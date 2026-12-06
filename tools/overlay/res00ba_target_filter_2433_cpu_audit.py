"""Focused, synthetic loaded-entry fixtures. Original and recovered callees all execute."""
import argparse
import ctypes as C
import contextlib
import io
from importlib import import_module
from hashlib import sha256
from pathlib import Path
import subprocess
import tempfile
from resident_loader_map import unpack

from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE
from unicorn import x86_const as R

ROOT = Path(__file__).resolve().parents[2]
SIZE = 1 << 20
NAMES = "ax bx cx dx si di bp sp cs ip ds es ss flags".split()
REGS = tuple(getattr(R, "UC_X86_REG_" + ("EFLAGS" if n == "flags" else n.upper()))
             for n in NAMES)


class Cpu(C.Structure):
    _fields_ = [(name, C.c_uint16) for name in NAMES]


def physical(seg, off):
    return ((seg << 4) + (off & 0xffff)) & (SIZE - 1)


def put(mem, seg, off, value):
    at = physical(seg, off)
    mem[at:at + 2] = value.to_bytes(2, 'little')


CHECKER_ROWS = ('RES_00BA_2433',)
SOURCES = (
    'overlay_u3c2_caller_0909.c',
    'overlay_u3c6_table_pair_0000.c',
    'overlay_u3c2_record_sort_002e_cpu.c',
    'system_runtime_leaves_cpu.c',
    'overlay_u3c2_entry4_057b.c',
    'overlay_u3c2_entry5_0422.c',
    'overlay_u3c2_line_init_01a0.c',
    'overlay_u3c2_sign_entry1_0000.c',
    'overlay_u3c2_entry3_02cc.c',
    'resident_00ba_target_filter_2433_cpu.c',
    'resident_00ba_zero_test_23b7_cpu.c',
    'overlay_u3c6_slot_getters_cpu.c',
    'system_string_move_leaves_cpu.c',
)


def build(directory):
    so = directory/'2433.so'
    sources = [str(ROOT / 'src/recovered' / source) for source in SOURCES]
    subprocess.run(['cc','-std=c11','-Wall','-Wextra','-Wpedantic','-Werror','-shared','-fPIC',
                    '-I',str(ROOT/'include'),*sources,'-o',str(so)],check=True)
    f = C.CDLL(str(so)).pr_res_00ba_target_filter_2433_cpu
    f.argtypes = [C.POINTER(C.c_uint8),C.c_size_t,C.POINTER(Cpu),C.c_uint16,C.c_size_t]
    f.restype = C.c_int
    return f


def load_original(fixture_module):
    M = ROOT / 'resources/DOS/POOLRAD'
    exe = (M/'START.EXE').read_bytes()
    ovr = (M/'GAME.OVR').read_bytes()
    assert sha256(exe).hexdigest() == 'd825df2b174675c9088ba1489488bdeebe66ad2a22943f17d3a198e60b6a07bd'
    assert sha256(ovr).hexdigest() == '872964a32cef0fc32bbf83bab68b15e04ad36d59076f37b00a179dfee7928614'
    with contextlib.redirect_stdout(io.StringIO()):
        image = bytes(unpack(exe)[0])
    bodies, decoded = fixture_module.source()
    original = image[0x2fd3:0x30fb]
    assert sha256(original).hexdigest() == '20fc9f643e4b8ada45ed124a058574d5195d86a632beba034b2697ae63ce41eb'
    units = {u['stub_para']:u for u in fixture_module.find_units(exe[fixture_module.parse_mz(exe)['header_bytes']:], ovr)}
    return image, ovr, original, units, bodies, decoded


def copy(m, seg, off, data):
    at = physical(seg,off)
    m[at:at+len(data)] = data

