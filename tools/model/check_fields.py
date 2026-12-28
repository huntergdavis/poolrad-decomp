#!/usr/bin/env python3
"""Check original byte ownership, independently of C layout and save/load code."""

import argparse
import csv
import itertools
import math
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
TABLE = ROOT / 'docs/model/fields.csv'
HEADERS = ROOT / 'include/poolrad/model'
COLUMNS = 'struct field original_record offset width record_size encoding shape target evidence'.split()

# Never infer these from CSV endpoints or sizeof. See docs/model/README.md.
RECORDS = {
    'MAP_ID': ('map', 1),
    'MAP_GRID': ('map', 4 * 16 * 16),
    'CHARACTER': ('character', 285),
    'ITEM': ('item', 63),
    'EFFECT_NODE': ('effect', 9),
    'COMBAT_STATE': ('combat_state', 22),
    'BATTLE_GRID': ('grid', 7 + 25 * 50),
    'OCCUPANCY': ('grid', 25 * 50),
    'SLOT_COUNT': ('grid', 1),
    'SLOT_MISS_X': ('grid', 1),
    'SLOT_MISS_Y': ('grid', 1),
    'COMBAT_SLOT': ('combat_slot', 4),
    'SLOT_ACTOR': ('combat_slot', 4),
    'PARTY_HEAD': ('party', 4),
    'ACTIVE_CHARACTER': ('party', 4),
    'SCRIPT_CALL': ('script_call', 6),
    'SCRIPT_CALLS': ('encounter', 4),
    'SCRIPT_ENTRIES': ('encounter', 5 * 2),
    'SCRIPT_POSITION': ('encounter', 2),
    'SCRIPT_COMPARISON': ('encounter', 6),
    'PREVIOUS_COMMAND': ('encounter', 1),
    'CURRENT_COMMAND': ('encounter', 1),
    'SCRIPT_EXIT': ('encounter', 1),
    'SCRIPT_INTERRUPT': ('encounter', 1),
    'BATTLEFIELD': ('game_state', 4),
    'BASH_MENU_ENABLED': ('game_state', 1),
    'CURRENT_SPELL': ('game_state', 1),
    'PENDING_EFFECT': ('game_state', 1),
    'PENDING_DAMAGE': ('game_state', 1),
    'DAMAGE_FLAGS': ('game_state', 1),
    'SAVGAM': (('encounter', 'party', 'game_state'), 13137),
}
# Coverage and C types alone cannot distinguish swaps of like-sized inputs.
# Pin the sensitive follow-on boundaries documented in docs/model/README.md.
BOUNDARY_OWNERS = {
    ('SLOT_MISS_X', 0): 'miss_x',
    ('SLOT_MISS_Y', 0): 'miss_y',
    ('SLOT_COUNT', 0): 'slot_count',
    ('BASH_MENU_ENABLED', 0): 'bash_menu_enabled',
    ('COMBAT_STATE', 4): 'attack_selector',
    ('COMBAT_STATE', 14): 'condition_progress',
    ('COMBAT_STATE', 15): 'direction_updates',
    ('COMBAT_STATE', 18): 'folded_direction_total',
    ('SAVGAM', 3523): 'encounter.variables.picture_slot',
    ('SAVGAM', 3524): 'encounter.variables.picture_slot',
}
# Header stems with a different name or more than one independent root.
HEADER_FOR = {'combat_state': 'combatant', 'combat_slot': 'grid', 'script_call': 'encounter'}
# These three embedded values are already checked as roots, not aliases
# to assign again under game_state. Require exactly these types and names.
EMBEDDED = {'map': 'map', 'party': 'party', 'encounter': 'encounter'}
SCALARS = {
    'u8': ('uint8_t', 1), 's8': ('int8_t', 1), 'raw8': ('uint8_t', 1),
    'u16le': ('uint16_t', 2), 's16le': ('int16_t', 2), 'raw16le': ('uint16_t', 2),
    'u32le': ('uint32_t', 4), 's32le': ('int32_t', 4), 'raw32le': ('uint32_t', 4),
}


def declarations(headers):
    """Expand embedded members, never links. No C padding enters the byte map."""
    fields = {}
    roots = set()
    for owner, _ in RECORDS.values():
        roots.update(owner if isinstance(owner, tuple) else (owner,))
    for tag in sorted(roots):
        path = headers / (HEADER_FOR.get(tag, tag) + '.h')
        source = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', path.read_text(encoding='utf-8'), flags=re.S)
        constants = dict(re.findall(r'^#define[ \t]+(\w+)[ \t]+([1-9][0-9]*)$', source, re.M))
        bodies = {}
        for name, body in re.findall(r'\bstruct\s+(\w+)\s*\{([^{}]*)\}\s*;', source):
            if name in bodies:
                raise ValueError(f'{path}: duplicate struct {name}')
            bodies[name] = body
        embedded = EMBEDDED.copy() if tag == 'game_state' else {}
        for name, kind, shape in members(bodies, constants, tag):
            if name in embedded:
                if (kind, shape) != ('struct' + embedded.pop(name), ''):
                    raise ValueError(f'{path}: invalid embedded root {name}')
                continue
            key = (tag, name)
            if key in fields:
                raise ValueError(f'{path}: duplicate {name}')
            fields[key] = (kind, shape)
        if embedded:
            raise ValueError(f'{path}: missing embedded roots {sorted(embedded)}')
    return fields


