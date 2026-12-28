"""Pack B test bridge. The typed DLL cannot see DOS addresses or registers."""
import ctypes as C
from dataclasses import dataclass
from pathlib import Path
import re

from fields import FIELDS, FRAME

U8, U16, U32 = C.c_uint8, C.c_uint16, C.c_uint32
OK, STOP, UNSUPPORTED = 0, 1, 2


class Ref(C.Structure):
    _fields_ = [('identity', U32)]


class Place(C.Structure):
    _fields_ = [('object', Ref), ('index', C.c_int32), ('field', C.c_int)]


class Cell(C.Structure):
    _fields_ = [('ref', Ref), ('word', U16), ('byte', U8), ('reserved', U8)]


class Request(C.Structure):
    _fields_ = [('subject', Ref), ('other', Ref), ('value', U16), ('amount', U16),
                ('key', U8), ('a', U8), ('b', U8), ('c', U8), ('d', U8), ('label', C.c_int)]


class Reply(C.Structure):
    _fields_ = [('subject', Ref), ('word', U16), ('byte', U8), ('equal', C.c_bool), ('carried', Request)]


ACCESS = C.CFUNCTYPE(C.c_bool, C.c_void_p, Place, C.POINTER(Cell), C.c_bool)
INVOKE = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_int, C.POINTER(Request), C.POINTER(Reply))
WALK = C.CFUNCTYPE(C.c_bool, C.c_void_p)


class Context(C.Structure):
    _fields_ = [('user', C.c_void_p), ('access', ACCESS), ('invoke', INVOKE), ('walk', WALK), ('status', C.c_int)]


class Refused(RuntimeError):
    pass


def need(ok, reason):
    if not ok:
        raise Refused(reason)


def encode(seg, off):
    return ((seg & 65535) << 16) | (off & 65535)


def clone(obj):
    return type(obj).from_buffer_copy(obj)


def enum_names(header, typename):
    body = header.split('} '+typename+';',1)[0].rsplit('typedef enum {',1)[1]
    values = tuple(m[2:] for m in re.findall(r'\bB_[A-Z0-9_]+\b',body))
    need(values and len(values)==len(set(values)) and '=' not in body, 'typed enum ABI')
    return values


HEADER=(Path(__file__).resolve().parents[3]/'src/experimental/spells_pack_b/spells.h').read_text()
FIELD=enum_names(HEADER,'BField')
SERVICE=enum_names(HEADER,'BService')
LABEL=enum_names(HEADER,'BLabel')
ENTRY={
    'bp_38_017f':((Ref,),('MEMBER',)), 'bp_38_1472':((Ref,),('MEMBER',)),
    'bp_38_2866':((Ref,),('MEMBER',)), 'bp_38_1699':((Ref,),('MEMBER',)),
    'bp_38_1168':((Ref,),('MEMBER',)), 'bp_38_2610':((Ref,),('ITEM',)),
    'bp_86_10e9':((U8,),('SPELL_ID',)), 'bp_86_2f99':((U8,),('SPELL_ID',)),
    'bp_86_1190':((U8,),('SPELL_ID',)), 'bp_9e_1656':((Ref,),('INPUT_TEXT',)),
    'bp_9e_10e4':((U8,U8,C.POINTER(U16)),('INPUT_A','SELECTOR','out16')),
    'bp_5e_0123':((Ref,C.POINTER(U8)),('MEMBER','out8')),
    'bp_9e_115c':((C.POINTER(U8),),('out8',)),
}


def configure(lib, entry):
    need(re.search(r'\bbool '+re.escape(entry)+r'\(',HEADER), 'missing declared typed entry')
    types,_=ENTRY.get(entry,((),()))
    fn=getattr(lib,entry)
    fn.argtypes=[C.POINTER(Context),*types]
    fn.restype=C.c_bool


@dataclass(frozen=True)
class Lease:
    reference: int
    role: str
    generation: int
    source: tuple | None


@dataclass(frozen=True)
class Boundary:
    seg: int
    off: int
    pop: int
    sp: int
    ss: int
    ds: int
    bp: int
    target_cs: int
    return_cs: int
    return_ip: int
    pending: tuple
    ram: bytes


