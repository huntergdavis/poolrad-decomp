"""Project typed Pack D cells at the same boundaries as the Pack B checker."""
import ctypes as C
from pathlib import Path
import re
import sys

HERE = Path(__file__).resolve().parent
sys.path.append(str(HERE.parent / 'spells_pack_b'))
from bridge import Bridge as DosProjection, Boundary, Lease, Refused, encode, need
from projection import FIELDS, FRAMES, ZERO_VIEWS

OK, STOP, REFUSED = 0, 1, 2
U8, U16, U32 = C.c_uint8, C.c_uint16, C.c_uint32
HEADER = (HERE.parents[2] / 'src/experimental/spells_pack_d/spells.h').read_text()


def names(enum):
    body = HEADER.split('} ' + enum + ';', 1)[0].rsplit('typedef enum {', 1)[1]
    out = tuple(re.findall(r'\bPD_([A-Z0-9_]+)\b', body))
    need('=' not in body and out and len(out) == len(set(out)), 'unrecognized C enum layout')
    return out


ROLES, FIELDS_ENUM, SERVICES, LABELS, ROUTINES = map(names, (
    'PdRole', 'PdField', 'PdService', 'PdLabel', 'PdRoutine'))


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
    lib.pd_run.argtypes = [C.POINTER(Host), C.c_int, C.POINTER(Scalar)]
    lib.pd_run.restype = C.c_int


def signed(value):
    return value if value < 128 else value - 256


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
        self.runner, self.case, self.row_definition = runner, case, row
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
        self.last_scalars = {}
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
        if spec.space == 'restoration_table':
            return spec, self.ds, (spec.offset + signed(index >> 8) * 56 + signed((index + 1) & 255) * 4) & 65535
        if spec.space == 'ds':
            return spec, self.ds, off
        if spec.space == 'local':
            need(-self.size <= off and off + spec.width <= 0, 'field outside local frame')
        else:
            need(6 <= off and off + spec.width <= 6 + self.exit_pop, 'field outside arguments')
        return spec, self.ss, (self.bp + off) & 65535

    def fetch(self, seg, off, width=1):
        if self.row != '9E_110D':
            return super().fetch(seg, off, width)
        # Each operand is physically contiguous, including a crossing at FFFFh.
        loc = self.runner.linear(seg, off)
        return sum(self.ram[(loc + i) & (len(self.ram) - 1)] << (8 * i) for i in range(width))

    def effects(self, name, raw, write):
        # Wire-only incidental high byte from source-proven operations.
        if not write:
            self.last_scalars[name] = raw
        if write and name in ('SAVED_TARGET', 'SAVED_NEXT'):
            self.high = (raw >> 8) & 255
        if not write and ((self.row == '1E_02ED' and name == 'KEY_TABLE') or
                          (self.row == '9E_100A' and name == 'KEY_TABLE')):
            self.high = 0
        if self.row == '86_2C43' and not write and name == 'TABLE_LOW':
            self.high = raw >> 8
        if self.row == '86_2385' and write and name == 'ROLL_GATE':
            power, tag = (self.last_scalars.get(k, 0) for k in ('LEVEL', 'RESTORE_LEVEL'))
            if power != tag:
                chance = 50 + (5 if power > tag else 2) * (power - tag)
                self.high = (chance >> 8) & 255
        if not write and name == 'DISPEL_CURSOR_TEST':
            self.high = (((raw >> 16) | raw) >> 8) & 255
        if self.row == '86_2385' and write and name == 'RESTORE_LEVEL':
            self.last_scalars[name] = raw
        if self.row == '9E_175D' and write and name == 'HEAL_VALUE' and 'CALL_AMOUNT' in self.last_scalars:
            self.high = (self.last_scalars.pop('CALL_AMOUNT') + self.last_scalars.get('HEAL_VALUE', 0)) >> 8
        if self.row == '38_2122' and write and name == 'DRAIN_QUOTIENT':
            self.high = 0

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
                if self.row == '86_028D' and name == 'NODE_NEXT' and not v.ref.token:
                    need(index_name(ROLES, v.ref.role) == spec.kind, 'wrong nil write role')
                    raw = 0
                else:
                    raw = self.physical(v.ref, (spec.kind,), allow_nil=True)
            else:
                need(v.ref.token == 0 and v.ref.role == 0 and v.scalar.present == 1 and
                     v.scalar.value < (1 << (spec.width * 8)), 'invalid scalar write')
                raw = v.scalar.value
            self.store(seg, off, spec.width, raw)
            if self.row == '86_028D' and name == 'NODE_NEXT' and raw == 0:
                self.high = 0
            self.effects(name, raw, True)
            return OK
        except Exception as exc:
            return self.fail(exc)

    def _invoke(self, _user, op, request, out):
        if self.live() != OK:
            return self.live()
        try:
            from d_services import service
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
        if self.walks > self.runner.long_run_limit(self.row_definition):
            return self.fail(Refused('typed loop bound'))
        return OK

    def indirect(self, site, pointer_slot, pop, ret):
        need(self.live() == OK and self.calls.get((0, site)) == pop and self.row == '9E_0000',
             'indirect site outside fixture ABI')
        need(len(self.pending) >= pop // 2 and self.pending == [(self.sp + 2 * i) & 65535
             for i in range(len(self.pending) - 1, -1, -1)], 'invalid indirect pending words')
        raw = self.fetch(self.ds, pointer_slot, 4)
        seg, off = raw >> 16, raw & 65535
        self.runner.live_target(self.id, site, seg, off, pop, set())
        self._stack(self.cs)
        self._stack(ret)
        self.steps.append(Boundary(seg, off, pop, self.sp, self.ss, self.ds, self.bp, seg, self.cs,
                                   ret, tuple(self.pending), bytes(self.ram)))
        ordinal = len(self.steps)
        need(ordinal <= 4096, 'indirect helper limit')
        if ordinal == self.case['stop']:
            self.stop = True
            return
        updated = dict(self.initial, bp=self.bp, sp=self.sp, cs=seg, ip=off)
        self.runner.stub(self.case, ordinal, self.ram, updated, pop, 'far')
        need(updated['ip'] == ret and updated['cs'] == self.cs and updated['bp'] == self.bp,
             'indirect return binding changed')
        self.sp, self.high = updated['sp'], updated['ax'] >> 8
        self.last_result = updated
        self.generation += 1
        if pop:
            del self.pending[-pop // 2:]

    def run(self, lib):
        result = Scalar()
        status = lib.pd_run(C.byref(self.ctx), ROUTINES.index(self.row), C.byref(result))
        if self.error:
            return 1
        if status != OK:
            if status == STOP and self.ctx.status == STOP and self.stop and not result.present and not result.value:
                return 2
            self.error = 'typed refusal or inconsistent terminal status'
            return 1
        need(self.ctx.status == OK and not self.stop, 'body ignored terminal stop')
        need(self.size or not self.pending, 'frameless procedure abandoned pending arguments')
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
