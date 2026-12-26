#!/usr/bin/env python3
"""Rank the not-yet-credited routines by how many call trees of credited routines they would complete
(docs/integration/NEXT_CALLEES.md; VP decision 2026-12-24). A suggestion for the coordinator, not a credit claim.

A credited routine's call tree is COMPLETE when every routine it can reach through the calls its shared-machine C makes
(DOS16 handler or pr_vm body; tools/integration/calls_inventory.py) is either a credited routine with shared-machine C
whose own tree is complete, or a Turbo Pascal runtime routine with a pr_vm body (infrastructure, not verified).

For an uncredited routine X, "completes" counts the credited routines whose tree is not complete today and would be if
X were credited with shared-machine C and X's own calls were all complete. That last part is an assumption: X has no
C to read its calls from. The table therefore also gives X's own calls as the ledger counts them in the original
(overlay routines only); X with no calls makes the number exact.

Usage: next_callees.py [--write] [--top N]   (--write regenerates docs/integration/NEXT_CALLEES.md)"""
import argparse
import collections
import csv
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/integration'))
import calls_inventory as CI   # noqa: E402

OUT = ROOT / 'docs/integration/NEXT_CALLEES.md'


def closure(graph, has_source, rtl, assumed):
    """Set of nodes whose tree is complete, given extra nodes assumed complete (fixpoint; cycles of sourced nodes
    count as complete when nothing outside them blocks)."""
    nodes = set(has_source) | set(assumed)
    done = set(assumed)
    ok = {n for n in has_source}
    changed = True
    while changed:                       # greatest fixpoint: drop any sourced node with a blocking callee
        changed = False
        for n in list(ok):
            for st, tg in graph[n]:
                if st == 'library' and tg in rtl:
                    continue
                if tg in done or tg in ok:
                    continue
                ok.discard(n)
                changed = True
                break
    return (ok | done) & nodes


def sizes(ledger):
    """ID -> (bytes, how measured). Overlay: the ledger's bound. Resident: the backlog's recorded body bytes, else the
    span to the next known resident start (an upper bound)."""
    out = {}
    for oid, r in ledger.items():
        if r['bound']:
            out[oid] = (int(r['bound']), 'ledger bound')
    starts, rows = [], {}
    with open(ROOT / 'docs/re/function_backlog_reconciliation.csv', newline='') as f:
        for r in csv.DictReader(f):
            if r['domain'] == 'resident':
                at = int(r['original_address'].split(':')[1], 16)
                starts.append(at)
                rows[r['id']] = (at, r['recorded_body_bytes'])
    starts.sort()
    for rid, (at, rec) in rows.items():
        if rec:
            out[rid] = (int(rec), 'recorded body')
        else:
            nxt = next((s for s in starts if s > at), None)
            if nxt is not None:
                out[rid] = (nxt - at, 'span to next start, upper bound')
    return out


