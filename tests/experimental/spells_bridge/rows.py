"""Strict loader for a pack's row table. Unknown keys, names or shapes are refused.

A row declares its frame, its field grants and its service sites. A site is
data: which request members it takes, what is pushed in which order, the call
and the reply. No Python is supplied by a pack.
"""
from __future__ import annotations

from dataclasses import dataclass
import json
import re

SPACES = {'ds', 'local', 'argument', 'object', 'absent'}
AH = {'zero', 'high', 'fold'}
REPLIES = re.compile(r'low|word|zf|same|ref:[A-Z_]+')
NAME = re.compile(r'[A-Z][A-Z0-9_]*')
HEX = r'[0-9A-F]{1,4}'
PUSHES = tuple((kind, re.compile(text)) for kind, text in (
    ('ref', r'(object|other)(!?)'), ('word', r'([a-z]+):w'), ('literal', rf'=({HEX})'), ('literal_word', rf'w=({HEX})'),
    ('raw', rf'raw=({HEX})'), ('carry_ax', r'ax'), ('ah_zero', r'ah=0'), ('memory', rf'ds\[({HEX})\]'),
    ('pair_code', rf'cs:({HEX})'), ('pair_data', rf'ds:({HEX})(?:\+({HEX})\*([a-z]+))?'), ('pair_local', rf'bp-({HEX})'),
    ('pair_argument', rf'\*bp\+({HEX})'), ('pair_memory', rf'\*ds:({HEX})'), ('byte', r'([a-z]+)')))
CALL = re.compile(rf'({HEX}):({HEX})/(\d+)>({HEX})')
INDIRECT = re.compile(rf'\[({HEX})(?:\+4\*([a-z]+))?\]@({HEX})/(\d+)>({HEX})')


class Malformed(RuntimeError):
    pass


def need(ok, why):
    if not ok:
        raise Malformed(why)


def exact(obj, required, optional=()):
    need(isinstance(obj, dict) and set(required) <= set(obj) <= set(required) | set(optional),
         'missing or unknown keys: ' + repr(sorted(obj) if isinstance(obj, dict) else obj)[:120])
    return obj


def number(v, low, high):
    need(type(v) is int and low <= v <= high, 'number outside its range')
    return v


@dataclass(frozen=True)
class Grant:
    space: str
    offset: int
    width: int
    mode: str
    owners: tuple
    kind: str
    count: int
    stride: int
    signed: bool
    ah_read: str | None
    ah_write: str | None
    zero_view: bool
    nil_write: bool
    absent_when_nil: int | None


@dataclass(frozen=True)
class Site:
    when: tuple | None      # (request scalar, value)
    refs: tuple             # roles of object, other
    scalars: dict           # name -> maximum
    pushes: tuple
    call: tuple | None      # seg, off, pop, ret
    indirect: tuple | None  # slot, index scalar, site, pop, ret
    reply: str | None
    carried: tuple          # pending words, then AX, that must equal these scalars


@dataclass(frozen=True)
class Row:
    key: str
    id: str
    frame: int
    pops: int
    result: int
    fields: dict
    sites: dict             # (service, label) -> tuple of Site


def grant(raw):
    exact(raw, ('at', 'off'), ('w', 'mode', 'owners', 'kind', 'count', 'stride', 'signed', 'ah_r', 'ah_w',
                               'zero_view', 'nil_write', 'absent_when_nil'))
    g = Grant(raw['at'], number(raw['off'], -4096, 65535), number(raw.get('w', 1), 1, 4), raw.get('mode', 'r'),
              tuple(raw.get('owners', ())), raw.get('kind', 'SCALAR'), number(raw.get('count', 1), 1, 256),
              number(raw.get('stride', 1), 1, 256), raw.get('signed', False), raw.get('ah_r'), raw.get('ah_w'),
              raw.get('zero_view', False), raw.get('nil_write', False), raw.get('absent_when_nil'))
    need(g.space in SPACES and g.mode in ('r', 'w', 'rw') and g.width in (1, 2, 4), 'invalid grant')
    need((g.space == 'object') == bool(g.owners) and (g.width == 4) == (g.kind != 'SCALAR'), 'owner or kind mismatch')
    need((g.space == 'absent') == (g.absent_when_nil is not None), 'absent exchange needs its nil test')
    need(all(type(v) is bool for v in (g.signed, g.zero_view, g.nil_write)), 'flags must be booleans')
    need(g.ah_read in AH | {None} and g.ah_write in AH | {None}, 'unknown AH rule')
    need((g.ah_read is None or 'r' in g.mode) and (g.ah_write is None or 'w' in g.mode), 'AH rule without that access')
    need(not g.zero_view or g.width == 4 and 'r' in g.mode, 'zero view on a scalar')
    need(not g.nil_write or g.width == 4 and 'w' in g.mode, 'nil write on a scalar')
    return g


def push(text):
    for kind, pattern in PUSHES:
        m = pattern.fullmatch(text)
        if m:
            return (kind, *(int(v, 16) if v is not None and re.fullmatch(HEX, v) else v for v in m.groups()))
    raise Malformed('unknown push: ' + repr(text))


