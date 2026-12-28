#!/usr/bin/env python3
"""Independent original/retained/typed replay; private inputs, no RAM dumps."""
import argparse
import ctypes as C
import gc
from hashlib import sha256
import importlib
import json
import os
from pathlib import Path
import subprocess
import sys
import time

if not __debug__:
    raise SystemExit('refusing optimized Python: pinned original runner requires assertions')


def require(ok, error):
    if not ok:
        raise RuntimeError(error)


def digest(blob):
    return sha256(blob).hexdigest()


def encoded(obj):
    return (json.dumps(obj,sort_keys=True,separators=(',',':'))+'\n').encode()


def git(repo,*args):
    return subprocess.check_output(['git','--no-optional-locks','-C',str(repo),*args])


def read_inputs(args):
    raw=args.lock.read_bytes()
    lock=json.loads(raw)
    match=[r for r in lock['rows'] if r['id']==args.row]
    require(len(match)==1,'wrong row lock')
    pin=match[0]
    require(git(args.repo,'rev-parse',lock['base']+'^{tree}').decode().strip()==lock['tree'],'base tree mismatch')
    data=git(args.repo,'show',lock['base']+':'+pin['fixture'])
    require(digest(data)==pin['fixture_sha256'],'fixture pin mismatch')
    r=json.loads(data)
    require((r['id'],r['source'],r['symbol'],len(r['cases']))==
            (pin['id'],pin['path'],pin['symbol'],pin['cases']) and
            sum(c['stop'] is not None for c in r['cases'])==pin['stops'],'fixture binding or cases mismatch')
    source=(args.reference/pin['path']).read_bytes()
    require(source==git(args.repo,'show',lock['base']+':'+pin['path']) and digest(source)==pin['sha256'],'retained pin mismatch')
    return r,pin,lock,digest(raw)


def call_contract(row):
    calls={}
    for r in row['calls']:
        t=(r['seg'],r['off'])
        require(not set(r)&{'indirect','near_true'} and t not in calls and
                type(r['args']) is int and r['args']>=0 and r['args']%2==0,'unsupported helper declaration')
        calls[t]=r['args']
    return calls


def decoded_frame(runner,row,image):
    ins=list(runner.demanded(row,image))
    prefix=[(i.mnemonic,i.op_str.replace(' ','')) for i in ins[:3]]
    require(prefix[:2]==[('push','bp'),('mov','bp,sp')],'unproven prologue for pending witness')
    op,operand=prefix[2]
    size=int(operand.split(',')[1],0) if op=='sub' and operand.startswith('sp,') else 0
    require(0<=size<=4096 and size%2==0,'unsupported decoded frame size')
    return size


