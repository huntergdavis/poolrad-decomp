#!/usr/bin/env python3
"""Compare the call-free resident level predicate with pinned DOS media."""
import ctypes as ct
import argparse
import subprocess
import tempfile
from hashlib import sha256
from pathlib import Path
from struct import pack
from itertools import product
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_PROT_ALL
from res0802_selector_094a_cpu_audit import Cpu, REGS, START_SHA, OVR_SHA
from overlay_inventory import find_units
from resident_loader_map import unpack, HEADER_BYTES, relocations
ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("RES_00BA_2F57",)
SOURCE = "src/recovered/resident_00ba_level_2f57_cpu.c"


def pinned_input(media):
    exe,ovr=[(media/f).read_bytes() for f in ('START.EXE','GAME.OVR')]
    assert (sha256(exe).hexdigest(),sha256(ovr).hexdigest())==(START_SHA,OVR_SHA)
    im,origin,fill,_=unpack(exe)
    a,b=0x3af7,0x3c3e
    body=bytes(im[a:b])
    assert sha256(body).hexdigest()=='92d1395ec0d47b1090757be19c072701fb430715adcb0c02cc4013207ff5f51c'
    assert [x+HEADER_BYTES for x in origin[a:b]]==list(range(0x3bad,0x3cf4))
    assert not any(fill[a:b]) and not any(a-1<=x<b for x in relocations(exe,im)[0])
    md=Cs(CS_ARCH_X86,CS_MODE_16)
    instructions=list(md.disasm(body,0x2f57))
    starts={i.address for i in instructions}
    assert len(starts)==110 and instructions[-1].mnemonic=='retf' and instructions[-1].op_str=='6'
    assert not any('call' in i.mnemonic for i in instructions)
    unit=next(u for u in find_units(exe[HEADER_BYTES:],ovr) if u['stub_para']==0x86)
    site=0x2d4a
    at=unit['ovr_offset']+site
    assert ovr[at:at+5]==bytes.fromhex('9a572fba00') and site+3 in unit['fixups']
    pending, visited = [0x2f57], set()
    decoded = {i.address: i for i in instructions}
    while pending:
        address = pending.pop()
        if address in visited:
            continue
        visited.add(address)
        insn = decoded[address]
        if insn.mnemonic.startswith('j'):
            pending.append(int(insn.op_str, 0))
        if insn.mnemonic not in ('jmp', 'retf'):
            pending.append(address + insn.size)
    assert visited == starts and sum(i.size for i in instructions) == len(body)
    return body, starts


n=1<<20
def build(directory):
    strict = ["cc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-pedantic",
              "-Wconversion", "-I", str(ROOT / "include")]
    source = str(ROOT / SOURCE)
    shared = directory / "candidate.so"
    consumer = directory / "consumer"
    subprocess.run([*strict, "-shared", "-fPIC", "-Wl,--no-undefined", source,
                    "-o", str(shared)], check=True)
    subprocess.run([*strict, source, "-x", "c", "-", "-o", str(consumer)],
                   check=True, text=True, input=r'''
#include "poolrad/recovered/resident_00ba_level_2f57_cpu.h"

int main(void)
{
    static uint8_t ram[PR_SYSTEM_LEAF_RAM_SIZE];
    pr_system_leaf_cpu cpu = {.ip = 0x2f57u, .sp = 0x8000u};
    ram[0x8004u] = 2u;
    ram[0x8009u] = 0x10u;
    ram[0x1002eu] = 2u;
    ram[0x10098u] = 7u;
    return pr_res_00ba_level_2f57_cpu(ram, sizeof ram, &cpu) != PR_SYSTEM_LEAF_RETURNED ||
           cpu.ax != 1u || cpu.sp != 0x800au;
}
''')
    subprocess.run([str(consumer)], check=True)
    leaf = ct.CDLL(str(shared)).pr_res_00ba_level_2f57_cpu
    leaf.argtypes = [ct.POINTER(ct.c_uint8), ct.c_size_t, ct.POINTER(Cpu)]
    leaf.restype = ct.c_int
    return leaf


