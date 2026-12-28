"""Pack F ABI over Pack B's unchanged DOS wire, lease and comparator code."""
import ctypes as C
from pathlib import Path
import re
import sys

from projection import FIELDS, FRAMES

HERE = Path(__file__).resolve().parent
SRC = HERE.parents[2] / 'src/experimental/spells_pack_f'
sys.path.insert(1, str(HERE.parent / 'spells_pack_b'))
from bridge import Bridge as Wire, Lease, Refused, encode, need

OK, STOP, REFUSED = 0, 1, 2
U8, U16, U32 = C.c_uint8, C.c_uint16, C.c_uint32
HEADER = (SRC / 'spells.h').read_text()


def enum(typename):
    body = HEADER.split('} ' + typename + ';', 1)[0].rsplit('typedef enum {', 1)[1]
    values = tuple(re.findall(r'\bPF_([A-Z0-9_]+)\b', body))
    need(values and len(values) == len(set(values)) and '=' not in body, 'unrecognized F enum ABI')
    return values


ROLES, FIELD, SERVICE, NOTICE = map(enum, ('PfRole','PfField','PfService','PfNotice'))
ROWS = tuple(re.findall(r'^PF_ROW\(([A-F0-9_]+), (OVL_[A-F0-9_]+), (\w+)\)',
                        (SRC / 'rows.def').read_text(), re.M))
ROUTINES = tuple(key for key, _, _ in ROWS)
need(len(ROUTINES) == len(set(ROUTINES)) == 28, 'bad F routine ABI')


def lookup(seq, i):
    need(0 <= i < len(seq), 'unknown F enum value')
    return seq[i]


class Ref(C.Structure):
    _fields_ = [('token', U32), ('role', C.c_int)]


class Scalar(C.Structure):
    _fields_ = [('value', U16), ('present', U8)]


class Value(C.Structure):
    _fields_ = [('ref', Ref), ('scalar', Scalar)]


class Request(C.Structure):
    _fields_ = [(k, Ref) for k in ('object','other','output')] + [(k, Scalar) for k in
                  ('key','amount','first','second','third','fourth')]


READ = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, Ref, U16, C.POINTER(Value))
WRITE = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, Ref, U16, C.POINTER(Value))
SERVICE_CB = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, C.POINTER(Request), C.POINTER(Value))
STEP = C.CFUNCTYPE(C.c_int, C.c_void_p)


class Host(C.Structure):
    _fields_ = [('user', C.c_void_p), ('read', READ), ('write', WRITE),
                ('service', SERVICE_CB), ('step', STEP), ('status', C.c_int)]


def configure(lib):
    lib.pf_run.argtypes = [C.POINTER(Host), C.c_int, C.POINTER(Scalar)]
    lib.pf_run.restype = C.c_int


def row_key(ident):
    _, unit, offset = ident.split('_')
    return f'{int(unit, 16):X}_{offset}'


def present(value):
    return Value(scalar=Scalar(value, 1))


def blank(v):
    return not (v.ref.token or v.ref.role or v.scalar.value or v.scalar.present)


