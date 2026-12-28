"""Opt-in typed-boundary differential. No fixture contents or RAM dumps."""
import argparse
import ctypes as C
import hashlib
import json
from pathlib import Path
import subprocess as sp
import sys
import tempfile
import time

from lockcheck import EXPECTED, check_mutation, check_row
from mutations import ROWS as MUTATION_ROWS, source_with_mutation
from projection import CONTRACT, ProjectionError, audit

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SOURCE = ROOT / 'src/experimental/spells_pilot1'
LOCK_PATH = 'tests/experimental/spells_pilot1/locks.json'
LOCK_TUPLES = {
    '38dcf0014b1448419ac53429030c88e1f240dbe26ea010c085fc4c3d6ea1f1f0',
    '6cc03acd6f2b63d995f35e3986bddf6d626b3540d393f9a3849d0c559bce3402',
    'cd1c9cf0502b487ac7975da756b8e7cb23f6f6acf60494e00b8ba59d978950ab',
}


def tracked_input(path):
    file = ROOT / path
    mode = b'100755' if path == 'tools/overlay/overlay_inventory.py' else b'100644'
    if file.is_symlink() or not file.is_file():
        raise ValueError(f'pilot input mode drift: {path}')
    exec_bits = file.stat().st_mode & 0o111
    if (mode == b'100755' and not exec_bits & 0o100) or (mode == b'100644' and exec_bits):
        raise ValueError(f'pilot input mode drift: {path}')
    commit = sp.check_output(['git','ls-tree','-z','HEAD','--',path],cwd=ROOT)
    entries = sp.check_output(['git','ls-files','--stage','-z','--',path],cwd=ROOT)
    oid = sp.check_output(['git','hash-object','--no-filters','--',path],cwd=ROOT).strip()
    suffix = b'\t' + path.encode() + b'\0'
    if commit != mode + b' blob ' + oid + suffix or entries != mode + b' ' + oid + b' 0' + suffix:
        raise ValueError(f'pilot tracked input blob or mode drift: {path}')
    return file.read_bytes()


LOCK_BYTES = tracked_input(LOCK_PATH)
if hashlib.sha256(LOCK_BYTES).hexdigest() not in LOCK_TUPLES:
    raise ValueError('unrecognized or mixed pilot input tuple')
LOCKS = json.loads(LOCK_BYTES)


def pinned(path, digest):
    name=Path(path)
    if name.is_absolute() or '..' in name.parts:
        raise ValueError('input lock must be checkout-relative')
    file=(ROOT/name).resolve(strict=True)
    if not file.is_relative_to(ROOT):
        raise ValueError('locked checkout input escapes the checkout')
    raw=file.read_bytes()
    if hashlib.sha256(raw).hexdigest()!=digest:
        raise ValueError(f'input pin mismatch: {path}')
    return raw


if set(LOCKS['rows'])!=set(EXPECTED):
    raise ValueError('source-lock IDs differ from the pilot selection')
for name,digest in LOCKS['inputs'].items():
    if hashlib.sha256(tracked_input(name)).hexdigest()!=digest:
        raise ValueError(f'pilot inherited input drift: {name}')
for row in LOCKS['rows'].values():
    for field,seal in (('source','source_sha256'),('fixture','fixture_sha256')):
        path = row[field]
        if hashlib.sha256(tracked_input(path)).hexdigest()!=row[seal]:
            raise ValueError(f'pilot locked row input drift: {path}')
sys.path.insert(0,str(ROOT/'tests/recovered'))
import check_dos16_handlers as runner

class Far(C.Structure):
    _fields_ = [('off', C.c_uint8 * 2), ('seg', C.c_uint8 * 2)]

class Request(C.Structure):
    _fields_ = [('subject', Far), ('amount', C.c_uint16),
                ('id', C.c_uint8), ('a', C.c_uint8), ('b', C.c_uint8), ('c', C.c_uint8)]

class Reply(C.Structure):
    _fields_ = [('value', C.c_uint16), ('amount_after_service', C.c_uint16)]

