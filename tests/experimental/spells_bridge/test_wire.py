#!/usr/bin/env python3
"""Bridge controls with synthetic data only: no compiler, runner or game media.

A Python body drives the real C callbacks. The reference side is written by
hand below, instruction by instruction, and shares no code with wire.py.
"""
import copy
import json

import rows
from snapshot import Unbound, paired
import wire

HEADER = '''
#ifndef X
#define X
#include <stdint.h>
typedef enum { PZ_OK, PZ_STOP, PZ_REFUSED } PzStatus;
typedef enum { PZ_SCALAR, PZ_ITEM, PZ_ACTOR } PzRole; /* note */
typedef struct { uint32_t token; PzRole role; } PzRef;
typedef struct { uint16_t value; uint8_t present; } PzScalar;
typedef enum { PZ_CALL_ITEM, PZ_MARK, PZ_SAVED, PZ_OUT_REF } PzField;
typedef enum { PZ_ASK, PZ_TELL } PzService;
typedef enum { PZ_NO_LABEL, PZ_PRIMARY } PzLabel;
typedef struct { PzRef object, other; PzScalar key, amount; PzLabel label; } PzRequest;
typedef struct { PzRef ref; PzScalar scalar; } PzValue;
typedef struct { void *user; PzStatus (*read)(void *, PzField, PzRef, uint8_t, PzValue *);
 PzStatus (*write)(void *, PzField, PzRef, uint8_t, const PzValue *);
 PzStatus (*service)(void *, PzService, const PzRequest *, PzValue *);
 PzStatus (*step)(void *); PzStatus status; } PzHost;
typedef enum { PZ_1_0010 } PzRoutine;
PzStatus pz_run(PzHost *host, PzRoutine routine, PzScalar *result);
#endif
'''
TABLE = dict(pack='z', commit='0' * 40, tree='0' * 40, lock='l', inherited=[], present=[], successors={}, unseen=[], wrong=[dict(file='f', old='a', new='b', rows=['1_0010'])],
             abi=dict(header='h', sources='s', type='Pz', constant='PZ_', entry='pz_run'),
             expected=dict(rows=1, cases=2, returns=1, stops=1), rows={'1_0010': dict(
                 id='OVL_0001_0010', frame=4, pops=4, result=1,
                 fields=dict(CALL_ITEM=dict(at='argument', off=6, w=4, kind='ITEM'), MARK=dict(at='object', off=3, owners=['ITEM'], mode='rw'),
                             SAVED=dict(at='local', off=-1, mode='rw', ah_w='zero'), OUT_REF=dict(at='ds', off=64, w=4, kind='ACTOR')),
                 services=dict(ASK=dict(NO_LABEL={'in': 'object:ITEM key:FF', 'push': 'object key bp-4', 'call': '20:30/8>105', 'out': 'low'}),
                               TELL=dict(PRIMARY={'in': 'amount:FFFF', 'push': 'amount:w', 'call': '0:44/2>120'})))})
FIXTURE = dict(id='OVL_0001_0010', calls=[dict(seg=0x20, off=0x30, far=1, load=0x777, args=8), dict(seg=0, off=0x44, far=0, load=0, args=2)])
CS, DS, SS, SP = 0xF000, 0x3000, 0xE000, 0x8000
passed = [0]


class Runner:
    linear = staticmethod(lambda seg, off: (seg * 16 + (off & 65535)) & 0xFFFFF)

    @classmethod
    def word(cls, ram, seg, off):
        return ram[cls.linear(seg, off)] | ram[cls.linear(seg, off + 1)] << 8

    @classmethod
    def put(cls, ram, seg, off, value):
        ram[cls.linear(seg, off)], ram[cls.linear(seg, off + 1)] = value & 255, value >> 8

    @classmethod
    def entry(cls, _row, _image, _case):
        ram = bytearray(1 << 20)
        for off, v in ((SP, 0x1234), (SP + 2, 0x4321), (SP + 4, 0x0200), (SP + 6, 0x5000)):
            cls.put(ram, SS, off, v)                     # caller IP, CS; the item pointer 5000:0200
        cls.put(ram, 0x5000, 0x203, 0x07)
        cls.put(ram, CS, 0x103, 0x777)                   # the loaded segment word of the far call
        return ram, dict(ax=0xAB00, bp=0x9999, sp=SP, cs=CS, ip=0x10, ds=DS, ss=SS, flags=2), cls.linear(0x4321, 0x1234)

    @classmethod
    def stub(cls, _case, number, ram, regs, args, _kind):
        regs['ip'], regs['cs'] = cls.word(ram, SS, regs['sp']), cls.word(ram, SS, regs['sp'] + 2)
        regs['sp'] += 4 + args
        regs['ax'] = 0x5500 + number
        ram[0x600 + number] = number

    long_run_limit = staticmethod(lambda _row: 5)
    live_target = staticmethod(lambda *_: None)


