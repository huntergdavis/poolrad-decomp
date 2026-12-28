#!/usr/bin/env python3
"""Private exact-sample replay. Reports only case indices, counts and failure classes."""
import argparse
import ctypes as C
import gc
import json
from pathlib import Path
import subprocess
import sys
import time

from sample import HERE, ROOT, digest, require, selected, show
from c_bridge import Bridge, ROUTINES, configure, row_key
from projection import FIELDS, FRAMES
from replay import decoded_frame, pending_witness

MODES = {'O2': (), 'O2-NDEBUG': ('-DNDEBUG',)}
INDIRECT = {0x0d74: 0x0d70, 0x0ec1: 0x0ebd}


def retained(runner, row, image, case, model, contracts):
    ram, regs, _ = runner.entry(row, image, case)
    memory = (C.c_uint8 * runner.RAM_SIZE).from_buffer(ram)
    cpu = runner.Cpu(**regs)
    events, errors = [], []

    @runner.CALLBACK
    def reply(_context, seg, off, _memory, state):
        try:
            regs = {name: getattr(state[0], name) for name in runner.REGS}
            pop = contracts[site(runner, row, seg, off, regs, ram)]
            require(len(events) < 4096, 'retained helper bound')
            events.append((seg, off, regs, bytes(ram), 'far', pop, 0))
            n = len(events)
            if n == case['stop']:
                return 0
            updated = dict(regs)
            runner.stub(case, n, ram, updated, pop, 'far')
            for k, v in updated.items():
                setattr(state[0], k, v)
            return 1
        except Exception as exc:
            errors.append(type(exc).__name__)
            return 0

    status = model(memory, len(ram), C.byref(cpu), reply, None)
    require(not errors, 'retained callback failed: ' + ','.join(errors))
    return status, events, {name: getattr(cpu, name) for name in runner.REGS}, bytes(ram)


def site(runner, row, seg, off, regs, ram):
    if row['id'] == 'OVL_0086_0C20':
        ret = runner.word(ram, regs['ss'], regs['sp'])
        if ret in INDIRECT:
            require((seg, off) == (regs['cs'], regs['ip']), 'indirect target/CPU mismatch')
            return 0, INDIRECT[ret]
    return seg, off


def tagged_source():
    h = ROOT / 'src/experimental/spells_pack_c'
    files = sorted(p for folder in (h, HERE) for p in folder.rglob('*')
                   if p.is_file() and p.suffix in ('.c', '.h', '.py', '.json', '.md', '.sh'))
    files.append(ROOT / '.github/workflows/spells-packs-plain.yml')
    return {str(p.relative_to(ROOT)): digest(p.read_bytes()) for p in files}


def build(mode, where):
    lib = where / (mode + '.so')
    sources = sorted((ROOT / 'src/experimental/spells_pack_c').glob('*.c'))
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', *MODES[mode],
                    '-shared', '-fPIC', *map(str, sources), '-o', str(lib)], check=True)
    dll = C.CDLL(str(lib))
    configure(dll)
    return dll, digest(lib.read_bytes())


