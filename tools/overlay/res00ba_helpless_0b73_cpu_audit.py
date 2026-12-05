#!/usr/bin/env python3
"""Compare resident helplessness and its composed lookup with pinned DOS media."""
import ctypes as ct
from collections import Counter
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack
import subprocess
import argparse
from functools import partial
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_PROT_ALL

from unicorn.x86_const import (
    UC_X86_REG_AX, UC_X86_REG_BX, UC_X86_REG_CX, UC_X86_REG_DX,
    UC_X86_REG_SI, UC_X86_REG_DI, UC_X86_REG_BP, UC_X86_REG_SP,
    UC_X86_REG_CS, UC_X86_REG_IP, UC_X86_REG_DS, UC_X86_REG_ES,
    UC_X86_REG_SS, UC_X86_REG_EFLAGS,
)

from overlay_inventory import find_units, parse_mz
from resident_loader_map import unpack as expand, HEADER_BYTES, relocations

N, START, END, LOOKUP = 1 << 20, 0xb73, 0xbb8, 0x2199
CS, DS, SS = 0x48ba, 0x5100, 0x3200
KEYS=(0x33,0x34,0x35,0x1f)
ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("RES_00BA_0B73",)
SOURCES = ("resident_00ba_helpless_0b73_cpu.c",
           "resident_00ba_sidecar_lookup_2199_cpu.c")

START_SHA = "d825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd"
OVR_SHA = "872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614"
FLAG_BITS = (0, 2, 4, 6, 7, 9, 10, 11, 12, 13, 14)
REGS = (UC_X86_REG_AX, UC_X86_REG_BX, UC_X86_REG_CX, UC_X86_REG_DX,
        UC_X86_REG_SI, UC_X86_REG_DI, UC_X86_REG_BP, UC_X86_REG_SP,
        UC_X86_REG_CS, UC_X86_REG_IP, UC_X86_REG_DS, UC_X86_REG_ES,
        UC_X86_REG_SS, UC_X86_REG_EFLAGS)


class Cpu(ct.Structure):
    _fields_ = [(name, ct.c_uint16) for name in
                "ax bx cx dx si di bp sp cs ip ds es ss flags".split()]


def physical(seg, off):
    return ((seg << 4) + (off & 0xffff)) & (N - 1)


def pinned_input(media):
    exe,ovr=(media/"START.EXE").read_bytes(),(media/"GAME.OVR").read_bytes()
    assert sha256(exe).hexdigest()==START_SHA and sha256(ovr).hexdigest()==OVR_SHA
    image,origin,fill,_=expand(exe)
    base=0xba0
    body=bytes(image[base+START:base+END])
    callee=bytes(image[base+LOOKUP:base+0x2208])
    assert sha256(body).hexdigest()=="873ee7d7b10087ce6d12ee07c80798ae0ac74dc5917ba355222ca6fa3f068ac1"
    assert [HEADER_BYTES+i for i in origin[base+START:base+END]]==list(range(0x17ef,0x1834))
    assert not any(fill[base+START:base+END])
    sites,_=relocations(exe,image)
    assert not set(sites)&set(range(base+START-1,base+END))
    md=Cs(CS_ARCH_X86,CS_MODE_16)
    ins=list(md.disasm(body,START))
    starts={i.address for i in ins}
    callee_starts={i.address for i in md.disasm(callee,LOOKUP)}
    lookup_ins = list(md.disasm(callee, LOOKUP))
    assert len(starts) == 28 and ins[-1].mnemonic == "retf" and ins[-1].op_str == "4"
    assert sum(i.size for i in ins) == len(body)
    assert len(callee_starts) == 37 and sum(i.size for i in lookup_ins) == len(callee) == 111
    assert lookup_ins[-1].mnemonic == "retf"
    assert [(i.address, i.mnemonic) for i in ins if i.mnemonic in ("call", "lcall")] == [(0xb9e, "call")]
    assert not any(i.mnemonic in ("call", "lcall", "int", "in", "out") for i in lookup_ins)
    assert sha256(callee).hexdigest() == "721e86627eac3e72deed41d2a26283e7c95444d99fc4f762a9714b11504dfa9c"
    assert [HEADER_BYTES+i for i in origin[base+LOOKUP:base+0x2208]] == list(range(0x2e15, 0x2e84))
    assert not any(fill[base+LOOKUP:base+0x2208])
    assert not set(sites) & set(range(base+LOOKUP-1, base+0x2208))
    assert [(i.address,i.op_str) for i in ins if i.mnemonic=="call"]==[(0xb9e,"0x2199")]
    assert [(i.mnemonic,i.op_str) for i in md.disasm(image[base+0xb44:base+0xb48],0xb44)]==[
        ("push","cs"),("call","0xb73")]
    units={u["stub_para"]:u for u in find_units(exe[parse_mz(exe)["header_bytes"]:],ovr)}
    for unit,site in ((0x2f,0xcf1),(0x31,0xf60),(0x5e,0x69a),(0x5e,0x896),
                      (0x5e,0xa68),(0x5e,0x144d),(0x5e,0x16e2),(0x5e,0x1fde)):
        u=units[unit]
        at=u["ovr_offset"]+site
        decoded=list(md.disasm(ovr[at:at+5],site))
        assert len(decoded)==1 and decoded[0].mnemonic=="lcall"
        assert decoded[0].op_str=="0xba, 0xb73" and site+3 in u["fixups"]
    return body, callee, starts, callee_starts


