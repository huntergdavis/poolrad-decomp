"""Project typed Pack E cells at the same boundaries as the Pack B checker."""
import ctypes as C
from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(1, str(HERE.parent / 'spells_pack_b'))
from bridge import Bridge as DosProjection, Boundary, Lease, Refused, encode, need
from projection import FIELDS, FRAMES, ZERO_VIEWS

OK, STOP, REFUSED = 0, 1, 2
U8, U16, U32 = C.c_uint8, C.c_uint16, C.c_uint32
HEADER = (HERE.parents[2] / 'src/experimental/spells_pack_e/spells.h').read_text()


def names(enum):
    body = HEADER.split('} ' + enum + ';', 1)[0].rsplit('typedef enum {', 1)[1]
    out = tuple(re.findall(r'\bPE_([A-Z0-9_]+)\b', body))
    need('=' not in body and out and len(out) == len(set(out)), 'unrecognized C enum layout')
    return out


ROLES, FIELDS_ENUM, SERVICES, LABELS, ROUTINES = map(names, (
    'PeRole', 'PeField', 'PeService', 'PeLabel', 'PeRoutine'))


def index_name(seq, index):
    need(0 <= index < len(seq), 'unknown typed enum value')
    return seq[index]


class Ref(C.Structure):
    _fields_ = [('token', U32), ('role', C.c_int)]


class Scalar(C.Structure):
    _fields_ = [('value', U16), ('present', U8)]


class Value(C.Structure):
    _fields_ = [('ref', Ref), ('scalar', Scalar)]


class Request(C.Structure):
    _fields_ = [('object', Ref), ('other', Ref)] + [(k, Scalar) for k in
                  ('key', 'amount', 'first', 'second', 'third', 'fourth')] + [('label', C.c_int)]


READ = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, Ref, U16, C.POINTER(Value))
WRITE = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, Ref, U16, C.POINTER(Value))
INVOKE = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, C.POINTER(Request), C.POINTER(Value))
STEP = C.CFUNCTYPE(C.c_int, C.c_void_p)


class Host(C.Structure):
    _fields_ = [('user', C.c_void_p), ('read', READ), ('write', WRITE), ('invoke', INVOKE),
                ('step', STEP), ('status', C.c_int)]


def configure(lib):
    lib.pe_run.argtypes = [C.POINTER(Host), C.c_int, C.POINTER(Scalar)]
    lib.pe_run.restype = C.c_int


def row_key(ident):
    _, unit, offset = ident.split('_')
    return f'{int(unit, 16):X}_{offset}'


def blank(value):
    return not (value.ref.token or value.ref.role or value.scalar.value or value.scalar.present)


def present(value):
    return Value(scalar=Scalar(value, 1))


