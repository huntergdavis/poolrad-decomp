"""Bounded retired-storage checks against observed executions, not a general mask."""
import csv
import random
import struct
import subprocess

import numpy as np
import boundary_liveness as live
from door_liveness import (Frame, HEADER, SIZE, TABLE, WORDS, check, load_table,
                           log_delta)
from retired import bind, intervals, pointers


def continuation(frame, span):
    if frame.tag>>16 != 0xfffc:
        return {}
    with TABLE.open() as f:
        row, = (r for r in csv.DictReader(f) if r['kind']=='in' and
                r['target']==span.owner and int(r['continuation'][-4:],16)==frame.regs['ip'])
    names=row['dead_out'].split('.')
    return live.masks(sum(live.BITS[n] for n in names if n!='-'))


def inspect(frame, point):
    span=bind(frame,point)
    if span:
        mask=continuation(frame,span)
        pointers(frame,span,{k for k,v in mask.items() if v==65535})
    return span


def changes(a,b):
    return np.flatnonzero(np.frombuffer(a,dtype=np.uint8)!=np.frombuffer(b,dtype=np.uint8))


def poison_delta(base, current, low, high, expected, initial=False):
    check(base.tag==current.tag,'poison changed service')
    check(base.regs==current.regs,'poison changed CPU')
    if base.ram[:low]!=current.ram[:low] or base.ram[high:]!=current.ram[high:]:
        bad=[hex(int(i)) for i in changes(base.ram,current.ram) if not low<=i<high]
        raise ValueError(('poison escaped',bad[:12]))
    # No new byte changes permitted. Each test-only XOR must remain
    # unchanged until overwritten, then never recur. This does NOT
    # authorize an OFF/ON exclusion in any later activation.
    for j in range(high-low):
        delta=base.ram[low+j]^current.ram[low+j]
        check(delta==expected[j] or (not initial and delta==0),
              ('poison propagated or reappeared',hex(low+j)))
        expected[j]=delta


def masks(seed, count):
    check(0<seed<2**32,'invalid poison seed')
    for _ in range(count):
        seed^=(seed<<13)&0xffffffff
        seed^=seed>>17
        seed^=(seed<<5)&0xffffffff
        yield 1+seed%255


def poison(exe, frames, points, index, span, seed, directory):
    low,high=span.physical()
    expected=bytearray(masks(seed,high-low))
    args=[str(exe),'--retired',*map(str,(index+1,span.ss,span.low,span.high,seed))]
    log=directory/f'poison-{index+1}-{seed}.log'
    with log.open('xb') as f, subprocess.Popen(args,stdout=subprocess.PIPE,stderr=f) as proc:
        for n,base in enumerate(frames):
            raw=proc.stdout.read(HEADER.size+SIZE)
            check(len(raw)==HEADER.size+SIZE,'short poison stream')
            tag,*cpu=HEADER.unpack_from(raw)
            now=Frame(tag,dict(zip(WORDS,cpu)),memoryview(raw)[HEADER.size:])
            if n<index:
                check(now.tag==base.tag and now.regs==base.regs and now.ram==base.ram,
                      'changed prefix')
                continue
            poison_delta(base,now,low,high,expected,n==index)
            if n==index:
                check(inspect(now,points[n])==span,'poison changed ownership')
        check(not proc.stdout.read(1) and proc.wait()==0,'poison route failed')
    check(log.read_bytes()==(directory/'ON.log').read_bytes(),'changed external results')
    print('poison',index+1,seed,high-low,'bytes, all CPU/services/other RAM unchanged',flush=True)


def reject(name, fn, message):
    try:
        fn()
    except ValueError as e:
        check(message in str(e),(name,'unexpected rejection',str(e)))
        print('rejected',name,str(e)[:120])
        return
    raise ValueError(('negative accepted',name))