def put(m,a,blob):
    for i,b in enumerate(blob):m[(a+i)%N]=b

def state(c):
    return tuple(getattr(c,n) for n,_ in Cpu._fields_)

def read(m,a,n):
    return bytes(m[(a+i)%N] for i in range(n))

def compare(leaf, original, stats, seen, chain, label, *, keys=KEYS, items=(), cap=12, cs=CS, ds=DS, ss=SS,
            sp=0x8000, flags=0x0ed7, member=(0x5800,0x400), cycle=False,
            bad=False, alias=False, node_seg=0x6600, expected=None):
    body, callee, starts, callee_starts = original
    m=bytearray(N)
    put(m,physical(cs,START),body)
    put(m,physical(cs,LOOKUP),callee)
    if bad:put(m,physical(cs,0xb9f),b"\x00\x00")
    put(m,physical(ds,0x286c),bytes(keys))
    put(m,physical(ss,sp),pack("<HHHH",0x2143,0x6521,member[1],member[0]))
    if items:
        put(m,physical(member[0],member[1]+0x7f),pack("<HH",0x200,node_seg))
    else:
        put(m,physical(member[0],member[1]+0x7f),bytes(4))
    for i,item in enumerate(items):
        at=0x200+i*0x20
        nxt=at+0x20 if i+1<len(items) else 0x200 if cycle else 0
        put(m,physical(node_seg,at),bytes([item])+bytes(4)+pack("<HH",nxt,node_seg if nxt else 0))
    a=(ct.c_uint8*N).from_buffer_copy(m)
    b=(ct.c_uint8*N).from_buffer_copy(m)
    initial=Cpu(0xa79c,0x1834,0xabff,0x7123,0x0178,0xefa0,0x5567,sp,cs,START,ds,0x7400,ss,flags)
    em=Uc(UC_ARCH_X86,UC_MODE_16)
    em.mem_map_ptr(0,N,UC_PROT_ALL,ct.addressof(a))
    em.mem_map_ptr(N,0x10000,UC_PROT_ALL,ct.addressof(a))
    for r,v in zip(REGS,state(initial)):em.reg_write(r,v)
    terminal,frames=[],[]
    previous=None
    loops=0

    def hook(uc,loc,_size,_ctx):
        nonlocal previous,loops
        regs=[uc.reg_read(r)&0xffff for r in REGS]
        regs[9]=(loc-(regs[8]<<4))&0xffff
        cpu=Cpu(*regs)
        def stop(status):
            terminal.append((status,state(cpu)))
            uc.emu_stop()
        if (cpu.cs,cpu.ip)==(0x6521,0x2143):return stop(0)
        assert cpu.cs==cs,(label,cpu.cs,cpu.ip)
        if cpu.ip in starts:
            seen.add(cpu.ip)
            if cpu.ip==0xb9e and bad:return stop(2)
        else:
            assert cpu.ip in callee_starts,(label,cpu.ip)
            chain.add(cpu.ip)
            if cpu.ip==LOOKUP:
                loops=0
                frame=unpack("<7H",read(a,physical(cpu.ss,cpu.sp),14))
                assert frame[0:2]==(0xba1,cs)
                assert frame[2:4]==((cpu.bp-6)&0xffff,cpu.ss)
                if not alias:assert frame[5:]==(member[1],member[0])
                frames.append(frame[4])
            if cpu.ip==0x21b9 and previous==0x21f7:
                loops+=1
                if loops>cap:return stop(3)
        previous=cpu.ip

    em.hook_add(UC_HOOK_CODE,hook)
    em.emu_start((cs<<4)+START,N+0x10000,count=15000)
    assert terminal,label
    cpu=Cpu(*state(initial))
    status=leaf(b,N,ct.byref(cpu),cap)
    assert status==terminal[0][0],(label,status,terminal)
    assert state(cpu)==terminal[0][1],(label,state(cpu),terminal)
    assert bytes(a)==bytes(b),label
    if expected is not None:
        assert status==0 and cpu.ax&255==expected,(label,status,cpu.ax)
    if status==0:
        assert len(frames)==4,(label,frames)
        if not alias:assert frames==list(keys)
    stats["cases"]+=1
    stats["lookup_frames"]+=len(frames)
    stats[f"status_{status}"]+=1

