"""Compare linked OFF handlers and ON policies to one execution per stored input.

Only the reference side decodes machine calls. The typed side passes fields,
logical buffers and native results through function prototypes, never a CPU.
"""
import csv,ctypes as C,gc,hashlib,sys,time
from pathlib import Path
import check_dos16_handlers as h

U=C.c_uint8
W=C.c_uint16
I=C.c_int
B=C.c_bool
V=C.c_void_p
P=C.POINTER(U)
Q=C.POINTER(W)
class Point(C.Structure):
    _fields_=[('x',C.c_int8),('y',C.c_int8)]
class Rule(C.Structure):
    _fields_=[('test',I),('sides',U),('limit',U)]
MASK=(1<<20)-1
def ptr(seg,off):
    return ((seg<<4)+(off&65535))&MASK
def read(m,a):
    return m[a]+256*m[(a+1)&MASK]
def put(m,a,w):
    m[a]=w&255
    m[(a+1)&MASK]=(w>>8)&255
def far(m,a):
    return read(m,(a+2)&MASK),read(m,a)
def block(m,f,n):
    seg,off=f
    start=ptr(seg,off)
    if start+n<=len(m) and off+n<=65536:return bytes(m[start:start+n])
    return bytes(m[ptr(seg,off+i)] for i in range(n))
def view(m,f):
    return block(m,f,m[ptr(*f)]+1)
def base(r):
    return ptr(r['ss'],r['sp'])
def check_state(m,want,lo,hi):
    if m[:lo]!=want[:lo] or m[hi:]!=want[hi:]:
        a=next(a for a,(x,y) in enumerate(zip(m,want)) if x!=y and not lo<=a<hi)
        raise ValueError(('game state',hex(a),m[a],want[a]))
def result(name,regs):
    return regs['ax']&255 if name in ('0294','04DF','0989','031F') else None

# Signatures are in caller order, not memory order. Pascal bytes take a
# word slot. L/R string helpers retain a destination; 0919 retains its file.
SIGNATURE={
 0x03d5002f:'bbb',0x00b00048:'bb',0x109:'bbb',0x8ae00dc:'w',0x03d5002a:'bbb',
 0x0af816a8:'dwb',0x03d50034:'bb',0x008c0025:'bb',0x0af80b0b:'ss',0x07090d68:'sb',
 0x03c5002a:'ssbbbbbe',0x03d50039:'bbb',0x0075002a:'',0x00850039:'e',0x68d:'',
 0x00850052:'b',0x00ba0767:'m',0x00ba290b:'',0x03e90034:'sbb',0x00ba2b5e:'',
 0x03f10137:'bbbb',0x0af80b25:'ssw',0x236:'b',0x0af80b98:'ss',0x5ee:'b',
 0x0af80c10:'ss',0:'bbb',0x294:'',0x4df:'',0x648:'',0x73b:'',0x818:'',
 0x03d0002f:'t',0x04642595:'p',0x0af81366:'wwwsw',0x08020716:'ssbvp',
 0x046400ff:'',0x0af80919:'fsw',0x0af8084a:'f',0x08990059:'',0x08990000:'',
 0x0af81685:'ddw',0x0af80254:'aw',
}
from fixture_strings import Buffer, Unproved, inputs, observed_writes, signature

def decode(tag,r,m,buffer=None):
    pos=base(r)+4
    args=[]
    for kind in reversed(SIGNATURE[tag]):
        if kind=='b':val=m[pos]
        elif kind=='w':val=read(m,pos)
        else:
            f=far(m,pos)
            if kind=='s':val=buffer(m,f) if buffer else view(m,f)
            else:
                size={'p':4,'e':1,'m':285,'f':128,'v':2,'t':66}
                if kind in ('a','d'):n=read(m,base(r)+(6 if tag==0xaf816a8 else 4))
                else:n=size[kind]
                val=block(m,f,n)
            pos+=2
        pos+=2
        args.append(val)
    return tuple(reversed(args))
def fingerprint(x):
    if isinstance(x,bytes):return (len(x),hashlib.sha256(x).hexdigest()[:16])
    return x
def match(tag,args,want):
    if args!=want:
        raise ValueError(('arguments',hex(tag),tuple(map(fingerprint,args)),tuple(map(fingerprint,want))))

