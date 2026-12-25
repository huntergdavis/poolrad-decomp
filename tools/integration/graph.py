#!/usr/bin/env python3
"""Write the call graph of poolrad-decomp as data: docs/integration/graph.json (VP request 2026-12-24; for a picture).

Nodes: the 771 routines, the Turbo Pascal runtime bodies (infrastructure, not verified, no credit, outside the 771), and
the library targets the credited C calls that have no body at all. Edges: calls, read from the credited routines' own
shared-machine C (DOS16 handler or pr_vm body; tools/integration/calls_inventory.py) and from the runtime bodies' manifest.
Routines with no shared-machine C have no outgoing edges here: their calls are not known to the tools.

Node attributes
  kind              routine | runtime | library_unregistered
  credited          in the 545 with strict credit
  form              shared-machine C the dispatcher can run: DOS16, VM, BOTH or none (runtime bodies: VM)
  tree_complete     every routine the tree reaches has such C (trees.py's strict rule); null for routines with no C
  tree_run          the tree ran end to end through the dispatcher (docs/integration/trees_results.json), else null/false
  uncredited_c      an uncredited DOS16 or pr_vm body exists (a candidate to credit; not in the dispatcher's table)
Also group (rank of its connected group, 1 = the largest; null when it stands alone) and group_size, for
routines with shared-machine C.
Edge attributes: kind (credited | counted_not_credited | library | runtime), dispatchable (the callee has runnable C in
the dispatcher's table), in_tree_run (both ends ran in some returned scenario of a root that ran).

Summary: the largest connected group of routines that can already call each other, that is the largest weakly connected
component of the dispatchable edges (with the runtime, and among credited routines only), the number and sizes of groups,
and the largest complete tree.
Usage: graph.py [--write]"""
import argparse
import collections
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/integration'))
import calls_inventory as CI   # noqa: E402
import next_callees as N       # noqa: E402
import ixlib                   # noqa: E402

OUT = ROOT / 'docs/integration/graph.json'
TREES = ROOT / 'docs/integration/trees_results.json'


class UnionFind:
    def __init__(self, items):
        self.p = {i: i for i in items}

    def find(self, x):
        while self.p[x] != x:
            self.p[x] = self.p[self.p[x]]
            x = self.p[x]
        return x

    def union(self, a, b):
        self.p[self.find(a)] = self.find(b)


def components(nodes, edges):
    uf = UnionFind(nodes)
    for a, b in edges:
        uf.union(a, b)
    groups = collections.defaultdict(list)
    for n in nodes:
        groups[uf.find(n)].append(n)
    return sorted(groups.values(), key=len, reverse=True)


