"""Stream exact game state and directed value/content records. Never retain a RAM dump."""
from pathlib import Path
import hashlib,struct,subprocess,sys
from typing import NamedTuple
CALL,DONE,REFUSED,ENTRY,START,END=range(6)
LOW,HIGH=0x24f20,0x28f20
class Event(NamedTuple):
    routine:int
    phase:int
    sequence:int
    values:bytes
    state:bytes
def records(exe,log):
    with subprocess.Popen([str(exe),'--semantic'],stdout=subprocess.PIPE,stderr=log) as child:
        try:
            while True:
                h=child.stdout.read(16)
                if not h:break
                tag,phase,n,length=struct.unpack('<4I',h)
                assert phase<=END and length<=1024
                args=child.stdout.read(length)
                state=child.stdout.read(1048576-(HIGH-LOW))
                assert len(args)==length and len(state)==1048576-(HIGH-LOW)
                yield Event(tag,phase,n,args,state)
            assert child.wait()==0
        finally:
            if child.poll() is None: child.terminate()
def compare(a,b):
    if not a or not b: raise ValueError('missing effect')
    if a[:3]!=b[:3]: raise ValueError(('effect order or status',a[:3],b[:3]))
    if a.values!=b.values:
        raise ValueError(('value or pointee',a.values.hex(),b.values.hex()))
    if a.state!=b.state:
        i=next(i for i,(x,y) in enumerate(zip(a.state,b.state)) if x!=y)
        addr=i if i<LOW else i+HIGH-LOW
        raise ValueError(('game state',hex(addr),a.state[i],b.state[i]))
def reject(a,b,name):
    try:compare(a,b)
    except ValueError:
        print('rejected',name,flush=True)
        return
    raise AssertionError(('undetected control',name))
def flip(s,i):return s[:i]+bytes([s[i]^1])+s[i+1:]
def controls():
    z=bytes(1048576-(HIGH-LOW))
    e=Event(0x08ae00dc,CALL,20,b'\x00\x00',z)
    compare(e,e)
    for field,v in [('routine',0x8ae00dd),('sequence',21),('phase',REFUSED),('values',b'\0\x01')]:
        reject(e,e._replace(**{field:v}),field)
    reject(e,None,'missing')
    for addr in (0x1c7c0+0x2628,0x50043,0x80078,0xb8000,0xf0042,LOW-1,HIGH):
        i=addr if addr<LOW else addr-HIGH+LOW
        reject(e,e._replace(state=flip(z,i)),f'physical {addr:05X}')
    for tag,phase,val in [(0x3c5002a,CALL,b'\0\x02PE'),(0x3c5002a,DONE,b'P\0'),(0x989,ENTRY,b'\0H'),(1,END,b'\x04')]:
        x=Event(tag,phase,1,val,z);reject(x,x._replace(values=flip(val,len(val)-1)),f'{tag:08X} phase {phase}')
def preflight(k,tag,phase,sequence):
    assert (tag,phase,sequence)==(0x002b002f,k-1,1)
# Pick, busy, Bash success, Bash miss, Knock, explicit exit, end only.
COUNTS=(26,24,24,22,26,24,19)
def totals(starts,ends,k):
    assert starts==ends==len(COUNTS) and k==2+sum(2*n+4 for n in COUNTS)
def run(off,on,out):
    from itertools import zip_longest
    controls()
    with (out/'OFF.log').open('x') as a,(out/'ON.log').open('x') as b,(out/'events.log').open('x') as log:
        starts=ends=0; entries=[]; calls=0; expected=None
        for k,(x,y) in enumerate(zip_longest(records(off,a),records(on,b)),1):
            print(k,*[(f'{z.routine:08X}',z.phase,z.sequence,len(z.values),hashlib.sha256(z.values).hexdigest(),hashlib.sha256(z.state).hexdigest()) if z else '-' for z in (x,y)],file=log,flush=True)
            try:compare(x,y)
            except ValueError as err:
                print('STOP',k,'scenario',starts,'at',x[:3] if x else None,err,flush=True)
                raise
            if k<=2:
                preflight(k,*x[:3])
                continue
            if x.phase==START:
                assert starts==ends==x.routine and x.sequence==0
                starts+=1;entries=[];calls=0
            elif x.phase==ENTRY:
                assert expected is None
                entries.append((x.routine,x.values))
            elif x.phase==CALL:
                calls+=1
                assert x.sequence==calls and expected is None
                expected=x.routine
                if x.routine==0x08ae00dc:print('resident command',starts,calls,int.from_bytes(x.values,'little'),flush=True)
            elif x.phase in (REFUSED,DONE):
                assert x.routine==expected and x.sequence==calls
                assert (x.phase==REFUSED)==(calls==COUNTS[starts-1])
                expected=None
            elif x.phase==END:
                assert starts==ends+1 and expected is None and calls==COUNTS[starts-1]
                assert entries==[(0x989,b'\0H'),(0xd6d,b'\0')] and x.values==b'\4'
                print('PASS scenario',starts,'calls',calls,'entries',entries,'caller refused on resume',flush=True)
                ends+=1
        totals(starts,ends,k)
        print('verified',k,'handoffs')
if __name__=='__main__':run(*map(Path,sys.argv[1:]))
