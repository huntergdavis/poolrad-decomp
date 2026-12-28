"""Fixture-free adapter regressions; no original media or retained test receipts."""
import ctypes as C
import json
from pathlib import Path
import tempfile
from unittest.mock import patch

from compare import (ARG_BYTE, CHARM, MEMBER, SOURCE, USE_OBJECTS, OutsideScope,
                     TypedAdapter, build_typed, pa, runner)
from lockcheck import EXPECTED, PASS, STOP, ZERO, check_matrix, check_row, reference_fields, worker_record
from mutations import source_with_mutation


def require(condition, message):
    if not condition:
        raise AssertionError(message)


def refused(action, message):
    try:
        action()
    except (OutsideScope,ValueError) as e:
        require(message in str(e),f'expected {message!r}, got {e!r}')
    else:
        raise AssertionError(f'not refused: {message}')


def synthetic(start, calls, *, replies=None, stop=None, ds=0x1000, sp=0x7000):
    row={'start':start,'id':f'OVL_{0x0038 if start in (0x0400,0x12fb) else 0x0086:04X}_{start:04X}',
         'calls':[dict(seg=s,off=o,args=n) for s,o,n in calls]}
    case={'seed':23,'al':{str(i):v for i,v in (replies or {}).items()},'pokes':[],'stop':stop}
    state=dict.fromkeys(runner.REGS,0)
    state.update(ss=0x2000,ds=ds,cs=0x3000,sp=sp,bp=0x1234,ip=start)
    ram=bytearray([0xa5])*runner.RAM_SIZE
    with patch.object(runner,'entry',return_value=(ram,state,None)):
        return TypedAdapter(row,b'',case)


def put(a,seg,off,n,width):
    for i,v in enumerate(n.to_bytes(width,'little')):
        a.ram[pa(seg,off+i)]=v


def token(a,seg,off,value):
    put(a,seg,off,value[0],2)
    put(a,seg,off+2,value[1],2)


def poke(a,ordinal,seg,off,data):
    a.case['pokes'].append((ordinal,pa(seg,off),data.hex()))


def word_at(mem,seg,off):
    return mem[pa(seg,off)] | mem[pa(seg,off+1)] << 8


def attachment(lib,mutant):
    def prepare():
        a=synthetic(0x2ee5,[(0xb0,0x007a,12),(0,0x07d6,2),(0xb0,0x0052,12)],
                    replies={1:0,2:0x23a1},stop=3)
        token(a,a.ds,0x6c95,(0x1101,0x3456))
        put(a,a.ds,0x681b,0x4d,1)
        poke(a,2,a.ds,0x6c95,b'\x56\x34\xf0\xde')
        poke(a,2,a.ss,a.sp-4,b'\x78\x56\x34\x12')
        poke(a,2,a.ss,a.bp-1,b'\x61')
        return a
    a=prepare()
    require(a.run(lib)==2 and len(a.steps)==3,'attachment control did not reach prescribed stop')
    _,_,_,pending,mem,_=a.steps[-1]
    require([word_at(mem,a.ss,off) for off,full in pending if full]==[0x1234,0x5678,0x23a1],
            'physical staged pending pair or full amount was not preserved')
    require([mem[pa(a.ss,off)] for off,full in pending if not full]==[0x26,0x61,1],
            'late out byte or byte arguments differ')
    require(word_at(mem,a.ds,0x6c95)==0x3456,'global poke missing')
    b=prepare()
    refused(lambda:b.run(mutant),'attachment subject differs from staged typed binding')
    require(len(b.steps)==2 and not b.stopped,'wrong token reached the final helper')
    print('PASS 2EE5 wrong-subject mutant rejected before attachment; staged pair and late out pokes preserved')


def overlapping_body(lib):
    a=synthetic(0x0400,[(0xba,0x23db,0)])
    s,o=0x4400,0x200
    cseg,coff=0x4410,0x20b
    require(pa(cseg,coff+3)==pa(s,o+0x10e),'test does not alias')
    put(a,a.ss,a.bp+6,0,1)
    token(a,a.ss,a.bp+8,(coff,cseg)); token(a,a.ss,a.bp+0xc,(o,s))
    token(a,s,o+0x108,(0x11,0x5800))
    put(a,s,o+0x10e,2,1); put(a,s,o+0x84,0x70,1)
    poke(a,1,s,o+0x110,b'\x97')
    before=bytes(a.ram[pa(s,o):pa(s,o)+0x11d])
    require(a.run(lib)==0 and len(a.steps)==1,'overlapping charm/member control did not return')
    after=bytes(a.ram[pa(s,o):pa(s,o)+0x11d])
    diffs={i:new for i,(old,new) in enumerate(zip(before,after,strict=True)) if old!=new}
    require(diffs=={0x84:0xb3,0x10e:1,0x10f:1,0x110:0x97},'dirty alias refresh, opaque write or padding poke lost')
    require(word_at(a.ram,0x5800,0x1b)==0==word_at(a.ram,0x5800,0x1d),'linked clears missing')
    print('PASS 0400 distinct DOS far tokens overlap; typed reload sees dirty byte, helper padding poke survives')