def reference(stop):
    """push bp; mov bp,sp; sub sp,4; ask(item, 9, &local); saved = al; tell(300h); return al."""
    r, put = Runner, Runner.put
    ram, regs, _ = r.entry(None, None, None)
    bp = SP - 2
    put(ram, SS, bp, 0x9999)
    sp = bp - 4
    events, slots = [], []
    a = [sp - 2 * k for k in (1, 2, 3, 4, 5)]
    for at, v in paired(a, (0x5000, 0x0200, 0xAB09, SS, bp - 4)):
        put(ram, SS, at, v)
    put(ram, SS, sp - 12, CS)
    put(ram, SS, sp - 14, 0x105)
    state = dict(regs, bp=bp, sp=sp - 14, cs=0x777, ip=0x30)
    events.append((0x20, 0x30, state, bytes(ram), 'far', 8, 0))
    slots.append(tuple(a))
    if stop == 1:
        return (2, events, state, bytes(ram)), slots
    ram[0x601] = 1                                       # this helper pops 8 of 10 bytes; one word stays
    ram[r.linear(SS, bp - 1)] = 1
    put(ram, SS, sp - 4, 0x0300)
    put(ram, SS, sp - 6, CS)
    put(ram, SS, sp - 8, 0x120)
    state = dict(regs, bp=bp, sp=sp - 8, cs=CS, ip=0x44)
    events.append((0, 0x44, state, bytes(ram), 'far', 2, 0))
    slots.append((sp - 2, sp - 4))
    if stop == 2:
        return (2, events, state, bytes(ram)), slots
    ram[0x602] = 2
    return (0, events, dict(regs, ax=0x7701, ip=0x1234, cs=0x4321, bp=0x9999, sp=SP + 8), bytes(ram)), slots


def check(ok, name):
    if not ok:
        raise SystemExit('failed: ' + name)
    passed[0] += 1


def refuse(expected, fn, kinds=(wire.Refused, rows.Malformed)):
    try:
        fn()
    except kinds as exc:
        check(expected in str(exc), f'wanted {expected!r}, got {exc}')
    else:
        raise SystemExit('negative control passed: ' + expected)


def loaded(change=None):
    data = copy.deepcopy(TABLE)
    if change:
        change(data)
    return rows.load(json.dumps(data))[1]


abi = wire.Abi(HEADER, 'Pz', 'PZ_', 'pz_run')
ROW = loaded()['1_0010']
abi.check(loaded())
S = wire.Scalar


class Host:
    """What a typed body can do, through the real ctypes callbacks."""
    def __init__(self, pointer):
        self.h = pointer._obj
        self.last = 0

    def keep(self, status):
        self.last = self.h.status = status
        return status

    def read(self, name, owner=None, index=0, out=None):
        out = out or wire.Value()
        self.keep(self.h.read(None, abi.fields.index(name), owner or wire.Ref(), index, out))
        return out

    def write(self, name, value, owner=None, index=0):
        return self.keep(self.h.write(None, abi.fields.index(name), owner or wire.Ref(), index, value))

    def serve(self, name, label='NO_LABEL', **members):
        out = wire.Value()
        self.keep(self.h.service(None, abi.services.index(name), abi.Request(label=abi.labels.index(label), **members), out))
        return out


def body(h, result):
    item = h.read('CALL_ITEM').ref
    answer = h.serve('ASK', object=item, key=S(9, 1)).scalar
    if not h.last:
        h.write('SAVED', wire.Value(scalar=answer))
        h.serve('TELL', 'PRIMARY', amount=S(0x300, 1))
    if not h.last:
        result._obj.value, result._obj.present = answer.value, 1


def run(play=body, stop=None, row=ROW):
    direct, through = rows.check_calls(row, FIXTURE)
    p = wire.Projection(abi, row, Runner, FIXTURE, b'', dict(stop=stop), direct, through)

    def function(host, _routine, result):
        h = Host(host)
        play(h, result)
        return h.last
    return p.run(function)


