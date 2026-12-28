#!/usr/bin/env python3
"""Recompute E (based on Pack C sampling) from the exact base, without reading owned game media."""
import ast
from hashlib import sha256
import json
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
BASE = '807b61924f57548bd51a6f584990b00e871ae165'
TREE = '1fa8b79a400bcdc2ac346296fdc184b3f8db329e'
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


def partition():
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
    # Freeze ordering before loading source text. A and B alternate,
    # C takes the next 15 in each pool, D exhausts B1 and takes 23 B2.
    for pool in pools:
        pool.sort(key=lambda r: r['rank'])
    groups = dict(A=pools[0][:30:2]+pools[1][:30:2],
                  B=pools[0][1:30:2]+pools[1][1:30:2],
                  C=pools[0][30:45]+pools[1][30:45],
                  D=pools[0][45:]+pools[1][45:68],
                  E=pools[1][68:])
    prior = [r for k in 'ABCD' for r in groups[k]]
    require(len(prior)==len({r['id'] for r in prior})==120, 'prior row collision')
    require([sum(r['batch']==batch for r in prior) for batch in ('B1','B2')]==[52,68], 'wrong prior cohorts')
    all_ids = [r['id'] for r in prior+groups['E']]
    require(len(all_ids)==len(set(all_ids))==141 and not excluded.intersection(all_ids), 'selection overlap')
    for pool in pools:
        for r in pool:
            r['sha256'] = digest(show(r['path']))
    return groups

def encode(rows):
    keys = ('rank', 'id', 'batch', 'path', 'symbol', 'cases', 'sha256', 'fixture_sha256')
    header = 'rank_sha256\tid\tcohort\tsource\tsymbol\tcases\tsource_sha256\tfixture_sha256\n'
    tsv = (header + ''.join('\t'.join(str(r[k]) for k in keys) + '\n' for r in rows)).encode()
    names = ''.join(r['id'] + '\n' for r in rows).encode()
    return names, tsv


ROSTERS = (
    '40fc07429633dfb8ec5d445ba21c1d7dcf99c1855bdb1504ade07c94277d4881',
    'fa53d607664a884421b3f075585bd3eec521d67f8c149d51c588a809b7dd6eae',
    '682bf35fe3e09c1af5e8b846cafc92647397acbdb13f89f97201ada38230f416',
    '04215654224dec1907c66da2d790511a9de6f6b76330dcaf9bd36ac30034075b',
    '2b760c4ce2639633eff4227a2a762dc96cfbcd40f6ce8e55b914d3de1aa31ad5',
)


def selected():
    groups = partition()
    for key, seal in zip('ABCDE', ROSTERS, strict=True):
        require(digest(encode(groups[key])[1]) == seal, 'roster mismatch: ' + key)
    rows = groups['E']
    ids, tsv = encode(rows)
    require(digest(ids) == '1405f67701474d504147bad8bb897f8234f30691ca5187bc167367f3c2b7df17',
            'changed Pack E ID list')
    require(sum(r['cases'] for r in rows) == 628 and sum(r['stops'] for r in rows) == 74,
            'changed case counts')
    return dict(base=BASE, tree=TREE, ids_sha256=digest(ids), selection_sha256=digest(tsv), rows=rows)


if __name__ == '__main__':
    lock = selected()
    if sys.argv[1:] == ['--print-lock']:
        print(json.dumps(lock, indent=2))
    else:
        require(not sys.argv[1:] and lock == json.loads((HERE / 'sample_lock.json').read_bytes()),
                'lock or arguments changed')
        print('Pack E: 40 pilots + 120 prior exclusions; B2 69..89, 628 cases (554 returns, 74 stops)')
