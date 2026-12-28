"""Media-free F-only binding controls; no retained rows or original input."""
import ctypes as C
from types import SimpleNamespace

from f_bridge import Bridge, FIELD, Ref, Refused, ROLES, Scalar, Value, Request, STOP
from f_services import emit, service
from projection import FRAMES
from sample import require


def fresh(row='9E_0026'):
    b=Bridge.__new__(Bridge)
    b.row=row
    b.runner=SimpleNamespace(linear=lambda seg,off:16*seg+(off&65535))
    b.ds,b.ss,b.cs,b.bp,b.sp=0x1000,0x1200,0x1400,0x808,0x800
    b.size,b.exit_pop,b.result_width=FRAMES[row]
    b.ram=bytearray(1<<20)
    b.leases,b.null_roles,b.generation,b.pending={},{},0,[]
    b.stop,b.error,b.high=False,None,0
    b.calls={(0,1):4}
    return b


def refused(fn):
    try:
        fn()
    except Refused:
        return
    raise RuntimeError('F accepted bad grant')


def main():
    b=fresh()
    a=b.mint(0x10000010,'NODE')
    same_ram=b.mint(0x10010000,'NODE')
    require(b.address(0x1000,16)==b.address(0x1001,0),'expected physical alias')
    require(not service(b,'SAME_REFERENCE',Request(object=a,other=same_ram)).scalar.value,
            'F collapsed distinct saved pairs')
    require(service(b,'SAME_REFERENCE',Request(object=a,other=a)).scalar.value==1,'F exact pair')
    refused(lambda:b.lease(a,('RECORD',)))
    refused(lambda:b.lease(Ref(a.token,ROLES.index('RECORD')),('RECORD',)))
    nil=b.mint(0,'NODE')
    refused(lambda:b.lease(nil,('NODE',)))
    require(b.field_address('NODE_NEXT',nil,0,True)[1:]==(0,5),'F unchecked zero view')
    require(b.mint(0,'NODE',zero=True).token,'F zero address lost its view')
    b.generation+=1
    refused(lambda:b.lease(a,('NODE',)))
    refused(lambda:b.field_address('CURSOR_LOCAL',Ref(),1))
    refused(lambda:b.field_address('MODE_ARG',Ref(),0,True))
    refused(lambda:emit(b,Request(), 'b:first'))
    refused(lambda:emit(b,Request(first=Scalar(0,2)), 'b:first'))
    refused(lambda:emit(b,Request(first=Scalar(256,1)), 'b:first'))
    refused(lambda:emit(b,Request(key=Scalar(0,1)), 'b:first'))
    refused(lambda:b.call(0,1,4,4))
    for delta, want in ((-2,0x4567),(8,0xabcd)):
        c=fresh()
        off=c.sp+delta
        c.store(c.ss,off,4,0x4567abcd)
        ptr=c.mint(0x4567abcd,'NODE',(c.ss,off))
        c.push_ref(ptr,('NODE',))
        require(c.fetch(c.ss,c.sp,2)==want and c.fetch(c.ss,c.sp+2,2)==0x4567,'F ordered alias')
        c.pending.reverse()
        refused(lambda:c.call(0,1,4,4))
    b.stop=True
    require(b._step(None)==STOP and b._write(None,FIELD.index('CURSOR_LOCAL'),Ref(),0,C.pointer(Value()))==STOP,
            'F stop is not sticky')
    print('Pack F: exact alias, role, nil/zero, stale, grant, width, pending and sticky controls passed')


if __name__=='__main__':
    main()