def report_row(runner, row, meta, model, typed, unrun, evidence):
    started = time.monotonic()
    name = row_key(row['id'])
    calls = {(x['seg'], x['off']): x['args'] for x in row['calls']}
    require(len(calls) == len(row['calls']) and all(type(n) is int and n >= 0 and n % 2 == 0 for n in calls.values()) and
            not any('near_true' in x for x in row['calls']), 'unsupported call contract')
    image, stubs = runner.original(row)
    decoded = runner.instruction_starts(row, image)
    frame = decoded_frame(runner, row, image)
    require(frame == FRAMES[name][0], 'decoded frame size mismatch')
    never = set(runner.never_run(row, runner.dos16_unreachable.load_list(runner.CHECKER_ROWS).get(row['id'])))
    covered = [set(), set()]
    sites, synthetic = set(), set()
    totals = dict(returns=0, stops=0, retained_original=0, helpers=0, pending_words=0)
    for mode in typed:
        totals[mode] = dict(returns=0, stops=0, original=0, retained=0, refusals=0)
    problems, counts = [], {}

    def issue(i, layer, why):
        key = layer + ': ' + why
        counts[key] = counts.get(key, 0) + 1
        if len(problems) < 10:
            problems.append([i, layer, why])

    for i, case in enumerate(row['cases']):
        reached = set()
        stop = case['stop']
        mode = 2 if stop is not None else 0
        terminal = 'stops' if mode else 'returns'
        try:
            events, regs, ram = runner.run_original(row, image, stubs, case, reached, synthetic=synthetic)
            require(stop is None or len(events) == stop, 'incorrect stop ordinal')
            slots, witness_steps = pending_witness(runner, case, frame, events)
            evidence.write(json.dumps(dict(id=row['id'], i=i, stop=stop, reached=sorted(reached),
                                           helper_witness=witness_steps), sort_keys=True) + '\n')
            original = mode, events, regs, ram
            covered[bool(mode)].update(reached)
            totals[terminal] += 1
            for seg, off, state, before, _kind, _pop, _skip in events:
                sites.add(site(runner, row, seg, off, state, before))
            totals['helpers'] += len(events)
            totals['pending_words'] += sum(map(len, slots))
        except Exception as exc:
            issue(i, 'original', type(exc).__name__)
            continue
        model_result = None
        try:
            model_result = retained(runner, row, image, case, model, calls)
            if model_result == original:
                totals['retained_original'] += 1
            else:
                issue(i, 'retained', 'full CPU/RAM mismatch')
        except Exception as exc:
            issue(i, 'retained', str(exc) if type(exc) is RuntimeError else type(exc).__name__)
        for mode_name, dll in typed.items():
            try:
                bridge = Bridge(runner, row, image, case, calls)
                status = bridge.run(dll)
                if status not in (0, 2):
                    totals[mode_name]['refusals'] += 1
                    issue(i, mode_name, bridge.error or 'typed refusal')
                    continue
                totals[mode_name]['stops' if status else 'returns'] += 1
                for kind, reference in (('original', original), ('retained', model_result)):
                    if reference is None:
                        continue
                    diff = bridge.compare(status, reference, slots)
                    if diff:
                        issue(i, mode_name + '/' + kind, diff)
                    else:
                        totals[mode_name][kind] += 1
            except Exception as exc:
                issue(i, mode_name, str(exc) if type(exc).__name__ == 'Refused' else type(exc).__name__)
        gc.collect()
    expected_returned = decoded - never - unrun
    if not expected_returned or covered[0] != expected_returned or never & covered[1] or covered[1] - decoded:
        issue(-1, 'coverage', 'returning/stopped instruction-set mismatch')
    if sites != set(calls):
        issue(-1, 'coverage', 'registered helper-site set mismatch')
    expected = (meta['cases'] - meta['stops'], meta['stops'])
    if (totals['returns'], totals['stops']) != expected or totals['retained_original'] != meta['cases']:
        issue(-1, 'totals', 'original or retained total mismatch')
    for mode_name in typed:
        t = totals[mode_name]
        if (t['returns'], t['stops']) != expected or t['original'] != meta['cases'] or t['retained'] != meta['cases'] or t['refusals']:
            issue(-1, mode_name, 'typed total mismatch')
    return dict(id=row['id'], seconds=round(time.monotonic() - started, 3), covered_return=len(covered[0]),
                covered_stop=len(covered[1]), decoded=len(decoded), never=len(never), unrun=len(unrun),
                synthetic_indirect_targets=len(synthetic), totals=totals, issues=counts, first=problems)


def main():
    require(__debug__, 'the existing DOS runner requires ordinary (non-optimized) Python')
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('output', type=Path, help='new ignored directory for the private receipt and binaries')
    a = p.parse_args()
    directory = a.output.resolve()
    require(directory.is_relative_to((ROOT / 'resources').resolve()), 'output must stay in this clone’s ignored resources')
    directory.mkdir()
    sys.path.insert(0, str(ROOT / 'tests/recovered'))
    import check_dos16_handlers as runner
    started = time.monotonic()
    lock = selected()
    require(lock == json.loads((HERE / 'sample_lock.json').read_bytes()), 'frozen lock changed')
    require(set(ROUTINES) == set(FIELDS) == set(FRAMES) == {row_key(r['id']) for r in lock['rows']}, 'partial or extra projection')
    source = tagged_source()
    rows = []
    for entry in lock['rows']:
        for path, sha in ((entry['fixture'], entry['fixture_sha256']), (entry['path'], entry['sha256'])):
            require(digest((ROOT / path).read_bytes()) == sha, 'working inputs do not match immutable blobs')
        rows.append(json.loads(show(entry['fixture'])))
    compiled = {mode: build(mode, directory) for mode in MODES}
    model = runner.build(rows, directory)
    unrun = runner.load_batch_unrun(runner.CHECKER_ROWS)
    receipts = []
    witness = directory / 'original-witness.jsonl'
    with (directory / 'rows.jsonl').open('x') as log, witness.open('x') as evidence:
        for row, entry in zip(rows, lock['rows'], strict=True):
            receipt = report_row(runner, row, entry, model[row['id']],
                                 {k: v[0] for k, v in compiled.items()}, unrun.get(row['id'], set()), evidence)
            receipts.append(receipt)
            line = json.dumps(receipt, sort_keys=True)
            log.write(line + '\n'); log.flush()
            print(line, flush=True)
    require(source == tagged_source(), 'tested sources changed during replay')
    green = sum(not report['issues'] for report in receipts)
    result = dict(base=lock['base'], sample=lock['selection_sha256'], input=source,
                  witness_sha256=digest(witness.read_bytes()), total_rows=30, passing_rows=green,
                  seconds=round(time.monotonic() - started, 3), binaries={k:v[1] for k,v in compiled.items()},
                  expected={'cases': 1040, 'returns': 892, 'stops': 148},
                  totals={k: sum(r['totals'][k] for r in receipts) for k in ('returns', 'stops', 'retained_original', 'helpers', 'pending_words')},
                  optimized={mode:{kind:sum(r['totals'][mode][kind] for r in receipts)
                             for kind in ('returns','stops','retained','original','refusals')} for mode in MODES})
    (directory / 'receipt.json').write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps(result, sort_keys=True), flush=True)
    return 0 if green == 30 else 1


if __name__ == '__main__':
    raise SystemExit(main())