INVOKE = C.CFUNCTYPE(C.c_bool, C.c_void_p, C.c_uint, C.POINTER(Request), C.POINTER(Reply))
BIND = C.CFUNCTYPE(C.c_void_p, C.c_void_p, C.c_uint)
RESOLVE = C.CFUNCTYPE(C.c_bool, C.c_void_p, C.c_uint, C.POINTER(Far))
CLEAR = C.CFUNCTYPE(C.c_bool, C.c_void_p)
OPAQUE = C.CFUNCTYPE(C.c_bool, C.c_void_p, Far, C.c_bool, C.POINTER(C.c_uint16))
USE_OBJECTS = C.CFUNCTYPE(C.c_int, C.c_void_p)
MEMBER, CHARM, WINDOW, ARG_BYTE, OUT_BYTE = range(1, 6)
EXTENT = {MEMBER:0x11d, CHARM:4, WINDOW:16, ARG_BYTE:1, OUT_BYTE:1}


def configure_bridge(lib):
    lib.pilot_with_objects.argtypes = [USE_OBJECTS]
    lib.pilot_with_objects.restype = C.c_int
    lib.pilot_import_object.argtypes = [C.c_void_p,C.c_uint,C.c_void_p,C.c_size_t]
    lib.pilot_import_object.restype = C.c_void_p
    lib.pilot_export_object.argtypes = [C.c_void_p,C.c_uint,C.c_void_p,C.c_size_t]
    lib.pilot_export_object.restype = C.c_bool

class Context(C.Structure):
    _fields_ = [('user', C.c_void_p), ('invoke', INVOKE), ('bind', BIND),
                ('resolve', RESOLVE), ('clear_pair', CLEAR), ('opaque_word', OPAQUE)]

def far(off, seg):
    return Far((off & 255, off >> 8), (seg & 255, seg >> 8))

def halves(value):
    return int.from_bytes(bytes(value.off), 'little'), int.from_bytes(bytes(value.seg), 'little')

def pa(seg, off):
    return ((seg << 4) + (off & 0xffff)) & 0xfffff

LOCAL = {0x0400:0, 0x0775:0x16, 0x0c4b:6, 0x12fb:0, 0x1490:2,
         0x28bf:0x1a, 0x14c7:2, 0x2892:0x0a, 0x2e02:0x0a, 0x2ee5:0x0e}

class OutsideScope(RuntimeError):
    pass

