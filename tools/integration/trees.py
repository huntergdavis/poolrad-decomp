#!/usr/bin/env python3
"""Run every complete call tree end to end through the dispatcher and write docs/integration/TREES.md and
docs/integration/trees_results.json (VP request 2026-12-24).

A call tree is COMPLETE when the routine and everything it can call is a credited routine with shared-machine C, or a
Turbo Pascal runtime routine with a pr_vm body (infrastructure, not verified; tools/integration/next_callees.py
`closure`). For each root this script starts tests/integration/run_trees.c, once per scenario, on synthetic memory, and
reads one result line back. Scenario 0 is zeroed memory; scenarios 1..N-1 fill all 1 MiB and the registers from a fixed
seed. The root is called as by a far call, with a return address on a stack; the dispatcher checks every return (CS:IP,
BP, SP including the RETF argument bytes) and stops on an unknown target.

"Ran end to end" means: in at least one scenario the root returned through the dispatcher with every nested call
returned and checked. It says that the machine, the entry table and the call/return conventions hold together. It does
NOT say the values are right: the memory is synthetic, there are no recorded inputs (see TREES.md, "Inputs").

Usage: trees.py --binary PATH/poolrad_integration_run_trees [--scenarios N] [--write] [--check-roots]
Run one process at a time; it starts one short child at a time."""
import argparse
import collections
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/integration'))
import calls_inventory as CI   # noqa: E402
import next_callees as N       # noqa: E402
import ixlib                   # noqa: E402

OUT_MD = ROOT / 'docs/integration/TREES.md'
OUT_JSON = ROOT / 'docs/integration/trees_results.json'


def static_depth(graph, root, ok, rtl_edges):
    """Longest chain of calls from the root, or None when a call cycle makes it unbounded."""
    memo, onpath = {}, set()

    def d(n):
        if n in memo:
            return memo[n]
        if n in onpath:
            raise RecursionError
        onpath.add(n)
        best = 1
        for tg in [tg for _, tg in graph[n]] + rtl_edges.get(n, []):
            if tg in ok or tg in rtl_edges:
                best = max(best, 1 + d(tg))
            else:
                best = max(best, 2)
        onpath.discard(n)
        memo[n] = best
        return best
    try:
        return d(root)
    except RecursionError:
        return None


def run(binary, ident, scenario):
    try:
        p = subprocess.run([binary, ident, str(scenario)], capture_output=True, text=True, timeout=60)
    except subprocess.TimeoutExpired:
        return {'scenario': scenario, 'status': 'timeout', 'calls': 0, 'depth': 0, 'callees': [], 'unverified': 0,
                'report': 'no result in 60 s'}
    line = next((l for l in p.stdout.splitlines() if l.startswith('RESULT\t')), None)
    if not line:
        return {'scenario': scenario, 'status': 'no-result', 'calls': 0, 'depth': 0, 'callees': [], 'unverified': 0,
                'report': f'exit {p.returncode}: {p.stderr.strip()[:200]}'}
    f = line.split('\t')
    return {'scenario': int(f[2]), 'status': f[3], 'calls': int(f[4]), 'depth': int(f[5]), 'unverified': int(f[7]),
            'callees': [c for c in f[9].split(',') if c and c != ident], 'report': f[10] if len(f) > 10 else ''}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--binary', required=True)
    ap.add_argument('--scenarios', type=int, default=4)
    ap.add_argument('--write', action='store_true')
    a = ap.parse_args()
    res = CI.analyse()
    graph, has_source, rtl, cred = res['graph'], res['has_source'], res['rtl'], res['cred_set']
    with_rt = N.closure(graph, has_source, rtl, set())
    without_rt = N.closure(graph, has_source, set(), set())
    roots = sorted(n for n in with_rt if n in cred)
    ok = with_rt
    rtl_edges, leaks = ixlib.runtime()
    rows = []
    for ident in roots:
        scen = [run(a.binary, ident, s) for s in range(a.scenarios)]
        reached = ixlib.reach(graph, ident, ok, rtl_edges) - {ident}
        leak = sorted(reached & set(leaks))
        done = set().union(*[set(s['callees']) for s in scen if s['status'] == 'returned'])
        ran = [s for s in scen if s['status'] == 'returned']
        best = max(ran, key=lambda s: (s['calls'], s['depth'])) if ran else None
        fail = next((s for s in scen if s['status'] != 'returned'), None)
        rows.append({
            'id': ident, 'needs_runtime': ident not in without_rt, 'static_nodes': len(reached),
            'static_depth': static_depth(graph, ident, ok, rtl_edges),
            'runtime_leaks': {k: leaks[k] for k in leak},
            'static_callees': sorted(reached), 'ran': bool(ran), 'scenarios_returned': len(ran),
            'scenarios': a.scenarios, 'calls': best['calls'] if best else 0, 'depth': best['depth'] if best else 0,
            'executed_callees': sorted(done), 'unverified_calls': max((s['unverified'] for s in ran), default=0),
            'first_stop': {'scenario': fail['scenario'], 'status': fail['status'], 'report': fail['report']} if fail else None,
            'statuses': [s['status'] for s in scen],
            'stop_reports': [s['report'] for s in scen if s['status'] != 'returned'],
            'all_callees_exercised': bool(ran) and reached <= done})
        print(ident, 'ran' if ran else 'STOPPED', f"{len(ran)}/{a.scenarios}", file=sys.stderr)
    out = {'scenarios': a.scenarios, 'roots': rows}
    text = render(rows, a.scenarios, len(without_rt & cred))
    if a.write:
        OUT_JSON.write_text(json.dumps(out, indent=1, sort_keys=True) + '\n')
        OUT_MD.write_text(text)
        print(f'wrote {OUT_MD.relative_to(ROOT)} and {OUT_JSON.relative_to(ROOT)}')
    else:
        print(text)
    return 0


