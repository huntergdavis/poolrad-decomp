#!/usr/bin/env python3
"""Resident Guard: original through-return vs fixed raw C composition, shared EGA bus."""
import argparse
import ctypes
import json
import struct
import subprocess
import tempfile
from hashlib import sha256
from pathlib import Path

from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from overlay_inventory import find_units, parse_mz
from resident_loader_map import unpack, relocations
import res00ba_display_1693_cpu_audit as V
from res00ba_display_1693_cpu_audit import Cpu, Ega, Bus, Env, OUT_FN, IN_FN, WRITE_FN, ROOT, SIZE, REGISTERS, physical, put16, check
from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INSN
from unicorn import x86_const as R

CHECKER_ROWS = ('RES_00BA_2686',)
ENTRY, END = 0x2686, 0x26C2
MENU, DECISION, SELECTOR = 0x3500, 0x3700, 0x3800
CHAR, LINK, RESULT = 0x4200, 0x4400, 0x4600
SOURCES = ('resident_00ba_guard_2686_composed', 'resident_00ba_guard_2686_cpu',
           'resident_00ba_target_reset_2637_cpu', 'system_string_leaves_cpu',
           'resident_00ba_display_1693_cpu', 'resident_0709_delay_wrapper_0dbe_cpu',
           'resident_a40_delay_029c_cpu', 'resident_0709_printer_0626_cpu',
           'system_strstore_fullstate_0b25', 'resident_0709_glyph_01df_cpu',
           'system_runtime_leaves_cpu', 'memory_bus', 'ega_hw', 'resident_03f1_clear_0137_cpu',
           'resident_0709_rect_fill_00b7_cpu', 'resident_0709_page_select_00a0_cpu',
           'resident_0709_ega_reset_0000_cpu', 'system_fillchar_bus_16a8_cpu')


def library(folder):
    path = folder/'guard.so'
    subprocess.run(['cc', '-O2', '-std=c11', '-Wall', '-Wextra', '-Wpedantic', '-Werror', '-shared', '-fPIC',
                    '-I', str(ROOT/'include'), *[str(ROOT/'src/recovered'/(s+'.c')) for s in SOURCES],
                    '-o', str(path)], check=True)
    lib = ctypes.CDLL(str(path))
    lib.pr_res_00ba_guard_2686_composed.argtypes = [ctypes.POINTER(Bus), ctypes.c_size_t, ctypes.POINTER(Cpu)]
    lib.pr_ega_reset.argtypes = [ctypes.POINTER(Ega)]
    return lib


def source():
    bodies, _, _ = V.source()  # authenticates both DOS files and the display closure
    p = ROOT/'resources/DOS/POOLRAD'
    exe = (p/'START.EXE').read_bytes(); ovr = (p/'GAME.OVR').read_bytes()
    img = bytes(unpack(exe)[0]); rel, _ = relocations(exe, img)
    units = {u['stub_para']:u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    def ov(u, a, b): return ovr[units[u]['ovr_offset']+a:units[u]['ovr_offset']+b]
    def res(s, a, b): return img[physical(s,a):physical(s,b)]
    body = res(0xba, ENTRY, END)
    check(sha256(body).hexdigest() == 'e80a0f053622a2a05985374e68c0e1aa04b3459b9f745f2ca47c0830b20cb732', 'Guard extent')
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, ENTRY))
    check(len(ins)==24 and sum(i.size for i in ins)==60 and ins[-1].mnemonic=='retf' and ins[-1].op_str=='4', 'Guard shape')
    check([(i.address,i.mnemonic) for i in ins if 'call' in i.mnemonic]==[(0x2693,'call'),(0x26b0,'lcall'),(0x26b6,'call')], 'call sites')
    check(physical(0xba,0x26b3) in rel and struct.unpack_from('<HH',body,0x26b1-ENTRY)==(0xb0b,0xaf8), 'StrLoad relocation')
    for u, site in ((0x2f,0xf80),(0x31,0xf9d)):
        check(site+3 in units[u]['fixups'] and ov(u,site,site+5)==struct.pack('<BHH',0x9a,ENTRY,0xba), 'caller binding')
    check(res(0xba,0x267d,ENTRY)[0]==8, 'literal extent')
    blobs = [(V.DISPLAY,0x2637,res(0xba,0x2637,END)), (V.SYS,0xb0b,res(0xaf8,0xb0b,0xb25)),
             (MENU,0xf76,ov(0x2f,0xf76,0xf8d)), (DECISION,0xf97,ov(0x31,0xf97,0xfa5)),
             (SELECTOR,0x685,ov(0x5e,0x685,0x694))]
    return bodies, blobs, [i.address for i in ins]


