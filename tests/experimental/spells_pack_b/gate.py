#!/usr/bin/env python3
"""Check fresh evidence against pinned static decode and sealed dynamic witness."""
import argparse
import hashlib
import importlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys

from replay import call_contract, decoded_frame, digest, git

LOCK_SHA='cad280dd5d6264e5f3f09ac85b49f72fc685afdc921bf6b17ff55f6bf8ac8279'
IDS_SHA='13812c0cf495779ce41e839c85bef2ecdcbb2dd78791dbf020e0afdd4fe846e6'
BASE='c3b1be2533e32a5d320296dd36b0bd3317fdfba9'
TREE='c32ce15a144c5ce68c3dd07c9a366508b65647f8'


def need(ok,error):
    if not ok:
        raise ValueError(error)


def read_json(blob):
    def unique(items):
        v={}
        for k,item in items:
            need(k not in v,'duplicate JSON key')
            v[k]=item
        return v
    return json.loads(blob,object_pairs_hook=unique)


def addr_set(xs):
    need(type(xs) is list and all(type(n) is int and 0<=n<=65535 for n in xs)
         and xs==sorted(set(xs)),'invalid address set encoding')
    return set(xs)


def row_file(folder):
    need((folder/'exit').read_bytes()==b'0\n','worker failure')
    need(not (folder/'stderr').read_bytes(),'worker had stderr')
    raw=(folder/'summary.json').read_bytes()
    need(raw== (folder/'stdout').read_bytes() and raw.count(b'\n')==1,'worker stdout/result differs')
    timer=re.fullmatch(r'wall_seconds=(\d+\.\d+) peak_rss_kib=(\d+) exit=0\n',(folder/'time').read_text())
    need(timer is not None and float(timer[1])>0 and 0<int(timer[2])<=1900*1024,'worker timing or memory guard invalid')
    return read_json(raw),float(timer[1]),int(timer[2])


def bind_inputs(work,attempt):
    raw=(attempt/'inputs.before').read_bytes()
    need(raw==(attempt/'inputs.after').read_bytes(),'input seal mutated')
    names=set()
    files={'matrix.sh','replay-lock.json','author/entries.txt'} | {
        str(p.relative_to(work)) for n in ('reference','candidate') for p in (work/n).rglob('*') if p.is_file()}
    for line in raw.decode().splitlines():
        m=re.fullmatch(r'([0-9a-f]{64})  (.+)',line)
        need(m and m[2] in files and m[2] not in names,'unexpected input seal path')
        p=work/m[2]
        need(not p.is_symlink() and digest(p.read_bytes())==m[1],'stale input path ' + m[2])
        names.add(m[2])
    need(names==files,'incomplete input seal')
    return digest(raw)


def frame_evidence(runner,fixture,shape,witness,calls,decoded,never):
    needed=sorted(decoded-never)
    need(witness['decoded']==sorted(decoded) and witness['never']==sorted(never)
         and witness['frame_size']==shape,'witness static decode mismatch')
    need(len(witness['cases'])==len(fixture['cases']),'incomplete original witness')
    groups=[set(),set()]
    seen=set()
    count=0
    words=0
    for index,(q,case) in enumerate(zip(witness['cases'],fixture['cases'],strict=True)):
        stop=case['stop']
        need(type(q['index']) is int and q['index']==index and q['stop']==stop,'original witness case or stop lineage')
        starts=addr_set(q['starts'])
        need(starts and starts<=decoded-never,'invalid case start witness')
        groups[int(stop is not None)].update(starts)
        _,_,entry_sp=runner.LAYOUTS[case['layout']]
        floor=(entry_sp-2-shape)&65535
        if stop is not None:
            need(len(q['helpers'])==stop,'stopped original helper count/ordinal differs')
        for h in q['helpers']:
            target=(h['seg'],h['off'])
            need(target in calls and calls[target]==h['pop'] and type(h['sp']) is int and 0<=h['sp']<=65535,
                 'ungranted original helper witness')
            extent=(floor-h['sp']-4)&65535
            need(h['pop']<=extent<=512 and not extent%2 and type(h['words']) is int and h['words']==extent//2,
                 'independent pending extent differs')
            need(re.fullmatch('[0-9a-f]{64}',h['word_sha256']),'missing pending-word digest')
            count+=1
            words+=extent//2
            seen.add(target)
    need(sorted(groups[0])==needed and seen==set(calls),'required returning starts or helper targets missing')
    return dict(decoded=sorted(decoded),never=sorted(never),returning=needed,stopping=sorted(groups[1]),
                targets=[list(x) for x in sorted(seen)],helper_boundaries=count,pending_words=words,
                projection_boundaries=count+len(fixture['cases']))


def check_summary(report,identity,pin,expected,witness_sha):
    need(all(report.get(k)==v for k,v in identity.items()),'stale worker identity')
    need(report.get('witness_sha256')==witness_sha and report.get('issues')==[],'absent witness or worker issues')
    n,stops=pin['cases'],pin['stops']
    math=dict(cases=n,stops=stops,masks=0,refusals=0,typed_retained=n,typed_original=n,retained_original=n,
              typed_returns=n-stops,original_returns=n-stops,retained_returns=n-stops,
              typed_stops=stops,original_stops=stops,retained_stops=stops)
    need(all(type(report.get(k)) is int and report[k]==v for k,v in math.items()),'worker count, stop or mask failure')
    for k, v in expected.items():
        got=report.get(k)
        need(type(got) is type(v) and got==v,'independent witness mismatch: '+k)
        if k in ('decoded','never','returning','stopping'):
            addr_set(got)


