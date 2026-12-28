"""One DOS projection and one comparison for every pack.

The typed body sees role-tagged tokens and present/absent scalars only. This
side owns addresses, the frame, pushed words and helper bindings, all taken
from the row table.
"""
from __future__ import annotations

import ctypes as C
from dataclasses import dataclass, replace
import re

from snapshot import paired

OK, STOP, REFUSED = 0, 1, 2
RETURNED, UNSUPPORTED, STOPPED = 0, 1, 2      # the runner's terminal codes
U8, U16, U32 = C.c_uint8, C.c_uint16, C.c_uint32
HELPER_LIMIT = 4096


class Refused(RuntimeError):
    pass


def need(ok, reason):
    if not ok:
        raise Refused(reason)


class Ref(C.Structure):
    _fields_ = [('token', U32), ('role', C.c_int)]


class Scalar(C.Structure):
    _fields_ = [('value', U16), ('present', U8)]


class Value(C.Structure):
    _fields_ = [('ref', Ref), ('scalar', Scalar)]


HEADER = '''typedef struct { uint32_t token; %Role role; } %Ref;
typedef struct { uint16_t value; uint8_t present; } %Scalar;
typedef struct { REQUEST } %Request;
typedef struct { %Ref ref; %Scalar scalar; } %Value;
typedef struct { void *user; %Status (*read)(void *, %Field, %Ref, INDEX, %Value *);
%Status (*write)(void *, %Field, %Ref, INDEX, const %Value *);
%Status (*service)(void *, %Service, const %Request *, %Value *);
%Status (*step)(void *); %Status status; } %Host;
%Status ENTRY(%Host *host, %Routine routine, %Scalar *result);'''


class Abi:
    """The typed ABI read from the pinned header; any other layout is refused."""
    def __init__(self, text, kind, constant, entry):
        text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
        text = re.sub(r'//[^\n]*', ' ', text)
        text = ' '.join(re.sub(r'^\s*#[^\n]*', ' ', text, flags=re.M).split())
        enums = {}

        def enum(m):
            names = [n.strip() for n in m[1].split(',')]
            need(all(re.fullmatch(re.escape(constant) + r'[A-Z0-9_]+', n) for n in names) and
                 len(names) == len(set(names)) and m[2] not in enums, 'unrecognized C enum layout')
            enums[m[2]] = tuple(n[len(constant):] for n in names)
            return ''
        text = ' '.join(re.sub(r'typedef enum \{([^{}]*)\} (\w+);', enum, text).split())
        need(set(enums) == {kind + n for n in ('Status', 'Role', 'Field', 'Service', 'Label', 'Routine')},
             'typed enum set')
        need(enums[kind + 'Status'] == ('OK', 'STOP', 'REFUSED'), 'status enum')
        self.roles, self.fields, self.services, self.labels, self.routines = (
            enums[kind + n] for n in ('Role', 'Field', 'Service', 'Label', 'Routine'))
        need(self.roles[0] == 'SCALAR' and self.labels[0] == 'NO_LABEL', 'zero role or label')
        want = re.escape(' '.join(HEADER.replace('%', kind).replace('ENTRY', entry).split()))
        want = want.replace('REQUEST', r'(?P<request>[^{}]*)').replace('INDEX', r'(?P<index>uint8_t|uint16_t)', 1)
        m = re.fullmatch(want.replace('INDEX', r'(?P=index)'), text)
        need(m, 'typed struct or entry layout is not the bridge ABI')
        members = []
        for part in m['request'].split(';')[:-1]:
            ctype, _, names = part.strip().partition(' ')
            ctype = {kind + 'Ref': Ref, kind + 'Scalar': Scalar, kind + 'Label': C.c_int}.get(ctype)
            need(ctype is not None, 'request member type')
            members += [(n.strip(), ctype) for n in names.split(',')]
        need([n for n, t in members if t is Ref] == ['object', 'other'] and
             [n for n, t in members if t is C.c_int] == ['label'], 'request reference or label members')
        self.scalars = tuple(n for n, t in members if t is Scalar)
        index = U8 if m['index'] == 'uint8_t' else U16
        self.Request = type('Request', (C.Structure,), {'_fields_': members})
        self.READ = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, Ref, index, C.POINTER(Value))
        self.WRITE = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, Ref, index, C.POINTER(Value))
        self.SERVICE = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, C.POINTER(self.Request), C.POINTER(Value))
        self.STEP = C.CFUNCTYPE(C.c_int, C.c_void_p)
        self.Host = type('Host', (C.Structure,), {'_fields_': [
            ('user', C.c_void_p), ('read', self.READ), ('write', self.WRITE), ('service', self.SERVICE),
            ('step', self.STEP), ('status', C.c_int)]})
        self.entry = entry

    def bind(self, library):
        function = getattr(library, self.entry)
        function.argtypes = [C.POINTER(self.Host), C.c_int, C.POINTER(Scalar)]
        function.restype = C.c_int
        return function

    def check(self, rows):
        """Every name in the table exists in the header, and the routine set is the same."""
        need(set(rows) == set(self.routines), 'row table and typed routines differ')
        for row in rows.values():
            for name, g in row.fields.items():
                need(name in self.fields and {g.kind, *g.owners} <= set(self.roles), row.id + ': undeclared field ' + name)
            for (service, label), variants in row.sites.items():
                need(service in self.services and label in self.labels, row.id + ': undeclared service ' + service)
                for s in variants:
                    need(set(s.refs) <= set(self.roles[1:]) and set(s.scalars) <= set(self.scalars),
                         row.id + ': undeclared request member')