def raw(model,capture,row,image,case,events,final,wr,span):
    m,r,_=h.entry(row,image,case)
    arr=(U*h.RAM_SIZE).from_buffer(m)
    cpu=h.Cpu(**r)
    seen=0
    error=[]
    @h.CALLBACK
    def service(_,seg,off,ram,state):
        nonlocal seen
        try:
            n=seen;seen+=1
            a,b,w,ref,kind,count,size=events[n]
            assert (seg,off)==(a,b),('order',seen,seg,off,a,b)
            now={k:getattr(state[0],k) for k in h.REGS}
            check_state(m,ref,*span)
            tag=a<<16|b
            match(tag,decode(tag,now,m),decode(tag,w,ref))
            if seen==case['stop']:return 0
            h.stub(case,seen,m,now,count,kind)
            assert not size
            for k in h.REGS:setattr(state[0],k,now[k])
            return 1
        except BaseException as ex:
            error.append(ex)
            return 0
    model.argtypes=[P,C.c_size_t,C.POINTER(h.Cpu),h.CALLBACK,V]
    model.restype=I
    code=model(arr,len(m),C.byref(cpu),service,None)
    if error:raise error[0]
    assert seen==len(events) and code==(h.CALL_ABORT if case['stop'] else h.OK),(seen,code)
    check_state(m,final,*span)
    if not case['stop']:assert result(capture,{'ax':cpu.ax})==result(capture,wr)

