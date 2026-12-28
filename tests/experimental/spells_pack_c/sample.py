#!/usr/bin/env python3
"""Recompute C from the exact base, without reading owned game media."""
import ast
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
BASE = 'f6d1f6bd48a6bed6c94432af906f9d0f56bac4b0'
TREE = 'c6e1f13ba944764cacbef86df2b11e305690f89d'
IDS = '09371274023a58cd33c6225be77acc84ab8911bcf7961125a1e15ae6c913ddbe'
ROSTER = '682bf35fe3e09c1af5e8b846cafc92647397acbdb13f89f97201ada38230f416'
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
    rows = []
    prior = []
    for pool in pools:
        pool.sort(key=lambda r: r['rank'])
        prior.extend(r['id'] for r in pool[:30])
        rows.extend(pool[30:45])
    require(len(set(prior)) == 60 and len({r['id'] for r in rows}) == 30 and
            not set(prior) & {r['id'] for r in rows}, 'selection is not disjoint')
    for r in rows:
        r['sha256'] = digest(show(r['path']))
    keys = ('rank', 'id', 'batch', 'path', 'symbol', 'cases', 'sha256', 'fixture_sha256')
    header = 'rank_sha256\tid\tcohort\tsource\tsymbol\tcases\tsource_sha256\tfixture_sha256\n'
    tsv = (header + ''.join('\t'.join(str(r[k]) for k in keys) + '\n' for r in rows)).encode()
    names = ''.join(r['id'] + '\n' for r in rows).encode()
    require(digest(names) == IDS and digest(tsv) == ROSTER, 'frozen roster or ID hash mismatch')
    require(sum(r['cases'] for r in rows) == 1040, 'frozen case count mismatch')
    return dict(base=BASE, tree=TREE, ids_sha256=IDS, selection_sha256=ROSTER, rows=rows)


def main():
    lock = selected()
    if sys.argv[1:] == ['--print-lock']:
        print(json.dumps(lock, indent=2))
    else:
        require(not sys.argv[1:], 'unknown arguments')
        require(json.loads((HERE / 'sample_lock.json').read_bytes()) == lock, 'sample lock altered')
        stops = sum(r['stops'] for r in lock['rows'])
        print(f'frozen C: 30 rows, 1040 cases ({1040 - stops} returning, {stops} stopped)')


if __name__ == '__main__':
    main()
