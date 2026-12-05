#!/usr/bin/env python3
"""Compare the resident spell-slot clear against owner-supplied DOS media."""
import argparse
import ctypes as ct
from hashlib import sha256
from pathlib import Path
from struct import pack
import subprocess
import tempfile

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_PROT_ALL

from overlay_inventory import find_units
from resident_loader_map import unpack, relocations, HEADER_BYTES
from res0802_selector_094a_cpu_audit import Cpu, REGS, FLAG_BITS, START_SHA, OVR_SHA, physical, require

ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("RES_00BA_148B",)
SOURCE = "src/recovered/resident_00ba_spell_slot_clear_148b_cpu.c"
BODY_SHA = "9e04ac250875bd319f8c317d19b62b8db47f4c90d9189b878b50131b0fa4af53"
N, ENTRY, END = 1 << 20, 0x148B, 0x14CE


def pinned_input(media):
    exe, ovr = (media/"START.EXE").read_bytes(), (media/"GAME.OVR").read_bytes()
    require(sha256(exe).hexdigest() == START_SHA, "START.EXE SHA-256")
    require(sha256(ovr).hexdigest() == OVR_SHA, "GAME.OVR SHA-256")
    image, origin, fill, _ = unpack(exe)
    body = bytes(image[0x202b:0x206e])
    require(sha256(body).hexdigest() == BODY_SHA, "expanded body SHA-256")
    require([HEADER_BYTES + n for n in origin[0x202b:0x206e]]
            == list(range(0x2107, 0x214a)), "packed body provenance")
    sites, _ = relocations(exe, image)
    require((not any(fill[0x202b:0x206e])), "expanded body has loader fill")
    require((not set(sites) & set(range(0x202a,0x206e))), "expanded body overlaps a relocation")
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    ins = list(md.disasm(body, ENTRY))
    require((len(ins) == 24 and ins[-1].mnemonic == "retf"
            and ins[-1].address + ins[-1].size == END and ins[-1].op_str == "2"), "24 starts and RETF 2 extent")
    require((not any("call" in i.mnemonic for i in ins)), "call-free body")
    starts = {i.address for i in ins}
    units = {u["stub_para"]:u for u in find_units(exe[HEADER_BYTES:], ovr)}
    for unit, site in ((0x5e,0x0531),(0x86,0x0cbf),(0x86,0x0ea7),
                       (0x86,0x0f20),(0x9e,0x154f)):
        u = units[unit]
        at = u["ovr_offset"] + site
        call = list(md.disasm(ovr[at:at+5],site))
        require((len(call) == 1 and call[0].mnemonic == "lcall"), "far call instruction")
        require((call[0].op_str == "0xba, 0x148b" and site+3 in u["fixups"]), "relocation-backed ingress")
    return body, starts


def put(m, at, data):
    for i,b in enumerate(data):
        m[(at+i)&(N-1)] = b

def state(c):
    return tuple(getattr(c,n) for n,_ in Cpu._fields_)

def compare(leaf, body, starts, *, value=0x33, hits=(), cs=0x48ba, ds=0x5100, ss=0x3200,
            sp=0x8000, record_seg=0x5800, record_off=0x0200, flags=0x0ed7,
            preserve_alias=False):
    memory = bytearray(N)
    put(memory, physical(cs,ENTRY), body)
    for i in range(21):
        memory[physical(record_seg,record_off+0x17+i)] = value if i in hits else (value+1)&255
    put(memory, physical(ds,0x5d92), pack("<HH",record_off,record_seg))
    put(memory, physical(ss,sp), pack("<HHH",0x2143,0x6521,0xd400|value))
    initial = Cpu(0xA5C7,0x1234,0x4321,0xEE0C,0x4422,0x2030,0xB142,
                  sp,cs,ENTRY,ds,0x3000,ss,flags)
    original = (ct.c_uint8*N).from_buffer_copy(memory)
    candidate = (ct.c_uint8*N).from_buffer_copy(memory)
    em = Uc(UC_ARCH_X86,UC_MODE_16)
    em.mem_map_ptr(0,N,UC_PROT_ALL,ct.addressof(original))
    em.mem_map_ptr(N,0x10000,UC_PROT_ALL,ct.addressof(original))
    for reg,word in zip(REGS,state(initial)):
        em.reg_write(reg,word)
    covered, returned = set(), []
    def hook(uc,loc,_length,_context):
        words = [uc.reg_read(reg)&0xffff for reg in REGS]
        words[9] = (loc-(words[8]<<4))&0xffff
        if words[8] == cs and words[9] in starts:
            covered.add(words[9])
        else:
            returned.append(tuple(words))
            uc.emu_stop()
    em.hook_add(UC_HOOK_CODE,hook)
    em.emu_start((cs<<4)+ENTRY,N+0x10000,count=400)
    require((len(returned) == 1), "original replay did not reach a return boundary")
    require((leaf(candidate,N,ct.byref(initial)) == 0), "C replay did not return")
    require((state(initial) == returned[0]), (state(initial), returned[0]))
    require((bytes(candidate) == bytes(original)), (cs,ds,ss,sp,record_seg,record_off,value,hits))
    if not preserve_alias:
        for i in range(21):
            expected = 0 if hits and i == min(hits) else value if i in hits else (value+1)&255
            require(candidate[physical(record_seg, record_off + 0x17 + i)] == expected,
                    "unexpected spell-slot result")
    return covered