class Bridge:
    def __init__(self,runner,row,image,case,calls):
        self.runner=runner
        self.case=case
        self.row=row['id'].removeprefix('OVL_')
        need(self.row in FRAME and self.row in FIELDS,'row outside schema')
        self.calls=calls
        self.ram,self.initial,self.return_pc=runner.entry(row,image,case)
        self.ds,self.ss,self.cs=[self.initial[k] for k in ('ds','ss','cs')]
        self.targets={(x['seg'],x['off']):x['load'] if x['far'] else self.cs for x in row['calls']}
        self.high=self.initial['ax']>>8
        self.sp=self.initial['sp']
        self._stack(self.initial['bp'])
        self.bp=self.sp
        self.size,self.exit_pop=FRAME[self.row]
        self.sp=(self.sp-self.size)&65535
        self.steps=[]
        self.pending=[]
        self.generation=0
        self.leases={}
        self.null_roles={}
        self.last_result=None
        self.attachment_compare=0
        self.opcount={}
        self.ticket=None
        self.walks=0
        self.error=None
        self.stop=False
        self.returned=None
        self.result=None
        self.cbs=ACCESS(self._access),INVOKE(self._invoke),WALK(self._walk)
        self.ctx=Context(None,*self.cbs,OK)

    def address(self,seg,off):
        p=self.runner.linear(seg,off)
        need(0<=p<len(self.ram),'outside bounded DOS memory')
        return p

    def fetch(self,seg,off,width=1):
        return int.from_bytes(bytes(self.ram[self.address(seg,off+i)] for i in range(width)),'little')

    def store(self,seg,off,width,value):
        targets=tuple(self.address(seg,off+i) for i in range(width))
        data=value.to_bytes(width,'little')
        need(len(set(targets))==width,'write aliases itself')
        before=bytes(self.ram[i] for i in targets)
        for loc,old,new in zip(targets,before,data,strict=True):
            if old!=new:
                self.ram[loc]=new

    def _stack(self,value):
        self.sp=(self.sp-2)&65535
        self.store(self.ss,self.sp,2,value)

    def push(self,value):
        self._stack(value)
        self.pending.append(self.sp)

    def byte_arg(self,value):
        need(0<=value<=255,'byte operand width')
        self.push((self.high<<8)|value)

    def word_arg(self,value):
        self.high=value>>8
        self.push(value)

    def pair(self,raw):
        self.push(raw>>16)
        self.push(raw&65535)

    def pair_from(self,seg,off,expected=None):
        # Validate the logical source before committing, then read and push in
        # DOS order. These are separate reads, even if the push aliases off.
        if expected is not None:
            need(self.fetch(seg,off,4)==expected,'staged source is not the granted binding')
        high=self.fetch(seg,off+2,2)
        self.push(high)
        low=self.fetch(seg,off,2)
        self.push(low)
        return encode(high,low)

    def local_pair(self,off):
        self.pair(encode(self.ss,self.bp+off))

    def argument(self,off,width=1):
        return self.fetch(self.ss,self.bp+off,width)

    def local(self,off,width=1):
        return self.fetch(self.ss,self.bp+off,width)

    def mint(self,raw,role,source=None):
        need(role,'untyped reference origin')
        ref=Lease(raw,role,self.generation,source)
        if raw==0:
            self.null_roles[role]=ref
            return Ref(0)
        token=len(self.leases)+1
        self.leases[token]=ref
        return Ref(token)

    def physical(self,token,roles,*,allow_nil=False):
        choices=tuple(roles.split()) if isinstance(roles,str) else roles
        if token.identity:
            grants=(self.leases.get(token.identity),)
        else:
            if allow_nil and not choices:
                return 0
            grants=tuple(self.null_roles.get(name) for name in choices)
        for grant in grants:
            if (grant is not None and grant.role in choices and grant.generation==self.generation and
                    (grant.source is None or self.fetch(*grant.source,4)==grant.reference)):
                return grant.reference
        raise Refused('unbound, wrong-role, stale-generation or rebound reference')

    def field_address(self,name,obj,index,write=False):
        spec=FIELDS[self.row].get(name)
        need(spec is not None,'field not granted to row')
        need(('w' if write else 'r') in spec.mode and 0<=index<spec.count,'field direction/index outside grant')
        off=spec.off+spec.stride*index
        if spec.where=='obj':
            val=self.physical(obj,spec.roles)
            return spec,val>>16,(val+off)&65535
        need(not obj.identity,'object passed to scalar binding')
        if spec.where=='ds':
            return spec,self.ds,off
        if spec.where=='local':
            need(-self.size<=off and off+spec.width<=0,'declared cell outside exchange block')
        else:
            need(6<=off and off+spec.width<=6+self.exit_pop,'declared argument exceeds scope')
        return spec,self.ss,self.bp+off

    def value(self,name,obj=None,index=0):
        spec,seg,off=self.field_address(name,obj or Ref(0),index)
        return self.fetch(seg,off,spec.width)

    def typed_value(self,name):
        spec,seg,off=self.field_address(name,Ref(0),0)
        v=self.fetch(seg,off,spec.width)
        return self.mint(v,spec.yields,(seg,off)) if spec.width==4 else v

    def _effects(self,name,index,value,write):
        # Source-specific provenance for incidental high argument bytes only.
        if self.row=='009E_1656' and not write:
            if name=='NODE_WORD' and self.attachment_compare==1:
                self.attachment_compare=2 if value else 0
            if name=='INPUT_VALUE' and self.attachment_compare==2:
                self.high=value>>8
                self.attachment_compare=0
        if self.row=='0086_295B':
            if not write and name=='RAY_OUTBOUND' and index<2:
                self.high=value>>8
            if not write and name=='RAY_CATEGORY':
                self.high=0
        if self.row=='0086_266B':
            if not write and name=='CANDIDATE_CODE':
                self.high=0
            if write and name=='LOCAL_A' and self.opcount.get('ROLL')==1:
                self.high=(2*(self.last_result['ax']&255)+1)>>8
        if self.row=='0086_151B' and name=='TARGET_SLOT':
            self.high=0

    def _access(self,_user,place,data,write):
        if self.error or self.stop:
            return False
        try:
            need(0<=place.field<len(FIELD),'unknown field')
            name=FIELD[place.field]
            spec,seg,off=self.field_address(name,place.object,place.index,write)
            detached=data.contents
            channels={1:detached.byte,2:detached.word,4:detached.ref.identity}
            need(detached.reserved==0 and not any(v for k,v in channels.items() if k!=spec.width),
                 'dirty data outside declared width')
            if write:
                raw=self.physical(detached.ref,spec.stores) if spec.width==4 and detached.ref.identity else channels[spec.width]
                self.store(seg,off,spec.width,raw)
            else:
                need(not channels[spec.width],'nonempty destination cell')
                raw=self.fetch(seg,off,spec.width)
                if spec.width==1:
                    detached.byte=raw
                elif spec.width==2:
                    detached.word=raw
                else:
                    detached.ref=self.mint(raw,spec.yields,(seg,off))
            self._effects(name,place.index,raw,write)
            return True
        except Exception as exc:
            self.error=str(exc) if isinstance(exc,Refused) else type(exc).__name__
            return False

    def _invoke(self,_user,op,inputs,outputs):
        if self.error or self.stop:
            return UNSUPPORTED
        try:
            from services import service
            need(0<=op<len(SERVICE),'unknown semantic service')
            q=clone(inputs.contents)
            need(0<=q.label<len(LABEL),'unknown service label')
            label=LABEL[q.label]
            tag=SERVICE[op]
            self.opcount[tag]=self.opcount.get(tag,0)+1
            result=Reply()
            service(self,tag,label,q,result)
            outputs[0]=result
            return STOP if self.stop else OK
        except Exception as exc:
            self.error=str(exc) if isinstance(exc,Refused) else type(exc).__name__
            return UNSUPPORTED

    def _walk(self,_user):
        self.walks+=1
        if self.walks>self.runner.long_run_limit({'id':'OVL_'+self.row}):
            self.error='typed walk bound'
        return not self.error and not self.stop

    def call(self,seg,off,pop,ret):
        need(not self.error and not self.stop,'service after terminal boundary')
        need(self.calls.get((seg,off))==pop,'target or consumed bytes not in row ABI')
        need(len(self.pending)>=pop//2 and self.pending==[(self.sp+2*i)&65535
             for i in range(len(self.pending)-1,-1,-1)],'malformed pending shape')
        load=self.targets[seg,off]
        if seg:
            need(self.fetch(self.cs,ret-2,2)==load,'loaded helper binding changed')
        self._stack(self.cs)
        self._stack(ret)
        self.steps.append(Boundary(seg,off,pop,self.sp,self.ss,self.ds,self.bp,load,self.cs,ret,
                                   tuple(self.pending),bytes(self.ram)))
        ordinal=len(self.steps)
        need(ordinal<=4096,'typed helper limit')
        if ordinal==self.case['stop']:
            self.stop=True
            return None
        updated=dict(self.initial,bp=self.bp,sp=self.sp)
        self.runner.stub(self.case,ordinal,self.ram,updated,pop,'far')
        need(updated['ip']==ret and updated['cs']==self.cs and updated['bp']==self.bp,'helper did not return to binding')
        self.sp=updated['sp']
        self.high=updated['ax']>>8
        self.last_result=updated
        self.generation+=1
        if pop:
            del self.pending[-pop//2:]
        return updated

    def run(self,lib,entry):
        types,names=ENTRY.get(entry,((),()))
        args=[]
        result=None
        for kind,name in zip(types,names,strict=True):
            if name in ('out8','out16'):
                result=U8() if name=='out8' else U16()
                args.append(C.byref(result))
            else:
                v=self.typed_value(name)
                need(isinstance(v,Ref)==(kind is Ref),'entry projection type')
                args.append(v)
        returned=getattr(lib,entry)(C.byref(self.ctx),*args)
        if self.error:
            return 1
        if not returned:
            if self.ctx.status==STOP and self.stop:
                return 2
            self.error='typed refusal or inconsistent terminal status'
            return 1
        need(self.ctx.status==OK and not self.stop,'body returned from stopped helper')
        need(self.size or not self.pending,'frameless body returned with remaining operands')
        need(self.ticket is None,'normal exit left unresolved typed carry')
        ip,cs=self.local(2,2),self.local(4,2)
        need(self.runner.linear(cs,ip)==self.return_pc,'typed caller return changed')
        self.returned=dict(ip=ip,cs=cs,bp=self.local(0,2),ss=self.ss,ds=self.ds,
                           sp=(self.bp+6+self.exit_pop)&65535)
        if result is not None:
            self.result=(255 if isinstance(result,U8) else 65535,result.value)
        return 0

    def compare(self,status,other,expected_pending):
        want_status,events,regs,ram=other
        if status!=want_status:
            return 'status'
        if len(self.steps)!=len(events) or len(events)!=len(expected_pending):
            return 'helper length'
        for i,(b,ref,slots) in enumerate(zip(self.steps,events,expected_pending,strict=True),1):
            seg,off,st,mem,kind,pop,size=ref
            if (b.seg,b.off,b.pop,b.target_cs,b.off,b.sp,b.ss,b.ds,b.bp)!=(
                    seg,off,pop,st['cs'],st['ip'],st['sp'],st['ss'],st['ds'],st['bp']) or kind!='far' or size:
                return f'helper target/ABI/frame {i}'
            if b.pending!=slots:
                return f'pending argument slot set {i}'
            if (self.runner.word(mem,b.ss,b.sp),self.runner.word(mem,b.ss,b.sp+2))!=(b.return_ip,b.return_cs):
                return f'helper return cell {i}'
            for off0 in slots:
                if self.runner.word(mem,b.ss,off0)!=self.runner.word(b.ram,b.ss,off0):
                    return f'pending argument {i}'
            if mem!=b.ram:
                return f'RAM at helper {i}'
        if self.ram!=ram:
            return 'RAM at exit'
        if self.returned is not None and any(regs[k]!=v for k,v in self.returned.items()):
            return 'caller return binding'
        if self.result is not None and (regs['ax']&self.result[0])!=self.result[1]:
            return 'typed return value'
        return None
