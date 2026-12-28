#!/usr/bin/env python3
"""Replay one pack at its pinned commit: original first, then retained, then each typed build.

The runner, fixtures, retained sources and typed sources all come from the
pinned Git objects. The receipt holds counts and failure classes only.
"""
from __future__ import annotations

import argparse
import ast
import ctypes as C
import gc
from hashlib import sha256
import importlib
from importlib import metadata
import json
from pathlib import Path
import platform
import shutil
import subprocess
import sys
import sysconfig
import time
from types import SimpleNamespace

import rows as table
import snapshot
import wire

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
MODES = {'O2': (), 'O2-NDEBUG': ('-DNDEBUG',)}
RUNNER = 'tests/recovered/check_dos16_handlers.py'
CASES = 'tests/recovered/dos16_cases/'
MODULE_DIRS = ('tests/recovered/', 'tools/overlay/')      # where the pinned runner looks for its imports
EXECUTED = None          # set by run.py: the blob ID of every bridge module it compiled


def require(ok, message):
    if not ok:
        raise RuntimeError(message)


def digest(data):
    return sha256(data).hexdigest()


def bind_bridge():
    """This bridge itself: exactly the committed files, and nothing else beside them."""
    here = str(HERE.relative_to(ROOT)) + '/'
    head = snapshot.git(ROOT, 'rev-parse', '--verify', 'HEAD^{commit}').decode().strip()
    tracked = {p for p in snapshot.tree(ROOT, head) if p.startswith(here)}
    present = {str(p.relative_to(ROOT)) for p in HERE.rglob('*') if not p.is_dir() and '__pycache__' not in p.parts}
    require(tracked == present, 'bridge directory has untracked or missing files')
    return head, snapshot.bind_checkout(ROOT, tracked)


def included(tree, read, sources):
    """Every quoted include the compiler can reach from these sources, inside the pin."""
    seen, queue = set(), list(sources)
    while queue:
        path = queue.pop()
        if path in seen:
            continue
        seen.add(path)
        for line in read(path).decode('utf-8', 'surrogateescape').splitlines():
            words = line.strip().removeprefix('#').split()
            if line.strip().startswith('#') and words[:1] == ['include'] and words[1].startswith('"'):
                name = words[1].strip('"')
                options = [str(Path(path).parent / name), 'include/' + name, 'src/recovered/' + name]
                found = next((o for o in options if o in tree), None)
                require(found is not None, 'unresolved include in ' + path)
                queue.append(found)
    return seen


def imported(tree, read, start):
    """Every pinned module that importing `start` can reach, at any depth and in any function."""
    seen, queue = set(), [start]
    while queue:
        path = queue.pop()
        if path in seen:
            continue
        seen.add(path)
        for node in ast.walk(ast.parse(read(path))):
            names = ([a.name for a in node.names] if isinstance(node, ast.Import) else
                     [node.module] if isinstance(node, ast.ImportFrom) and node.module and not node.level else [])
            for name in names:
                file = name.replace('.', '/') + '.py'
                queue += [d + file for d in MODULE_DIRS if d + file in tree][:1]
    return seen