def witness_manifest(attempt,ids):
    return ''.join(digest((attempt/ident/'original-witness.json').read_bytes())+'  '+ident+'\n'
                   for ident in ids).encode()


def verify_authority(attempt, ids, authority):
    made = witness_manifest(attempt, ids)
    need(made == (attempt/'original-witnesses.SHA256').read_bytes() and digest(made) == authority,
         'original witness authority changed')


def verification(work,attempt,authority):
    need((attempt/'matrix.exit').read_bytes()==b'0\n','matrix failed or not terminal')
    raw=(work/'replay-lock.json').read_bytes()
    need(digest(raw)==LOCK_SHA,'wrong replay lock')
    lock=read_json(raw)
    need((lock['base'],lock['tree'])==(BASE,TREE) and git(work/'repo','rev-parse',BASE+'^{tree}').decode().strip()==TREE,
         'wrong comparison base')
    ids=[x['id'] for x in lock['rows']]
    need(len(ids)==len(set(ids))==30 and digest(('\n'.join(ids)+'\n').encode())==IDS_SHA,'wrong ranked sample')
    need({e.name for e in attempt.iterdir() if e.is_dir()}==set(ids),'missing or extra worker')
    verify_authority(attempt,ids,authority)
    seal=bind_inputs(work,attempt)
    nonce=(attempt/'nonce').read_text().strip()
    need(re.fullmatch('[0-9a-f]{32}',nonce),'bad attempt nonce')
    binary=digest((attempt/'typed.so').read_bytes())
    guards=(attempt/'matrix.log').read_text().splitlines()
    need(len(guards)==32,'incomplete serial guard log')
    all_peaks=[]
    for label,line in zip(['start',*ids,'done'],guards,strict=True):
        date,actual,cap,swap,load,peak=line.split()
        need(date.endswith('Z') and actual==label and cap=='cap=1992294400' and swap=='swap=0'
             and load.startswith('load=') and float(load[5:])<14 and peak.startswith('peak='),'host guard changed')
        all_peaks.append(int(peak[5:]))
    need(0<max(all_peaks)<=1992294400 and all_peaks==sorted(all_peaks),'invalid peak trace')
    sys.path.insert(0,str(work/'reference/tests/recovered'))
    runner=importlib.import_module('check_dos16_handlers')
    listed=runner.dos16_unreachable.load_list(runner.CHECKER_ROWS)
    rows=[]
    seconds=[]
    peaks=[]
    for pin in lock['rows']:
        ident=pin['id']
        d=attempt/ident
        original=(d/'original-witness.json').read_bytes()
        wp=read_json(original)
        expected_identity=dict(id=ident,attempt=attempt.name,nonce=nonce,input_seal=seal,
                               lock_sha256=LOCK_SHA,base=BASE,fixture=pin['fixture_sha256'],binary=binary)
        need(all(wp.get(k)==v for k,v in expected_identity.items()),'original witness identity differs')
        f_raw=git(work/'repo','show',BASE+':'+pin['fixture'])
        need(digest(f_raw)==pin['fixture_sha256'],'fixture changed during decode cross-check')
        f=read_json(f_raw)
        image,_=runner.original(f)
        decoded=set(runner.instruction_starts(f,image))
        never=set(runner.never_run(f,listed.get(ident)))
        reference=frame_evidence(runner,f,decoded_frame(runner,f,image),wp,call_contract(f),decoded,never)
        row,sec,rss=row_file(d)
        check_summary(row,expected_identity,pin,reference,digest(original))
        rows.append(row);seconds.append(sec);peaks.append(rss)
    from datetime import datetime
    start,end=[datetime.fromisoformat((attempt/(k+'.utc')).read_text().strip().replace('Z','+00:00')) for k in ('start','end')]
    elapsed=(end-start).total_seconds()
    need(elapsed>0,'bad matrix duration')
    totals={k:sum(r[k] for r in rows) for k in ('cases','stops','typed_retained','typed_original',
            'retained_original','helper_boundaries','pending_words','projection_boundaries','masks','refusals')}
    return dict(**totals,rows=len(rows),returning_starts=sum(len(r['returning']) for r in rows),
                stopped_starts=sum(len(r['stopping']) for r in rows),matrix_wall_seconds=elapsed,
                summed_worker_wall_seconds=round(sum(seconds),2),peak_rss_kib=max(peaks),cgroup_peak_bytes=max(all_peaks),
                witness_authority=authority,input_seal=seal,replay_lock=LOCK_SHA,binary_sha256=binary)


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--work',type=Path,required=True)
    p.add_argument('--attempt',type=Path,required=True)
    p.add_argument('--original-witness-seal',required=True)
    a=p.parse_args()
    print(json.dumps(verification(a.work,a.attempt,a.original_witness_seal),sort_keys=True))


if __name__=='__main__':
    main()
