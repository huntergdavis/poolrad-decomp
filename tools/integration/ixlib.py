"""Shared helpers of tools/integration/trees.py and graph.py: the runtime's own call graph, and what a tree reaches."""
import collections
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/integration'))
import calls_inventory as CI   # noqa: E402
import next_callees as N       # noqa: E402


def rtl_ident(c):
    return 'RES_%s_%s' % (c['target_seg'][2:].upper().zfill(4), c['target_off'][2:].upper().zfill(4))


def runtime():
    """(edges, leaks): edges = runtime body -> [runtime routine it calls]; leaks = body -> why its tree leaves the 50 bodies:
    a near call to a routine that has no body, a call through a DS cell (far_indirect), or a jump out of the body (the
    RunError exits at 0AF8:00E2, found by the pr_vm 'callee_off' assignment in src/vm/pr_borland_rtl.c)."""
    man = json.loads((ROOT / 'docs/re/vm_borland_rtl_manifest.json').read_text())
    ids = {f['id'] for f in man['functions']}
    edges = {f['id']: [] for f in man['functions']}
    leaks = collections.defaultdict(list)
    for f in man['functions']:
        for c in f['calls']:
            if 'target_seg' not in c:
                leaks[f['id']].append(f"call through a DS cell at {c['site']}")
                continue
            t = rtl_ident(c)
            edges[f['id']].append(t)
            if t not in ids:
                leaks[f['id']].append(f'call to {t}, which has no body')
    cur = None
    for line in (ROOT / 'src/vm/pr_borland_rtl.c').read_text().splitlines():
        m = re.match(r'pr_vm_status pr_vm_body_res_(\w+)_(\w+)\(', line)
        if m:
            cur = 'RES_%s_%s' % (m.group(1).upper(), m.group(2).upper())
        m = re.search(r'callee_off = (0x[0-9A-F]+)u;', line)
        if m and cur in ids:
            leaks[cur].append(f'jump out of the body to 0AF8:{m.group(1)[2:].zfill(4)}')
    return edges, dict(leaks)


def reach(graph, root, ok, rtl_edges):
    """Every routine the root's tree can call: credited routines through the static graph, runtime bodies through the
    runtime's own calls. The root itself only when it is part of a call cycle."""
    seen, todo = set(), [root]
    while todo:
        n = todo.pop()
        nxt = [tg for _, tg in graph[n]] if n in graph or n in ok else []
        nxt += rtl_edges.get(n, [])
        for tg in nxt:
            if tg not in seen:
                seen.add(tg)
                if tg in ok or tg in rtl_edges:
                    todo.append(tg)
    return seen