class TypedAdapter:
    def __init__(self, row, image, case):
        self.row, self.case = row, case
        self.ram, self.initial, _ = runner.entry(row, image, case)
        self.ds, self.ss, self.cs = [self.initial[k] for k in ('ds','ss','cs')]
        self.views = {}
        self.objects = None
        self.character_value = None
        self.staged_attach = None
        self.staged_key = None
        self.sp, self.steps = self.initial['sp'], []
        self.abi, self.lossy, self.external, self.live_reads = set(), set(), set(), set()
        self.pending = []
        self.errors = []
        self.stopped = False
        self.stack_word(self.initial['bp'], True)
        self.bp = self.sp
        self.sp = (self.sp - LOCAL[row['start']]) & 0xffff
        self.regs = dict(self.initial)
        self.cb = (INVOKE(self.callback), BIND(self.bind_cb), RESOLVE(self.resolve_cb),
                   CLEAR(self.clear_cb), OPAQUE(self.opaque_cb))
        self.ctx = Context(None, *self.cb)

    def maintain_read(self, p):
        self.live_reads.add(p)
        if p in self.lossy:
            self.errors.append('live read of unmodeled byte-push high half')

    def rd(self, seg, off, live=True):
        a = pa(seg, off)
        if live: self.maintain_read(a)
        return self.ram[a]

    def rw(self, seg, off, live=True):
        a, b = pa(seg, off), pa(seg, off+1)
        if live:
            self.maintain_read(a)
            self.maintain_read(b)
        return self.ram[a] | self.ram[b] << 8

    def wr(self, seg, off, value):
        a = pa(seg, off)
        self.external.add(a)
        self.ram[a] = value & 255

    def ww(self, seg, off, value):
        a, b = pa(seg, off), pa(seg, off+1)
        self.external.update((a,b))
        self.ram[a] = value & 255
        self.ram[b] = (value >> 8) & 255

    def fp(self, seg, off):
        return far(self.rw(seg, off), self.rw(seg, off+2))

    def stack_word(self, word, full):
        self.sp = (self.sp - 2) & 0xffff
        a, b = pa(self.ss, self.sp), pa(self.ss, self.sp+1)
        self.abi.update((a,b))
        self.ram[a] = word & 255
        self.ram[b] = (word >> 8) & 255
        if full: self.lossy.discard(b)
        else: self.lossy.add(b)
        self.lossy.discard(a)

    def push(self, word, full=False):
        self.stack_word(word, full)
        self.pending.append((self.sp, full))

    def pair(self, value):
        off, seg = halves(value)
        self.push(seg, True)
        self.push(off, True)

    def local(self, index):
        self.pair(far((self.bp-index)&0xffff, self.ss))

    def text(self, offs, ret):
        self.pair(far(offs, self.cs))
        return self.call(0x0af8, 0x0b0b, 4, ret)

    def call(self, seg, off, pops, ret):
        if not any(c['seg']==seg and c['off']==off and c['args']==pops for c in self.row['calls']):
            raise OutsideScope('logical helper not in scoped ABI binding')
        self.stack_word(self.cs, True)
        self.stack_word(ret, True)
        snapshot = (seg, off, self.sp, tuple(self.pending), bytes(self.ram), set(self.abi)-self.external)
        self.steps.append(snapshot)
        ordinal = len(self.steps)
        if self.case['stop'] == ordinal:
            self.stopped = True
            return None
        state = dict(self.regs, sp=self.sp)
        runner.stub(self.case, ordinal, self.ram, state, pops, 'far')
        # Stub memory writes are observable, including if they touch ABI scratch.
        for when, start, encoded in self.case['pokes']:
            if when == ordinal:
                for a in range(start, start+len(encoded)//2):
                    self.external.add(a)
                    self.lossy.discard(a)
        self.sp, self.regs = state['sp'], state
        if pops:
            del self.pending[-(pops//2):]
        return state['ax']

    def span(self, seg, off, size):
        p = pa(seg, off)
        if p + size > len(self.ram) or (off & 0xffff)+size > 0x10000:
            raise OutsideScope('typed view spans a wrap boundary')
        return tuple(range(p,p+size))

    def gather(self, slot, seg, off, read=(), write=()):
        if slot in self.views:
            raise OutsideScope('typed object rebound without committing its lease')
        addresses = self.span(seg,off,EXTENT[slot])
        for i in read:
            self.maintain_read(addresses[i])
        baseline = bytes(self.ram[a] for a in addresses)
        address = self.lib.pilot_import_object(self.objects,slot,baseline,len(addresses))
        if not address:
            raise OutsideScope('declared object import refused')
        self.views[slot] = (addresses, baseline, frozenset(write))
        return address

    def commit_views(self):
        """Close borrows; scatter only byte deltas, never a saved whole span."""
        dirty, protected = {}, set()
        for slot,(addresses,before,writable) in self.views.items():
            result = (C.c_uint8*len(addresses))()
            if not self.lib.pilot_export_object(self.objects,slot,result,len(addresses)):
                raise OutsideScope('declared object export refused')
            # Preserve r1's external obligations even for a same-value store.
            # Authorization is not a prediction of the actual dirty bytes.
            protected.update(addresses[i] for i in writable)
            for i,(old,new) in enumerate(zip(before,result,strict=True)):
                if old == new:
                    continue
                a = addresses[i]
                if i not in writable:
                    raise OutsideScope('dirty byte outside declared write lease')
                if a in dirty or self.ram[a] != old:
                    raise OutsideScope('conflicting dirty alias; resampling required')
                dirty[a] = new
        for a,v in dirty.items():
            self.ram[a] = v
        self.external.update(protected)
        self.views.clear()

    def view(self, b):
        if b == 12:
            start=self.row['start']; ro={0x0c4b:(4,),0x2e02:(5,),0x2ee5:(5,)}.get(start,())
            wo={0x0400:(15,),0x0775:(9,),0x0c4b:(4,)}.get(start,())
            return self.gather(WINDOW,self.ds,0x6816,ro,wo)
        if b == 13:
            return self.gather(OUT_BYTE,self.ss,self.bp-1,(0,))
        o,s=halves(self.fp(self.ss,self.bp+(0xc if b <= 5 else 8)))
        if 1 <= b <= 5:
            field={1:0x10e,2:0x10e,3:0x84,4:0x84,5:0x10f}[b]
            return self.gather(MEMBER,s,o,(field,) if b in (1,3) else (), (field,) if b in (2,4,5) else ())
        if b in (6,7): return self.gather(CHARM,s,o,(3,) if b==6 else (), (3,) if b==7 else ())
        if b in (8,9): return self.gather(ARG_BYTE,s,o+3,(0,) if b==8 else (), (0,) if b==9 else ())
        raise OutsideScope('unknown typed binding')

    def bind_cb(self, _, b):
        try:
            self.commit_views()
            return self.view(b)
        except Exception as e:
            self.errors.append(str(e))
            return None

    def resolve_cb(self, _, which, out):
        try:
            self.commit_views()
            if which == 1:
                if self.character_value is None or halves(out[0]) != self.character_value:
                    raise OutsideScope('typed character token differs from prior binding')
                out[0] = self.fp(self.ss,self.bp+0xc)
                self.character_value = halves(out[0])
            elif which == 2:
                out[0] = self.fp(self.ds,0x6c95)
            else:
                raise OutsideScope('unknown far binding')
            return True
        except Exception as e:
            self.errors.append(str(e))
            return False

    def clear_cb(self, _):
        try:
            self.commit_views()
            co,cs=halves(self.fp(self.ss,self.bp+0xc))
            o,s=halves(self.fp(cs,co+0x108))
            self.ww(s,o+0xa,0)
            self.ww(s,o+0xc,0)
            return True
        except Exception as e:
            self.errors.append(str(e))
            return False

    def opaque_cb(self, _, f, write, value):
        try:
            self.commit_views()
            o,s=halves(f)
            if write:
                self.ww(s,o+0x30,value[0])
            else:
                value[0]=self.rw(s,o+0x30)
            return True
        except Exception as e:
            self.errors.append(str(e))
            return False

    def callback(self, _, op, request, out):
        try:
            self.commit_views()
            answer=self.request(op, request.contents)
            if answer is None: return False
            out[0]=Reply(*answer) if isinstance(answer,tuple) else Reply(answer,0)
            return True
        except Exception as e:
            self.errors.append(str(e))
            return False

    def preceding_pushes(self, words):
        return {pa(self.ss,self.sp-i) for i in range(1,2*words+1)}

    def storage_pair(self, value, seg, off):
        # The retained push of the segment precedes sampling the offset word.
        # These locked layouts do not alias it; refuse any new layout that does.
        if {pa(seg,off),pa(seg,off+1)} & self.preceding_pushes(1):
            raise OutsideScope('source offset aliases preceding segment push')
        self.pair(value)

    def request(self, op, q):
        P,L,F,B = self.pair,self.local,self.call,self.push
        def character():
            self.storage_pair(q.subject,self.ss,self.bp+0xc)
        def global_target():
            self.storage_pair(q.subject,self.ds,0x6c95)
        if op==1: return F(0xba,0x23db,0,0x04b1)
        if op==2: character(); B(q.id); L(4); return F(0xba,0x2199,10,0x078e)
        if op==3: character(); B(q.id); L(0x15); return self.text(0x0764,0x07aa)
        if op==4: return F(0,0x0058,10,0x07ae)
        if op==5: character(); B(q.id); P(far(0,0)); return F(0xb0,0x002a,10,0x07c7)
        if op==6: character(); L(5); return self.text(0x0c46,0x0c86)
        if op==7: B(q.a); B(q.b); return F(0xba,0x16ec,12,0x0c91)
        if op==8:
            o,s=halves(self.fp(self.ss,self.bp+8))
            sources={pa(s,o+3),*(pa(self.ss,self.bp+8+i) for i in range(4))}
            if sources & self.preceding_pushes(3):
                raise OutsideScope('12FB late source aliases earlier argument pushes')
            character(); B(q.id); B(q.a); B(q.amount,True); return F(0,0x001f,10,0x1317)
        if op==9: character(); B(q.a); B(q.b); return F(0xb0,0x0089,8,0x132c)
        if op==10: character(); return F(0xba,0x234a,4,0x133b)
        if op==11: B(q.id); return F(0,0x0000,2,0x14e5)
        if op==12: character(); B(q.a); B(q.b); return F(0x03e0,0x007f,8,0x28de)
        if op==13: character(); B(q.id); L(0x1a); return self.text(0x28a5,0x28f6)
        if op==14: return F(0xb0,0x0057,10,0x28fb)
        if op==16:
            B(q.id); B(0); B(0)
            # The original samples the current ID again after staging notice inputs.
            B(self.rd(self.ds,0x681b)); return F(0xba,0x26c2,2,0x14e0)
        if op==18:
            B(q.amount,True)
            held = self.pending[-1]
            B(q.a); B(q.b); rolled=F(0xb0,0x004d,4,0x14ee)
            if rolled is None:
                return None
            if not self.pending or self.pending[-1] != held or held != (self.sp,True):
                raise OutsideScope('roll did not leave the carried amount in its bound slot')
            # An outside call can physically poke the carried amount. Return its
            # current value as part of one semantic reply, not KEEP/TAKE services.
            carried=self.rw(self.ss,self.sp)
            self.pending.pop(); self.sp=(self.sp+2)&0xffff
            return rolled,carried
        if op==20: B(q.amount,True); B(q.c); L(1); return self.text(0x14c6,0x1506)
        if op==21: return F(0,0x08c3,14,0x150a)
        if op==23:
            if q.id != self.staged_key:
                raise OutsideScope('typed key differs from the entry binding')
            B(q.a); L(0xa); return self.text(0x2888,0x28b4)
        if op==24: return F(0,0x2764,8,0x28b8)
        if op==25: global_target(); B(q.id); return F(0xb0,0x006b,6,0x2e18)
        if op==26: B(q.id); B(q.a); B(q.b); B(q.amount); B(q.c); L(0xa); return self.text(0x2df8,0x2e3b)
        if op==27: return F(0,0x08c3,14,0x2e3f)
        if op==28: global_target(); B(q.a); B(q.b); L(1); return F(0xb0,0x007a,12,0x2f03)
        if op==29: global_target(); L(0xd); return self.text(0x2ed9,0x2f1e)
        if op==30: B(q.a); B(q.b); return F(0xba,0x16ec,12,0x2f29)
        if op==31:
            if pa(self.ds,0x681b) in self.preceding_pushes(3):
                raise OutsideScope('2EE5 late ID aliases earlier argument pushes')
            if self.staged_attach is not None:
                raise OutsideScope('attachment subject staged twice')
            global_target(); B(q.a)
            self.staged_attach=(halves(q.subject),tuple(self.pending[-3:]))
            B(q.id); return F(0,0x07d6,2,0x2f3c)
        if op==32:
            if self.staged_attach != (halves(q.subject),tuple(self.pending[-3:])):
                raise OutsideScope('attachment subject differs from staged typed binding')
            if pa(self.ss,self.bp-1) in self.preceding_pushes(1):
                raise OutsideScope('2EE5 late out byte aliases preceding amount push')
            self.staged_attach=None
            # Do not rewrite or recover the physical pending pair from the
            # semantic identity. Reply pokes to its existing words stay live.
            B(q.amount,True); B(q.a); B(q.b); return F(0xb0,0x0052,12,0x2f49)
        raise OutsideScope('unsupported pilot operation')

    def entry_args(self):
        args=[]; kind=[]; add=lambda v,k: (args.append(v),kind.append(k))
        start=self.row['start']; u=C.c_uint8; ptr=C.c_void_p
        if start==0x0400:
            selector=self.rd(self.ss,self.bp+6)
            a,ds=halves(self.fp(self.ss,self.bp+8)); charm=self.gather(CHARM,ds,a,(3,))
            o,s=halves(self.fp(self.ss,self.bp+0xc))
            member=self.gather(MEMBER,s,o,() if selector else (0x10e,), (0x10e,) if selector else ())
            add(member,ptr); add(charm,ptr); add(selector,u)
        if start in (0x0775,0x0c4b,0x12fb,0x28bf):
            initial=self.fp(self.ss,self.bp+0xc)
            self.character_value=halves(initial)
            add(initial,Far)
        if start in (0x0c4b,0x28bf):
            o,s=halves(self.fp(self.ss,self.bp+8))
            address=self.gather(ARG_BYTE,s,o+(3 if start==0x0c4b else 4),
                                (0,) if start==0x0c4b else (), (0,) if start==0x28bf else ())
            add(address,ptr)
        if start==0x12fb:
            a,s=halves(self.fp(self.ss,self.bp+8)); add(self.rd(s,a+3),u)
        if start==0x1490:
            # The original's private loop bytes remain projected only where
            # they cannot alias the typed window.
            loc={pa(self.ss,self.bp-i) for i in (1,2)}
            if loc & set(self.span(self.ds,0x6816,16)):
                raise OutsideScope('1490 loop scratch aliases its typed DS view')
            flags=self.rd(self.ds,0x6819)
            if flags & 1:
                self.abi.add(pa(self.ss,self.bp-2))
                if self.rd(self.ds,0x681c): self.abi.add(pa(self.ss,self.bp-1))
            add(self.gather(WINDOW,self.ds,0x6816,(0,2,3,6),(0,2)),ptr)
        if start==0x14c7: add(self.rd(self.ds,0x681b),u)
        if start==0x2892:
            self.staged_key=0x2a
            self.push(self.staged_key)
            o,s=halves(self.fp(self.ds,0x5d92))
            add(self.gather(MEMBER,s,o,(0x10e,)),ptr)
        if start==0x2e02: add(self.fp(self.ds,0x6c95),Far)
        return args,kind

    def run(self, lib):
        self.lib=lib
        ep=getattr(lib,'pilot_'+self.row['id'].removeprefix('OVL_').lower())

        @USE_OBJECTS
        def enter(objects):
            self.objects=objects
            try:
                args,kind=self.entry_args()
                ep.argtypes=[C.POINTER(Context),*kind]; ep.restype=C.c_bool
                ok=ep(C.byref(self.ctx),*args)
                if self.errors:
                    return -1
                self.commit_views()
                if ok == self.stopped:
                    raise OutsideScope('typed return/stop disagrees with adapter')
                return 0 if ok else 2
            except Exception as e:
                self.errors.append(str(e))
                return -1
            finally:
                self.views.clear()
                self.objects=None

        status=lib.pilot_with_objects(enter)
        if self.errors:
            raise OutsideScope(self.errors[0])
        if status not in (0,2):
            raise OutsideScope('declared-object entry failed')
        return status

def reference_run(row, case, image, fn):
    ram, regs, _=runner.entry(row,image,case)
    memory=(C.c_uint8*runner.RAM_SIZE).from_buffer(ram)
    state=runner.Cpu(**regs); events=[]
    pops={(x['seg'],x['off']):x['args'] for x in row['calls']}
    @runner.CALLBACK
    def outside(_ctx, seg, off, _ram, cpu):
        state_now={k:getattr(cpu[0],k) for k in runner.REGS}
        events.append((seg,off,dict(state_now),bytes(memory),'far',pops.get((seg,off),-1),0))
        ordinal=len(events)
        if ordinal==case['stop'] or (seg,off) not in pops: return 0
        runner.stub(case,ordinal,ram,state_now,pops[seg,off],'far')
        for k,v in state_now.items():setattr(cpu[0],k,v)
        return 1
    status=fn(memory,runner.RAM_SIZE,C.byref(state),outside,None)
    return status,events,{k:getattr(state,k) for k in runner.REGS},bytes(memory)

def equal_live(a,b,abi):
    if a==b:return True
    try:
        import numpy as np
        aa=np.frombuffer(a,dtype=np.uint8);bb=np.frombuffer(b,dtype=np.uint8)
        return all(int(x) in abi for x in np.flatnonzero(aa!=bb))
    except ImportError:
        return all(i in abi for i in range(len(a)) if a[i]!=b[i])

def project(adapter, status, expected, final, boundary_status):
    if status!=boundary_status:return 'exit status'
    if len(adapter.steps)!=len(expected):return 'ordered helper count'
    for i,(actual,ref) in enumerate(zip(adapter.steps,expected),1):
        seg,off,sp0,pending,mem,abi=actual
        rseg,roff,regs,rmem,kind,args,_=ref
        if (seg,off,sp0)!=(rseg,roff,regs['sp']) or kind!='far':return f'helper target or frame {i}'
        for off0,full in pending:
            a,b=pa(regs['ss'],off0),pa(regs['ss'],off0+1)
            if mem[a]!=rmem[a] or full and mem[b]!=rmem[b]:
                return f'logical helper or pending argument {i}'
        if not equal_live(mem,rmem,abi):return f'external RAM before helper {i}'
    if not equal_live(adapter.ram,final,adapter.abi-adapter.external):return 'final external RAM'
    return None

BUILD_FLAGS=['cc','-std=c11','-O1','-Wall','-Wextra','-Wpedantic','-Werror','-shared','-fPIC']


def build_typed(output, candidate=SOURCE/'typed.c'):
    sp.run(BUILD_FLAGS+['-I',str(SOURCE),str(candidate),str(HERE/'objects.c'),'-o',str(output)],check=True)
    lib=C.CDLL(str(output.resolve()))
    configure_bridge(lib)
    return lib


def build_pair(row, build_dir, mutation):
    candidate=SOURCE/'typed.c'
    if mutation:
        mutated=build_dir/'mutated.c'
        mutated.write_text(source_with_mutation(candidate.read_text(),mutation))
        candidate=mutated
    typed=build_typed(build_dir/'typed.so',candidate)
    retained=build_dir/'retained.so'
    sp.run(BUILD_FLAGS+['-DDOS16_SHIFT_AF=0','-I',str(ROOT/'include'),'-I',str(ROOT/'src/recovered'),
                       str(ROOT/row['source']),'-o',str(retained)],check=True)
    lib=C.CDLL(str(retained))
    ref=getattr(lib,row['symbol'])
    ref.argtypes=[runner.RAM_PTR,C.c_size_t,C.POINTER(runner.Cpu),runner.CALLBACK,C.c_void_p]
    ref.restype=C.c_int
    return typed,ref


def expected_rejection(mutation, ad, entry, events):
    if mutation=='dirty':
        return bool(entry[pa(ad.ss,ad.bp+6)])
    for prev, event in zip(events,events[1:]):
        if event[:2]!=(0xb0,0x0052):
            continue
        if prev[:2]!=(0,0x07d6):
            raise ValueError('attachment control lost the compute boundary')
        out=pa(ad.ss,ad.bp-1)
        return mutation=='subject' or prev[3][out]!=event[3][out]
    return False


def run_row(row, typed, ref, image, stubs, mutation):
    started=time.monotonic()
    counts=dict.fromkeys(('typed_retained_pass','typed_original_pass','retained_original_exact_pass',
                          'unresolved','typed_fail','original_fail','projection_pass','helper_events',
                          'typed_stops','retained_stops','original_stops','ds_eq_ss'),0)
    metrics=dict.fromkeys(('boundaries','words','bytes','high_diff','private_diff','max_mask','read_abi'),0)
    returning,stopped,seen=set(),set(),set()
    details=[]; predicted=[]
    for i,case in enumerate(row['cases']):
        rs,rev,rr,rm=reference_run(row,case,image,ref)
        counts['retained_stops']+=rs==2
        stop=case['stop'] is not None
        try:
            oe,oreg,om=runner.run_original(row,image,stubs,case,stopped if stop else returning)
        except Exception as e:
            counts['original_fail']+=1; details.append([i,'original:'+type(e).__name__])
            continue
        os0=2 if stop else 0  # the registered runner first asserts actual stop/return
        counts['original_stops']+=stop
        if (rs,rev,rr,rm)==(os0,oe,oreg,om):
            counts['retained_original_exact_pass']+=1
        else:
            details.append([i,'retained/original exact boundary differs'])
        ad=TypedAdapter(row,image,case); entry=bytes(ad.ram)
        counts['ds_eq_ss']+=ad.ds==ad.ss
        if mutation and expected_rejection(mutation,ad,entry,oe):
            predicted.append(i)
        try:
            st=ad.run(typed)
        except OutsideScope as e:
            counts['unresolved']+=1; details.append([i,str(e)])
            continue
        counts['typed_stops']+=st==2
        counts['helper_events']+=len(ad.steps)
        rd=project(ad,st,rev,rm,rs); od=project(ad,st,oe,om,os0)
        if rd:
            counts['typed_fail']+=1; details.append([i,'retained:'+rd])
        else:
            counts['typed_retained_pass']+=1
        if od:
            details.append([i,'original:'+od])
        else:
            counts['typed_original_pass']+=1
        try:
            result,targets=audit(row,case,ad,entry,oe,om)
        except ProjectionError as e:
            details.append([i,'projection:'+str(e)])
        else:
            counts['projection_pass']+=1
            for k,n in result.items():
                metrics[k]=max(metrics[k],n) if k=='max_mask' else metrics[k]+n
            seen.update(targets)
    want=runner.instruction_starts(row,image)
    return dict(id=row['id'],source=row['source'],checked=len(row['cases']),original='available',
                seconds=round(time.monotonic()-started,3),expected_starts=len(want),
                returning_starts=len(returning),stopped_starts=len(stopped),
                returning_starts_exact=returning==want,stopped_starts_in_body=stopped<=want,
                all_helpers_seen=seen==set(CONTRACT[row['id']][1]),
                locked_stops=sum(case['stop'] is not None for case in row['cases']),
                **counts,projection=metrics,details=details,mutation=mutation,predicted_rejections=predicted)


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('id',choices=sorted(EXPECTED))
    ap.add_argument('--dos-dir',type=Path,required=True,help='local directory containing registered DOS originals')
    ap.add_argument('--output',type=Path,required=True)
    ap.add_argument('--mutation',choices=MUTATION_ROWS)
    a=ap.parse_args()
    if a.mutation and MUTATION_ROWS[a.mutation]!=a.id:
        ap.error('mutation has a different locked row')
    x=LOCKS['rows'][a.id]
    row=json.loads(pinned(x['fixture'],x['fixture_sha256']))
    pinned(x['source'],x['source_sha256'])
    if (row['id'],row['symbol'],row['source'])!=(a.id,x['symbol'],x['source']):
        raise ValueError('receipt binding mismatch')
    runner.DOS=a.dos_dir
    try:
        image,stubs=runner.original(row)
    except Exception as e:
        raise SystemExit(f'{a.id}: registered original unavailable or failed authentication ({type(e).__name__})') from None
    with tempfile.TemporaryDirectory(prefix='poolrad-pilot1-') as tmp:
        typed,ref=build_pair(row,Path(tmp),a.mutation)
        result=run_row(row,typed,ref,image,stubs,a.mutation)
    line=json.dumps(result)
    with a.output.open('x') as log:
        print(line,file=log)
    print(line,flush=True)
    if a.mutation:
        check_mutation(result,a.mutation)
        return 1  # An authenticated, deliberately rejected candidate is not a passing worker.
    check_row(result,a.id)
    return 0


if __name__=='__main__':
    try:
        sys.exit(main())
    except (ValueError, FileNotFoundError) as e:
        sys.exit(str(e))