# The hand-written reference agrees, and every altered field is rejected by name.
for stop, terminal in ((None, 0), (1, 2), (2, 2)):
    ref, slots = reference(stop)
    outcome = run(stop=stop)
    check(outcome.status == terminal and wire.compare(outcome, ref, slots, Runner.word) is None, f'reference {stop}')
    n, bad = wire.survivors(outcome, ref, slots, Runner.word, Runner.linear)
    check(n >= 20 and not bad, f'mutations {stop}: {bad}')
    passed[0] += n
ref, slots = reference(None)


def differs(expected, play=body, stop=None, row=ROW, ref=ref, slots=slots):
    found = wire.compare(run(play, stop, row), ref, slots, Runner.word)
    check(found is not None and found.startswith(expected), f'wanted {expected}, got {found}')


# The comparison also rejects references it cannot vouch for.
differs('helper 1 kind', ref=(ref[0], [(*ref[1][0][:4], 'near', 8, 0), ref[1][1]], *ref[2:]))
differs('helper 1 kind', ref=(ref[0], [(*ref[1][0][:4], 'far', 8, 2), ref[1][1]], *ref[2:]))
differs('helper count', slots=slots[:1])
differs('status', stop=2)
differs('return sp', ref=(ref[0], ref[1], dict(ref[2], sp=SP), ref[3]))
differs('result value', ref=(ref[0], ref[1], dict(ref[2], ax=0x7702), ref[3]))


# Wrong bodies and wrong rows are seen.
def variant(**k):
    def play(h, result):
        item = h.read('CALL_ITEM').ref
        a = h.serve('ASK', object=item, key=S(k.get('key', 9), 1)).scalar
        if k.get('save', True):
            h.write('SAVED', wire.Value(scalar=a))
        if k.get('tell', True):
            h.serve('TELL', 'PRIMARY', amount=S(k.get('amount', 0x300), 1))
        result._obj.value, result._obj.present = k.get('result', a.value), k.get('present', 1)
    return play


differs('helper 1 pending word 2', variant(key=8))
differs('helper 2 pending word 1', variant(amount=0x301))
differs('helper 2 RAM', variant(save=False))
differs('helper count', variant(tell=False))
differs('result value', variant(result=2))


def service_change(push=None, call=None):
    def change(d):
        s = d['rows']['1_0010']['services']['ASK']['NO_LABEL']
        s.update({k: v for k, v in (('push', push), ('call', call)) if v})
    return loaded(change)['1_0010']


differs('helper 1 pending word', row=service_change(push='key object bp-4'))
differs('helper 1 pending word 4', row=service_change(push='object key bp-3'))
differs('helper 2 return_ip', row=loaded(
    lambda d: d['rows']['1_0010']['services']['TELL']['PRIMARY'].update(call='0:44/2>121'))['1_0010'])
refuse('loaded helper binding', lambda: run(row=service_change(call='20:30/8>107')))
refuse('declared calls differ', lambda: run(row=service_change(call='20:30/6>105')))
refuse('declared calls differ', lambda: run(row=service_change(call='20:31/8>105')))
differs('helper 2 RAM', row=loaded(lambda d: d['rows']['1_0010']['fields']['SAVED'].update(off=-2))['1_0010'])
differs('return sp', row=loaded(lambda d: d['rows']['1_0010'].update(pops=8))['1_0010'])


refuse('unequal lengths', lambda: paired((1, 2), (1,)), Unbound)
refuse('unequal lengths', lambda: paired((), (1,)), Unbound)
check(list(paired((1, 2), 'ab')) == [(1, 'a'), (2, 'b')], 'equal lengths pair in order')

# Capability and terminal refusals.
def item(h):
    return h.read('CALL_ITEM').ref


def after_call(h):
    old = item(h)
    h.serve('ASK', object=old, key=S(9, 1))
    h.read('MARK', old)