def pending_witness(runner,case,frame_size,events):
    ds,ss,initial_sp=runner.LAYOUTS[case['layout']]
    bp=(initial_sp-2)&65535
    floor=(bp-frame_size)&65535
    slots=[]
    parts=[]
    for e in events:
        seg,off,regs,mem,kind,pop,skip=e
        require(kind=='far' and skip==0 and (regs['ds'],regs['ss'],regs['bp'])==(ds,ss,bp),'original outside bounded helper frame')
        arg0=(regs['sp']+4)&65535
        active=(floor-arg0)&65535
        require(pop<=active<=512 and active%2==0,'invalid independently derived pending extent')
        order=tuple((arg0+2*i)&65535 for i in range(active//2-1,-1,-1))
        slots.append(order)
        raw=b''.join(runner.word(mem,ss,x).to_bytes(2,'little') for x in order)
        parts.append(dict(seg=seg,off=off,sp=regs['sp'],pop=pop,words=len(order),word_sha256=digest(raw)))
    return slots,parts


def retained_run(runner,row,case,image,model,calls):
    ram,regs,_=runner.entry(row,image,case)
    memory=(C.c_uint8*runner.RAM_SIZE).from_buffer(ram)
    cpu=runner.Cpu(**regs)
    events=[]
    errors=[]

    @runner.CALLBACK
    def response(_context,seg,off,_mem,state):
        try:
            require((seg,off) in calls and len(events)<4096,'retained helper outside declared scope')
            regs={n:getattr(state[0],n) for n in runner.REGS}
            n=len(events)+1
            pop=calls[seg,off]
            events.append((seg,off,regs,bytes(ram),'far',pop,0))
            if n==case['stop']:
                return 0
            updated=dict(regs)
            runner.stub(case,n,ram,updated,pop,'far')
            for key,v in updated.items():
                setattr(state[0],key,v)
            return 1
        except Exception as exc:
            errors.append(type(exc).__name__)
            return 0

    status=model(memory,len(ram),C.byref(cpu),response,None)
    require(not errors,'retained callback failed')
    return status,events,{k:getattr(cpu,k) for k in runner.REGS},bytes(ram)


def main():
    p=argparse.ArgumentParser(description=__doc__)
    for name in ('repo','reference','lock','work','library','output','witness'):
        p.add_argument('--'+name,required=True,type=Path)
    for name in ('row','attempt','nonce','input-seal'):
        p.add_argument('--'+name,required=True)
    args=p.parse_args()
    sys.path.insert(0,str(args.reference.resolve()/'tests/recovered'))
    runner=importlib.import_module('check_dos16_handlers')
    from bridge import Bridge, configure
    begun=time.monotonic()
    row,pin,lock,lock_sha=read_inputs(args)
    image,stubs=runner.original(row)
    calls=call_contract(row)
    decoded=set(runner.instruction_starts(row,image))
    never=set(runner.never_run(row,runner.dos16_unreachable.load_list(runner.CHECKER_ROWS).get(args.row)))
    frame=decoded_frame(runner,row,image)
    model=runner.build([row],args.work)[args.row]
    typed=C.CDLL(str(args.library.resolve()))
    configure(typed,pin['entry'])
    identity=dict(id=args.row,attempt=args.attempt,nonce=args.nonce,input_seal=args.input_seal,
                  lock_sha256=lock_sha,base=lock['base'],fixture=pin['fixture_sha256'],
                  binary=digest(args.library.read_bytes()))
    witness=dict(**identity,decoded=sorted(decoded),never=sorted(never),frame_size=frame,cases=[])
    got={k:0 for k in ('typed_retained','typed_original','retained_original','typed_returns','typed_stops',
                       'retained_returns','retained_stops','original_returns','original_stops',
                       'helper_boundaries','pending_words','projection_boundaries','masks','refusals')}
    problems=[]
    returning,stopping,targets=set(),set(),set()
    for i,case in enumerate(row['cases']):
        gc.collect()
        stop=case['stop']
        mode=2 if stop is not None else 0
        orig=ret=None
        try:
            starts=set()
            e,r,m=runner.run_original(row,image,stubs,case,starts)
            if stop is not None:
                require(len(e)==stop,'original stopped at another helper')
            slots, ev_witness=pending_witness(runner,case,frame,e)
            witness['cases'].append(dict(index=i,stop=stop,starts=sorted(starts),helpers=ev_witness))
            (stopping if mode else returning).update(starts)
            targets.update(x[:2] for x in e)
            got['original_stops' if mode else 'original_returns']+=1
            got['helper_boundaries']+=len(e)
            orig=mode,e,r,m
        except Exception as exc:
            problems.append([i,'original',type(exc).__name__])
        try:
            ret=retained_run(runner,row,case,image,model,calls)
            if ret[0] in (0,2):
                got['retained_stops' if ret[0] else 'retained_returns']+=1
            if orig is not None:
                if orig==ret:
                    got['retained_original']+=1
                else:
                    problems.append([i,'retained_original','full-state mismatch'])
        except Exception as exc:
            problems.append([i,'retained',type(exc).__name__])
        try:
            bridge=Bridge(runner,row,image,case,calls)
            status=bridge.run(typed,pin['entry'])
            if status not in (0,2):
                got['refusals']+=1
                problems.append([i,'typed',bridge.error or 'unsupported'])
                continue
            got['typed_stops' if status else 'typed_returns']+=1
            got['pending_words']+=sum(len(x.pending) for x in bridge.steps)
            got['projection_boundaries']+=len(bridge.steps)+1
            for name,other in (('typed_original',orig),('typed_retained',ret)):
                if other is None or orig is None:
                    continue
                diff=bridge.compare(status,other,slots)
                if diff:
                    problems.append([i,name,diff])
                else:
                    got[name]+=1
        except Exception as exc:
            problems.append([i,'typed',str(exc) if type(exc).__name__=='Refused' else type(exc).__name__])
    if returning!=decoded-never or not returning or stopping-(decoded-never) or never-decoded:
        problems.append([-1,'coverage','returning/stopped address sets differ'])
    if targets!=set(calls):
        problems.append([-1,'coverage','helper set differs'])
    w=encoded(witness)
    summary=dict(**identity,seconds=round(time.monotonic()-begun,3),cases=pin['cases'],stops=pin['stops'],
                 decoded=sorted(decoded),never=sorted(never),returning=sorted(returning),stopping=sorted(stopping),
                 targets=sorted(targets),witness_sha256=digest(w),issues=problems,**got)
    raw=encoded(summary)
    with args.witness.open('xb') as f:
        f.write(w)
    with args.output.open('xb') as f:
        f.write(raw)
    sys.stdout.buffer.write(raw)
    return int(bool(problems))


if __name__=='__main__':
    raise SystemExit(main())
