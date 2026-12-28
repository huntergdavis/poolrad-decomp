"""Compare only consumed bytes; refuse to widen owners using seeded lengths."""
from dataclasses import dataclass

class Unproved(Exception):
    """The fixture does not supply a bounded logical object."""

@dataclass
class Buffer:
    name: tuple
    size: int
    fetch: object

    def read(self,n):
        if not 1<=n<=self.size:
            raise Unproved(('extent',self.name,n,self.size))
        data=self.fetch(n)
        assert len(data)==n
        return data

    def length(self):
        return self.read(1)[0]

def signature(certificate):
    caps=certificate['consumer_assignments']
    result={}
    for service,target,fields in (
            (0x03c5002a,'U03B0:03BD',[24,20]),
            (0x07090d68,'R0709:0D68',[8]),
            (0x08020716,'R0802:0716',[20,16]),
            (0x03e90034,'U03CE:01C8',[10])):
        actual=caps[target]
        assert [index for index,_ in actual]==fields
        result[service]=tuple(width for _,width in actual)
    return result

def inputs(tag,args,caps):
    """No StrLoad, StrAssign or Format writes are inferred from the listing.
    Bind output objects by role, without reading an old length. The scripted
    provider is the only source of external writes.
    """
    values=list(args)
    def consume(i,limit=255):
        buf=args[i]
        values[i]=buf.read(1+min(buf.length(),limit))
    def output(i):
        buf=args[i]
        assert buf.name[0]=='local'
        values[i]=('out',buf.name,buf.size)
    if tag==0x0af80b0b:
        output(0)
        consume(1)
    elif tag==0x0af81366:
        output(3)
        assert args[4]+1<=args[3].size
    elif tag==0x0af80b25:
        consume(0,args[2]&255)
        output(1)
        assert args[2]+1<=args[1].size
    elif tag==0x0af80b98:
        # Existing prefix is also preserved, not merely its length byte.
        consume(0)
        consume(1,255-args[0].length())
    elif tag==0x0af80c10:
        # StrCmp reads both lengths then CMPSB up to first inequality.
        left,right=args
        end=1
        for i in range(min(left.length(),right.length())):
            end=i+2
            if left.read(end)[-1]!=right.read(end)[-1]:break
        values=[buf.read(end) for buf in args]
    elif tag==0x0af80919:
        consume(1)
    elif tag in caps:
        for i,width in enumerate(caps[tag]):consume(i,width)
    assert not any(isinstance(x,Buffer) for x in values),hex(tag)
    return tuple(values)

def observed_writes(case,n,expected,actual):
    touched=set()
    for when,addr,hexdata in case['pokes']:
        if when==n:
            touched.update(range(addr,addr+len(bytes.fromhex(hexdata))))
    for addr in sorted(touched):
        value=actual(addr)
        if value!=expected[addr]:
            raise ValueError(('scripted write',n,hex(addr),value,expected[addr]))
    return len(touched)

def controls(caps,match):
    def buf(data,n=None):
        return Buffer(('local',39),len(data) if n is None else n,lambda k:data[:k])
    def display(data):
        return inputs(0x07090d68,(buf(data),14),caps)
    def reject(why,kind,run):
        try:run()
        except kind:print('rejected',why)
        else:raise AssertionError(why)
    reject('consumed byte',ValueError,lambda:match(0x07090d68,display(b'\x02ab'),display(b'\x02ac')))
    reject('over-owner',Unproved,lambda:display(b'\x02a'))
    reject('changed write',ValueError,lambda:observed_writes(
        {'pokes':[(2,0,'62')]},2,b'b',lambda _:97))
    reject('append source',Unproved,lambda:inputs(0x0af80b98,(buf(bytes(256)),buf(b'\xffa')),caps))
    assert display(bytes([255])+bytes(40))==display(bytes([255])+bytes(40)+b'x')
    out=Buffer(('local',51),1,lambda n:(_ for _ in ()).throw(AssertionError('read output')))
    assert inputs(0x0af80b0b,(out,buf(b'\0')),caps)[0]==('out',('local',51),1)
    assert observed_writes({'pokes':[(2,0,'62')]},2,b'b',lambda _:98)==1
    print('exact bound, output-only and valid write controls passed')