for expected, play in (
        ('outside row grant', lambda h, r: h.write('CALL_ITEM', wire.Value())),
        ('outside row grant', lambda h, r: h.read('MARK', item(h), 1)),
        ('nil dereference', lambda h, r: h.read('MARK', wire.Ref(0, 1))),
        ('wrong reference role', lambda h, r: h.read('MARK', wire.Ref(item(h).token, 2))),
        ('unbound', lambda h, r: h.read('MARK', wire.Ref(9, 1))),
        ('stale', lambda h, r: after_call(h)),
        ('owner for a scalar', lambda h, r: h.read('SAVED', item(h))),
        ('not clean', lambda h, r: h.read('SAVED', out=wire.Value(scalar=S(0, 1)))),
        ('invalid scalar write', lambda h, r: h.write('SAVED', wire.Value(scalar=S(256, 1)))),
        ('invalid scalar write', lambda h, r: h.write('SAVED', wire.Value(scalar=S(1, 0)))),
        ('invalid scalar write', lambda h, r: h.write('SAVED', wire.Value(scalar=S(1, 2)))),
        ('service outside row', lambda h, r: h.serve('TELL', amount=S(1, 1))),
        ('missing or out of range', lambda h, r: h.serve('ASK', object=item(h), key=S(0, 0))),
        ('missing or out of range', lambda h, r: h.serve('ASK', object=item(h), key=S(256, 1))),
        ('undeclared service scalar', lambda h, r: h.serve('ASK', object=item(h), key=S(1, 1), amount=S(0, 1))),
        ('undeclared service reference', lambda h, r: h.serve('ASK', object=item(h), other=item(h), key=S(1, 1))),
        ('wrong reference role', lambda h, r: h.serve('ASK', object=h.read('OUT_REF').ref, key=S(1, 1))),
        ('typed loop bound', lambda h, r: [h.keep(h.h.step(None)) for _ in range(6)]),
        ('explicit result missing', lambda h, r: None),
        ('out of range', variant(result=256)),
        ('missing or out of range', variant(present=0)),
        ('inconsistent terminal', lambda h, r: setattr(h, 'last', 2)),
        ('inconsistent terminal', lambda h, r: setattr(h, 'last', 1)),
        ('stop disagree', lambda h, r: h.keep(1))):
    refuse(expected, lambda: run(play))


def ignore_stop(h, r):
    h.serve('ASK', object=item(h), key=S(9, 1))
    h.serve('TELL', 'PRIMARY', amount=S(1, 1))
    check(h.last == 1, 'a later service stays stopped')
    h.keep(0)


refuse('stop disagree', lambda: run(ignore_stop, 1))
refuse('returned a value', lambda: run(lambda h, r: (h.serve('ASK', object=item(h), key=S(9, 1)), setattr(r._obj, 'present', 1)), 1))

# Table and header shapes that must not load.
F, V = (lambda d: d['rows']['1_0010']['fields']), (lambda d: d['rows']['1_0010']['services']['ASK']['NO_LABEL'])
for expected, change in (
        ('unknown keys', lambda d: d.update(extra=1)),
        ('unknown keys', lambda d: F(d)['MARK'].update(size=1)),
        ('owner or kind', lambda d: F(d)['MARK'].pop('owners')),
        ('owner or kind', lambda d: F(d)['CALL_ITEM'].pop('kind')),
        ('AH rule without', lambda d: F(d)['CALL_ITEM'].update(ah_w='zero')),
        ('no use', lambda d: V(d).update({'in': 'object:ITEM key:FF amount:FF'})),
        ('undeclared member', lambda d: V(d).update({'in': 'object:ITEM'})),
        ('byte push of a word', lambda d: V(d).update({'in': 'object:ITEM key:FFFF'})),
        ('unknown push', lambda d: V(d).update(push='object key bp+4')),
        ('exactly one call', lambda d: V(d).pop('call')),
        ('reply syntax', lambda d: V(d).update(out='high')),
        ('row key', lambda d: d['rows']['1_0010'].update(id='OVL_0002_0010')),
        ('without a target', lambda d: d['wrong'][0].update(rows=['2_0010'])),
        ('without a target', lambda d: d['wrong'][0].update(new='a')),
        ('listed once', lambda d: d.update(unseen=['b', 'a'])),
        ('every row needs', lambda d: d['wrong'].clear()),
        ('row count', lambda d: d['expected'].update(rows=2))):
    refuse(expected, lambda: loaded(change))
refuse('duplicate key', lambda: rows.load('{"pack": 1, "pack": 2}'))
for expected, old, new in (('struct or entry', 'uint16_t value; uint8_t present', 'uint8_t present; uint16_t value'),
                           ('struct or entry', 'PzRef ref; PzScalar scalar; } PzValue', 'PzScalar scalar; PzRef ref; } PzValue'),
                           ('enum layout', 'PZ_ASK, PZ_TELL', 'PZ_ASK = 4, PZ_TELL'), ('status enum', 'PZ_OK, PZ_STOP', 'PZ_STOP, PZ_OK'),
                           ('request member type', 'PzScalar key, amount', 'uint8_t key; PzScalar amount')):
    check(old in HEADER, 'header control applies')
    refuse(expected, lambda: wire.Abi(HEADER.replace(old, new), 'Pz', 'PZ_', 'pz_run'))
refuse('undeclared field', lambda: abi.check(loaded(lambda d: F(d).update(NOPE=dict(at='ds', off=1)))))
print(f'bridge: {passed[0]} controls held')