fields=[k for k,_ in Cpu._fields_]
def state(cpu):return tuple(getattr(cpu,k) for k in fields)
def physical(seg,off):return ((seg<<4)+(off&0xffff))&(n-1)
def put(r,at,data):
    for k,v in enumerate(data):r[(at+k)&(n-1)]=v
def compare(leaf, body, starts, kind,index,level,strength,variant):
    cs,ds,ss,sp=(
        (0x2500,0x3400,0x5100,0x9000),
        (0x3900,0x4700,0xffff,0x0030),
        (0x4700,0x3800,0x5100,0x0008),
        (0x2b00,0x4800,0x5100,0xfff6),
    )[variant%4]
    record_seg,record_off=0x6200,(0xffd0 if variant%4 else 0x140)
    if variant>=4:
        record_seg=ss
        record_off=(sp-2+(variant-4)-8-0x96)&0xffff
    ram=bytearray(n)
    put(ram,physical(cs,0x2f57),body)
    ram[physical(record_seg,record_off+0x2e)]=kind
    ram[physical(record_seg,record_off+0x10)]=strength
    signed=index if index<128 else index-256
    ram[physical(record_seg,record_off+signed+0x96)]=level
    put(ram,physical(ss,sp),pack('<HHHHH',0x1357,0x7500,index|0xb400,record_off,record_seg))
    c=Cpu(0xc5a5,0x1234,0x4567,0x8765,0x5678,0x5487,0x8765,sp,cs,0x2f57,ds,0x3111,ss,0x0ed7 if variant%2 else 0x0646)
    orig=(ct.c_uint8*n).from_buffer_copy(ram)
    cand=(ct.c_uint8*n).from_buffer_copy(ram)
    model=Cpu(*state(c))
    u=Uc(UC_ARCH_X86,UC_MODE_16)
    u.mem_map_ptr(0,n,UC_PROT_ALL,ct.addressof(orig))
    u.mem_map_ptr(n,0x10000,UC_PROT_ALL,ct.addressof(orig))
    for reg,value in zip(REGS,state(c)):u.reg_write(reg,value)
    seen=set();done=[]
    def hook(em,at,_size,_ctx):
        v=[em.reg_read(reg)&0xffff for reg in REGS]
        v[9]=(at-(v[8]<<4))&0xffff
        if v[8]==cs and v[9] in starts:seen.add(v[9])
        else:done.append(tuple(v));em.emu_stop()
    u.hook_add(UC_HOOK_CODE,hook)
    u.emu_start(physical(cs,0x2f57),n+0x10000,count=150)
    assert leaf(cand,n,ct.byref(model))==0
    assert done==[state(model)],(kind,index,level,strength,variant,done,state(model))
    assert bytes(cand)==bytes(orig),(kind,index,level,strength,variant)
    return seen
def replay(leaf, body, starts):
    cases=[(k,i,l,s,(k+i+l+s)%4) for k,i,l,s in product(range(7),(0,1,2,0x80,0xff),(0,4,5,6,7,8,9,0x7f,0x80,0xff),(16,17,18,19))
           if i==2 or s==17]
    cases += [(4,2,7,17,j) for j in range(4,24)]
    seen=set()
    for case in cases:seen |= compare(leaf, body, starts, *case)
    assert len(cases) == 580 and seen == starts, starts - seen
    print(f'{len(cases)} exact CPU/FLAGS/full-RAM comparisons, {len(seen)}/110 starts, zero synthetic calls')



def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--media", type=Path, default=ROOT / "resources/DOS/POOLRAD")
    args = parser.parse_args()
    if not __debug__:
        parser.error("run without Python optimization so all oracle checks execute")
    with tempfile.TemporaryDirectory(prefix="poolrad-2f57-") as directory:
        leaf = build(Path(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
        else:
            replay(leaf, *pinned_input(args.media))


if __name__ == "__main__":
    main()