def replay(leaf, body, starts):
    covered = set()
    count = 0
    def add(**kwargs):
        nonlocal count
        covered.update(compare(leaf, body, starts, **kwargs))
        count += 1
    for value in range(256):
        flags = 2 | sum(1<<bit for j,bit in enumerate(FLAG_BITS) if (value+(value<<3))&(1<<j))
        add(value=value,hits=() if value%4==0 else (value%21,),flags=flags,
            cs=(0x18ba,0x48ba,0x88ba)[value%3])
    for i in range(21):
        add(hits=(i,20))
    for sp in (4,5,0xFFF8,0xFFF9):
        add(sp=sp,hits=(20,))
    add(hits=(20,),record_off=0xffda)
    add(hits=(20,),ss=0xffff,sp=0x24,record_seg=0xffff,record_off=0,preserve_alias=True)
    add(hits=(20,),ss=0xffff,sp=0x24,record_seg=0xffff,record_off=0x100)
    for first in range(0x7ffb,0x8007):
        add(record_seg=0x3200,record_off=first-0x17,hits=(0,4,20),value=0x21,preserve_alias=True)
    for first in range(0x5d90,0x5d97):
        add(record_seg=0x5100,record_off=first-0x17,hits=(0,4,20),value=0x51,preserve_alias=True)
    add(ds=0x5100,ss=0x5100,sp=0x5d94,record_seg=0x6521,record_off=0x2143,
        hits=(8,),preserve_alias=True)
    require(count == 304 and covered == starts, "304 cases and all 24 original starts")
    print(f"{count} exact CPU/FLAGS/full-RAM comparisons, {len(covered)}/24 original starts")

def build(tmp):
    source = ROOT / SOURCE
    strict = ["cc","-std=c11","-Wall","-Wextra","-Werror","-pedantic","-I",str(ROOT/"include")]
    so = tmp/"148b.so"
    subprocess.run([*strict,"-shared","-fPIC","-Wl,--no-undefined",str(source),"-o",str(so)],check=True)
    consumer = tmp/"consumer"
    subprocess.run([*strict,str(source),"-x","c","-","-o",str(consumer)],text=True,check=True,input=r'''
#include "poolrad/recovered/resident_00ba_spell_slot_clear_148b_cpu.h"

int main(void)
{
    static uint8_t ram[PR_SYSTEM_LEAF_RAM_SIZE];
    pr_system_leaf_cpu cpu = {.ip = 0x148Bu, .sp = 0x8000u};
    ram[0x8004] = 0x39u;
    ram[0x0017] = ram[0x0018] = 0x39u;
    return pr_res_00ba_spell_slot_clear_148b_cpu(ram, sizeof ram, &cpu) != PR_SYSTEM_LEAF_RETURNED ||
           ram[0x0017] != 0 || ram[0x0018] != 0x39u || cpu.sp != 0x8006u;
}
''')
    subprocess.run([str(consumer)], check=True)
    leaf = ct.CDLL(str(so)).pr_res_00ba_spell_slot_clear_148b_cpu
    leaf.argtypes = [ct.POINTER(ct.c_uint8),ct.c_size_t,ct.POINTER(Cpu)]
    leaf.restype = ct.c_int
    return leaf


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compile-only", action="store_true")
    parser.add_argument("--media", type=Path, default=ROOT / "resources/DOS/POOLRAD")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="poolrad-148b-") as directory:
        leaf = build(Path(directory))
        if args.compile_only:
            print("CHECKER_BUILD_OK")
        else:
            replay(leaf, *pinned_input(args.media))


if __name__ == "__main__":
    main()