def address(ident, alias_back):
    if ident.startswith('OVL_'):
        _, u, o = ident.split('_')
        return f'unit {u}h +{o}h'
    if ident.startswith('RES_IMAGE_'):
        names = [a for a in alias_back.get(ident, []) if a.startswith('RES_') and not a.startswith('RES_IMAGE')]
        img = ident.split('_')[2]
        return (names[0].replace('RES_', '').replace('_', ':') + ' / ' if names else '') + f'image {img}h'
    return ident


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--top', type=int, default=40)
    a = ap.parse_args()
    res = CI.analyse()
    graph, has_source, rtl, ledger = res['graph'], res['has_source'], res['rtl'], res['ledger']
    cred = res['cred_set']
    alias_back = collections.defaultdict(list)
    for k, v in res['alias'].items():
        alias_back[v].append(k)
    base = closure(graph, has_source, rtl, set())
    base_cred = {n for n in base if n in cred}

    demand, sites, blockers_other = collections.Counter(), collections.Counter(), collections.Counter()
    for n in has_source:
        for st, tg in graph[n]:
            if st == 'counted_not_credited':
                demand[tg] += 1
            elif st == 'credited' and tg not in has_source:
                blockers_other[tg] += 1
    candidates = sorted(demand)
    gain = {}
    for x in candidates:
        gain[x] = len({n for n in closure(graph, has_source, rtl, {x}) if n in cred} - base_cred)
    # reach: credited routines (not complete today) whose tree contains x
    rev = collections.defaultdict(set)
    for n in has_source:
        for st, tg in graph[n]:
            rev[tg].add(n)

    def reach(x):
        seen, todo = set(), [x]
        while todo:
            for p in rev[todo.pop()]:
                if p not in seen:
                    seen.add(p)
                    todo.append(p)
        return {p for p in seen if p in cred and p not in base}
    reach_n = {x: len(reach(x)) for x in candidates}

    # greedy: pick the routine that completes the most, repeat
    greedy, assumed, current = [], set(), set(base_cred)
    for _ in range(a.top):
        best, best_gain = None, 0
        for x in candidates:
            if x in assumed:
                continue
            g = len({n for n in closure(graph, has_source, rtl, assumed | {x}) if n in cred} - current)
            if g > best_gain or (g == best_gain and best is not None and g and reach_n[x] > reach_n[best]):
                best, best_gain = x, g
        if not best or best_gain == 0:
            break
        assumed.add(best)
        current = {n for n in closure(graph, has_source, rtl, assumed) if n in cred}
        greedy.append((best, best_gain, len(current)))

    size = sizes(ledger)
    has_c = {}
    for x in candidates:
        kind, s, o = (x.split('_') + [None])[:3] if not x.startswith('RES_IMAGE') else ('RES', None, None)
        names = []
        if s:
            for sym in (f'pr_vm_body_{kind.lower()}_{s.lower()}_{o.lower()}', f'pr_{kind.lower()}_{s.lower()}_{o.lower()}'):
                if sym in res['defs']:
                    names.append('pr_vm' if sym.startswith('pr_vm') else 'DOS16')
        has_c[x] = '+'.join(names) or '-'

    def own_calls(x):
        r = ledger.get(x)
        if not r:
            return 'not in ledger'
        n = sum(int(r[c] or 0) for c in ('far_runtime', 'far_overlay', 'far_resident', 'near', 'indirect'))
        return 'none' if n == 0 else (f"{n} (runtime {r['far_runtime']}, overlay {r['far_overlay']}, resident {r['far_resident']}, near {r['near']}"
                                    + (f", indirect {r['indirect']}" if int(r['indirect'] or 0) else '') + ')')

    ranked = sorted(candidates, key=lambda x: (-gain[x], -reach_n[x], -demand[x], x))
    lines = [
        '# Next callees: uncredited routines that would complete the most call trees',
        '',
        '**Generated** by `tools/integration/next_callees.py --write`; do not edit by hand. A suggestion for the Poolrad',
        'coordinator (VP decision 2026-12-24), not a credit claim. Definitions are in the script header and in',
        '[CALLS.md](CALLS.md).',
        '',
        f'- Credited routines with shared-machine C (DOS16 or pr_vm): {len(has_source)}.',
        f'- Of these, {len(base_cred)} have a complete call tree today. This counts the 50 pr_vm runtime bodies as',
        '  available: they are infrastructure, not verified, and get no credit.',
        f'- Uncredited routines (in the 771) called directly by those {len(has_source)}: {len(candidates)}.',
        f'- Credited routines that block trees because they have no shared-machine C (only a private-struct or semantic',
        f'  model): {len(blockers_other)}. They need conversion, not decompilation (CALLS.md, proposal for the 311).',
        '',
        '**Columns:**',
        '',
        '- "Completes": credited trees that would become complete if this routine alone were added.',
        '- "In trees": credited routines whose tree is incomplete today and contains this routine.',
        '- "Direct callers": credited routines that call it directly.',
        '- "Size": bytes. Overlay sizes are the ledger bound. Resident sizes are the recorded body, or else the span to the',
        '  next known start (an upper bound).',
        '- "Own calls": the original\'s calls, as the ledger counts them. "none" makes "Completes" exact; otherwise it',
        '  assumes those calls are complete too.',
        '- "C exists": an uncredited DOS16 handler or pr_vm body is already in the tree.',
        '',
        '## Greedy order',
        '',
        'Each step adds the routine that completes the most further trees, given the earlier steps. The order stops',
        'where no single further routine completes a tree; the trees left need two or more routines, or a conversion',
        'from the last table.',
        '',
        '| Step | Routine | Address | Size | Completes | Complete trees after |',
        '| ---: | --- | --- | ---: | ---: | ---: |',
    ]
    for k, (x, g, tot) in enumerate(greedy, 1):
        sz = size.get(x)
        lines.append(f'| {k} | `{x}` | {address(x, alias_back)} | {sz[0] if sz else "?"} | {g} | {tot} |')
    lines += ['', f'## Ranked by trees completed alone (top {a.top})', '',
              '| Rank | Routine | Address | Size (how) | Completes | In trees | Direct callers | Own calls | C exists |',
              '| ---: | --- | --- | --- | ---: | ---: | ---: | --- | --- |']
    for k, x in enumerate(ranked[:a.top], 1):
        sz = size.get(x)
        szs = f'{sz[0]} ({sz[1]})' if sz else '?'
        lines.append(f'| {k} | `{x}` | {address(x, alias_back)} | {szs} | {gain[x]} | {reach_n[x]} | {demand[x]} | '
                     f'{own_calls(x)} | {has_c[x]} |')
    lines += ['', '## Credited routines that block trees for lack of shared-machine C', '',
              '| Routine | Direct callers among the 234 |', '| --- | ---: |']
    for x, n in sorted(blockers_other.items(), key=lambda kv: (-kv[1], kv[0])):
        lines.append(f'| `{x}` | {n} |')
    lines.append('')
    text = '\n'.join(lines)
    if a.write:
        OUT.write_text(text)
        print(f'wrote {OUT.relative_to(ROOT)}: base {len(base_cred)}, {len(candidates)} candidates, greedy {len(greedy)} steps')
    else:
        print(text)
    return 0


if __name__ == '__main__':
    sys.exit(main())
