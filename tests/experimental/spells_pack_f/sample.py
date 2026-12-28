"""Check the exact Pack F roster and its inherited readable/fixture blobs."""
from hashlib import sha256
import json
from pathlib import Path
import subprocess

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
BASE = '41551dc18200f11196dce3317b6963033b1edbaf'
TREE = 'ac38f319f3f2b5718fd9b2738ce6b1992d97f902'
SELECTION = 'a8df1f896e856c2e1d84b28e6207f043a573af9d67aecd88694add4e60ffd252'
LOCK = 'c664ecd91e46adeeefed0da0a4572d83908d289f8afb237505fee83eeb702a8e'

def require(ok, message):
    if not ok:
        raise RuntimeError(message)

def digest(payload):
    return sha256(payload).hexdigest()

def git(*args):
    return subprocess.check_output(('git','--no-optional-locks',*args),cwd=ROOT)

def show(path):
    return git('show',BASE+':'+path)

def selected():
    from f_bridge import ROWS, ROUTINES, row_key
    from projection import FIELDS, FRAMES
    data=(HERE/'sample_lock.json').read_bytes()
    require(digest(data)==LOCK,'F manifest drift')
    lock=json.loads(data)
    require((lock['base'],lock['tree'],lock['selection_sha256'])==(BASE,TREE,SELECTION) and
            git('rev-parse',BASE+'^{tree}').decode().strip()==TREE, 'F base drift')
    rows=lock['rows']
    require(tuple(r['id'] for r in rows)==tuple(row[1] for row in ROWS) and
            tuple(row_key(r['id']) for r in rows)==ROUTINES and
            set(ROUTINES)==set(FIELDS)==set(FRAMES),'F row/projected order drift')
    require(len(rows)==28 and sum(r['cases'] for r in rows)==1312 and
            sum(r['stops'] for r in rows)==274, 'F roster dimensions')
    forbidden={'OVL_0038_1490','OVL_0038_28BF','OVL_0086_2E02','OVL_0086_2EE5'}
    require(not forbidden.intersection(r['id'] for r in rows), 'Pilot1 overlap in F')
    holds={r['id']:(r['cases'],r['stops']) for r in rows if r['id'] in ('OVL_0038_1935','OVL_0086_3092')}
    require(set(holds)=={'OVL_0038_1935','OVL_0086_3092'} and
            sum(v[0] for v in holds.values())==19 and sum(v[1] for v in holds.values())==6,'F name/move holds drift')
    loaded=[]
    for row in rows:
        for path, key in ((row['fixture'],'fixture_sha256'),(row['path'],'sha256')):
            pinned=show(path)
            require(digest(pinned)==row[key] and (ROOT/path).read_bytes()==pinned, 'unbound F input '+row['id'])
        body=json.loads(show(row['fixture']))
        require((body['id'],body['source'],body['symbol'],len(body['cases']),
                 sum(c['stop'] is not None for c in body['cases']))==
                (row['id'],row['path'],row['symbol'],row['cases'],row['stops']), 'unbound F metadata')
        loaded.append(body)
    return lock,loaded

if __name__=='__main__':
    selected()
    print('Pack F fixed sample: 28 rows / 1,312 stored cases / 1,038 returns / 274 prescribed stops')