def members(bodies, constants, tag, parents=()):
    if tag in parents or tag not in bodies:
        raise ValueError(f'invalid embedded struct {tag}')
    declarations = bodies[tag].split(';')
    if declarations.pop().strip():
        raise ValueError(f'unterminated member in {tag}')
    for member in declarations:
        decl = ' '.join(member.split())
        match = re.fullmatch(r'(u?int(?:8|16|32)_t |struct \w+(?:\s*\*\s*| ))(\w+)((?:\[\w+\])*)', decl)
        if not match:
            raise ValueError(f'unsupported member: {decl}')
        kind, name, suffix = match.groups()
        shape = [constants.get(d, d) for d in re.findall(r'\[(\w+)\]', suffix)]
        if not all(re.fullmatch('[1-9][0-9]*', d) for d in shape):
            raise ValueError(f'invalid dimension in {decl}')
        if tag == 'game_state' and name in EMBEDDED:
            yield name, kind.replace(' ', ''), 'x'.join(shape)
        elif kind.startswith('struct ') and '*' not in kind:
            child = kind.split()[1]
            for indices in itertools.product(*(range(int(d)) for d in shape)):
                prefix = name + ''.join(f'[{i}]' for i in indices)
                for leaf, scalar, dims in members(bodies, constants, child, parents + (tag,)):
                    yield f'{prefix}.{leaf}', scalar, dims
        else:
            yield name, kind.replace(' ', ''), 'x'.join(shape)


def decimal(value, column):
    if not re.fullmatch(r'0|[1-9][0-9]*', value):
        raise ValueError(f'invalid {column}: {value!r}')
    return int(value)


def check_row(row, remaining, owners):
    tag, name, record, start, width, size, encoding, shape, target, evidence = row
    if record not in RECORDS:
        raise ValueError(f'unknown record {record!r}')
    expected_tag, extent = RECORDS[record]
    allowed = expected_tag if isinstance(expected_tag, tuple) else (expected_tag,)
    if tag not in allowed or decimal(size, 'record_size') != extent:
        raise ValueError(f'{record} requires struct {expected_tag} and size {extent}')
    if not evidence.strip():
        raise ValueError('missing evidence')
    start = decimal(start, 'offset')
    width = decimal(width, 'width')
    if not width or start + width > extent:
        raise ValueError(f'empty or out-of-bounds range {start}+{width} in {record}')
    if encoding == 'link':
        if not re.fullmatch(r'[a-z][a-z0-9_]*', target):
            raise ValueError('missing or invalid link target')
        kind, unit = f'struct{target}*', 4
    elif encoding in SCALARS and not target:
        kind, unit = SCALARS[encoding]
    else:
        raise ValueError(f'unknown encoding or unexpected target: {encoding!r}/{target!r}')
    if shape and not re.fullmatch(r'[1-9][0-9]*(?:x[1-9][0-9]*)*', shape):
        raise ValueError(f'invalid shape {shape!r}')
    count = math.prod(map(int, shape.split('x'))) if shape else 1
    if width != unit * count:
        raise ValueError('width disagrees with encoding and shape')
    member = remaining.pop((tag, name), None)
    if member is None:
        raise ValueError(f'unknown or duplicate member {tag}.{name}')
    if member != (kind, shape):
        raise ValueError(f'type or shape mismatch for {tag}.{name}: header has {member}')
    for index in range(start, start + width):
        previous = owners[record][index]
        if previous is not None:
            raise ValueError(f'overlap at {record}[{index}]: {previous} and {name}')
        owners[record][index] = f'{tag}.{name}' if len(allowed) > 1 else name


def check(table=TABLE, headers=HEADERS):
    remaining = declarations(headers)
    owners = {record: [None] * size for record, (_, size) in RECORDS.items()}
    with table.open(encoding='utf-8', newline='') as source:
        rows = csv.reader(source, strict=True)
        if next(rows, None) != COLUMNS:
            raise ValueError('invalid CSV header')
        for row in rows:
            try:
                if len(row) != len(COLUMNS):
                    raise ValueError('invalid column count')
                check_row(row, remaining, owners)
            except ValueError as error:
                raise ValueError(f'{table}:{rows.line_num}: {error}') from error
    for record, assigned in owners.items():
        if None in assigned:
            raise ValueError(f'gap at {record}[{assigned.index(None)}]')
    if remaining:
        raise ValueError(f'unmapped header member(s): {sorted(remaining)}')
    for (record, index), expected in BOUNDARY_OWNERS.items():
        if owners[record][index] != expected:
            raise ValueError(f'{record}[{index}] must belong to {expected}')
    return owners


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('table', nargs='?', type=Path, default=TABLE)
    args = parser.parse_args()
    try:
        owners = check(args.table)
    except (OSError, ValueError, csv.Error) as error:
        print(error, file=sys.stderr)
        return 1
    for record, assigned in owners.items():
        print(f'{record}: {len(assigned)} bytes, {len(set(assigned))} fields, exactly one owner per byte')
    total = sum(len(assigned) for assigned in owners.values())
    leaves = sum(len(set(assigned)) for assigned in owners.values())
    print(f'{len(owners)} record kinds: {total} bytes, {leaves} fields')
    return 0


if __name__ == '__main__':
    sys.exit(main())
