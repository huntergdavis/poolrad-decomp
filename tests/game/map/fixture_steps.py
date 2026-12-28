"""Stored-case bindings to the linked native map operation tables."""
from semantic_cases import B,I,P,Q,U,V,W,Point,Rule,block,far,ptr,put,read
import ctypes as C

def grid(f,lib):
    # Caller order X, Y. Each is a signed byte passed in a word slot.
    x,y=f.m[f.fields+8],f.m[f.fields+6]
    fn=lib.map_is_in_map_grid
    fn.argtypes=[Point];fn.restype=B
    return int(fn(Point(x,y)))

def party(f,lib):
    bash=f.name=='0294'
    for field,off,n in [('cursor',5,4),('selected',10,4),('found',6,1),('result',1,1)]:
        f.declare(field,off,n)
    live=f.local
    live['cursor']=int.from_bytes(f.m[ptr(f.ds,0x5d96):ptr(f.ds,0x5d96)+4],'little')
    live['found']=0
    def pending():
        return bool(live['cursor'] and not live['found'])
    def select():
        live['selected']=live['cursor']
        return 0
    def member(i):
        v=live['selected']
        return f.m[ptr(v>>16,(v&65535)+i)]
    def succeed():live['found']=1
    def advance():
        v=live['cursor']
        off=read(f.m,ptr(v>>16,v+0x104))
        seg=read(f.m,ptr(v>>16,v+0x106))
        live['cursor']=off|(seg<<16)
        return 0
    def mark(adjacent):
        x,y,face=f.triplet()
        if adjacent:
            x=(x+f.d(0x2736+face))&255
            y=(y+f.d(0x273f+face))&255
            face=(face+4)%8
        return f.event(0x109,x,y,face)
    def roll(count,sides,out):
        return f.write_reply(out,f.event(0x00b00048,count,sides))
    if bash:
        def query(out):return f.write_reply(out,f.event(0x03d5002f,*f.triplet()))
        def die(rule,out):return roll(1,rule.sides,out)
        ops=f.table((B,pending),(I,select),(B,query,P),(U,member,W),
                    (None,lambda:f.store(0x6dde,0)),(B,die,Rule,P),(None,succeed),
                    (I,advance),(B,lambda:bool(live['found'])),(I,lambda adj:0 if mark(adj) else 4,B))
        f.run(lib.map_bash_sequence,ops)
    else:
        def attempt(count,sides,out):
            select()
            return roll(count,sides,out)
        def clear():
            f.store(0x6ddf,0)
            return bool(live['found'])
        ops=f.table((B,pending),(B,attempt,U,U,P),(U,lambda:member(0x78)),
                    (B,lambda:bool(member(0x10c))),(None,succeed),(None,lambda:advance()),
                    (B,clear),(B,mark,B))
        f.run(lib.map_try_door_p_action,ops)
    return live['found']

def direction(f,y):return f.d((0x273f if y else 0x2736)+f.d(0x6aaf))

def wrapped(f,lib):
    def axis(y):return C.addressof(U.from_buffer(f.m,ptr(f.ds,0x6aad+int(y))))
    def delta(y,out):
        out[0]=direction(f,y)
        return True
    def wall(_):
        if not f.event(0x03d5002a,*f.triplet()):return False
        f.store(0x6ab0,f.answer)
        return True
    def fill():return f.event(0x0af816a8,block(f.m,(f.ds,0x6dde),3),3,1)
    def cell(_):
        if not f.event(0x03d50034,*f.triplet()[:2]):return False
        f.store(0x6ab1,f.answer)
        return True
    def flag(out):
        out[0]=read(f.m,f.at(0x49d6,0x594))&1
        return True
    ops=f.table((B,lambda:f.event(0x08ae00dc,f.dw(0x2628))),(V,axis,B),
                (B,delta,B,P),(B,wall,V),(B,fill),(B,cell,V),(B,flag,C.POINTER(C.c_uint)),
                (B,lambda a,b:f.event(0x008c0025,a,b),W,W))
    f.run(lib.map_commit_sequence,ops)

def tile(f,lib):
    x,y,col=U(),U(),U()
    def base(out):
        out[0]=f.d(0x3c76+f.d(0x49fa))
        return True
    def sample(addr,out):
        out[0]=f.d(addr)
        return True
    def message(color):
        ok=f.event(0x0af80b0b,f.string(0x27),f.text(0x7f4))
        if ok:ok=f.event(0x07090d68,f.string(0x27),color)
        return 0 if ok else 2
    def store(off,w):put(f.m,f.at(0x49d2,off),w)
    ops=f.table(C.addressof(x),C.addressof(y),C.addressof(col),
                (U,lambda y:direction(f,y),B),(W,lambda off:read(f.m,f.at(0x49d2,off)),W),
                (B,base,P),(B,sample,W,P),(I,message,U),(B,lambda:True),(None,store,W,W),
                (B,lambda a,b,s:f.event(0x008c0025,a,b),U,U,B))
    f.run(lib.map_tile_sequence,ops)