def bind_pack(raw):
    """Load the table and bind every input to the pinned tree and to the live checkout."""
    data, rows = table.load(raw)
    tree = snapshot.tree(ROOT, data['commit'], data['tree'])
    cache = {}

    def read(path):
        require(path in tree, 'not in the pinned tree: ' + path)
        if path not in cache:
            cache[path], = [content for _, content in snapshot.blobs(ROOT, [tree[path][1]])]
        return cache[path]

    header = data['abi']
    abi = wire.Abi(read(header['header']).decode(), header['type'], header['constant'], header['entry'])
    abi.check(rows)
    lock = json.loads(read(data['lock']))
    require([r['id'] for r in lock['rows']] == [r.id for r in rows.values()], 'row order or IDs differ from the lock')
    fixtures, sources = {}, []
    for pin, row in snapshot.paired(lock['rows'], rows.values()):
        body = read(CASES + row.id + '.json')
        fixture = fixtures[row.key] = json.loads(body)
        stops = sum(c['stop'] is not None for c in fixture['cases'])
        for name, ours, theirs in (
                ('fixture path', pin['fixture'], CASES + row.id + '.json'), ('id', pin['id'], fixture['id']),
                ('source', pin['path'], fixture['source']), ('symbol', pin['symbol'], fixture['symbol']),
                ('cases', pin['cases'], len(fixture['cases'])), ('stops', pin['stops'], stops),
                ('fixture digest', pin['fixture_sha256'], digest(body)), ('source digest', pin['sha256'], digest(read(pin['path'])))):
            require(ours == theirs, f'{row.id}: lock and pinned input disagree on {name}')
        table.check_calls(row, fixture)
        sources.append(pin['path'])
    want = data['expected']
    stops = sum(r['stops'] for r in lock['rows'])
    cases = sum(r['cases'] for r in lock['rows'])
    require((len(rows), cases, cases - stops, stops) == tuple(want[k] for k in ('rows', 'cases', 'returns', 'stops')),
            'expected totals differ from the lock')
    typed = sorted(p for p in tree if p.startswith(header['sources']) and p.endswith('.c'))
    require(typed, 'no typed sources')
    modules = imported(tree, read, RUNNER)
    require(modules <= set(data['inherited']), 'runner module is not declared: ' +
            ', '.join(sorted(modules - set(data['inherited']))))
    paths = set(data['inherited']) | included(tree, read, sources + typed) | {CASES + r.id + '.json' for r in rows.values()}
    present = set(data['present'])           # only their existence is read; their text may move on
    require(data['lock'] in paths and paths | present <= set(tree) and not paths & present, 'inherited paths are incomplete')
    successors = {n: {p: tuple(v) for p, v in s.items()} for n, s in data['successors'].items()}
    for name, state in successors.items():
        actual = snapshot.tree(ROOT, name)
        require(all(actual.get(p) == v for p, v in state.items()), 'declared successor is not what its commit holds')
    checkout = snapshot.bind_checkout(ROOT, paths | present)
    state = snapshot.admit({p: checkout[p] for p in paths}, {p: tree[p] for p in paths}, successors)
    inputs = {p: tree[p] for p in sorted(paths)}
    return SimpleNamespace(data=data, rows=rows, abi=abi, lock=lock, fixtures=fixtures, tree=tree, typed=typed, state=state,
                           inputs=inputs, present={p: tree[p] for p in sorted(present)}, modules=sorted(modules), checkout=checkout)


def foreign_modules(pin):
    """Python that is neither the interpreter's own, nor the pin's, nor measured bridge source."""
    own = [q for p in {sys.prefix, sys.base_prefix, *sysconfig.get_paths().values()} for q in (Path(p), Path(p).resolve())]
    bad = []
    for name, module in tuple(sys.modules.items()):
        file = getattr(module, '__file__', None)
        if not file or file.startswith('<'):
            continue
        path = Path(file).resolve()
        if path.is_relative_to(pin):
            continue
        inside = path.is_relative_to(ROOT)
        if inside and not (path.parent == HERE and (EXECUTED is None or path.stem in EXECUTED)):
            bad.append(name)
        if not inside and not any(q.is_relative_to(p) for p in own for q in (path, Path(file))):
            bad.append(name)
        if name.startswith(('dos16', 'check_dos16')) and not path.is_relative_to(pin):
            bad.append(name)
    return bad


def load_runner(pin, modules):
    require(not any(n.startswith(('check_dos16', 'dos16_')) for n in sys.modules), 'a runner is already loaded')
    sys.path[:0] = [str(pin / d) for d in MODULE_DIRS]       # the runner adds the second one itself, later
    runner = importlib.import_module('check_dos16_handlers')
    require(Path(runner.__file__).resolve() == pin / RUNNER and Path(runner.ROOT).resolve() == pin, 'runner is not the pinned one')
    for path in modules:                     # imports read data too: a missing dependency shows here, before any case
        try:
            importlib.import_module(Path(path).stem)
        except (OSError, SystemExit) as exc:
            raise RuntimeError(f'pinned dependency missing for {path}: {exc}') from None
        require(Path(sys.modules[Path(path).stem].__file__).resolve() == pin / path, 'module is not the pinned one: ' + path)
    require(not foreign_modules(pin), 'dependency loaded from outside the pin: ' + ', '.join(foreign_modules(pin)))
    return runner


