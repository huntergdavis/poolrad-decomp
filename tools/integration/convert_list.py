#!/usr/bin/env python3
"""Rank the credited routines that have no shared-machine form (DOS16 handler or pr_vm body) and block call trees, and write
docs/integration/CONVERT.md (VP request 2026-12-24; the recipe text is in tools/integration/convert_recipe.md, which this
script includes verbatim).

For each routine X without a form that some routine with a form calls (credited, in the call graph of
tools/integration/calls_inventory.py):
  trees alone   other credited trees that become complete if X alone got a form and X's own calls were complete
                (next_callees.closure; the "+ itself" is not counted)
  greedy        complete trees after converting the routines down to this row, in greedy order
  callers       routines with a form that call X directly
  size          ledger bound in bytes (overlay) or the backlog's span/body (resident, upper bound)
  model         the C file(s) that carry X's credit today: the src/recovered files named in its evidence document, or a file
                whose name has the offset; the interface is read from its public signature (heuristic)
  evidence      the audit or checker scripts of credit_evidence_kind.csv and the tests that name the offset
  own calls     the original's calls as the overlay ledger counts them
Usage: convert_list.py [--write]"""
import argparse
import collections
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/integration'))
import calls_inventory as CI   # noqa: E402
import next_callees as N       # noqa: E402

OUT = ROOT / 'docs/integration/CONVERT.md'
RECIPE = ROOT / 'tools/integration/convert_recipe.md'


def read(name):
    with open(ROOT / 'docs/re' / name, newline='') as f:
        return list(csv.DictReader(f))


def model_files(ident, doc):
    """(files, how): files whose name has the offset and unit (strict), else the src/recovered files its evidence document names."""
    kind, seg, off = CI.parse_id(ident)
    tag = f'{off:04x}'
    named = []
    for p in sorted((ROOT / 'src/recovered').glob('**/*.c')):
        n = p.name
        if tag in n and 'vm_' not in n and 'dos16' not in n and (f'u{seg:x}' in n or f'{seg:04x}' in n):
            named.append(p.relative_to(ROOT).as_posix())
    if named:
        return named[:3], 'name'
    docs = []
    if doc and (ROOT / doc).exists() and doc.endswith('.md'):
        docs = [f for f in dict.fromkeys(re.findall(r'src/recovered/[\w./-]+\.c', (ROOT / doc).read_text()))
                if (ROOT / f).exists() and 'dos16' not in f and '/vm_' not in f]
    return docs[:3], 'doc'


