#!/usr/bin/env python3
"""Run deliberately wrong versions on the pack's real cases; every one must be caught.

Two kinds: the C edits a pack declares in its table (compiled from an edited
copy of the pin), and one or more altered copies of every table entry. The
original is the only reference. A wrong version is caught at its first
difference or refusal; one that agrees on every case is a survivor. No wrong C
may survive. Altered table entries that the cases cannot see must be exactly
the table's `unseen` list, which test_pack_c.py settles on synthetic state.
"""
from __future__ import annotations

from dataclasses import replace
import gc
import json
import shutil
import time

import replay
import wire


def wrong_sites(site):
    """Each push, call and reply of one site, altered on its own."""
    for i, (kind, *a) in enumerate(site.pushes):
        def at(*new):
            return replace(site, pushes=(*site.pushes[:i], new, *site.pushes[i + 1:]))
        if kind in ('literal', 'literal_word', 'raw', 'pair_code', 'pair_local', 'pair_argument'):
            yield f'push {i} {kind}', at(kind, a[0] + 1, *a[1:])
        elif kind in ('memory', 'pair_data', 'pair_memory'):
            yield f'push {i} {kind}', at(kind, a[0] + 2, *a[1:])
        elif kind in ('ref', 'byte', 'word', 'carry_ax'):
            yield f'push {i} {kind} dropped', replace(site, pushes=site.pushes[:i] + site.pushes[i + 1:])
        zeros = [p for p in site.pushes[max(i - 1, 0):i + 1] if p in (('raw', 0), ('literal_word', 0))]
        if i and site.pushes[i - 1] != site.pushes[i] and kind != 'ah_zero' and len(zeros) < 2:
            order = list(site.pushes)
            order[i - 1:i + 1] = order[i], order[i - 1]
            yield f'pushes {i - 1},{i} swapped', replace(site, pushes=tuple(order))
    if site.call:
        seg, off, pop, ret = site.call
        yield 'return address', replace(site, call=(seg, off, pop, ret + 1))
        yield 'popped bytes', replace(site, call=(seg, off, pop + 2, ret))
        yield 'target', replace(site, call=(seg, off + 1, pop, ret))
    if site.indirect:
        slot, index, at_site, pop, ret = site.indirect
        yield 'slot', replace(site, indirect=(slot + 4, index, at_site, pop, ret))
        yield 'return address', replace(site, indirect=(slot, index, at_site, pop, ret + 1))
    if site.reply in ('low', 'word', 'zf'):
        yield 'reply', replace(site, reply='zf' if site.reply != 'zf' else 'low')


def wrong_rows(row):
    """(name, altered row) for the frame, every field grant and every service site."""
    yield 'frame', replace(row, frame=row.frame + 2)
    yield 'popped', replace(row, pops=row.pops + 2)
    yield 'result', replace(row, result=0 if row.result else 1)
    for name, g in row.fields.items():
        changes = [('offset', dict(offset=g.offset + (-1 if g.space in ('local', 'absent') else 1)))]
        if g.count > 1:
            changes.append(('stride', dict(stride=g.stride + 1)))
        if g.signed:
            changes.append(('sign', dict(signed=False)))
        for way in ('ah_read', 'ah_write'):
            if getattr(g, way):
                changes.append((way + ' none', {way: None}))
                if g.width > 1:              # the high byte of a one-byte value is zero: the same rule
                    changes.append((way + ' other', {way: 'zero' if getattr(g, way) != 'zero' else 'high'}))
        if g.zero_view:
            changes.append(('zero view', dict(zero_view=False)))
        if g.nil_write:
            changes.append(('nil write', dict(nil_write=False)))
        for what, change in changes:
            yield f'{name} {what}', replace(row, fields=dict(row.fields, **{name: replace(g, **change)}))
    for (service, label), variants in row.sites.items():
        for i, site in enumerate(variants):
            for what, new in wrong_sites(site):
                changed = (*variants[:i], new, *variants[i + 1:])
                yield f'{service}/{label}[{i}] {what}', replace(row, sites={**row.sites, (service, label): changed})