def negatives(frame, point, trace, layout):
    span=inspect(frame,point)
    lo,hi=span.physical()
    check(hi-lo>=4 and lo>0 and hi<SIZE,'negative range')
    def altered(pos, data=None):
        ram=bytearray(frame.ram)
        if data is None:
            ram[pos]^=1
        else:
            ram[pos:pos+len(data)]=data
        return frame._replace(ram=memoryview(ram))
    for v in (lo,hi-1):
        # Deliberately unaligned storage, noncanonical physical alias.
        seg=v//16-5
        test=altered(0x1235,struct.pack('<HH',v-16*seg,seg))
        reject('far alias '+hex(v),lambda:inspect(test,point),'far pointer')
    near=altered(hi+4,struct.pack('<H',span.low))
    reject('argument near pointer',lambda:inspect(near,point),'memory offset')
    regs=dict(frame.regs,es=span.ss-1,di=span.low+16)
    reject('live register pair',lambda:inspect(frame._replace(regs=regs),point),'register pointer')
    def changed(current):
        poison_delta(frame,current,lo,hi,bytearray(hi-lo))
    for pos in (lo-1,hi,hi+4):
        reject('live RAM '+hex(pos),lambda:changed(altered(pos)),'poison escaped')
    reject('CPU',lambda:changed(frame._replace(regs=dict(frame.regs,ax=frame.regs['ax']^1))),
           'changed CPU')
    reject('service',lambda:changed(frame._replace(tag=frame.tag^1)),'changed service')
    reject('missing trace',lambda:intervals(trace[:-1],layout),'incomplete route')
    first=next(i for i,e in enumerate(trace) if e['kind']=='enter')
    reject('missing BP save',lambda:intervals(trace[:first+1]+trace[first+2:],layout),
           'missing saved BP')
    wrong=trace.copy()
    wrong[first]=dict(trace[first],ss=trace[first]['ss']-1)
    reject('stack switch',lambda:intervals(wrong,layout),'invalid stack domain')
    print('negative controls OK',flush=True)


def compare(frames,points,certify):
    """Fail at the first protected handoff; prove each new interval first."""
    table=load_table()
    count=old=0
    edge=None
    for idx,(a,b) in enumerate(zip(*frames)):
        high=a.tag>>16
        check(a.tag==b.tag,('service order',idx+1))
        spans=[inspect(f,t[idx]) for f,t in zip((a,b),points)]
        if high!=0xfffc:
            old+=1
        if high==0xfffc:
            check(spans[0] and spans[1],'unverified return')
            mask=continuation(a,spans[0])
            name='area exit '+spans[0].owner
        elif high==0xffff:
            edge,mask=None,{}
            count+=1
            name='start/stop'
        elif high==0xfffd:
            check(edge is not None,'missing service')
            mask=table.get(edge,{}).get('dead_out',{})
            name='return '+str(edge)
            edge=None
        else:
            count+=1
            edge=a.edge()
            check(edge==b.edge(),('target or return',edge,b.edge()))
            mask=table.get(edge,{}).get('dead_in',{})
            name='call '+str(edge)
        print('handoff',idx+1,'edge',old,'record',count,name,flush=True)
        # Full CPU checks even where a RAM exclusion might apply.
        failed=log_delta(name,a._replace(ram=b.ram),b,mask,required=False)
        if a.ram!=b.ram:
            diff=changes(a.ram,b.ram)
            valid=spans[0] is not None and spans[0]==spans[1]
            if valid:
                lo,hi=spans[0].physical()
                valid=all(lo<=i<hi for i in diff)
            if valid and not failed:
                certify(idx,spans[1])
            for i in diff:
                print(name,'RAM',f'{i:05X}',f'{a.ram[i]:02X}->{b.ram[i]:02X}',
                      'retired by proof' if valid and not failed else 'protected')
            failed |= not valid
        check(not failed,('STOP',idx+1,old,count,name))
    print('linked comparison complete',flush=True)