def interface(path):
    text = (ROOT / path).read_text()
    m = re.search(r'^[\w \*]+?\b(pr_\w+)\s*\(([^)]*)\)\s*\{', text, re.M)
    if not m:
        return 'unknown'
    params = m.group(2)
    st = re.search(r'\b(\w+_cpu|pr_cpu|\w+_regs?)\s*\*', params)
    if st:
        return f'private register struct `{st.group(1)}`' + (' + budget' if 'budget' in params else '')
    return 'typed C, no register state'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    a = ap.parse_args()
    res = CI.analyse()
    g, hs, rtl, cred, ledger, alias = res['graph'], res['has_source'], res['rtl'], res['cred_set'], res['ledger'], res['alias']
    base = N.closure(g, hs, rtl, set()) & cred
    callers = collections.defaultdict(set)
    for n in hs:
        for st, t in g[n]:
            if st == 'credited' and t not in hs:
                callers[t].add(n)
    size = N.sizes(ledger)
    doc = {r['id']: r['detail'] for r in read('strict_full_c_addresses.csv')} if False else {}
    with open(ROOT / 'docs/re/strict_full_c_addresses.csv', newline='') as f:
        rows = list(csv.reader(f))
    doc = {r[0]: r[1] for r in rows[1:] if len(r) > 1}
    ev = {r['id']: r['detail'] for r in read('credit_evidence_kind.csv')}
    alone = {x: len((N.closure(g, hs, rtl, {x}) & cred) - base - {x}) for x in callers}
    greedy, assumed, cur = [], set(), set(base)
    todo = set(callers)
    while todo:
        best = max(sorted(todo), key=lambda x: (len((N.closure(g, hs, rtl, assumed | {x}) & cred) - cur - assumed - {x}),
                                                 len(callers[x]), x))
        assumed.add(best)
        todo.discard(best)
        now = N.closure(g, hs, rtl, assumed) & cred
        greedy.append((best, len(now - cur - assumed), len(now - assumed)))   # others completed, complete credited trees with form
        cur = now
    order = {x: i for i, (x, _, _) in enumerate(greedy)}
    rank = sorted(callers, key=lambda x: (-alone[x], -len(callers[x]), x))
    L = ['# Converting the credited routines that block trees: ranked list and recipe', '',
         '**Generated** by `tools/integration/convert_list.py --write`; the recipe is `tools/integration/convert_recipe.md`. '
         'Do not edit by hand. Context: [CALLS.md](CALLS.md), [TREES.md](TREES.md), [NEXT_CALLEES.md](NEXT_CALLEES.md).', '',
         f'{len(rank)} credited routines have no shared-machine form (DOS16 handler or pr_vm body) and are called by one that has. '
         f'Today {len(base)} credited trees are complete (with the runtime bodies available). A tree needs every routine it reaches '
         'to have a form, so one conversion rarely completes a tree alone: look at the two number columns together.', '',
         '- **Trees alone**: other trees that become complete if only this routine were converted. Assumes its own calls are complete.',
         '- **Greedy**: the order that adds the most complete trees at each step, and the credited trees with a form complete after '
         'that step (counting the converted routines themselves).',
         '- **Callers**: routines that already have a form and call it directly.', '',
         '| Rank | Routine | Address | Size | Trees alone | Callers | Greedy step (trees after) | Model today | Evidence | Own calls |',
         '| ---: | --- | --- | ---: | ---: | ---: | ---: | --- | --- | --- |']
    for k, x in enumerate(rank, 1):
        sz = size.get(CI.canonical(x, alias)) or size.get(x)
        files, how = model_files(x, doc.get(x, ''))
        models = '<br>'.join(f'`{f}` ({interface(f)})' + ('' if how == 'name' else ' (named by its evidence document, not by the file name)') for f in files) or 'no file found by name or in the evidence document'
        e = ev.get(x, '')
        kind, seg, off = CI.parse_id(x)
        tests = sorted(p.name for d in ('tests/recovered', 'tests/overlay') for p in (ROOT / d).glob(f'*{off:04x}*') if p.suffix in ('.c', '.py'))[:3]
        evid = '; '.join(filter(None, [f'`{e}`' if e else '', ', '.join(f'`{t}`' for t in tests)])) or 'doc only'
        r = ledger.get(x)
        own = 'not in ledger'
        if r:
            n = sum(int(r[c] or 0) for c in ('far_runtime', 'far_overlay', 'far_resident', 'near', 'indirect'))
            own = 'none' if n == 0 else f"{n} (rtl {r['far_runtime']}, ovl {r['far_overlay']}, res {r['far_resident']}, near {r['near']}" + (f", ind {r['indirect']})" if int(r['indirect'] or 0) else ')')
        gs = order[x] + 1
        L.append(f"| {k} | `{x}` | {N.address(x, {})} | {sz[0] if sz else '?'} | {alone[x]} | {len(callers[x])} | {gs} ({greedy[order[x]][2]}) | {models} | {evid} | {own} |")
    after_conv = N.closure(g, hs, rtl, set(rank)) & cred
    cands = set()
    for n in hs:
        for st, tg in g[n]:
            if st == 'counted_not_credited':
                cands.add(tg)
    after_both = N.closure(g, hs, rtl, set(rank) | cands) & cred
    L += ['', f'**What all {len(rank)} conversions are worth alone:** the complete credited trees that already had a form go from '
          f'{len(base)} to {len(after_conv - set(rank))} (the converted routines themselves not counted). The rest of the 234 wait on '
          f'the {len(cands)} uncredited routines in [NEXT_CALLEES.md](NEXT_CALLEES.md). With both done (and the own calls of all of them '
          f'complete, an assumption) {len(after_both - set(rank))} of the 234 would be complete. Convert and decompile in step.', '']
    L += [RECIPE.read_text()]
    text = '\n'.join(L)
    if a.write:
        OUT.write_text(text)
        print(f'wrote {OUT.relative_to(ROOT)}: {len(rank)} routines')
    else:
        print(text)
    return 0


if __name__ == '__main__':
    sys.exit(main())
