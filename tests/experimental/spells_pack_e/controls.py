"""Media-free adapter negatives. No emulator imports or game fixtures."""
from types import SimpleNamespace
from e_bridge import Bridge, Ref, Refused, ROLES, Request, Scalar, Value, OK, REFUSED, STOP
from e_services import args, collect
from projection import FRAMES
from sample import require
import ctypes as C


def fresh(row='5E_20C3'):
    b = Bridge.__new__(Bridge)
    b.row = row
    b.runner = SimpleNamespace(linear=lambda seg,off:16*seg+(off&65535))
    b.ds,b.ss,b.cs,b.bp,b.sp = 0x1000,0x1200,0x1400,0x808,0x800
    b.size,b.exit_pop,b.result_width = FRAMES[row]
    b.ram = bytearray(1<<20)
    b.leases,b.null_roles,b.generation,b.pending = {},{},0,[]
    b.stop,b.error,b.high = False,None,0
    b.calls = {(0,1):4}
    return b


def rejected(test):
    try:
        test()
    except Refused:
        return
    raise RuntimeError('bridge accepted a bad binding')


def main():
    b = fresh()
    a = b.mint(0x10000010,'MEMBER')
    alias = b.mint(0x10010000,'MEMBER')
    require(b.address(0x1000,16)==b.address(0x1001,0),'physical alias control')
    require(collect(b,'SAME_REFERENCE',Request(object=a,other=alias)).scalar.value==0,
            'logical equality collapsed segmented aliases')
    require(collect(b,'SAME_REFERENCE',Request(object=a,other=a)).scalar.value==1,'identity control')
    rejected(lambda:b.lease(a,('FLAG',)))
    rejected(lambda:b.lease(Ref(a.token,ROLES.index('ITEM')),('ITEM',)))
    nil=b.mint(0,'MEMBER')
    rejected(lambda:b.lease(nil,('MEMBER',)))
    rejected(lambda:b.lease(nil,('FLAG',),True))
    require(b.physical(b.mint(0,'MEMBER',zero_view=True),'MEMBER')==0,'explicit zero view')
    b.generation+=1
    rejected(lambda:b.lease(a,('MEMBER',)))
    b.store(b.ds,12,4,0x12340000)
    stale=b.mint(0x12340000,'MEMBER',(b.ds,12))
    b.store(b.ds,12,4,0x12340001)
    rejected(lambda:b.push_ref(stale,'MEMBER'))
    rejected(lambda:b.field_address('AREA_KEY',Ref(),256))
    rejected(lambda:b.field_address('AREA_KEY',Ref(),0,True))
    rejected(lambda:b.field_address('AREA_KEY',a,0))
    rejected(lambda:args(b,Request(),first=255))
    rejected(lambda:args(b,Request(first=Scalar(0,2)),first=255))
    rejected(lambda:args(b,Request(first=Scalar(256,1)),first=255))
    rejected(lambda:args(b,Request(key=Scalar(0,1))))
    args(b,Request(first=Scalar(0,1)),first=255)
    rejected(lambda:b.call(0,1,4,4))
    # The first push aliases the low source word. Only the subsequent
    # source read may observe that store. The disjoint twin must not.
    for off,expected in ((b.sp-2,0x4567),(b.sp+8,0xabcd)):
        c=fresh()
        c.store(c.ss,off,4,0x4567abcd)
        c.push_ref(c.mint(0x4567abcd,'MEMBER',(c.ss,off)),'MEMBER')
        require(c.fetch(c.ss,c.sp,2)==expected and c.fetch(c.ss,c.sp+2,2)==0x4567,'ordered pair alias')
        c.pending.reverse()
        rejected(lambda:c.call(0,1,4,4))
    b.stop=True
    require(b._step(None)==STOP and b._write(None,0,Ref(),0,C.pointer(Value()))==STOP,'stop not sticky')
    print('Pack E: role, nil, zero, stale/rebound, grant, refusal, pending and alias controls passed')


if __name__=='__main__':
    main()