@dataclass(frozen=True)
class Lease:
    raw: int
    role: str
    generation: int
    source: tuple | None


@dataclass(frozen=True)
class Boundary:
    seg: int
    off: int
    pop: int
    cs: int
    ip: int
    sp: int
    ss: int
    ds: int
    bp: int
    return_ip: int
    return_cs: int
    pending: tuple
    ram: bytes


@dataclass(frozen=True)
class Outcome:
    status: int
    steps: tuple
    ram: bytes
    returned: dict | None
    result: tuple | None     # (mask, value) or None for a procedure
    result_width: int


def named(names, i):
    need(0 <= i < len(names), 'unknown typed enum value')
    return names[i]


class Projection:
    def __init__(self, abi, row, runner, fixture, image, case, direct, through):
        self.abi, self.row, self.runner, self.case = abi, row, runner, case
        self.direct, self.through = direct, through
        self.ram, self.initial, self.return_to = runner.entry(fixture, image, case)
        self.ds, self.ss, self.cs = (self.initial[k] for k in ('ds', 'ss', 'cs'))
        self.loads = {(c['seg'], c['off']): c['load'] if c['far'] else self.cs
                      for c in fixture['calls'] if 'indirect' not in c}
        self.step_limit = runner.long_run_limit(fixture)
        self.ah = self.initial['ax'] >> 8
        self.sp = self.initial['sp']
        self.stack(self.initial['bp'])
        self.bp = self.sp
        self.sp = (self.sp - row.frame) & 65535
        self.steps, self.pending = [], []
        self.leases, self.nils = {}, {}
        self.generation = self.walked = 0
        self.reply = self.error = None
        self.stopped = False

    # Memory and stack -----------------------------------------------------
    def places(self, seg, off, width):
        out = tuple(self.runner.linear(seg & 65535, (off + i) & 65535) for i in range(width))
        need(all(0 <= p < len(self.ram) for p in out) and len(set(out)) == width, 'outside bounded DOS memory')
        return out

    def fetch(self, seg, off, width):
        return int.from_bytes(bytes(self.ram[p] for p in self.places(seg, off, width)), 'little')

    def store(self, seg, off, width, value):
        for p, b in paired(self.places(seg, off, width), value.to_bytes(width, 'little')):
            self.ram[p] = b

    def stack(self, value):
        self.sp = (self.sp - 2) & 65535
        self.store(self.ss, self.sp, 2, value)

    def push(self, value):
        self.stack(value)
        self.pending.append(self.sp)

    def push_byte(self, value):
        need(0 <= value <= 255, 'byte operand width')
        self.push(self.ah << 8 | value)

    def push_word(self, value):
        self.ah = value >> 8
        self.push(value)

    def push_pair(self, seg, off):
        self.push(seg & 65535)
        self.push(off & 65535)

    def push_memory_pair(self, seg, off, expected=None):
        # Two separate reads in DOS order: the first push may alias the second word.
        need(expected is None or self.fetch(seg, off, 4) == expected, 'staged source is not the granted binding')
        self.push(self.fetch(seg, off + 2, 2))
        self.push(self.fetch(seg, off, 2))

    # References -----------------------------------------------------------
    def mint(self, raw, role, source=None, zero_view=False):
        need(role in self.abi.roles[1:], 'invalid reference role')
        lease = Lease(raw, role, self.generation, source)
        if raw == 0 and not zero_view:
            self.nils[role] = lease
            return Ref(0, self.abi.roles.index(role))
        token = len(self.leases) + 1
        self.leases[token] = lease
        return Ref(token, self.abi.roles.index(role))

    def lease(self, ref, roles, nil=False):
        role = named(self.abi.roles, ref.role)
        need(role in roles, 'wrong reference role')
        need(ref.token or nil, 'nil dereference')
        item = self.leases.get(ref.token) if ref.token else self.nils.get(role)
        need(item is not None and item.role == role and item.generation == self.generation,
             'unbound, wrong-role or stale reference')
        need(item.source is None or self.fetch(*item.source, 4) == item.raw, 'rebound reference')
        return item

    # Typed callbacks ------------------------------------------------------
    def live(self):
        return REFUSED if self.error else STOP if self.stopped else OK

    def guarded(self, action):
        if self.live() != OK:
            return self.live()
        try:
            action()
        except Exception as exc:
            self.error = str(exc) if isinstance(exc, Refused) else type(exc).__name__
        return self.live()

    def place(self, name, owner, index, access):
        g = self.row.fields.get(name)
        need(g is not None and access in g.mode and 0 <= index < g.count, 'field, direction or index outside row grant')
        off = g.offset + g.stride * (index - 256 if g.signed and index >= 128 else index)
        if g.space == 'object':
            raw = self.lease(owner, g.owners).raw
            return g, raw >> 16, (raw + off) & 65535
        need(owner.token == 0 and owner.role == 0, 'owner for a scalar binding')
        if g.space == 'ds':
            return g, self.ds, off & 65535
        if g.space == 'absent':
            need(self.fetch(self.ss, self.bp + g.absent_when_nil, 4) == 0, 'absent exchange used with a nonnil head')
            return g, 0, off
        if g.space == 'local':
            need(-self.row.frame <= off and off + g.width <= 0, 'field outside local frame')
        else:
            need(6 <= off and off + g.width <= 6 + self.row.pops, 'field outside arguments')
        return g, self.ss, (self.bp + off) & 65535

    def follow_ah(self, rule, raw):
        if rule == 'zero':
            self.ah = 0
        elif rule == 'high':
            self.ah = raw >> 8 & 255
        elif rule == 'fold':
            self.ah = (raw >> 16 | raw) >> 8 & 255

    def read(self, name, owner, index, out):
        need(not (out.ref.token or out.ref.role or out.scalar.value or out.scalar.present), 'read destination not clean')
        g, seg, off = self.place(name, owner, index, 'r')
        raw = self.fetch(seg, off, g.width)
        if g.width == 4:
            out.ref = self.mint(raw, g.kind, (seg, off), g.zero_view)
        else:
            out.scalar = Scalar(raw, 1)
        self.follow_ah(g.ah_read, raw)

    def write(self, name, owner, index, value):
        g, seg, off = self.place(name, owner, index, 'w')
        if g.width == 4:
            need(not value.scalar.present and not value.scalar.value, 'dirty scalar on reference write')
            if g.nil_write and not value.ref.token:
                need(named(self.abi.roles, value.ref.role) == g.kind, 'wrong nil write role')
                raw = 0
            else:
                raw = self.lease(value.ref, (g.kind,), nil=True).raw
        else:
            need(not value.ref.token and not value.ref.role and value.scalar.present == 1 and
                 value.scalar.value < 1 << g.width * 8, 'invalid scalar write')
            raw = value.scalar.value
        self.store(seg, off, g.width, raw)
        self.follow_ah(g.ah_write, raw)

    def request(self, site, q):
        for name in self.abi.scalars:
            v = getattr(q, name)
            if name in site.scalars:
                need(v.present == 1 and v.value <= site.scalars[name], 'required service scalar missing or out of range')
            else:
                need(not v.present and not v.value, 'undeclared service scalar')
        for i, ref in enumerate((q.object, q.other)):
            if i < len(site.refs):
                self.lease(ref, (site.refs[i],), nil=True)
            else:
                need(not ref.token and not ref.role, 'undeclared service reference')

    def service(self, service, label, q, out):
        need(not (out.ref.token or out.ref.role or out.scalar.value or out.scalar.present), 'service destination not clean')
        variants = self.row.sites.get((service, label))
        need(variants, 'service outside row')
        site = next((s for s in variants if s.when is None or getattr(q, s.when[0]).value == s.when[1]), None)
        need(site is not None, 'no declared variant for this request')
        self.request(site, q)
        if site.reply == 'same':
            a, b = (self.lease(r, (role,), nil=True).raw for r, role in paired((q.object, q.other), site.refs))
            out.scalar = Scalar(int(a == b), 1)
            return
        if site.carried:
            *words, ax = (getattr(q, n).value for n in site.carried)
            need([self.fetch(self.ss, off, 2) for off in self.pending] == words and
                 self.reply is not None and self.reply['ax'] == ax, 'carried words mismatch')
        for action in site.pushes:
            self.perform(action, site, q)
        if site.call:
            reply = self.call(*site.call)
        else:
            slot, index, at, pop, ret = site.indirect
            reply = self.call_through(at, slot + (4 * getattr(q, index).value if index else 0), pop, ret)
        if reply is None or site.reply is None:
            return
        if site.reply == 'low':
            out.scalar = Scalar(reply['ax'] & 255, 1)
        elif site.reply == 'word':
            out.scalar = Scalar(reply['ax'], 1)
        elif site.reply == 'zf':
            out.scalar = Scalar(int(bool(reply['flags'] & 0x40)), 1)
        else:
            out.ref = self.mint(reply['dx'] << 16 | reply['ax'], site.reply.removeprefix('ref:'))

    def perform(self, action, site, q):
        kind, *a = action
        if kind == 'ref':
            lease = self.lease(getattr(q, a[0]), (site.refs[a[0] == 'other'],), nil=True)
            # "!" is LES into registers first; otherwise the pair is pushed from its own cell.
            if lease.source is None or a[1]:
                self.push_pair(lease.raw >> 16, lease.raw)
            else:
                self.push_memory_pair(*lease.source, lease.raw)
        elif kind == 'byte':
            self.push_byte(getattr(q, a[0]).value)
        elif kind == 'word':
            self.push_word(getattr(q, a[0]).value)
        elif kind == 'literal':
            self.push_byte(a[0])
        elif kind == 'literal_word':
            self.push_word(a[0])
        elif kind == 'raw':
            self.push(a[0])
        elif kind == 'carry_ax':
            need(self.reply is not None, 'no reply to carry')
            self.push_word(self.reply['ax'])
        elif kind == 'ah_zero':
            self.ah = 0
        elif kind == 'memory':
            self.push(self.fetch(self.ds, a[0], 2))
        elif kind == 'pair_code':
            self.push_pair(self.cs, a[0])
        elif kind == 'pair_data':
            self.push_pair(self.ds, a[0] + (a[1] * getattr(q, a[2]).value if a[2] else 0))
        elif kind == 'pair_local':
            need(0 < a[0] <= self.row.frame or self.row.frame == 0, 'local pointer outside frame')
            self.push_pair(self.ss, self.bp - a[0])
        elif kind == 'pair_argument':
            self.push_memory_pair(self.ss, self.bp + a[0])
        elif kind == 'pair_memory':
            self.push_memory_pair(self.ds, a[0])
        else:
            raise Refused('unknown push')

    # Helper boundaries ----------------------------------------------------
    def shape(self, pop):
        n = len(self.pending)
        need(n >= pop // 2 and self.pending == [(self.sp + 2 * i) & 65535 for i in range(n - 1, -1, -1)],
             'malformed pending shape')

    def call(self, seg, off, pop, ret):
        need(self.direct.get((seg, off)) == pop, 'target or popped bytes outside the fixture ABI')
        self.shape(pop)
        load = self.loads[seg, off]
        need(not seg or self.fetch(self.cs, ret - 2, 2) == load, 'loaded helper binding changed')
        return self.boundary(seg, off, load, pop, ret)

    def call_through(self, at, slot, pop, ret):
        need(self.through.get(at) == pop, 'indirect site outside the fixture ABI')
        self.shape(pop)
        raw = self.fetch(self.ds, slot, 4)
        seg, off = raw >> 16, raw & 65535
        self.runner.live_target(self.row.id, at, seg, off, pop, set())
        return self.boundary(seg, off, seg, pop, ret)

    def boundary(self, seg, off, load, pop, ret):
        self.stack(self.cs)
        self.stack(ret)
        self.steps.append(Boundary(seg, off, pop, load, off, self.sp, self.ss, self.ds, self.bp, ret, self.cs,
                                   tuple(self.pending), bytes(self.ram)))
        need(len(self.steps) <= HELPER_LIMIT, 'typed helper limit')
        if len(self.steps) == self.case['stop']:
            self.stopped = True
            return None
        after = dict(self.initial, bp=self.bp, sp=self.sp, cs=load, ip=off)
        self.runner.stub(self.case, len(self.steps), self.ram, after, pop, 'far')
        need((after['ip'], after['cs'], after['bp']) == (ret, self.cs, self.bp), 'helper did not return to its binding')
        self.sp, self.ah, self.reply = after['sp'], after['ax'] >> 8, after
        self.generation += 1
        if pop:
            del self.pending[-(pop // 2):]
        return after

    def walk(self):
        self.walked += 1
        need(self.walked <= self.step_limit, 'typed loop bound')

    def run(self, function):
        abi = self.abi
        callbacks = (
            abi.READ(lambda _u, f, owner, i, out: self.guarded(lambda: self.read(named(abi.fields, f), owner, i, out[0]))),
            abi.WRITE(lambda _u, f, owner, i, v: self.guarded(lambda: self.write(named(abi.fields, f), owner, i, v[0]))),
            abi.SERVICE(lambda _u, s, q, out: self.guarded(lambda: self.service(
                named(abi.services, s), named(abi.labels, q[0].label), abi.Request.from_buffer_copy(q[0]), out[0]))),
            abi.STEP(lambda _u: self.guarded(self.walk)))
        host, result = abi.Host(None, *callbacks, OK), Scalar()
        status = function(C.byref(host), abi.routines.index(self.row.key), C.byref(result))
        need(self.error is None, self.error)
        need(status == host.status and status in (OK, STOP), 'typed refusal or inconsistent terminal status')
        need((status == STOP) == self.stopped, 'body and helper stop disagree')
        if self.stopped:
            need(not result.present and not result.value, 'a stopped body returned a value')
            return Outcome(STOPPED, tuple(self.steps), bytes(self.ram), None, None, self.row.result)
        need(self.row.frame or not self.pending, 'frameless body left pending arguments')
        old_bp, ip, cs = (self.fetch(self.ss, self.bp + k, 2) for k in (0, 2, 4))
        need(self.runner.linear(cs, ip) == self.return_to, 'typed caller return changed')
        returned = dict(ip=ip, cs=cs, bp=old_bp, ss=self.ss, ds=self.ds, sp=(self.bp + 6 + self.row.pops) & 65535)
        value = None
        if self.row.result:
            mask = (1 << self.row.result * 8) - 1
            need(result.present == 1 and result.value <= mask, 'explicit result missing or out of range')
            value = mask, result.value
        else:
            need(not result.present and not result.value, 'procedure returned an undeclared value')
        return Outcome(RETURNED, tuple(self.steps), bytes(self.ram), returned, value, self.row.result)


TERMINAL = ('ip', 'cs', 'bp', 'ss', 'ds', 'sp')


def compare(outcome, reference, slots, word):
    """The first differing field by name, or None. Nothing is skipped when it is missing.

    reference: (status, events, registers, RAM) of an independent run; slots: per
    helper, the pending word addresses derived from the original's own frame.
    """
    status, events, regs, ram = reference
    if outcome.status != status or status not in (RETURNED, STOPPED):
        return 'status'
    if not len(outcome.steps) == len(events) == len(slots):
        return 'helper count'
    for i, (b, (seg, off, state, memory, kind, pop, skip), want) in enumerate(paired(outcome.steps, events, slots), 1):
        if kind != 'far' or skip:
            return f'helper {i} kind'
        for name, ours, theirs in (('seg', b.seg, seg), ('off', b.off, off), ('pop', b.pop, pop),
                                   *((k, getattr(b, k), state[k]) for k in ('cs', 'ip', 'sp', 'ss', 'ds', 'bp')),
                                   ('return_ip', b.return_ip, word(memory, state['ss'], state['sp'])),
                                   ('return_cs', b.return_cs, word(memory, state['ss'], state['sp'] + 2)),
                                   ('pending', b.pending, want)):
            if ours != theirs:
                return f'helper {i} {name}'
        for k, at in enumerate(want):
            if word(b.ram, b.ss, at) != word(memory, state['ss'], at):
                return f'helper {i} pending word {k}'
        if b.ram != memory:
            return f'helper {i} RAM'
    if outcome.ram != ram:
        return 'final RAM'
    if status == STOPPED:
        if not events or outcome.steps[-1].ram != ram or outcome.returned is not None or outcome.result is not None:
            return 'stop terminal'
        return None
    if outcome.returned is None or set(outcome.returned) != set(TERMINAL):
        return 'return binding'
    for name in TERMINAL:
        if outcome.returned[name] != regs[name]:
            return 'return ' + name
    if (outcome.result is None) != (outcome.result_width == 0):
        return 'result presence'
    if outcome.result is not None:
        mask, value = outcome.result
        if mask != (1 << 8 * outcome.result_width) - 1 or regs['ax'] & mask != value:
            return 'result value'
    return None


def flip(data, at):
    out = bytearray(data)
    out[at] ^= 1
    return bytes(out)


def mutations(outcome, linear):
    """(expected difference, altered outcome) for every field the comparison claims to check."""
    yield 'status', replace(outcome, status=STOPPED if outcome.status == RETURNED else RETURNED)
    yield 'final RAM', replace(outcome, ram=flip(outcome.ram, 0x500))
    n = len(outcome.steps)
    if n:
        def at(i, **changes):
            steps = list(outcome.steps)
            steps[i] = replace(steps[i], **changes)
            return replace(outcome, steps=tuple(steps))
        yield 'helper count', replace(outcome, steps=outcome.steps[:-1])
        for i in {0, n - 1}:
            b = outcome.steps[i]
            for name in ('seg', 'off', 'pop', 'cs', 'ip', 'sp', 'ss', 'ds', 'bp', 'return_ip', 'return_cs'):
                yield f'helper {i + 1} {name}', at(i, **{name: getattr(b, name) ^ 1})
            yield f'helper {i + 1} pending', at(i, pending=(*b.pending, b.sp))
            if b.pending:
                yield f'helper {i + 1} pending', at(i, pending=b.pending[1:])
                yield f'helper {i + 1} pending word 0', at(i, ram=flip(b.ram, linear(b.ss, b.pending[0])))
            yield f'helper {i + 1} RAM', at(i, ram=flip(b.ram, 0x500))
        swapped = [i for i in range(n - 1) if (outcome.steps[i].seg, outcome.steps[i].off) !=
                   (outcome.steps[i + 1].seg, outcome.steps[i + 1].off)]
        if swapped:
            i, steps = swapped[0], list(outcome.steps)
            steps[i], steps[i + 1] = steps[i + 1], steps[i]
            yield f'helper {i + 1} ', replace(outcome, steps=tuple(steps))
    if outcome.status == STOPPED:
        yield 'stop terminal', replace(outcome, returned={})
        yield 'stop terminal', replace(outcome, result=(255, 0))
        return
    yield 'return binding', replace(outcome, returned=None)
    yield 'return binding', replace(outcome, returned={k: v for k, v in outcome.returned.items() if k != 'sp'})
    for name in TERMINAL:
        yield 'return ' + name, replace(outcome, returned=dict(outcome.returned, **{name: outcome.returned[name] ^ 1}))
    if outcome.result is None:
        yield 'result presence', replace(outcome, result=(255, 0))
    else:
        yield 'result presence', replace(outcome, result=None)
        yield 'result value', replace(outcome, result=(outcome.result[0], outcome.result[1] ^ 1))
        yield 'result value', replace(outcome, result=(0, 0))


def survivors(outcome, reference, slots, word, linear):
    """Run every mutation; return (count, those not reported as the altered field)."""
    count, bad = 0, []
    for expected, altered in mutations(outcome, linear):
        count += 1
        found = compare(altered, reference, slots, word)
        if found is None or not found.startswith(expected):
            bad.append((expected, found))
    return count, bad