def site(raw):
    exact(raw, (), ('when', 'in', 'push', 'call', 'indirect', 'out', 'carried'))
    refs, scalars = [], {}
    for item in raw.get('in', '').split():
        name, sep, value = item.partition(':')
        need(sep, 'request member needs a role or maximum')
        if name in ('object', 'other'):
            need(NAME.fullmatch(value) and name == ('object', 'other')[len(refs)], 'reference members in order')
            refs.append(value)
        else:
            need(name not in scalars and re.fullmatch(HEX, value), 'scalar member')
            scalars[name] = int(value, 16)
    when = None
    if 'when' in raw:
        m = re.fullmatch(rf'([a-z]+)=({HEX})', raw['when'])
        need(m and m[1] in scalars, 'variant on an undeclared scalar')
        when = m[1], int(m[2], 16)
    pushes = tuple(push(t) for t in raw.get('push', '').split())
    used = [p[1] for p in pushes if p[0] == 'ref'] + [p[1] for p in pushes if p[0] in ('byte', 'word')]
    used += [p[3] for p in pushes if p[0] == 'pair_data' and p[3]]
    need(len(used) == len(set(used)), 'request member pushed twice')
    need(all(n in scalars or n in ('object', 'other')[:len(refs)] for n in used), 'push of an undeclared member')
    need(all(scalars[p[1]] <= 255 for p in pushes if p[0] == 'byte'), 'byte push of a word')
    call = indirect = None
    if 'call' in raw:
        m = CALL.fullmatch(raw['call'])
        need(m, 'call syntax')
        call = int(m[1], 16), int(m[2], 16), int(m[3]), int(m[4], 16)
    if 'indirect' in raw:
        m = INDIRECT.fullmatch(raw['indirect'])
        need(m and (m[2] is None or m[2] in scalars), 'indirect syntax')
        indirect = int(m[1], 16), m[2], int(m[3], 16), int(m[4]), int(m[5], 16)
        used += [m[2]] if m[2] else []
    reply = raw.get('out')
    need(reply is None or REPLIES.fullmatch(reply), 'reply syntax')
    if reply == 'same':
        need(call is indirect is None and not pushes and len(refs) == 2 and not scalars, 'comparison takes two references')
        used += ['object', 'other']
    else:
        need((call is None) != (indirect is None), 'a site makes exactly one call')
    carried = tuple(raw.get('carried', '').split())
    need(all(c in scalars for c in carried), 'carried scalar')
    used += [*carried, *([when[0]] if when else [])]
    need(set(used) == set(scalars) | set(('object', 'other')[:len(refs)]), 'a declared request member has no use')
    return Site(when, tuple(refs), scalars, pushes, call, indirect, reply, carried)


def load(raw):
    """The table as (header data, rows in order)."""
    def unique(pairs):
        need(len(pairs) == len({k for k, _ in pairs}), 'duplicate key in row table')
        return dict(pairs)
    data = json.loads(raw, object_pairs_hook=unique)
    exact(data, ('pack', 'commit', 'tree', 'abi', 'lock', 'inherited', 'present', 'successors', 'expected', 'unseen', 'wrong', 'rows'))
    exact(data['abi'], ('header', 'sources', 'type', 'constant', 'entry'))
    exact(data['expected'], ('rows', 'cases', 'returns', 'stops'))
    rows = {}
    for key, r in data['rows'].items():
        exact(r, ('id', 'frame', 'pops', 'result', 'fields', 'services'))
        kind, unit, off = r['id'].split('_')
        need(key == f'{int(unit, 16):X}_{off}' and kind in ('OVL', 'RES'), 'row key does not match its ID')
        need(r['frame'] % 2 == r['pops'] % 2 == 0, 'odd frame')
        sites = {}
        for service, labels in r['services'].items():
            for label, value in labels.items():
                variants = tuple(map(site, value if isinstance(value, list) else [value]))
                need(len(variants) == 1 or all(v.when for v in variants) and
                     len({v.when for v in variants}) == len(variants) and len({v.when[0] for v in variants}) == 1,
                     'variants must be told apart by one scalar')
                sites[service, label] = variants
        rows[key] = Row(key, r['id'], number(r['frame'], 0, 4096), number(r['pops'], 0, 64), number(r['result'], 0, 2),
                        {name: grant(g) for name, g in r['fields'].items()}, sites)
    need(len(rows) == data['expected']['rows'] and len({r.id for r in rows.values()}) == len(rows), 'row count')
    need(data['unseen'] == sorted(set(data['unseen'])), 'unseen entries are listed once, in order')
    for w in data['wrong']:
        exact(w, ('file', 'old', 'new', 'rows'))
        need(w['old'] != w['new'] and w['rows'] and set(w['rows']) <= set(rows), 'wrong version without a target row')
    need({k for w in data['wrong'] for k in w['rows']} == set(rows), 'every row needs a deliberately wrong version')
    return data, rows


def check_calls(row, fixture):
    """The declared calls must be exactly the fixture's calls, with the same popped bytes."""
    direct = {(c['seg'], c['off']): c['args'] for c in fixture['calls'] if 'indirect' not in c}
    through = {c['off']: c['args'] for c in fixture['calls'] if 'indirect' in c}
    need(len(direct) + len(through) == len(fixture['calls']) and not any('near_true' in c for c in fixture['calls']),
         row.id + ': unsupported call contract')
    ours, pointers = {}, {}
    for variants in row.sites.values():
        for s in variants:
            table, k, pop = ((ours, s.call[:2], s.call[2]) if s.call else
                             (pointers, s.indirect[2], s.indirect[3]) if s.indirect else (None, None, None))
            if table is not None:
                need(table.setdefault(k, pop) == pop, row.id + ': one target with two argument sizes')
    need(ours == direct and pointers == through, row.id + ': declared calls differ from the fixture')
    return direct, through
