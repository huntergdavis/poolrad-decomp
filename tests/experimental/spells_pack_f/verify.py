#!/usr/bin/env python3
"""Run each fixed original case once, then compare separate retained and typed starts."""
import argparse
import ctypes as C
import gc
import json
from pathlib import Path
import subprocess
import sys
import time

from sample import ROOT, require, selected
from f_bridge import Bridge, Refused, configure, row_key
from projection import FRAMES
from provenance import MODES, bindings, canonical, check_runtime, filehash, runtime
from replay import call_contract, decoded_frame, pending_witness, retained_run
import f_services  # pin before input capture


def build(folder, jobs, runner, rows):
    products, libs = {}, {}
    for key, cmd in jobs.items():
        path=folder/(key+'.so')
        subprocess.run([*cmd,'-shared','-o',str(path)],cwd=ROOT,check=True)
        products[path.name]=filehash(path)
        lib=C.CDLL(str(path))
        if key.startswith('typed'):
            configure(lib)
        else:
            for r in rows:
                fn=getattr(lib,r['symbol'])
                fn.argtypes=[runner.RAM_PTR,C.c_size_t,C.POINTER(runner.Cpu),runner.CALLBACK,C.c_void_p]
                fn.restype=C.c_int
        libs[key]=lib
    return products,libs


def compare_modes(runner,row,image,case,calls,libs,original,slots):
    outcome={}
    for mode in MODES:
        model=getattr(libs['retained-'+mode],row['symbol'])
        kept=retained_run(runner,row,case,image,model,calls)
        b=Bridge(runner,row,image,case,calls)
        st=b.run(libs['typed-'+mode])
        err=b.error or ('unexpected refusal' if st not in (0,2) else '')
        outcome[mode]=dict(retained_original=kept==original,typed_status=st,
                           typed_original=err or b.compare(st,original,slots),
                           typed_retained=err or b.compare(st,kept,slots))
        del b,kept
        gc.collect()
    return outcome


def run_row(runner,row,program,libs,never,unrun,log):
    started=time.monotonic()
    ident=row['id']
    image,stubs=program
    calls=call_contract(row)
    frame=decoded_frame(runner,row,image)
    require(frame==FRAMES[row_key(ident)][0],'F frame size: '+ident)
    starts=set(runner.instruction_starts(row,image))
    excluded=set(runner.never_run(row,never.get(ident)))
    gap=set(unrun.get(ident,()))
    r=dict(id=ident,starts=sorted(starts),never=sorted(excluded),unrun=sorted(gap),
           cases=0,returns=0,stops=0,helpers=0,pending=0,issues=[],coverage_issues=[],
           pass_counts={m:dict(returns=0,stops=0,refusals=0) for m in MODES})
    seen={False:set(),True:set()}
    targets=set()
    for i,case in enumerate(row['cases'],1):
        reached=set()
        stop=case['stop']
        record=dict(id=ident,index=i,seed=case['seed'],stop=stop)
        try:
            events,regs,ram=runner.run_original(row,image,stubs,case,reached)
            require(stop is None or stop==len(events),'original prescribed stop discrepancy')
            slots,helpers=pending_witness(runner,case,frame,events)
        except (AssertionError,RuntimeError,ValueError) as e:
            record['error']='original:'+type(e).__name__
            r['issues'].append([i,record['error']])
            print(json.dumps(record,sort_keys=True),file=log)
            continue
        original=(2 if stop is not None else 0,events,regs,ram)
        r['cases']+=1
        group='stops' if stop is not None else 'returns'
        r[group]+=1
        r['helpers']+=len(helpers)
        r['pending']+=sum(h['words'] for h in helpers)
        seen[stop is not None].update(reached)
        targets.update((h['seg'],h['off']) for h in helpers)
        record.update(reached=sorted(reached),helpers=helpers)
        try:
            comparisons=compare_modes(runner,row,image,case,calls,libs,original,slots)
        except (AssertionError,RuntimeError,ValueError,Refused) as e:
            record['error']='comparison:'+type(e).__name__
            r['issues'].append([i,record['error']])
            print(json.dumps(record,sort_keys=True),file=log)
            continue
        record['comparisons']=comparisons
        print(json.dumps(record,sort_keys=True),file=log)
        for mode,v in comparisons.items():
            if (not v['retained_original'] or v['typed_original'] or v['typed_retained'] or
                    v['typed_status']!=original[0]):
                r['issues'].append([i,mode,v])
                r['pass_counts'][mode]['refusals']+=int(v['typed_status']==1)
            else:
                r['pass_counts'][mode][group]+=1
        del original,events,ram
        gc.collect()
    if targets!=set(calls):
        r['coverage_issues'].append('observed helper set differs')
    if seen[False]!=starts-excluded-gap or excluded & seen[True] or not seen[False]:
        r['coverage_issues'].append('return or stop instruction coverage differs')
    r['seconds']=round(time.monotonic()-started,3)
    return r


def main():
    require(__debug__,'inherited original checker requires ordinary Python')
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('out',type=Path)
    folder=p.parse_args().out.resolve()
    require(folder.is_relative_to((ROOT/'resources').resolve()),'private F output required')
    folder.mkdir()
    sys.path.insert(0,str(ROOT/'tests/recovered'))
    import check_dos16_handlers as runner
    started=time.monotonic()
    lock,rows=selected()
    require(set(r['id'] for r in rows)<=set(runner.CHECKER_ROWS),'unregistered retained F row')
    programs=[runner.original(r) for r in rows]
    never=runner.dos16_unreachable.load_list(runner.CHECKER_ROWS)
    unrun=runner.load_batch_unrun(runner.CHECKER_ROWS)
    inputs=bindings(rows)
    products,libs=build(folder,inputs['commands'],runner,rows)
    before=runtime()
    witness=folder/'witness.jsonl'
    summaries=[]
    with witness.open('x',buffering=1) as log:
        for row,program in zip(rows,programs,strict=True):
            r=run_row(runner,row,program,libs,never,unrun,log)
            summaries.append(r)
            print(r['id'],r['returns'],r['stops'],r['pass_counts'],'discrepancies',
                  len(r['issues']),r['issues'][:1],r['coverage_issues'],flush=True)
    totals={k:sum(r[k] for r in summaries) for k in ('cases','returns','stops','helpers','pending')}
    pass_counts={m:{k:sum(r['pass_counts'][m][k] for r in summaries)
                    for k in ('returns','stops','refusals')} for m in MODES}
    after=runtime()
    receipt=dict(base=lock['base'],tree=lock['tree'],sample=lock['selection_sha256'],
                 inputs=inputs,products=products,runtime_before=before,runtime_after=after,
                 witness=filehash(witness),totals=totals,pass_counts=pass_counts,rows=summaries,
                 seconds=round(time.monotonic()-started,3))
    (folder/'receipt.json').write_text(json.dumps(receipt,indent=2,sort_keys=True)+'\n')
    print(totals,pass_counts,receipt['seconds'],canonical(receipt),flush=True)
    require(inputs==bindings(rows),'F input drift')
    require(products=={k:filehash(folder/k) for k in products},'F binary drift')
    check_runtime(before,after)
    require((totals['cases'],totals['returns'],totals['stops'])==(1312,1038,274),'F observed coverage incomplete')
    require(not any(r['issues'] or r['coverage_issues'] for r in summaries),'F discrepancies retained')
    print('F stored sample passed both builds')

if __name__=='__main__':
    main()
