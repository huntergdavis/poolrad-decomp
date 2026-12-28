#!/usr/bin/env python3
"""Recompute D from the exact base, without reading owned game media."""
import ast
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
BASE = '20071aa3c1c3b19367381d4b052810ce00d2886f'
TREE = '9b3bf89415ff473336f78a0a26cc61281554d34f'
IDS = 'b2d67b98c82dcefefa2d00adafdeaa873f14e9d128a3dba2cf4d5da497fcffae'
ROSTER = '04215654224dec1907c66da2d790511a9de6f6b76330dcaf9bd36ac30034075b'
FIXTURES = 'tests/recovered/dos16_cases/'
RUNNER = 'tests/recovered/check_dos16_handlers.py'


def require(ok, message):
    if not ok:
        raise RuntimeError(message)


def digest(data):
    return sha256(data).hexdigest()


def git(*args):
    return subprocess.check_output(['git', '--no-optional-locks', '-C', str(ROOT), *args])


def show(path):
    return git('show', f'{BASE}:{path}')


def rank(ident):
    return digest(('poolrad-spells-next60-v1:' + ident).encode('ascii'))


def selected():
    require(git('rev-parse', BASE + '^{tree}').decode().strip() == TREE, 'wrong immutable tree')
    cohorts = [set(json.loads(show(f'docs/re/move_proofs/spells-batch{i}-production.json'))['source_moves'].values())
               for i in (1, 2)]
    require(not (cohorts[0] & cohorts[1]), 'overlapping cohorts')
    pilots = (json.loads(show('tests/experimental/spells_pilot1/locks.json'))['rows'],
              json.loads(show('tests/experimental/spells_pilot2/sample_lock.json'))['rows'])
    excluded = set(pilots[0]) | {row['id'] for row in pilots[1]}
    require(len(excluded) == 40, 'pilot exclusion count')
    source = ast.parse(show(RUNNER))
    registry, = [ast.literal_eval(n.value) for n in source.body if isinstance(n, ast.Assign)
                 and any(isinstance(t, ast.Name) and t.id == 'CHECKER_ROWS' for t in n.targets)]
    paths = set(git('ls-tree', '-r', '--name-only', BASE, FIXTURES).decode().splitlines())
    ids = sorted(i for i in set(registry) - excluded if FIXTURES + i + '.json' in paths)
    pools = [[], []]
    # Get exact blobs from Git; do not infer source/fixture ownership from a dirty checkout.
    queries = ''.join(f'{BASE}:{FIXTURES}{ident}.json\n' for ident in ids).encode()
    data = subprocess.run(['git', '-C', str(ROOT), 'cat-file', '--batch'], input=queries,
                          capture_output=True, check=True).stdout
    p = 0
    for ident in ids:
        n = data.index(b'\n', p)
        _, kind, size = data[p:n].split()
        require(kind == b'blob', 'invalid fixture binding')
        end = n + 1 + int(size)
        blob = data[n + 1:end]
        require(data[end:end + 1] == b'\n', 'truncated fixture blob')
        p = end + 1
        j = json.loads(blob)
        require(j['id'] == ident, 'fixture ID mismatch')
        for k, cohort in enumerate(cohorts, 1):
            if j['source'] in cohort:
                pools[k - 1].append(dict(id=ident, batch=f'B{k}', rank=rank(ident), path=j['source'],
                                         symbol=j['symbol'], fixture=FIXTURES + ident + '.json',
                                         fixture_sha256=digest(blob), cases=len(j['cases']),
                                         stops=sum(c['stop'] is not None for c in j['cases'])))
    require(p == len(data) and list(map(len, pools)) == [52, 89], 'pool population changed')
    for pool in pools:
        pool.sort(key=lambda r: r['rank'])
    def name_hash(entries):
        return digest(''.join(r['id'] + '\n' for r in entries).encode())
    first = [r for pool in pools for r in pool[:30:2]]
    second = [r for pool in pools for r in pool[1:30:2]]
    third = [r for pool in pools for r in pool[30:45]]
    prior_hashes = dict(A=name_hash(first), B=name_hash(second), C=name_hash(third))
    require(prior_hashes == dict(
        A='c302d2b7a7b30e107c32d93fee5ac4b3a0a3bc9cb75e275093f641bd48f54d66',
        B='13812c0cf495779ce41e839c85bef2ecdcbb2dd78791dbf020e0afdd4fe846e6',
        C='09371274023a58cd33c6225be77acc84ab8911bcf7961125a1e15ae6c913ddbe'), 'A/B/C exclusion order changed')
    excluded_ids = {r['id'] for r in first+second+third}
    remaining = [[r for r in pool if r['id'] not in excluded_ids] for pool in pools]
    require(len(excluded_ids) == 90 and list(map(len, remaining)) == [7, 44], 'remaining pool sizes changed')
    rows = (remaining[0] + remaining[1])[:30]
    require(len({r['id'] for r in rows}) == 30 and not excluded_ids & {r['id'] for r in rows} and
            not excluded & {r['id'] for r in rows}, 'selection is not disjoint')
    require(len({r['path'] for r in rows}) == 30, 'non-unique retained source bindings')
    for r in rows:
        r['sha256'] = digest(show(r['path']))
    keys = ('rank', 'id', 'batch', 'path', 'symbol', 'cases', 'sha256', 'fixture_sha256')
    header = 'rank_sha256\tid\tcohort\tsource\tsymbol\tcases\tsource_sha256\tfixture_sha256\n'
    tsv = (header + ''.join('\t'.join(str(r[k]) for k in keys) + '\n' for r in rows)).encode()
    names = ''.join(r['id'] + '\n' for r in rows).encode()
    if IDS is not None:
        require(digest(names) == IDS and digest(tsv) == ROSTER, 'frozen roster or ID hash mismatch')
    return dict(base=BASE, tree=TREE, ids_sha256=digest(names), selection_sha256=digest(tsv),
                prior_ids_sha256=prior_hashes, eligible_before_A_B_C=[52,89], remaining_before_D=[7,44],
                rows=rows)



def main():
    lock = selected()
    if sys.argv[1:] == ['--print-lock']:
        print(json.dumps(lock, indent=2))
    else:
        require(not sys.argv[1:], 'unknown arguments')
        require(json.loads((HERE / 'sample_lock.json').read_bytes()) == lock, 'sample lock altered')
        stops = sum(r['stops'] for r in lock['rows'])
        total = sum(r['cases'] for r in lock['rows'])
        print(f'frozen D: 30 rows, {total} cases ({total - stops} returning, {stops} stopped)')


if __name__ == '__main__':
    main()