def leases(lib):
    a=synthetic(0x0400,[])
    a.lib=lib
    errors=[]
    @USE_OBJECTS
    def probe(objects):
        a.objects=objects
        try:
            s,o=0x4400,0x200
            p=pa(s,o)
            m=a.gather(MEMBER,s,o,write=(0x10e,))
            c=a.gather(CHARM,0x4410,0x20b,read=(3,))
            require(m!=c,'overlapping DOS spans received same native address')
            C.c_uint8.from_address(m+0x10e).value=0x56
            a.ram[p+0x101]=0xa7 # disjoint late external change while the stale copy is leased
            a.commit_views()
            c=a.gather(CHARM,0x4410,0x20b,read=(3,))
            require(C.c_uint8.from_address(c+3).value==0x56 and a.ram[p+0x101]==0xa7,'dirty-byte scatter clobbered padding or alienated an alias')
            a.commit_views()
            m=a.gather(MEMBER,s,o,write=(0x10e,))
            C.c_uint8.from_address(m+0x10e).value=0x57
            C.c_uint8.from_address(m+0x101).value=0x11
            refused(a.commit_views,'dirty byte outside declared write lease')
            require(a.ram[p+0x10e]==0x56 and a.ram[p+0x101]==0xa7,'failed commit partially scattered')
            a.views.clear()
            m=a.gather(MEMBER,s,o,write=(0x10e,))
            c=a.gather(CHARM,0x4410,0x20b,write=(3,))
            C.c_uint8.from_address(m+0x10e).value=0x66
            C.c_uint8.from_address(c+3).value=0x77
            refused(a.commit_views,'conflicting dirty alias')
            require(a.ram[p+0x10e]==0x56,'conflicting writes changed backing byte')
            a.views.clear()
            b=a.gather(ARG_BYTE,s,o+0x101,read=(0,))
            require(C.c_uint8.from_address(b).value==0xa7,'byte gather missed preserved padding')
            a.commit_views()
            return 0
        except Exception as e:
            errors.append(e)
            return 1
        finally:
            a.objects=None
    result=lib.pilot_with_objects(probe)
    if errors:
        raise errors[0]
    require(result==0,'lease tests failed')
    print('PASS dirty-byte merge preserves disjoint late padding; out-of-scope padding and two dirty aliases fail atomically')


def late_inputs(lib):
    a=synthetic(0x12fb,[(0,0x001f,10)],stop=1)
    token(a,a.ss,a.bp+8,(a.sp-7,a.ss))
    token(a,a.ss,a.bp+0xc,(0x11,0x3456))
    refused(lambda:a.run(lib),'12FB late source aliases earlier argument pushes')
    require(not a.steps,'12FB refused too late')
    b=synthetic(0x14c7,[(0xba,0x26c2,2),(0xb0,0x004d,4),(0xaf8,0x0b0b,4)],
                replies={1:0xff80,2:0xa5f9},stop=3)
    put(b,b.ds,0x681b,0x44,1)
    poke(b,2,b.ss,b.sp-8,b'\x23\x12')
    require(b.run(lib)==2,'14C7 carry control did not stop at text')
    _,_,_,pending,mem,_=b.steps[-1]
    off,full=pending[3]
    require(full and word_at(mem,b.ss,off)==0x131c,'carry poke or full word sum lost')
    c=synthetic(0x2e02,[(0xb0,0x006b,6)],stop=1,ds=0x2000,sp=0x6ca3)
    token(c,c.ds,0x6c95,(0x0a,0x1234))
    require(pa(c.ds,0x6c95) in c.preceding_pushes(1),'global offset test does not alias')
    refused(lambda:c.run(lib),'source offset aliases preceding segment push')
    require(not c.steps,'global-far alias reached the helper')
    print('PASS late-byte/ordered far-pair aliases refused; 14C7 preserves poke-sensitive carry and word sum')


def gate(out):
    records=out/'gate-synthetic'
    records.mkdir()
    for rid,(n,s,_,h) in EXPECTED.items():
        row=reference_fields(rid)
        row.update(dict(helper_events=h,details=[],all_helpers_seen=True,mutation=None,predicted_rejections=[],
                        projection={'boundaries':n+h}))
        row.update(dict.fromkeys(PASS,n)); row.update(dict.fromkeys(STOP,s)); row.update(dict.fromkeys(ZERO,0))
        check_row(row,rid)
        for key,value in [('checked',n-1),('typed_original_pass',n-1),('original','unavailable'),
                          ('projection_pass',n-1),('original_stops',s-1),('unresolved',1),('details',[[0,'test']]),
                          ('returning_starts_exact',False)]:
            refused(lambda:check_row(dict(row,**{key:value}),rid),key)
        f=records/rid
        raw=json.dumps(row)+'\n'
        f.with_suffix('.exit').write_text('0\n')
        f.with_suffix('.time').write_text('wall_seconds=0.01 exit=0\n')
        f.with_suffix('.jsonl').write_text(raw)
        f.with_suffix('.stdout').write_text(raw)
        f.with_suffix('.stderr').write_text('')
    rid=next(iter(EXPECTED))
    require(worker_record(records,rid,0)['checked']==EXPECTED[rid][0],'valid worker receipt refused')
    p=records/(rid+'.exit')
    p.write_text('1\n'); refused(lambda:worker_record(records,rid,0),'unexpected worker exit'); p.write_text('0\n')
    p=next(records.glob('*.jsonl')); p.unlink()
    refused(lambda:check_matrix(records),'worker IDs differ')
    print('PASS disagreement despite process success, nonzero worker, and incomplete attempt cannot seal')


def main():
    with tempfile.TemporaryDirectory(prefix='poolrad-pilot1-synthetic-') as tmp:
        out=Path(tmp)
        lib=build_typed(out/'control.so')
        mutant=out/'wrong-subject.c'
        mutant.write_text(source_with_mutation((SOURCE/'typed.c').read_text(),'subject'))
        attachment(lib,build_typed(out/'wrong-subject.so',mutant))
        overlapping_body(lib); leases(lib); late_inputs(lib); gate(out)

if __name__=='__main__':
    main()