# Original-side evidence ------------------------------------------------------
def frame_size(runner, fixture, image):
    """The local frame the original's own prologue makes."""
    ins = list(runner.demanded(fixture, image))[:3]
    text = [(i.mnemonic, i.op_str.replace(' ', '')) for i in ins]
    require(text[:2] == [('push', 'bp'), ('mov', 'bp,sp')], 'unproven prologue')
    op, operand = text[2]
    size = int(operand.split(',')[1], 0) if op == 'sub' and operand.startswith('sp,') else 0
    require(0 <= size <= 4096 and size % 2 == 0, 'unsupported frame size')
    return size


def pending(runner, case, size, events):
    """Per helper, the addresses of all pushed words, from the original's registers alone."""
    ds, ss, sp = runner.LAYOUTS[case['layout']]
    bp = (sp - 2) & 65535
    slots, witness = [], []
    for seg, off, regs, memory, kind, pop, skip in events:
        require(kind == 'far' and not skip and (regs['ds'], regs['ss'], regs['bp']) == (ds, ss, bp),
                'original outside the bounded helper frame')
        first = (regs['sp'] + 4) & 65535
        extent = (bp - size - first) & 65535
        require(pop <= extent <= 512 and extent % 2 == 0, 'invalid pending extent')
        slots.append(tuple((first + 2 * i) & 65535 for i in range(extent // 2 - 1, -1, -1)))
        words = b''.join(runner.word(memory, ss, at).to_bytes(2, 'little') for at in slots[-1])
        witness.append(dict(seg=seg, off=off, sp=regs['sp'], pop=pop, words=extent // 2, word_sha256=digest(words)))
    return slots, witness


class Contract:
    """Which declared call an event belongs to. Indirect calls are told by their return address."""
    def __init__(self, runner, row, fixture):
        self.runner = runner
        self.direct, self.through = table.check_calls(row, fixture)
        self.returns = {s.indirect[4]: s.indirect[2] for v in row.sites.values() for s in v if s.indirect}
        self.all = set(self.direct) | {(0, at) for at in self.through}

    def site(self, seg, off, regs, ram):
        at = self.returns.get(self.runner.word(ram, regs['ss'], regs['sp']))
        if at is not None:
            require((seg, off) == (regs['cs'], regs['ip']), 'indirect target differs from the CPU')
            return (0, at), self.through[at]
        require((seg, off) in self.direct, 'undeclared helper')
        return (seg, off), self.direct[seg, off]


def run_retained(runner, fixture, image, case, model, contract):
    ram, regs, _ = runner.entry(fixture, image, case)
    memory = (C.c_uint8 * runner.RAM_SIZE).from_buffer(ram)
    cpu = runner.Cpu(**regs)
    events, errors = [], []

    @runner.CALLBACK
    def reply(_context, seg, off, _memory, state):
        try:
            regs = {n: getattr(state[0], n) for n in runner.REGS}
            _, pop = contract.site(seg, off, regs, ram)
            require(len(events) < wire.HELPER_LIMIT, 'retained helper limit')
            events.append((seg, off, regs, bytes(ram), 'far', pop, 0))
            if len(events) == case['stop']:
                return 0
            after = dict(regs)
            runner.stub(case, len(events), ram, after, pop, 'far')
            for k, v in after.items():
                setattr(state[0], k, v)
            return 1
        except Exception as exc:
            errors.append(type(exc).__name__)
            return 0

    status = model(memory, len(ram), C.byref(cpu), reply, None)
    require(not errors, 'retained callback failed: ' + ','.join(errors))
    return status, events, {n: getattr(cpu, n) for n in runner.REGS}, bytes(ram)


def reason(exc):
    return str(exc) if type(exc) in (wire.Refused, RuntimeError) else type(exc).__name__


def replay_row(runner, abi, row, pin, fixture, model, builds, unrun, evidence):
    started = time.monotonic()
    image, stubs = runner.original(fixture)
    decoded = runner.instruction_starts(fixture, image)
    size = frame_size(runner, fixture, image)
    require(size == row.frame, row.id + ': declared frame differs from the original')
    never = set(runner.never_run(fixture, runner.dos16_unreachable.load_list(runner.CHECKER_ROWS).get(row.id)))
    contract = Contract(runner, row, fixture)
    issues, first = {}, []
    totals = dict(returns=0, stops=0, retained_original=0, helpers=0, pending_words=0)
    typed = {m: dict(returns=0, stops=0, original=0, retained=0, refusals=0) for m in builds}
    controls = dict(run=0, survived=0, terminals=[])
    reached = {0: set(), 2: set()}
    sites, synthetic = set(), set()

    def issue(i, layer, why):
        issues[f'{layer}: {why}'] = issues.get(f'{layer}: {why}', 0) + 1
        if len(first) < 10:
            first.append([i, layer, why])

    for i, case in enumerate(fixture['cases']):
        gc.collect()
        status = 0 if case['stop'] is None else 2
        try:                                       # the original decides, and is written down, first
            starts = set()
            events, regs, ram = runner.run_original(fixture, image, stubs, case, starts, synthetic=synthetic)
            require(case['stop'] is None or len(events) == case['stop'], 'original stopped at another helper')
            slots, witness = pending(runner, case, size, events)
            for seg, off, state, memory, _kind, pop, _skip in events:
                found, declared = contract.site(seg, off, state, memory)
                require(declared == pop, 'original popped other bytes')
                sites.add(found)
            evidence.write(json.dumps(dict(id=row.id, i=i, stop=case['stop'], reached=sorted(starts),
                                           helper_witness=witness), sort_keys=True) + '\n')
            evidence.flush()
        except Exception as exc:
            issue(i, 'original', reason(exc))
            continue
        original = status, events, regs, ram
        reached[status].update(starts)
        totals['stops' if status else 'returns'] += 1
        totals['helpers'] += len(events)
        totals['pending_words'] += sum(map(len, slots))
        kept = None
        try:
            kept = run_retained(runner, fixture, image, case, model, contract)
            if kept == original:
                totals['retained_original'] += 1
            else:
                issue(i, 'retained', 'full CPU/RAM mismatch')
        except Exception as exc:
            issue(i, 'retained', reason(exc))
        for mode, function in builds.items():
            count = typed[mode]
            try:
                body = wire.Projection(abi, row, runner, fixture, image, case, contract.direct, contract.through)
                outcome = body.run(function)
            except Exception as exc:
                count['refusals'] += 1
                issue(i, mode, reason(exc))
                continue
            count['stops' if outcome.status else 'returns'] += 1
            for name, reference in (('original', original), ('retained', kept)):
                diff = 'no reference' if reference is None else wire.compare(outcome, reference, slots, runner.word)
                if diff:
                    issue(i, f'{mode}/{name}', diff)
                    continue
                count[name] += 1
                # The same real comparison must reject every altered field, once per terminal kind.
                if name == 'original' and (mode, status) not in controls['terminals']:
                    n, bad = wire.survivors(outcome, reference, slots, runner.word, runner.linear)
                    controls['terminals'].append((mode, status))
                    controls['run'] += n
                    controls['survived'] += len(bad)
                    if bad:
                        issue(i, mode, 'mutation control not rejected: ' + repr(bad[0]))
    expected = decoded - never - unrun
    if not expected or reached[0] != expected or never & reached[2] or reached[2] - decoded:
        issue(-1, 'coverage', 'instruction set mismatch')
    if sites != contract.all:
        issue(-1, 'coverage', 'helper-site set mismatch')
    want = pin['cases'] - pin['stops'], pin['stops']
    if (totals['returns'], totals['stops']) != want or totals['retained_original'] != pin['cases']:
        issue(-1, 'totals', 'original or retained total mismatch')
    for mode, t in typed.items():
        if ((t['returns'], t['stops']) != want or t['refusals'] or not t['original'] == t['retained'] == pin['cases']):
            issue(-1, mode, 'typed total mismatch')
    if len(controls['terminals']) != len(builds) * sum(map(bool, want)):
        issue(-1, 'controls', 'mutation controls did not run on every terminal kind')
    return dict(id=row.id, seconds=round(time.monotonic() - started, 3), totals=totals, typed=typed,
                controls={k: controls[k] for k in ('run', 'survived')}, decoded=len(decoded), never=len(never),
                unrun=len(unrun), covered_return=len(reached[0]), covered_stop=len(reached[2]),
                synthetic_indirect_targets=len(synthetic), issues=issues, first=first)


def tools():
    """What actually compiled and emulated. On macOS cc is a shim, so its target is named by xcrun."""
    cc = Path(shutil.which('cc')).resolve()
    out = dict(platform=platform.platform(), machine=platform.machine(), python=sys.version,
               cc_version=subprocess.check_output([str(cc), '--version'], text=True).splitlines()[0],
               cc_sha256=digest(cc.read_bytes()))
    if sys.platform == 'darwin':
        real = Path(subprocess.check_output(['xcrun', '-f', 'clang'], text=True).strip()).resolve()
        out.update(clang=str(real), clang_sha256=digest(real.read_bytes()))
    for name in ('capstone', 'unicorn'):
        out[name] = dict(distribution=metadata.version(name), module=importlib.import_module(name).__version__)
    return out


def build(pin, typed, mode, directory):
    library = directory / f'{mode}.so'
    subprocess.run(['cc', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-O2', *MODES[mode], '-shared', '-fPIC',
                    *typed, '-o', str(library)], check=True, cwd=pin)
    return C.CDLL(str(library)), digest(library.read_bytes())


def verdict(want, reports):
    """Recompute the totals from the row reports; every number must be exact."""
    totals = {k: sum(r['totals'][k] for r in reports) for k in reports[0]['totals']}
    modes = {m: {k: sum(r['typed'][m][k] for r in reports) for k in reports[0]['typed'][m]} for m in MODES}
    controls = {k: sum(r['controls'][k] for r in reports) for k in ('run', 'survived')}
    exact = dict(returns=want['returns'], stops=want['stops'], original=want['cases'], retained=want['cases'], refusals=0)
    passed = (len(reports) == want['rows'] and not any(r['issues'] for r in reports) and
              all(m == exact for m in modes.values()) and totals['retained_original'] == want['cases'] and
              (totals['returns'], totals['stops']) == (want['returns'], want['stops']) and
              controls['run'] > 0 and controls['survived'] == 0)
    return passed, totals, modes, controls


def prepare(description, extra=()):
    """Shared by every private run: bind, extract the pin into a new directory, load its runner."""
    require(__debug__, 'the DOS runner needs ordinary (non-optimized) Python')
    sys.dont_write_bytecode = True
    parser = argparse.ArgumentParser(description=description)
    parser.add_argument('pack', help='row table name under packs/')
    parser.add_argument('output', type=Path, help='new directory under this checkout\'s ignored resources/')
    for name, about in extra:
        parser.add_argument(name, action='store_true', help=about)
    args = parser.parse_args()
    directory = args.output.resolve()
    require(directory.is_relative_to((ROOT / 'resources').resolve()) and directory != (ROOT / 'resources').resolve(),
            'output must be under ignored resources/')
    source = HERE / 'packs' / (args.pack + '.json')
    require(source.parent == HERE / 'packs' and source.is_file(), 'unknown pack')
    head, own = bind_bridge()
    folder = str(HERE.relative_to(ROOT)) + '/'
    require(EXECUTED and all(own[folder + n + '.py'][1] == oid for n, oid in EXECUTED.items()),
            'use run.py: the executed bridge source is not measured')
    raw = source.read_bytes()
    bound = bind_pack(raw)
    parts = {**bound.inputs, **bound.present}      # nothing else exists in the pin, so nothing else can be used
    directory.mkdir(mode=0o700)
    pin = directory / 'pin'
    snapshot.materialize(ROOT, parts, pin)
    runner = load_runner(pin, bound.modules)

    def recheck():
        snapshot.verify(pin, parts)
        require(bind_bridge() == (head, own) and source.read_bytes() == raw, 'bridge changed during the run')
        require(snapshot.bind_checkout(ROOT, bound.checkout) == bound.checkout, 'inherited checkout changed during the run')
        require(not foreign_modules(pin), 'dependency loaded from outside the pin: ' + ', '.join(foreign_modules(pin)))
    data = bound.data
    identity = dict(pack=data['pack'], commit=data['commit'], tree=data['tree'], bridge_head=head, checkout_state=bound.state,
                    bridge=own, executed=EXECUTED, inputs=bound.inputs, present=bound.present, runner_modules=bound.modules,
                    lock_sha256=digest((pin / data['lock']).read_bytes()))
    return SimpleNamespace(args=args, directory=directory, pin=pin, runner=runner, data=data, rows=bound.rows, abi=bound.abi,
                           lock=bound.lock, fixtures=bound.fixtures, typed=bound.typed, parts=parts, identity=identity, recheck=recheck)


def main():
    started = time.monotonic()
    run = prepare(__doc__, [('--bind-only', 'bind and extract; compile and execute nothing')])
    directory, pin, runner, data, rows, abi, lock, fixtures = (
        run.directory, run.pin, run.runner, run.data, run.rows, run.abi, run.lock, run.fixtures)
    if run.args.bind_only:
        run.recheck()
        print(json.dumps(dict(bound=True, rows=len(rows), files=len(run.parts), inputs=len(run.identity['inputs']),
                              checkout_state=run.identity['checkout_state'], bridge_head=run.identity['bridge_head'],
                              seconds=round(time.monotonic() - started, 3))))
        return 0
    order = [fixtures[k] for k in rows]
    libraries = {m: build(pin, run.typed, m, directory) for m in MODES}
    builds = {m: abi.bind(library) for m, (library, _) in libraries.items()}
    models = runner.build(order, directory)
    unrun = runner.load_batch_unrun(runner.CHECKER_ROWS)
    reports = []
    with (directory / 'rows.jsonl').open('x') as log, (directory / 'original-witness.jsonl').open('x') as evidence:
        for row, entry in snapshot.paired(rows.values(), lock['rows']):
            report = replay_row(runner, abi, row, entry, fixtures[row.key], models[row.id], builds,
                                unrun.get(row.id, set()), evidence)
            reports.append(report)
            line = json.dumps(report, sort_keys=True)
            log.write(line + '\n')
            log.flush()
            print(line, flush=True)
    run.recheck()
    want = data['expected']
    passed, totals, modes, controls = verdict(want, reports)
    result = dict(run.identity, passed=passed, expected=want, totals=totals, typed=modes, mutation_controls=controls,
                  passing_rows=sum(not r['issues'] for r in reports), seconds=round(time.monotonic() - started, 3),
                  witness_sha256=digest((directory / 'original-witness.jsonl').read_bytes()),
                  rows_sha256=digest((directory / 'rows.jsonl').read_bytes()),
                  binaries={m: sha for m, (_, sha) in libraries.items()},
                  tools=tools())
    (directory / 'receipt.json').write_text(json.dumps(result, indent=1, sort_keys=True) + '\n')
    print(json.dumps({k: v for k, v in result.items() if k not in ('bridge', 'inputs', 'tools')}, sort_keys=True), flush=True)
    return 0 if passed else 1



if __name__ == '__main__':
    raise SystemExit('use run.py: it measures the bridge source before executing it')