class Bridge(DosProjection):
    """Reuse only the pinned DOS wire/comparison methods, not B's grants or C ABI."""
    def __init__(self, runner, row, image, case, calls):
        self.runner, self.case = runner, case
        self.id, self.row = row['id'], row_key(row['id'])
        need(self.row in FIELDS and self.row in FRAMES, 'unimplemented fixed row')
        self.calls = calls
        self.ram, self.initial, self.return_pc = runner.entry(row, image, case)
        self.ds, self.ss, self.cs = (self.initial[k] for k in ('ds', 'ss', 'cs'))
        self.targets = {(x['seg'], x['off']): x['load'] if x['far'] else self.cs for x in row['calls']}
        self.high = self.initial['ax'] >> 8
        self.sp = self.initial['sp']
        self._stack(self.initial['bp'])
        self.bp = self.sp
        self.size, self.exit_pop, self.result_width = FRAMES[self.row]
        self.sp = (self.sp - self.size) & 65535
        self.steps, self.pending = [], []
        self.generation, self.walks = 0, 0
        self.leases, self.null_roles, self.opcount = {}, {}, {}
        self.last_result = self.error = self.returned = self.result = None
        self.stop = False
        self.staged = None
        self.cbs = READ(self._read), WRITE(self._write), INVOKE(self._invoke), STEP(self._step)
        self.ctx = Host(None, *self.cbs, OK)

    def live(self):
        return STOP if self.stop else REFUSED if self.error else OK

    def fail(self, exc):
        self.error = str(exc) if isinstance(exc, Refused) else type(exc).__name__
        return REFUSED

    def mint(self, raw, role, source=None, *, zero_view=False):
        need(role != 'SCALAR', 'invalid reference role')
        lease = Lease(raw, role, self.generation, source)
        if raw == 0 and not zero_view:
            self.null_roles[role] = lease
            return Ref(0, ROLES.index(role))
        token = len(self.leases) + 1
        self.leases[token] = lease
        return Ref(token, ROLES.index(role))

    def lease(self, ref, roles, allow_nil=False):
        expected = index_name(ROLES, ref.role)
        need(expected in roles, 'wrong reference role')
        need(ref.token or allow_nil, 'nil dereference')
        item = self.leases.get(ref.token) if ref.token else self.null_roles.get(expected)
        need(item is not None and item.role == expected and item.generation == self.generation,
             'unbound, wrong-role or stale reference')
        need(item.source is None or self.fetch(*item.source, 4) == item.reference, 'rebound reference')
        return item

    def physical(self, token, roles, *, allow_nil=False):
        return self.lease(token, tuple(roles.split()) if isinstance(roles, str) else roles,
                          allow_nil).reference

    def push_ref(self, token, role, *, loaded=False):
        v = self.lease(token, (role,), True)
        # LES into a physical pair is distinct from direct ordered stack-memory pushes.
        if v.source is None or loaded:
            self.pair(v.reference)
        else:
            self.pair_from(*v.source, v.reference)

    def field_address(self, name, owner, index, write=False):
        spec = FIELDS[self.row].get(name)
        need(spec is not None and ('w' if write else 'r') in spec.mode and 0 <= index < spec.count,
             'field width/direction/index outside row grant')
        step = index - 256 if spec.signed_index and index >= 128 else index
        off = spec.offset + spec.stride * step
        if spec.space == 'object':
            val = self.physical(owner, spec.owners)
            return spec, val >> 16, (val + off) & 65535
        need(owner.token == 0 and owner.role == ROLES.index('SCALAR'), 'owner for scalar binding')
        if spec.space == 'ds':
            return spec, self.ds, off
        if spec.space == 'local':
            need(-self.size <= off and off + spec.width <= 0, 'field outside local frame')
        else:
            need(6 <= off and off + spec.width <= 6 + self.exit_pop, 'field outside arguments')
        return spec, self.ss, (self.bp + off) & 65535

    def effects(self, name, raw, write):
        # Legacy high-byte transport, never a typed decision input.
        if write and name in ('POISON_RECORD', 'POISON_TARGET'):
            self.high = (raw >> 8) & 255
        if self.row == '86_2540' and not write and name == 'ITEM_CURSOR':
            self.high = (raw | raw >> 16) >> 8 & 255
        if self.row == '86_190F' and not write and name == 'CURSOR':
            self.high = (raw | raw >> 16) >> 8 & 255
        if self.row == '38_2915' and write and name == 'THRESHOLD':
            self.high = (self.argument(6) - 5 * (11 - self.local(-1))) >> 8 & 255
        if self.row == '86_0F4F' and name == 'TARGETS':
            self.high = 0
        if self.row == '86_059C' and name in ('CHOICE_BYTES', 'KNOWN', 'PREPARED'):
            self.high = 0
        if self.row == '5E_20C3' and name == 'TARGET_MODE':
            self.area_high = self.high
            self.high = 0
        if self.row == '5E_20C3' and name == 'LINK_TARGET':
            self.area_high = ((raw | (raw >> 16)) >> 8) & 255
            self.high = self.area_high

    def _read(self, _user, field, owner, index, out):
        if self.live() != OK:
            return self.live()
        try:
            name = index_name(FIELDS_ENUM, field)
            need(blank(out.contents), 'read destination not clean')
            spec, seg, off = self.field_address(name, owner, index)
            raw = self.fetch(seg, off, spec.width)
            if spec.width == 4:
                zero_view = name in ZERO_VIEWS.get(self.row, ())
                out[0] = Value(ref=self.mint(raw, spec.kind, (seg, off), zero_view=zero_view))
            else:
                out[0] = present(raw)
            self.effects(name, raw, False)
            return OK
        except Exception as exc:
            return self.fail(exc)

    def _write(self, _user, field, owner, index, value):
        if self.live() != OK:
            return self.live()
        try:
            name = index_name(FIELDS_ENUM, field)
            spec, seg, off = self.field_address(name, owner, index, True)
            v = value.contents
            if spec.width == 4:
                need(v.scalar.present == 0 and v.scalar.value == 0, 'dirty scalar on reference write')
                if not v.ref.token:
                    need(index_name(ROLES, v.ref.role) == spec.kind, 'wrong nil write role')
                    raw = 0
                else:
                    raw = self.physical(v.ref, (spec.kind,), allow_nil=True)
            else:
                need(v.ref.token == 0 and v.ref.role == 0 and v.scalar.present == 1 and
                     v.scalar.value < (1 << (spec.width * 8)), 'invalid scalar write')
                raw = v.scalar.value
            self.store(seg, off, spec.width, raw)
            self.effects(name, raw, True)
            return OK
        except Exception as exc:
            return self.fail(exc)

    def _invoke(self, _user, op, request, out):
        if self.live() != OK:
            return self.live()
        try:
            from e_services import service
            tag = index_name(SERVICES, op)
            self.opcount[tag] = self.opcount.get(tag, 0) + 1
            q = Request.from_buffer_copy(request.contents)
            need(blank(out.contents), 'service destination not clean')
            reply = service(self, tag, index_name(LABELS, q.label), q)
            if not self.stop:
                out[0] = reply
            return self.live()
        except Exception as exc:
            return self.fail(exc)

    def _step(self, _user):
        if self.live() != OK:
            return self.live()
        self.walks += 1
        if self.walks > self.runner.long_run_limit({'id': self.id}):
            return self.fail(Refused('typed loop bound'))
        return OK

    def run(self, lib):
        result = Scalar()
        status = lib.pe_run(C.byref(self.ctx), ROUTINES.index(self.row), C.byref(result))
        if self.error:
            return 1
        if status != OK:
            if status == STOP and self.ctx.status == STOP and self.stop and not result.present and not result.value:
                return 2
            self.error = 'typed refusal or inconsistent terminal status'
            return 1
        need(self.ctx.status == OK and not self.stop, 'body ignored terminal stop')
        need(not self.pending and self.staged is None, 'procedure abandoned pending arguments')
        ip, cs = self.local(2, 2), self.local(4, 2)
        need(self.runner.linear(cs, ip) == self.return_pc, 'typed caller return changed')
        self.returned = dict(ip=ip, cs=cs, bp=self.local(0, 2), ss=self.ss, ds=self.ds,
                             sp=(self.bp + 6 + self.exit_pop) & 65535)
        if self.result_width:
            mask = (1 << (self.result_width * 8)) - 1
            need(result.present == 1 and result.value <= mask, 'explicit result missing or out of range')
            self.result = (mask, result.value)
        else:
            need(not result.present and not result.value, 'procedure returned an undeclared value')
        return 0
