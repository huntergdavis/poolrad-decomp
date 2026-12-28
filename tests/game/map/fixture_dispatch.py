"""Native operation tables for the two menu policies. No machine calls."""
import ctypes as C
from semantic_cases import B,I,P,U,V,W,block,ptr,put,read,view

def dispatch(f,lib):
    keys=f.name=='0989'
    for n,off in [('key',3 if keys else 44),('decision',2 if keys else 1),('ext',4 if keys else 2)]:
        f.declare(n,off)
    live=f.local
    def clear():put(f.m,f.at(0x49d6,0x592),0)
    def load(dst,src):return f.event(0x0af80b0b,f.string(dst),f.text(src))
    def prompt(out,grid):
        choices=f.external(f.m,(f.ds,0x04b6 if grid else 0x04df)) if keys else f.string(43)
        return f.write_reply(out,f.event(0x03c5002a,f.string(51 if keys else 53),choices,
                                      13,10,15,int(keys),0,bytes([live['ext']])))
    def key_call(mode,op,a,out):
        if op==0:return load(55,0x984) and f.event(0x03e90034,f.string(55),a,9+a)
        if op==1:return f.event(0x00ba2b5e)
        if op==2:return load(51,0x97a)
        if op==3:return prompt(out,mode==1)
        if op==4:return f.event(0x03d50039,*f.triplet())
        if op==5:return load(59,0x97b)
        if op==6:return f.event(0x07090d68,f.string(59),14)
        if op==7:return f.event(0x0075002a)
        if op==8:return f.event(0x00850039,f.local_bytes(46,1))
        if op==9:return f.event(0x008c0025,1,2)
        if op==10:return f.event(0x68d)
        if op==11:return f.event(0x08ae00dc,f.dw(0x2628))
        if op==12:return f.write_reply(out,f.event(0x03d5002a,*f.triplet()))
        if op==13:return f.event(0x00850052,a)
        if op==14:return f.event(0x00ba0767,block(f.m,f.root(0x5d92),285))
        if op==15:return f.event(0x00ba290b)
        if op==16:return f.event(0x03f10137,1,17,38,22)
        raise ValueError(op)
    def begin(menu):live['menu']=0
    def assign(src):
        return f.event(0x0af80b25,src,f.string(43),40)
    def offer(part):
        if not part:return assign(f.text(0xd4c))
        return (f.event(0x0af80b0b,f.string(300),f.string(43)) and
                f.event(0x0af80b98,f.string(300),f.text({1:0xd51,2:0xd57,3:0xd5e}[part])) and
                assign(f.string(300)))
    def only_end(out):
        if not f.event(0x0af80c10,f.string(43),f.text(0xd5e)):return False
        out[0]=f.equal
        return True
    def move_call(op,out):
        if op==0:return f.write_reply(out,f.event(0x03d5002f,*f.triplet()))
        if op in (1,3):return f.write_reply(out,f.event(0x236,6 if op==1 else 5))
        if op==2:
            if not f.event(0x5ee,31):return False
            out[0]=f.nonnull
            return True
        if op==4:return f.event(0,*f.triplet())
        if op==5:
            if not load(53,0xd64) or not prompt(out,True):return False
            live['key']=out[0]
            return True
        if op in (6,7,8):return f.write_reply(out,f.event({6:0x294,7:0x4df,8:0x648}[op]))
        if op==9:return f.event(0x73b)
        if op==10:return f.event(0x08ae00dc,f.dw(0x2622))
        if op==11:return f.event(0x818)
        if op in (12,13):return f.event(0x00ba290b)
        if op==14:return f.event(0x03d0002f,block(f.m,(f.ds,0x6abe),66))
        if op in (15,16):return f.event(0x04642595,block(f.m,(f.ds,0x6b01 if op==15 else 0x6b06),4))
        raise ValueError(op)
    addresses=([0x49fa,0x49f9,'decision','ext','key',0x6aac,None,0x6aaf,0x6ab0,0x84e4] if keys
               else [0x49fa,'decision',0x6dde,0x6ddf,0x6de0,0x6b00,0x6b05])
    def get(which):
        a=addresses[which]
        if a is None:return f.m[f.at(0x5d92,0x10c)]
        return live[a] if isinstance(a,str) else f.d(a)
    def write(which,x):
        a=addresses[which]
        if isinstance(a,str):live[a]=x
        else:f.store(a,x)
    common=[(U,get,I),(None,write,I,U)]
    if keys:
        ops=f.table(*common,(None,clear),(B,lambda:read(f.m,f.at(0x49d2,0x1f6))==0),
                    (W,lambda:read(f.m,f.at(0x49d6,0x594))),
                    (None,lambda x:put(f.m,f.at(0x49d6,0x594),x),W),
                    (None,lambda:put(f.m,ptr(f.ds,0x49ed),f.dw(0x49e5))),
                    (None,lambda _a,_b,x:f.store(0x6aaf,x),U,U,U),(B,key_call,I,I,U,P),None)
    else:
        f.declare('menu',43)
        ops=f.table(*common,(W,lambda:read(f.m,f.at(0x49d6,0x592))),(None,clear),
                    (None,begin,I),(B,offer,I),(B,only_end,C.POINTER(B)),(B,move_call,I,P),None)
    fn=lib.fixture_dispatch
    fn.argtypes=[V,V,P];fn.restype=B
    answer=U()
    ok=fn(ops if keys else None,None if keys else ops,C.byref(answer))
    if f.error:raise f.error
    assert ok==bool(not f.halted),(ok,f.halted)
    return answer.value if keys else None

def loader(f,lib):
    for name,off,n in [('id',-6,1),('position',8,2),('block',6,4),('size',2,2),('key',11,1)]:
        f.declare(name,off,n)
    live=f.local
    def request(size):
        if not (f.event(0x0af81366,0,f.d(0x5376),0,f.string(10),1) and
                f.event(0x0af80b0b,f.string(267),f.text(0x109d)) and
                f.event(0x0af80b98,f.string(267),f.string(10)) and
                f.event(0x0af80b0b,f.string(272),f.text(0x10a1)) and
                f.event(0x08020716,f.string(267),f.string(272),live['id'],
                        live['size'].to_bytes(2,'little'),live['block'].to_bytes(4,'little'))):return False
        size[0]=live['size']
        return True
    def notice(_):
        def file():return block(f.m,(f.ds,0x8608),128)
        if not (f.event(0x046400ff) and f.event(0x0af80919,file(),f.text(0x10a6),0) and
                f.event(0x0af8084a,file()) and f.event(0x08990059)):return 1
        live['key']=f.answer
        return 0 if f.event(0x046400ff) and f.event(0x08990000) else 1
    def data(add,count):
        v=live['block']
        return block(f.m,(v>>16,(v+add)&65535),count)
    def move(src,dst,n):
        live['position']=src
        seg,off=f.root(0x6a5c)
        return 0 if f.event(0x0af81685,data(src,n),block(f.m,(seg,(off+dst)&65535),n),n) else 1
    def release():
        return f.event(0x0af80254,data(0,live['size']),live['size'])
    def store_id():
        put(f.m,f.at(0x49d2,0x18a),live['id'])
        return live['id']
    f.run(lib.map_geometry_sequence,f.table((B,request,C.POINTER(W)),(I,notice,V),
        (W,lambda:live['position']),(I,move,W,W,W),(B,release),(U,store_id)))