def cpu_out(uc):
    return Cpu(*(uc.reg_read(reg)&65535 for reg in REGISTERS))


def engine(m, c, device=None):
    uc = Uc(UC_ARCH_X86,UC_MODE_16); backing=(ctypes.c_uint8*SIZE).from_buffer_copy(m)
    def read(em,off,size,user): return sum(device.read((off+j)&65535)<<(8*j) for j in range(size))
    def write(em,off,size,value,user):
        for j in range(size): device.write((off+j)&65535,(value>>(8*j))&255)
    for base in (0,SIZE):
        if device is None: uc.mem_map_ptr(base,SIZE,7,ctypes.addressof(backing))
        else:
            uc.mem_map_ptr(base,0xA0000,7,ctypes.addressof(backing))
            uc.mmio_map(base+0xA0000,65536,read,None,write,None)
            uc.mem_map_ptr(base+0xB0000,0x50000,7,ctypes.addressof(backing)+0xB0000)
    for (n,_),reg in zip(Cpu._fields_,REGISTERS): uc.reg_write(reg,getattr(c,n))
    return uc,backing


def fixture(src, *, sp=0x8000, ingress=None, alias=None, factor=1, count=2, active=1, mode=1, flags=2, **opts):
    bodies,blobs,_=src
    m,c=V.build(bodies,sp=sp,mode=mode,factor=factor,count=count,active=active,flags=flags,**opts)
    for s,a,b in blobs:
        p=physical(s,a);m[p:p+len(b)]=b
    for s,a,b in [(V.DISPLAY,0x26b3,V.SYS),(MENU,0xf83,V.DISPLAY),(DECISION,0xfa0,V.DISPLAY)]:put16(m,s,a,b)
    link_s,link_o=(LINK,0x1000) if alias is None else (c.ss,(sp-alias-7)&65535)
    put16(m,CHAR,0x908,link_o);put16(m,CHAR,0x90a,link_s)
    if alias==11:
        # Reset's first linked +3 write hits the high byte of its live
        # character offset: 0800h becomes 0000h. Give the reloaded argument
        # a real linked record in ordinary RAM, not the A5:A5 fill pattern
        # (A5A5:A5A5 is in the EGA aperture, outside the flat reset ABI).
        put16(m,CHAR,0x108,0x1200);put16(m,CHAR,0x10a,LINK)
    flag=physical(link_s,(link_o+7)&65535);m[flag]=0x52
    c.cs,c.ip,c.bp=V.DISPLAY,ENTRY,0x6000
    endpoint=(0x9001,0x7000)
    if ingress:
        c.cs,c.ip = (MENU,0xf76) if ingress=='menu' else (DECISION,0xf97)
        c.ax=0x5247;c.sp=(sp+8)&65535
        for delta,val in [(6,0x900 if ingress=='menu' else 0x800),(8,RESULT if ingress=='menu' else CHAR),
                          (10,0x800),(12,CHAR),(-6,0x800),(-4,CHAR)]:
            put16(m,c.ss,c.bp+delta,val)
        endpoint=(c.cs,0xf85 if ingress=='menu' else 0xfa2)
        uc,back=engine(m,c);uc.emu_start(physical(c.cs,c.ip),physical(V.DISPLAY,ENTRY),count=10)
        c=cpu_out(uc);m=bytes(back)
        check((c.cs,c.ip,c.sp)==(V.DISPLAY,ENTRY,sp),'original caller entry')
    else:
        for j,v in enumerate((endpoint[1],endpoint[0],0x800,CHAR)):put16(m,c.ss,(sp+2*j)&65535,v)
    return m,c,endpoint,flag


def original(m,c,endpoint,flag,starts):
    device=V.PythonEga();uc,back=engine(m,c,device);events=[];trace=[];phases=[];visits=set();returned=[]
    child_keys={(V.DISPLAY,0x2637),(V.SYS,0xb0b),(V.DISPLAY,0x1693),(V.CS,0xdbe),(V.DELAY,0x29c)}
    def hook(em,address,size,user):
        cs=em.reg_read(R.UC_X86_REG_CS);ip=em.reg_read(R.UC_X86_REG_IP);key=(cs,ip)
        if key==endpoint:
            returned.append(True);em.emu_stop();return
        if cs==V.DISPLAY and ENTRY<=ip<END:
            trace.append(ip)
            if ip in (ENTRY,0x2696,0x26a6,0x26b9):phases.append((back[flag],em.reg_read(R.UC_X86_REG_AX)&255))
        if key in child_keys:
            visits.add(key)
            resume={(V.DISPLAY,0x2637):0x2696,(V.SYS,0xb0b):0x26b5,(V.DISPLAY,0x1693):0x26b9}.get(key)
            if resume is not None:
                at=physical(em.reg_read(R.UC_X86_REG_SS),em.reg_read(R.UC_X86_REG_SP))
                check(struct.unpack_from('<HH',back,at)==(resume,V.DISPLAY),'actual nested far frame')
    def out(em,p,size,value,user):
        events.append((p,value,size,em.reg_read(R.UC_X86_REG_CS),em.reg_read(R.UC_X86_REG_IP)));device.out(p,value,size)
    uc.hook_add(UC_HOOK_CODE,hook);uc.hook_add(UC_HOOK_INSN,out,None,1,0,R.UC_X86_INS_OUT)
    uc.emu_start(physical(c.cs,c.ip),2*SIZE,count=2000000)
    check(returned and trace==starts and visits==child_keys,'whole parent/child continuations')
    return bytes(back),cpu_out(uc),events,device.writes,device.packed(),phases


