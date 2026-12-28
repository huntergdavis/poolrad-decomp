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
MOVE220_BASE = '6d010b90bfe79495234d12d381bd5f9857e2005f'
MOVE220 = '22e3980d372a514b4f34561e25a4ed35e7b2eab0'
MOVE220_TREE = '32711f2f98364c48c4503311f31ca34f284dbb16'
MOVE220_LOCK = '61b572288a077a722cebf4d066a668847d6c120e80201ceaf0ac30d1e343ca04'
LOCK_PATH = 'tests/experimental/spells_pack_f/sample_lock.json'


def locator_phase():
    file = ROOT/LOCK_PATH
    require(not file.is_symlink() and file.is_file() and not file.stat().st_mode & 0o111,
            'F manifest working mode drift')
    data = file.read_bytes()
    sha = digest(data)
    require(sha in (LOCK, MOVE220_LOCK), 'F manifest drift')
    moved = sha == MOVE220_LOCK
    pin, tree = (MOVE220, MOVE220_TREE) if moved else (BASE, TREE)
    require(git('rev-parse',pin+'^{tree}').decode().strip()==tree, 'F locator tree drift')
    lock_pin = MOVE220 if moved else MOVE220_BASE
    oid = b'e078c6223ce7ce5c0c9130fa3f4e74097e1d90e1' if moved else b'a95af84ca0fca53ed495303c325d47a20a9878fe'
    tail = b'\t' + LOCK_PATH.encode() + b'\0'
    tree_entry = b'100644 blob ' + oid + tail
    require(git('show',lock_pin+':'+LOCK_PATH)==data and
            git('hash-object','--no-filters','--',LOCK_PATH).strip()==oid and
            git('ls-tree','-z',lock_pin,'--',LOCK_PATH)==tree_entry and
            git('ls-tree','-z','HEAD','--',LOCK_PATH)==tree_entry and
            git('ls-files','--stage','-z','--',LOCK_PATH)==b'100644 '+oid+b' 0'+tail,
            'F manifest working, tracked or snapshot object/mode drift')
    return moved, pin, json.loads(data)


def move220_rows():
    prior = git('show',MOVE220_BASE+':'+LOCK_PATH)
    moved = git('show',MOVE220+':'+LOCK_PATH)
    require(digest(prior)==LOCK and digest(moved)==MOVE220_LOCK, 'F historical lock drift')
    return zip(json.loads(prior)['rows'], json.loads(moved)['rows'], strict=True)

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
    moved, pin, lock = locator_phase()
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
            pinned=git('show',pin+':'+path)
            require(digest(pinned)==row[key] and (ROOT/path).read_bytes()==pinned, 'unbound F input '+row['id'])
        body=json.loads(git('show',pin+':'+row['fixture']))
        require((body['id'],body['source'],body['symbol'],len(body['cases']),
                 sum(c['stop'] is not None for c in body['cases']))==
                (row['id'],row['path'],row['symbol'],row['cases'],row['stops']), 'unbound F metadata')
        loaded.append(body)
    return lock,loaded

if __name__=='__main__':
    selected()
    print('Pack F fixed sample: 28 rows / 1,312 stored cases / 1,038 returns / 274 prescribed stops')