def build():
    res = CI.analyse()
    graph, has_source, rtl, cred = res['graph'], res['has_source'], res['rtl'], res['cred_set']
    names771, alias, entries = res['names771'], res['alias'], res['entries']
    cred_by_canon = {CI.canonical(i, alias): i for i in res['credited']}
    key = {n: cred_by_canon.get(n, n) for n in names771}          # one node per routine of the 771
    assert len(set(key.values())) == 771, len(set(key.values()))
    rtl_edges, leaks = ixlib.runtime()
    ok = N.closure(graph, has_source, rtl, set())
    trees = json.loads(TREES.read_text()) if TREES.exists() else None
    ran = {r['id']: r['ran'] for r in trees['roots']} if trees else {}
    ran_calls = {r['id']: set(r['executed_callees']) for r in trees['roots'] if r['ran']} if trees else {}
    all_ran = set(ran_calls)
    for s in ran_calls.values():
        all_ran |= s
    complete_strict = {n for n in ok if n in cred and not (ixlib.reach(graph, n, ok, rtl_edges) & set(leaks))}
    uncredited_c = set()
    for x in key.values():
        if x in cred or x.startswith('RES_IMAGE'):
            continue
        k, s, o = x.split('_')
        for sym in (f'pr_vm_body_{k.lower()}_{s.lower()}_{o.lower()}', f'pr_{k.lower()}_{s.lower()}_{o.lower()}'):
            if sym in res['defs']:
                uncredited_c.add(x)

    nodes = {}

    def form(n):
        e = entries.get(n)
        if not e:
            return 'none'
        return 'BOTH' if e['dos16'] and e['vm'] else ('DOS16' if e['dos16'] else 'VM' if e['vm'] else 'none')
    for n in sorted(set(key.values())):
        runnable = n in has_source
        nodes[n] = {'kind': 'routine', 'credited': n in cred, 'form': form(n) if runnable else 'none',
                    'tree_complete': (n in complete_strict) if runnable else None,
                    'tree_run': (bool(ran.get(n)) if n in complete_strict else None) if runnable else None,
                    'uncredited_c': n in uncredited_c}
    for r in rtl_edges:
        nodes[r] = {'kind': 'runtime', 'credited': False, 'form': 'VM', 'infrastructure_unverified': True,
                    'tree_complete': r not in leaks, 'tree_run': None, 'uncredited_c': False,
                    **({'leaks': leaks[r]} if r in leaks else {})}
    edges = []
    for n in sorted(has_source):
        for st, tg in sorted(graph[n]):
            if tg not in nodes:
                nodes[tg] = {'kind': 'library_unregistered', 'credited': False, 'form': 'none', 'tree_complete': None,
                             'tree_run': None, 'uncredited_c': False}
            edges.append({'from': n, 'to': tg, 'kind': st})
    for r, ts in sorted(rtl_edges.items()):
        for tg in sorted(set(ts)):
            if tg not in nodes:
                nodes[tg] = {'kind': 'library_unregistered', 'credited': False, 'form': 'none', 'tree_complete': None,
                             'tree_run': None, 'uncredited_c': False}
            edges.append({'from': r, 'to': tg, 'kind': 'runtime'})
    runnable = {n for n, v in nodes.items() if v['form'] != 'none'}
    for e in edges:
        e['dispatchable'] = e['from'] in runnable and e['to'] in runnable
        e['in_tree_run'] = e['from'] in all_ran and e['to'] in all_ran and bool(trees)
    disp = [(e['from'], e['to']) for e in edges if e['dispatchable']]
    comp_all = components(sorted(runnable), disp)
    cred_nodes = sorted(n for n in runnable if nodes[n]['kind'] == 'routine')
    comp_cred = components(cred_nodes, [(a, b) for a, b in disp if a in set(cred_nodes) and b in set(cred_nodes)])
    ran_nodes = sorted(n for n in all_ran if n in nodes)
    comp_ran = components(ran_nodes, [(e['from'], e['to']) for e in edges if e['in_tree_run']]) if trees else []
    for rank, g in enumerate(comp_all, 1):
        for n in g:
            nodes[n]['group'] = rank if len(g) > 1 else None   # 1 = the largest group
            nodes[n]['group_size'] = len(g)
    biggest_tree = max((len(ixlib.reach(graph, n, ok, rtl_edges)) for n in complete_strict), default=0)

    def sizes(c):
        return [len(g) for g in c if len(g) > 1][:10]
    summary = {
        'routines_771': len(key), 'runtime_nodes': len(rtl_edges),
        'library_unregistered_nodes': sum(1 for v in nodes.values() if v['kind'] == 'library_unregistered'),
        'edges': len(edges), 'edges_dispatchable': len(disp),
        'credited': len(cred), 'with_shared_machine_form': sum(1 for n in cred_nodes), 'tree_complete_credited': len(complete_strict),
        'tree_run_credited': sum(1 for n in complete_strict if ran.get(n)) if trees else None,
        'largest_connected_group_with_runtime': len(comp_all[0]),
        'largest_connected_group_credited_only': len(comp_cred[0]),
        'largest_group_that_ran_together': len(comp_ran[0]) if comp_ran else None,
        'group_sizes_with_runtime_top10': sizes(comp_all), 'group_sizes_credited_only_top10': sizes(comp_cred),
        'groups_with_runtime_over_1': sum(1 for g in comp_all if len(g) > 1),
        'groups_credited_only_over_1': sum(1 for g in comp_cred if len(g) > 1),
        'isolated_with_shared_machine_form': sum(1 for g in comp_all if len(g) == 1),
        'largest_complete_tree_nodes_below_root': biggest_tree,
        'definition': 'Group = weakly connected component of dispatchable edges (caller and callee both have shared-machine C '
                      'in the dispatcher table). Edges exist only for routines whose C is known. A group is linked by calls, not closed: most '
                      'of its routines also call routines with no C, so a run stops there. largest_group_that_ran_together is the '
                      'largest group of routines that actually ran together in docs/integration/trees_results.json.',
    }
    return {'summary': summary, 'nodes': nodes, 'edges': edges}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    a = ap.parse_args()
    out = build()
    text = json.dumps(out, indent=1, sort_keys=False) + '\n'
    if a.write:
        OUT.write_text(text)
        print(f'wrote {OUT.relative_to(ROOT)}')
    print(json.dumps(out['summary'], indent=1))
    return 0


if __name__ == '__main__':
    sys.exit(main())