class Bridge(Wire):
    def __init__(self, runner, row, image, case, calls):
        self.id, self.row = row['id'], row_key(row['id'])
        need(self.row in FIELDS and self.row in FRAMES and self.row in ROUTINES, 'row outside F grants')
        self.runner, self.case, self.calls = runner, case, calls
        self.ram, self.initial, self.return_pc = runner.entry(row, image, case)
        self.ds, self.ss, self.cs = (self.initial[k] for k in ('ds', 'ss', 'cs'))
        self.targets = {(x['seg'],x['off']):x['load'] if x['far'] else self.cs for x in row['calls']}
        self.high = self.initial['ax'] >> 8
        self.sp = self.initial['sp']
        self._stack(self.initial['bp'])
        self.bp = self.sp
        self.size, self.exit_pop, self.result_width = FRAMES[self.row]
        self.sp = (self.bp - self.size) & 65535
        self.steps, self.pending = [], []
        self.leases, self.null_roles, self.opcount = {}, {}, {}
        self.generation, self.walks = 0, 0
        self.last_result = self.error = self.returned = self.result = self.staged = None
        self.stop = False
        self.cache = {}
        self.context()

    def context(self):
        self.cbs = READ(self._read), WRITE(self._write), SERVICE_CB(self._service), STEP(self._step)
        self.ctx = Host(None, *self.cbs, OK)

    def live(self):
        return STOP if self.stop else REFUSED if self.error else OK

    def fail(self, exc):
        self.error = str(exc) if isinstance(exc, Refused) else type(exc).__name__
        return REFUSED

    def mint(self, raw, role, source=None, *, zero=False):
        need(role in ROLES and role != 'ROOT', 'invalid F reference origin')
        item = Lease(raw, role, self.generation, source)
        if not raw and not zero:
            self.null_roles[role] = item
            return Ref(0, ROLES.index(role))
        token = len(self.leases) + 1
        self.leases[token] = item
        return Ref(token, ROLES.index(role))

    def lease(self, ref, roles, *, nil=False, explicit=False):
        role = lookup(ROLES, ref.role)
        need(role in roles and (ref.token or nil), 'wrong F role or nil dereference')
        item = self.leases.get(ref.token) if ref.token else self.null_roles.get(role)
        if not ref.token and explicit:
            return Lease(0, role, self.generation, None)
        need(item is not None and item.role == role and item.generation == self.generation,
             'unbound, stale or forged F reference')
        need(item.source is None or self.fetch(*item.source,4) == item.reference, 'rebound F reference')
        return item

    def push_ref(self, ref, roles, *, loaded=False, explicit=False):
        item = self.lease(ref, roles, nil=True, explicit=explicit)
        if loaded or item.source is None:
            self.pair(item.reference)
        else:
            self.pair_from(*item.source, item.reference)

    def field_address(self, name, owner, i, write=False):
        g = FIELDS[self.row].get(name)
        if isinstance(g, tuple):  # 1B11 cell output and four indexed ID outputs
            g = g[bool(i)]
        need(g is not None and ('w' if write else 'r') in g.mode and 0 <= i < g.count,
             f'{name}: direction/index outside F grant')
        n = i - 256 if g.signed and i >= 128 else i
        off = g.offset + g.stride*n
        if g.space == 'obj':
            raw = self.lease(owner, g.owner.split(), nil=g.unchecked).reference
            return g, raw >> 16, (raw + off) & 65535
        need(not owner.token and not owner.role, 'non-root F binding')
        if g.space == 'ds':
            return g, self.ds, off & 65535
        if g.space in ('loc','addr'):
            need(-self.size <= off < 0 and off + g.width <= 0, f'{name}: outside F local frame')
        else:
            need(g.space == 'arg' and 6 <= off and off + g.width <= 6 + self.exit_pop,
                 f'{name}: outside F caller arguments')
        return g, self.ss, (self.bp + off) & 65535

    def _read(self, _user, field, owner, index, out):
        if self.live() != OK:
            return self.live()
        try:
            from f_services import transport
            name = lookup(FIELD, field)
            need(blank(out.contents), 'dirty F read destination')
            # The C sign-extends its byte index before requesting this field.
            grant = FIELDS[self.row].get(name)
            if grant is not None and not isinstance(grant,tuple) and grant.signed:
                need(index <= 127 or index >= 0xff80, 'noncanonical F signed byte index')
                index &= 255
            g, seg, off = self.field_address(name, owner, index)
            if not g.width:
                raw = encode(seg,off)
                out[0] = Value(ref=self.mint(raw,g.result,zero=True))
            else:
                raw = self.fetch(seg,off,g.width)
                out[0] = Value(ref=self.mint(raw,g.result,(seg,off),zero=g.zero)) if g.width == 4 else present(raw)
            transport(self,name,index,raw,False)
            return OK
        except Exception as exc:
            return self.fail(exc)

    def _write(self, _user, field, owner, index, value):
        if self.live() != OK:
            return self.live()
        try:
            from f_services import transport
            name = lookup(FIELD, field)
            g, seg, off = self.field_address(name, owner, index, True)
            v = value.contents
            if g.width == 4:
                need(not v.scalar.present and not v.scalar.value, 'scalar on F reference write')
                raw = self.lease(v.ref,(g.result,),nil=True,explicit=True).reference
            else:
                need(not v.ref.token and not v.ref.role and v.scalar.present == 1 and
                     v.scalar.value < 1 << (8*g.width), 'F scalar write width')
                raw = v.scalar.value
            self.store(seg,off,g.width,raw)
            transport(self,name,index,raw,True)
            return OK
        except Exception as exc:
            return self.fail(exc)

    def _service(self, _user, op, request, out):
        if self.live() != OK:
            return self.live()
        try:
            from f_services import service
            tag = lookup(SERVICE,op)
            need(blank(out.contents), 'dirty F service result')
            reply = service(self,tag,Request.from_buffer_copy(request.contents))
            self.opcount[tag] = self.opcount.get(tag,0) + 1
            if not self.stop:
                out[0] = reply
            return self.live()
        except Exception as exc:
            return self.fail(exc)

    def _step(self, _user):
        if self.live() != OK:
            return self.live()
        from f_services import step_transport
        self.walks += 1
        if self.walks > self.runner.long_run_limit({'id':self.id}):
            return self.fail(Refused('F loop bound exceeded'))
        step_transport(self)
        return OK

    def run(self, lib):
        result = Scalar()
        status = lib.pf_run(C.byref(self.ctx),ROUTINES.index(self.row),C.byref(result))
        if self.error:
            return 1
        if status == STOP and self.ctx.status == STOP and self.stop and not result.present and not result.value:
            return 2
        try:
            need(status == OK and self.ctx.status == OK and not self.stop, 'F terminal status')
            need(not self.pending and self.staged is None, 'F left staged call arguments')
            ip, cs = self.local(2,2), self.local(4,2)
            need(self.runner.linear(cs,ip) == self.return_pc, 'F caller return changed')
            self.returned = dict(ip=ip,cs=cs,bp=self.local(0,2),ss=self.ss,ds=self.ds,
                                 sp=(self.bp+6+self.exit_pop)&65535)
            if self.result_width:
                mask = (1 << (8*self.result_width))-1
                need(result.present == 1 and result.value <= mask, 'missing or invalid F result')
                self.result = mask,result.value
            else:
                need(not result.present and not result.value, 'F procedure returned a value')
            return 0
        except Refused as exc:
            self.fail(exc)
            return 1
