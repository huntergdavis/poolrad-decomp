#!/usr/bin/env python3
"""Compare the five original U03BD +031F return paths with recovered C."""

import argparse
import subprocess
import tempfile
import ctypes as c
from hashlib import sha256
from pathlib import Path
from struct import pack_into


ROOT = Path(__file__).resolve().parents[2]
CHECKER_ROWS = ("OVL_03BD_031F",)
SOURCES = ("overlay_u3bd_in_grid_031f.c",)


fields="ax bx cx dx si di bp sp cs ip ds es ss flags".split()
class Cpu(c.Structure):
    _fields_=[(name,c.c_uint16) for name in fields]


def compare(media_root, leaf):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
    from unicorn import x86_const as R
    from capstone import Cs, CS_ARCH_X86, CS_MODE_16

    regs = [getattr(R, "UC_X86_REG_" + ("EFLAGS" if x == "flags" else x.upper()))
            for x in fields]
    ovr=(media_root / "GAME.OVR").read_bytes()
    assert sha256(ovr).hexdigest()=="872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614"
    body=ovr[0x2ec16:0x2ec47]
    assert sha256(body).hexdigest()=="ab4d7f5e3d42b8d23dba77a563b5041f669850990444583890627278764f281b"
    decoded=list(Cs(CS_ARCH_X86,CS_MODE_16).disasm(body,0x31f))
    assert len(decoded)==18 and (decoded[-1].address,decoded[-1].mnemonic,decoded[-1].op_str)==(0x34d,"retf","4")
    N=1<<20
    array=c.c_uint8*N
    all_starts=set()
    all_edges=set()
    compares={i.address for i in decoded if i.mnemonic=="cmp"}
    last_compares=set()
    cases=[("x-high",16,4),("x-low",255,4),("y-high",13,16),("y-low",13,255),("in-range",13,4),
           ("both-zero",0,0),("both-fifteen",15,15),("signed-min",128,128)]
    for name,x,y in cases:
        cpu=Cpu(0xab77,0x1234,0x3456,0x5678,0x789a,0x9abc,0x3eb6,0x8000,0x2d14,0x31f,0x14a0,0x5000,0x1d16,0x7216)
        init=bytearray([0xa5])*N
        code=cpu.cs*16+cpu.ip
        init[code:code+len(body)]=body
        pack_into("<4H",init,cpu.ss*16+cpu.sp,0x808,cpu.cs,0xce00|y,0x9b00|x)
        original=array.from_buffer_copy(init)
        uc=Uc(UC_ARCH_X86,UC_MODE_16)
        for offset in (0,N):
            uc.mem_map_ptr(offset,N,7,c.addressof(original))
        for reg,field in zip(regs,fields): uc.reg_write(reg,getattr(cpu,field))
        starts=[]
        def hook(core,_a,_s,_u):
            ip=core.reg_read(R.UC_X86_REG_IP)
            starts.append(ip)
            if ip==0x808:
                assert starts[-2]==0x34d
                core.emu_stop()
        uc.hook_add(UC_HOOK_CODE,hook)
        uc.emu_start(code,0,count=40)
        assert starts[-1]==0x808
        all_starts.update(starts[:-1])
        all_edges.update(zip(starts[:-2],starts[1:-1]))
        last_cmp=next(i for i in reversed(starts) if i in compares)
        last_compares.add(last_cmp)
        model=array.from_buffer_copy(init)
        assert leaf(model,N,c.byref(cpu))==0
        want=tuple(uc.reg_read(reg)&0xffff for reg in regs)
        got=tuple(getattr(cpu,field) for field in fields)
        assert got==want and bytes(model)==bytes(original),(name,got,want)
        print(f"{name} last CMP={last_cmp:04x} AL={cpu.ax&255:02x} FLAGS={cpu.flags:04x} exact CPU14/raw FLAGS/full 1 MiB RAM")
    assert all_starts=={i.address for i in decoded} and last_compares==compares
    print(f"{len(cases)} directed original-vs-existing-C comparisons; {len(all_starts)} starts; {len(all_edges)} internal edges")

    assert len(all_edges) == 21
    print("ROW_EXECUTED OVL_03BD_031F PASS")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--compile-only", action="store_true")
    mode.add_argument("--unicorn", action="store_true")
    parser.add_argument("--media-root", type=Path,
                        default=ROOT / "resources/DOS/POOLRAD")
    args = parser.parse_args()
    if not __debug__:
        parser.error("run without Python optimization")
    with tempfile.TemporaryDirectory() as temp:
        shared = Path(temp) / "031f.so"
        subprocess.run([
            "cc", "-shared", "-fPIC", "-std=c11", "-Wall", "-Wextra", "-Werror",
            "-I", str(ROOT / "include"),
            *[str(ROOT / "src/recovered" / source_file) for source_file in SOURCES],
            "-o", str(shared),
        ], check=True)
        leaf = c.CDLL(str(shared)).pr_u3bd_in_grid_031f
        leaf.argtypes = (c.POINTER(c.c_uint8), c.c_size_t, c.POINTER(Cpu))
        leaf.restype = c.c_int
        if args.compile_only:
            print("CHECKER_BUILD_OK")
            return
        compare(args.media_root, leaf)


if __name__ == "__main__":
    main()