def candidate(lib,m,c):
    ram=(ctypes.c_uint8*SIZE).from_buffer_copy(m);ega=Ega();lib.pr_ega_reset(ctypes.byref(ega))
    for p in range(4):ctypes.memset(ctypes.addressof(ega.plane[p]),0x31+p*0x27,65536)
    events=[];writes=[]
    def out(ctx,p,value,size,cs,ip):events.append((p,value,size,cs,ip));return 0
    env=Env(None,OUT_FN(out),IN_FN());bus=Bus(ram,ctypes.pointer(ega),ctypes.pointer(env),WRITE_FN(lambda _,off,v:writes.append((off,v))),None)
    after=Cpu.from_buffer_copy(c)
    status=lib.pr_res_00ba_guard_2686_composed(ctypes.byref(bus),SIZE,ctypes.byref(after))
    return status,bytes(ram),after,events,writes,bytes(ega)


def consumers(m,c,flag):
    # Complete the menu's real result store, then start the independent
    # selection snippet on that RAM (not a continuous native control path).
    uc,back=engine(m,c);uc.emu_start(physical(MENU,0xf85),physical(MENU,0xf8b),count=3)
    check(back[physical(RESULT,0x900)]==1,'caller result')
    for control,dest in ((False,0x694),(True,0x701)):
        if control:back[flag]=0
        uc.reg_write(R.UC_X86_REG_CS,SELECTOR)
        uc.emu_start(physical(SELECTOR,0x685),physical(SELECTOR,dest),count=4)
        check(uc.reg_read(R.UC_X86_REG_IP)==dest,'record+7 consumer')


def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--compile-only',action='store_true');p.add_argument('--unicorn',action='store_true')
    args=p.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        lib=library(Path(tmp))
        if args.compile_only:print('CHECKER_BUILD_OK');return
        src=source()
        cases=[{},dict(ingress='menu'),dict(ingress='decision'),dict(factor=0),dict(factor=2,count=3),
               dict(active=0),dict(mode=0),dict(mode=2),dict(flags=0x8d7),dict(flags=0x402),
               dict(alias=3),dict(alias=11)]+[dict(sp=s) for s in (0x17e,0x17f,0xfff7,0xfff8)]
        outs=writes=0
        for i,opts in enumerate(cases):
            m,c,end,flag=fixture(src,**opts);want=original(m,c,end,flag,src[2]);s,ram,after,events,w,dev=candidate(lib,m,c)
            check(s==0 and bytes(after)==bytes(want[1]),f'CPU/status case {i}: {s}')
            check(ram==want[0],f'RAM case {i}');check((events,w,dev)==want[2:5],f'device case {i}')
            if opts.get('alias')==11:
                check(ram[physical(LINK,0x1207)]==0 and ram[flag]==ord('G'), 'live reset rebind and local string alias')
            if opts.get('ingress')=='menu':
                check([x for x,_ in want[5]]==[0x52,0,1,1] and want[5][-1][1]!=1 and after.ax&255==1,'saved AL and flag producer')
                consumers(ram,after,flag)
            outs+=len(events);writes+=len(w)
        for reg,value in [('sp',0x17d),('sp',0xfff9),('ds',0x9001),('ss',0xafff),('cs',0xa000)]:
            m,c,_,_=fixture(src);setattr(c,reg,value)
            s,ram,after,events,w,dev=candidate(lib,m,c)
            check(s==1 and ram==m and bytes(c)==bytes(after) and not events and not w and dev==V.PythonEga().packed(),'atomic refusal')
        print(json.dumps(dict(returns=len(cases),starts=len(src[2]),caller_ingresses=2,direct_calls=3,conditional_edges=0,
                              sp_refusals=2,segment_refusals=3,outs=outs,vram_writes=writes,cpu_words=14,ram_bytes=SIZE)))
        print('ROW_EXECUTED RES_00BA_2686 PASS')

if __name__=='__main__':main()