def build_wrong(run):
    """Compile each declared C edit from its own copy of the typed sources."""
    out = []
    for n, w in enumerate(run.data['wrong']):
        root = run.directory / f'wrong-{n}'
        for path in run.parts:
            if path.startswith(run.data['abi']['sources']):
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(run.pin / path, root / path)
        text = (root / w['file']).read_text()
        replay.require(text.count(w['old']) == 1, f'wrong version {n} does not match one place')
        (root / w['file']).write_text(text.replace(w['old'], w['new']))
        library, _ = replay.build(root, run.typed, 'O2', root)
        out.append((f"C {n}: {w['old']!r} -> {w['new']!r}", set(w['rows']), run.abi.bind(library)))
    return out


def hunt(run, row, right, versions):
    """{name: how it was caught}; the right version must agree on the same cases."""
    runner, fixture = run.runner, run.fixtures[row.key]
    image, stubs = runner.original(fixture)
    contract = replay.Contract(runner, row, fixture)
    size = replay.frame_size(runner, fixture, image)
    caught, alive = {}, dict(versions)
    for i, case in enumerate(fixture['cases']):
        gc.collect()
        events, regs, ram = runner.run_original(fixture, image, stubs, case, set(), synthetic=set())
        slots, _ = replay.pending(runner, case, size, events)
        reference = (0 if case['stop'] is None else 2), events, regs, ram

        def difference(shape, function):
            if shape.frame != size:          # the replay refuses this row before any case
                return 'declared frame'
            try:
                body = wire.Projection(run.abi, shape, runner, fixture, image, case, contract.direct, contract.through)
                return wire.compare(body.run(function), reference, slots, runner.word)
            except Exception as exc:
                return 'refused: ' + replay.reason(exc)
        found = difference(row, right)
        replay.require(found is None, f'{row.id} case {i}: the right version differs: {found}')
        for name, (shape, function) in list(alive.items()):
            found = difference(shape, function)
            if found:
                caught[name] = [i, found]
                del alive[name]
    return caught, sorted(alive)


def main():
    started = time.monotonic()
    run = replay.prepare(__doc__)
    right = run.abi.bind(replay.build(run.pin, run.typed, 'O2', run.directory)[0])
    bodies = build_wrong(run)
    report, survivors, total = {}, {'C': [], 'table': []}, {'C': 0, 'table': 0}
    for row in run.rows.values():
        versions = {name: (row, function) for name, keys, function in bodies if row.key in keys}
        total['C'] += len(versions)
        tables = {'table ' + name: (shape, right) for name, shape in wrong_rows(row)}
        total['table'] += len(tables)
        caught, alive = hunt(run, row, right, {**versions, **tables})
        for name in alive:
            survivors['C' if name in versions else 'table'].append(f"{row.key} {name.removeprefix('table ')}")
        report[row.key] = dict(caught=caught, alive=alive)
        print(row.key, len(caught), 'caught', len(alive), 'alive', flush=True)
    run.recheck()
    unseen = sorted(survivors['table'])
    passed = not survivors['C'] and unseen == run.data['unseen']
    result = dict(run.identity, passed=passed, versions=total, survivors=survivors, seconds=round(time.monotonic() - started, 3), rows=report)
    (run.directory / 'wrong.json').write_text(json.dumps(result, indent=1, sort_keys=True) + '\n')
    print(json.dumps(dict(passed=passed, versions=total, wrong_c_survivors=survivors['C'], unseen=len(unseen),
                          unexpected=sorted(set(unseen) ^ set(run.data['unseen'])), seconds=result['seconds'])))
    return 0 if passed else 1



if __name__ == '__main__':
    raise SystemExit('use run.py: it measures the bridge source before executing it')
