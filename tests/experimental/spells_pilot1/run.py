"""Opt-in serial differential and controls for the ten typed C pilot rows."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import time

from compare import HERE, LOCKS, runner
from lockcheck import EXPECTED, check_matrix, check_mutation, worker_record
from mutations import ROWS as MUTATION_ROWS


def worker(path, name, script, *args):
    stem=path/name
    started=time.monotonic()
    with stem.with_suffix('.stdout').open('x') as stdout, stem.with_suffix('.stderr').open('x') as stderr:
        result=subprocess.run([sys.executable,'-B',str(HERE/script),*map(str,args)],stdout=stdout,stderr=stderr,
                              env=dict(os.environ,OPENBLAS_NUM_THREADS='1'),check=False)
    rc=result.returncode
    stem.with_suffix('.exit').write_text(f'{rc}\n')
    stem.with_suffix('.time').write_text(f'wall_seconds={time.monotonic()-started:.3f} exit={rc}\n')
    return rc


def authenticate(dos):
    media={'GAME.OVR':runner.OVR_SHA,'START.EXE':runner.EXE_SHA}
    for name,digest in media.items():
        try:
            with (dos/name).open('rb') as f:
                valid=hashlib.file_digest(f,'sha256').hexdigest()==digest
        except OSError as e:
            raise ValueError(f'{name}: registered local resource unavailable ({type(e).__name__})') from None
        if not valid:
            raise ValueError(f'{name}: registered SHA-256 does not match')
    return media


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--dos-dir',required=True,type=Path,help='local directory containing GAME.OVR and START.EXE')
    ap.add_argument('--output',required=True,type=Path,help='new receipt directory (use ignored resources/ or outside the checkout)')
    a=ap.parse_args()
    media=authenticate(a.dos_dir)
    a.output.mkdir(parents=True,exist_ok=False)
    positive=a.output/'matrix'; negative=a.output/'controls'; positive.mkdir(); negative.mkdir()
    for rid in sorted(EXPECTED):
        worker(positive,rid,'compare.py',rid,'--dos-dir',a.dos_dir,'--output',positive/(rid+'.jsonl'))
    result=check_matrix(positive)
    for row in result['rows']:
        if row['source']!=LOCKS['rows'][row['id']]['source']:
            raise ValueError('matrix result is not bound to the registered source')
    mutations={}
    for mutation,rid in MUTATION_ROWS.items():
        worker(negative,mutation,'compare.py',rid,'--dos-dir',a.dos_dir,'--output',negative/(mutation+'.jsonl'),
               '--mutation',mutation)
        record=worker_record(negative,mutation,1)
        if record['source']!=LOCKS['rows'][rid]['source']:
            raise ValueError('mutation result is not bound to the registered source')
        mutations[mutation]=dict(id=rid,checked=record['checked'],rejected=check_mutation(record,mutation))
    if worker(negative,'synthetic','regress.py')!=0 or (negative/'synthetic.stderr').stat().st_size:
        raise ValueError('fixture-free adapter regressions failed')
    lines=(negative/'synthetic.stdout').read_text().splitlines()
    if len(lines)!=5 or not all(line.startswith('PASS ') for line in lines):
        raise ValueError('fixture-free regression receipt incomplete')
    result.update(base=LOCKS['base'],resources_sha256=media,negative_controls=mutations,synthetic_checks=len(lines))
    (a.output/'summary.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps({key:result[key] for key in ('totals','projection','negative_controls','synthetic_checks')}))


if __name__=='__main__':
    try:
        main()
    except (ValueError,OSError) as e:
        print(f'pilot1: {e}',file=sys.stderr)
        sys.exit(1)