class Fixture:
    def __init__(self,row,image,case,events,span,certificate):
        self.m,r,_=h.entry(row,image,case)
        self.ds,self.cs=r['ds'],r['cs']
        self.fields=base(r)-2
        self.name=row['id'][-4:]
        self.events,self.case,self.span=events,case,span
        self.n=0
        self.error=None
        self.halted=False
        self.local={}
        self.declarations={}
        self.keep=[]
        self.caps=signature(certificate)
        self.sizes={int(k):v for k,v in certificate['sizes'].get(self.name,{}).items()}
        self.consumption=[]
        self.writes=0
        self.outputs=0
    def declare(self,name,offset,width=1):
        # A value input for a named local from fixture data, not a saved
        # frame or scratch register. Never materialize an ON frame in RAM.
        a=self.fields-offset
        assert self.span[0]<=a and a+width<=self.span[1]
        self.declarations[name]=(a,width)
        self.local[name]=int.from_bytes(self.m[a:a+width],'little')
    def updates(self):
        for n,a,data in self.case['pokes']:
            if n!=self.n:continue
            for j,val in enumerate(bytes.fromhex(data)):
                addr=a+j
                if not self.span[0]<=addr<self.span[1]:
                    self.m[addr]=val
                    continue
                for name,(first,count) in self.declarations.items():
                    if first<=addr<first+count:
                        shift=8*(addr-first)
                        self.local[name]=(self.local[name]&~(255<<shift))|(val<<shift)
                        break
                else:raise ValueError(('unnamed fixture write',self.name,self.fields-addr))
    def d(self,i):return self.m[ptr(self.ds,i)]
    def dw(self,i):return read(self.m,ptr(self.ds,i))
    def store(self,i,x):self.m[ptr(self.ds,i)]=x
    def root(self,i):return far(self.m,ptr(self.ds,i))
    def at(self,i,j):
        s,o=self.root(i)
        return ptr(s,o+j)
    def external(self,m,where):
        seg,off=where
        if seg not in (self.ds,self.cs):
            raise Unproved(('unknown string owner',seg,off))
        # Fixture data and code are separate, seeded input spans. This
        # does not certify real installed literals or synthetic copy effects.
        def fetch(n):
            first=ptr(seg,off)
            if first+n>len(m) or max(first,self.span[0])<min(first+n,self.span[1]):
                raise Unproved(('external string collision',where,n))
            return block(m,where,n)
        return Buffer(('code' if seg==self.cs else 'data',off),65536-off,fetch)
    def text(self,i):return self.external(self.m,(self.cs,i))
    def reference(self,m,where):
        delta=self.fields-ptr(*where)
        if delta in self.sizes:
            return Buffer(('local',delta),self.sizes[delta],lambda n:block(m,where,n))
        return self.external(m,where)
    def updated(self,addr):
        if not self.span[0]<=addr<self.span[1]:return self.m[addr]
        for name,(a,size) in self.declarations.items():
            if a<=addr<a+size:return self.local[name]>>(8*(addr-a))&255
        raise ValueError(('unbound write',addr))
    def local_bytes(self,offset,count):
        start=self.fields-offset
        if start<self.span[0] or start+count>self.fields:
            raise Unproved(('local view beyond owner',offset,count))
        data=bytearray(self.m[start:start+count])
        # A borrowed view may cover bytes of explicitly declared arguments.
        for name,(a,width) in self.declarations.items():
            first=max(start,a);last=min(a+width,start+count)
            if first<last:
                data[first-start:last-start]=self.local[name].to_bytes(width,'little')[first-a:last-a]
        return bytes(data)
    def string(self,offset):
        return Buffer(('local',offset),self.sizes[offset],lambda n:self.local_bytes(offset,n))
    def triplet(self):return self.d(0x6aad),self.d(0x6aae),self.d(0x6aaf)
    def event(self,tag,*args):
        assert not self.halted and self.n<len(self.events),('excess call',hex(tag))
        a,b,r,ref,kind,count,size=self.events[self.n]
        self.n+=1
        assert tag==a<<16|b,('service order',self.n,hex(tag),hex(a<<16|b))
        check_state(self.m,ref,*self.span)
        expected=decode(tag,r,ref,self.reference)
        for actual,original in zip(args,expected,strict=True):
            if isinstance(original,Buffer):
                assert isinstance(actual,Buffer)
                if original.name[0]=='local' or actual.name[0]=='local':
                    assert actual.name==original.name,('wrong object',actual.name,original.name)
        want=inputs(tag,expected,self.caps)
        got=inputs(tag,args,self.caps)
        match(tag,got,want)
        for buf,value in zip(args,got):
            if isinstance(buf,Buffer):
                if isinstance(value,bytes):self.consumption.append((self.n,tag,buf.name,len(value)))
                else:self.outputs+=1
        if tag==0x03c5002a:
            for name in ('key','decision'):
                addr,width=self.declarations[name]
                assert width==1 and self.local[name]==ref[addr],('nested parameter',name)
        if self.case['stop']==self.n:
            self.halted=True
            return False
        # Reuse only the checker-supplied response for this original input.
        # No CPU or control data is given to the typed entry.
        after=dict(r)
        reply=bytearray(ref)
        h.stub(self.case,self.n,reply,after,count,kind)
        self.answer=after['ax']&255
        self.nonnull=bool(after['ax'] or after['dx'])
        self.equal=bool(after['flags']&64)
        self.updates()
        self.writes+=observed_writes(self.case,self.n,reply,self.updated)
        return True
    def write_reply(self,dst,ok):
        if ok:dst[0]=self.answer
        return ok
    def table(self,*ops):
        # Use the native operation signatures. Convert callback exceptions
        # to a hard failure outside ctypes rather than silently continuing.
        fields=[('context',V)]
        values=[None]
        for i,op in enumerate(ops):
            if not isinstance(op,tuple):
                fields.append(('data'+str(i),V));values.append(op)
                continue
            ret,fn,*inputs=op
            sig=C.CFUNCTYPE(ret,V,*inputs)
            def guarded(_, *args,fn=fn,ret=ret):
                if self.error is None:
                    try:return fn(*args)
                    except BaseException as exc:self.error=exc
                return 1 if ret is I else 0
            fields.append(('op'+str(i),sig));values.append(sig(guarded))
        cls=type('Ops',(C.Structure,),{'_fields_':fields})
        table=cls(*values)
        self.keep.append(table)
        return C.byref(table)
    def run(self,fn,ops):
        fn.argtypes=[V,V]
        fn.restype=I
        status=fn(ops,None)
        if self.error:raise self.error
        assert (status==0)==(not self.halted),('status',status,self.n,self.halted)
    def finish(self,answer,ref,r):
        if self.error:raise self.error
        assert self.halted==bool(self.case['stop']) and self.n==len(self.events),(self.halted,self.n,len(self.events))
        check_state(self.m,ref,*self.span)
        if not self.halted:assert answer==result(self.name,r),('result',answer,result(self.name,r))