def render(rows, scen, no_rt_total):
    strict = [r for r in rows if not r['runtime_leaks']]
    leaky = [r for r in rows if r['runtime_leaks']]
    y, x = len(strict), sum(r['ran'] for r in strict)
    x0 = sum(r['ran'] for r in strict if not r['needs_runtime'])
    full = sum(r['all_callees_exercised'] for r in strict)
    withc = [r for r in strict if r['static_nodes']]
    xc = sum(r['ran'] for r in withc)
    L = [f'**{x} of {y} complete trees run end to end.**', '',
         '# Complete call trees run end to end through the dispatcher', '',
         '**Generated** by `tools/integration/trees.py --write`; do not edit by hand. The run is '
         '`tests/integration/run_trees.c`, one process per root and scenario. Data: [trees_results.json](trees_results.json). '
         'Context: [CALLS.md](CALLS.md).', '',
         '## What the number says', '',
         f'- **{x} of {y}** (the headline): a tree is complete when every routine it can reach is a credited routine with shared-machine C, '
         'or a Turbo Pascal runtime routine with a pr_vm body (infrastructure, not verified, no credit) whose own calls stay inside those '
         f'bodies. Of the {no_rt_total} trees that need no runtime body at all, {sum(1 for r in strict if not r["needs_runtime"])} are in the set and {x0} ran.',
         f'- **{xc} of {len(withc)}** of the roots that call something at all ran end to end; the other {y - len(withc)} are leaves.',
         f'- **{full} of {y}** ran with every routine of the static tree actually called in at least one scenario (the union of '
         'the scenarios that returned). This is the stronger number: the rest took a short path and left part of their tree unused.',
         f'- **Correction to the 47 of earlier reports** ({len(rows)} with the runtime bodies registered): {len(leaky)} of them ' + ('touches' if len(leaky) == 1 else 'touch') + ' a runtime '
         'body that jumps or calls out of the 50 bodies, so their tree is not complete. They were run too and are listed last. '
         + ' '.join(f"`{r['id']}` reaches " + '; '.join(f"`{k}`: {', '.join(v)}" for k, v in r['runtime_leaks'].items()) + '.' for r in leaky),
         '- "Ran end to end" means: in at least one of the scenarios the root returned through the dispatcher, and every nested call '
         'came back to its pushed CS:IP with the caller\'s BP and SP past the return address and the RETF argument bytes. '
         'It shows that the entry table, the load map, the stub resolution and the call and return conventions hold together. '
         '**It does not show that the values are right.**', '',
         '## Inputs (what was NOT reused)', '',
         f'- Each root ran in {scen} scenarios on 1 MiB of synthetic memory: scenario 0 all zeroes with all-zero registers; scenarios '
         '1 to ' + str(scen - 1) + ' fill all memory and the registers from a fixed xorshift seed. DS and SS are fixed, the stack is '
         'clean, the return address is a fixed far address. No game data.',
         '- **Recorded cases were not reused.** Only 3 of the roots (`RES_00BA_08EF`, `RES_00BA_10AD`, `RES_0464_007B`) have a '
         'case file in `tests/recovered/dos16_cases`. Those cases hold seeds and pokes only; the checker builds the rest from the '
         'original code image and compares with an emulator on it, so they cannot be replayed on synthetic memory without the game. '
         'The other roots (pr_vm) have per-routine tests with their own harness, but no shared case format.',
         '- Because the inputs are garbage, many routines take one short path. The table lists the callees each root actually '
         'called against the static tree. A better input set (per root) is the next step to make "ran" mean "ran meaningfully".', '',
         '## Table', '',
         'Columns: **Static nodes / depth**: routines reachable in the tree and its longest chain (root = 1; `cycle` when calls '
         'recurse). **Scen.**: scenarios that returned of those run. **Calls / depth**: the most calls and the deepest nesting seen '
         'in one returned scenario. **Callees**: distinct routines called in a returned scenario, of the static tree. **RT**: the '
         'tree calls the runtime (calls to unverified bodies in the best run).', '',
         '| Root | RT | Static nodes | Static depth | Scen. | Calls | Depth | Callees | Result |',
         '| --- | :-: | ---: | ---: | ---: | ---: | ---: | ---: | --- |']
    for r in strict + leaky:
        res = 'ran through' if r['ran'] else 'STOPPED: ' + (r['first_stop']['report'] or r['first_stop']['status']).replace('|', '/')[:200]
        if r['ran'] and r['first_stop']:
            res += f"; scenario {r['first_stop']['scenario']} stopped: " + r['first_stop']['report'].replace('|', '/')[:140]
        L.append(f"| `{r['id']}`{' (not complete)' if r['runtime_leaks'] else ''} | {'yes (' + str(r['unverified_calls']) + ')' if r['needs_runtime'] else '-'} | {r['static_nodes']} | "
                 f"{r['static_depth'] if r['static_depth'] is not None else 'cycle'} | {r['scenarios_returned']}/{r['scenarios']} | "
                 f"{r['calls']} | {r['depth']} | {len(r['executed_callees'])}/{r['static_nodes']} | {res} |")
    stops = collections.Counter()
    for r in strict + leaky:
        if not r['ran']:
            stops[(r['first_stop'] or {}).get('status', '?')] += 1
    runs = collections.Counter(s for r in rows for s in r['statuses'])
    kinds = collections.Counter()
    for r in rows:
        for rep in r['stop_reports']:
            k = ('step budget of 1,048,576 ran out (a loop on garbage data)' if 'status 2 at' in rep else
                 'jump out of a runtime body to an address with no routine' if 'tail jump' in rep else
                 'bad return (stack or BP changed; garbage pointer writes are the likely cause, not examined)' if 'bad return' in rep else
                 'unknown target' if 'unknown target' in rep else 'other: ' + rep[:60])
            kinds[k] += 1
    L += ['', '## Stops', '',
          f'All {sum(runs.values())} runs (roots x scenarios): ' + ', '.join(f'{k} {v}' for k, v in sorted(runs.items())) + '.', '',
          'Why the others stopped (counted per run, not per root):', ''] + [f'- {v} x {k}' for k, v in kinds.most_common()] + [
          '', 'Roots that never returned in any scenario, by kind: ' + (', '.join(f'{k} {v}' for k, v in sorted(stops.items())) or 'none') + '.', '']
    return '\n'.join(L)


if __name__ == '__main__':
    sys.exit(main())