def fixture(party, distance, values, seed, sp, inputs, fixture_module):
    image, ovr, original, units, bodies, decoded = inputs
    m,c,pair,sys = fixture_module.fixture(party=party,seed=seed,sp=sp)
    c = Cpu.from_buffer_copy(c)
    builder,res,ret = c.cs,0x1000,0xA000
    fixture_module.install(m,c,pair,sys,bodies,decoded)
    c.cs,c.ip=res,0x2433
    copy(m,res,0x2433,original)
    copy(m,res,0x23b7,image[0x2f57:0x2f7b])
    copy(m,sys,0x1685,image[0xAF80+0x1685:0xAF80+0x16a8])
    unit = units[0x3c6]['ovr_offset']
    copy(m,pair,0xbe7,ovr[unit+0xbe7:unit+0xcb9])
    for site,seg,off,target,targetseg in (
        (0x243f,0x03e0,0x005c,0x0be7,pair),
        (0x244b,0x03e0,0x0061,0x0c0f,pair),
        (0x2460,0x03e0,0x0066,0x0c37,pair),
        (0x246e,0x03db,0x003e,0x0909,builder),
    ):
        put(m,res,site+3,seg)
        copy(m,seg,off,b'\xea'+target.to_bytes(2,'little')+targetseg.to_bytes(2,'little'))
    put(m,res,0x24fd,sys)
    put(m,c.ds,0x6716,0x8000)
    put(m,c.ds,0x6718,c.ds)
    for i in range(1,len(party)+1):
        put(m,c.ds,0x65b9+4*i,0x200*i)
        put(m,c.ds,0x65bb+4*i,0x7000)
        m[physical(0x7000,0x200*i+0x10e)] = values[i-1]
    for i,w in enumerate((0x9000,ret,distance,0x200,0x7000)):
        put(m,c.ss,c.sp+2*i,w)
    return m,c,pair,ret,res

def compare(f, inputs, fixture_module):
    count = 0
    visits = set()
    calls = {}
    for party,distance,values in [
        (((10,10,1),),0,(0,)),
        (((10,10,0),),0,(0,)),
        (((10,10,1),),25,(0,)),
        (((10,10,1),(12,12,1),(13,10,1)),25,(0,1,2)),
        (((10,10,1),(12,12,1),(13,10,1)),25,(0,0,0)),
        (((10,10,1),(12,12,1),(13,10,1)),25,(1,0,1)),
        (((10,10,1),(12,12,1),(13,10,1)),25,(1,0,0)),
        (((10,10,1),(36,36,1)),1,(0,1)),
    ]:
        for seed,sp in ((0,0xf000),(1,0x00b0),(2,0xfff6),(3,0xf001)):
            m,c,pair,ret,res=fixture(party,distance,values,seed,sp,inputs,fixture_module)
            raw=(C.c_uint8*SIZE).from_buffer_copy(m)
            uc=Uc(UC_ARCH_X86,UC_MODE_16)
            uc.mem_map_ptr(0,SIZE,7,C.addressof(raw))
            uc.mem_map_ptr(SIZE,SIZE,7,C.addressof(raw))
            for n,r in zip(NAMES,REGS): uc.reg_write(r,getattr(c,n))
            stopped=[]
            def hook(uc,address,size,_):
                cs=uc.reg_read(R.UC_X86_REG_CS)
                ip=uc.reg_read(R.UC_X86_REG_IP)&65535
                if (cs,ip)==(ret,0x9000):
                    stopped.append(True)
                    uc.emu_stop()
                if cs==res and 0x2433<=ip<0x255b:
                    visits.add(ip)
                    if ip in (0x243f,0x244b,0x2460,0x246e,0x24a2,0x24fa):
                        calls[ip]=calls.get(ip,0)+1
            uc.hook_add(UC_HOOK_CODE,hook)
            uc.emu_start(physical(res,0x2433),2*SIZE,count=3000000)
            assert stopped,(count,hex(uc.reg_read(R.UC_X86_REG_CS)),hex(uc.reg_read(R.UC_X86_REG_IP)))
            ram=(C.c_uint8*SIZE).from_buffer_copy(m)
            status=f(ram,SIZE,C.byref(c),pair,20000)
            assert status==0,(count,status,hex(c.cs),hex(c.ip))
            for n,r in zip(NAMES,REGS):
                assert getattr(c,n)==uc.reg_read(r)&65535,(count,n,hex(getattr(c,n)),hex(uc.reg_read(r)&65535))
            assert bytes(ram)==bytes(raw),(count,[(hex(i),a,b) for i,(a,b) in enumerate(zip(ram,raw)) if a!=b][:14])
            print('PASS',count,'AL',c.ax&255)
            count+=1
    print('exact returns',count,'starts',len(visits),'calls',{hex(k):v for k,v in calls.items()})
    assert len(calls)==6
    assert len(visits)==114, visits
    print("ROW_EXECUTED RES_00BA_2433 PASS")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compile-only', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='res00ba-2433-') as directory:
        f = build(Path(directory))
        if args.compile_only:
            print('CHECKER_BUILD_OK')
            return
        # Reuse only original-byte and fixture helpers. Their separate
        # compiler entry points do not participate in this build.
        fixture_module = import_module('u3c2_caller_0909_audit')
        compare(f, load_original(fixture_module), fixture_module)


if __name__ == '__main__':
    main()