def replay(leaf, original):
    stats = Counter()
    seen, chain = set(), set()
    compare_case = partial(compare, leaf, original, stats, seen, chain)

    for mask in range(16):
        items=tuple(key for i,key in enumerate(KEYS) if mask&(1<<i))
        for shape in (items,(0x90,*reversed(items),0x24)):
            compare_case(f"mask-{mask}-{len(shape)}",items=shape,expected=bool(mask))
    for j in range(16):
        flags=2|sum(1<<bit for k,bit in enumerate(FLAG_BITS) if (j+(j<<5))&(1<<k))
        keys=tuple((j*17+i*21)&255 for i in range(4))
        compare_case(f"table-{j}",keys=keys,items=(0x7a,*keys[j%4:]),flags=flags,
                cs=(0x18ba,0x48ba,0x88ba)[j%3],expected=1)
    compare_case("zero key",keys=(0,0,0,0),items=(0,),expected=1)
    compare_case("repeat key",keys=(0x33,)*4,items=(0x33,),expected=1)
    compare_case("cycle",items=(0x90,),cycle=True,cap=3)
    compare_case("match at loop limit",items=(0x33,),cap=0)
    compare_case("bad near binding",bad=True)
    for sp in (0x1a,0x1b,0xfff6,0xfff7):
        compare_case(f"frame-{sp:x}",sp=sp,items=(0x1f,),expected=1)
    compare_case("A20 stack",ss=0xffff,sp=0x100,items=(0x35,),expected=1)
    compare_case("A20 object",member=(0xffff,0xff90),items=(0x34,),expected=1)
    compare_case("cursor aliases table",ds=SS,sp=0x2874,items=(0x33,),alias=True)
    compare_case("head aliases cursor",member=(SS,0x7f79),items=(0x33,),alias=True)
    compare_case("table aliases saved frame",ds=SS,sp=0x286e,items=(0x34,),alias=True)
    assert seen == original[2] and chain == original[3]
    assert stats == {"cases": 62, "lookup_frames": 238,
                     "status_0": 59, "status_3": 2, "status_2": 1}
    print(dict(stats),"caller starts",len(seen),"lookup starts",len(chain))

def build(tmp):
    sources = [str(ROOT / "src/recovered" / source) for source in SOURCES]
    strict=["cc","-std=c11","-Wall","-Wextra","-Werror","-pedantic","-I",str(ROOT/"include")]
    so=tmp/"0b73.so"
    subprocess.run([*strict,"-shared","-fPIC","-Wl,--no-undefined",*sources,"-o",str(so)],check=True)
    subprocess.run([*strict,*sources,"-x","c","-","-o",str(tmp/"consumer")],input=r'''
#include "poolrad/recovered/resident_00ba_helpless_0b73_cpu.h"
int main(void)
{
    static uint8_t ram[PR_RES_2199_RAM_SIZE];
    pr_res_2199_cpu cpu = {.ip=0x0B73u,.sp=0x8000u};
    ram[0x0B9Eu]=0xE8u;
    ram[0x0B9Fu]=0xF8u;
    ram[0x0BA0u]=0x15u;
    pr_res_0b73_status status = pr_res_00ba_helpless_0b73_cpu(ram,sizeof ram,&cpu,4u);
    return status
           != PR_RES_0B73_RETURNED || cpu.ax!=0u || cpu.sp!=0x8008u;
}
''',text=True,check=True)
    subprocess.run([str(tmp/"consumer")],check=True)
    leaf=ct.CDLL(str(so)).pr_res_00ba_helpless_0b73_cpu
    leaf.argtypes=[ct.POINTER(ct.c_uint8),ct.c_size_t,ct.POINTER(Cpu),ct.c_uint]
    leaf.restype=ct.c_int
    return leaf


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--media", type=Path, default=ROOT / "resources/DOS/POOLRAD")
    args = parser.parse_args()
    if not __debug__:
        parser.error("run without Python optimization so all oracle checks execute")
    with tempfile.TemporaryDirectory(prefix="poolrad-0b73-") as directory:
        leaf = build(Path(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
        else:
            replay(leaf, pinned_input(args.media))


if __name__ == "__main__":
    main()
