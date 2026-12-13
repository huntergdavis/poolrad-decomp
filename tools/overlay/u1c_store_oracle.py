"""Shared U1C store caller oracle. Reuse the 0234 fixture layout, C ABI and service implementations."""
# NOT_A_ROW_CHECKER: support module used by address-specific checkers
import ctypes
import struct
import sys
import time
from hashlib import sha256
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
import ovl001c_0234_cpu_audit as R
from ovl001c_0234_cpu_audit import (A, C, E08, W, Cpu, ROOT, SIZE, REGISTERS, physical, check, SEG1C, SEG25,
                                     EXE_SHA, OVR_SHA, find_units, parse_mz)


def source(entry, end, digest, count, caller, sites):
    ctx = C.source()
    exe, ovr = [(ROOT / 'resources/DOS/POOLRAD' / name).read_bytes() for name in ('START.EXE', 'GAME.OVR')]
    check(sha256(exe).hexdigest() == EXE_SHA and sha256(ovr).hexdigest() == OVR_SHA, 'media provenance')
    units = {x['stub_para']: x for x in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}
    u, u25 = units[0x1C], units[0x25]
    check(u25['memory_segment'] == 0x2B and all(u25['entries'][(o - 0x20) // 5] == e for o, e in R.STUBS.items()),
          'U25 loaded overlay entries')
    code = ovr[u['ovr_offset']:u['ovr_offset'] + u['code_size']]
    body = code[entry:end]
    check(sha256(body).hexdigest() == digest, 'body identity')
    ins = list(Cs(CS_ARCH_X86, CS_MODE_16).disasm(body, entry))
    check(len(ins) == count and sum(i.size for i in ins) == len(body) and ins[-1].address == end - 1
          and ins[-1].mnemonic == 'retf' and not ins[-1].op_str, 'extent')
    check([(i.address, i.op_str) for i in ins if i.mnemonic == 'lcall'] == sites, 'far calls')
    check(sorted(f for f in u['fixups'] if entry <= f < end) == [a + 3 for a, _ in sites], 'fixups')
    check(not any(i.mnemonic in ('int', 'in', 'out', 'call', 'ret') for i in ins), 'unexpected transfer')
    callers = [k for k in range(1, len(code) - 2) if code[k] == 0xE8 and code[k - 1] == 0x0E
               and (k + 3 + int.from_bytes(code[k + 1:k + 3], 'little')) & 0xFFFF == entry]
    check(callers == [caller] and entry not in u['entries'], 'private PUSH CS / CALL')
    ctx.update(code1c=code, fixups1c=sorted(u['fixups']), decoded_body={i.address: i for i in ins},
               extra_segments=(), entry=entry)
    return ctx, units, ovr


def bind(path, name):
    f = getattr(ctypes.CDLL(str(path)), name)
    f.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_size_t, ctypes.POINTER(Cpu),
                  ctypes.POINTER(R.Env0234), ctypes.POINTER(R.Diag0234)]
    f.restype = ctypes.c_int
    return f


# Adapt the 0234 Unicorn service hooks with per-caller fetch checks and a far-call trace.
def run_unicorn(name, ctx, m, c, spec):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_16, UC_HOOK_CODE, UC_HOOK_INTR, UC_HOOK_INSN
    from unicorn import x86_const as RR
    Q, M = W.Q, W.M
    env = Q.Env(**M.ENVSPEC); fs = W.file_service(spec); script = list(spec['keys']); ahead = list(spec['typeahead'])
    uc = Uc(UC_ARCH_X86, UC_MODE_16); backing = (ctypes.c_uint8 * SIZE).from_buffer_copy(m)
    for origin in (0, SIZE):
        uc.mem_map_ptr(origin, SIZE, 7, ctypes.addressof(backing))
    for (n, _), reg in zip(Cpu._fields_, REGISTERS):
        uc.reg_write(reg, getattr(c, n))
    s = dict(stop=None, steps=0, last=None, writer=None)
    seen, edges, seen_cls, edges_cls, seen_0a74, seen_body, edges_body = set(), set(), set(), set(), set(), set(), set()
    own = dict(ctx['decoded_0c77']); own.update(ctx['decoded_06fb'])
    SYS = W.SYS
    calls, stores = [], []

    def code(em, address, size, user):
        cs = uc.reg_read(RR.UC_X86_REG_CS); ip = uc.reg_read(RR.UC_X86_REG_IP)
        if (cs, ip) == spec['ret']:
            s['stop'] = 'RETURN'; return uc.emu_stop()
        if (cs, ip) == (SYS, 0x00E2):
            s['stop'] = 'RUNERROR'; return uc.emu_stop()
        if (cs, ip) == (SYS, 0x00E9):
            s['stop'] = 'EXIT'; return uc.emu_stop()
        if (cs, ip) == (W.BASE + W.R.CRT, 0x014B):
            s['stop'] = 'BREAK'; return uc.emu_stop()
        check(W.BASE <= cs < W.BASE + 0x1000 or cs in (W.STUB_SEG, W.OVSEG, E08.SEG3BD, SEG25, SEG1C)
              or cs in ctx["extra_segments"],
              f'escape {name} {cs:04x}:{ip:04x}')
        if cs == SEG1C:
            check(ip in ctx['decoded_body'], f'{name}: fetch outside caller decode {ip:04x}')
            ins = ctx['decoded_body'][ip]
            if ins.mnemonic == 'lcall':
                calls.append(ip)
                if ins.op_str == '0x2b, 0x52':
                    at = physical(uc.reg_read(RR.UC_X86_REG_SS), uc.reg_read(RR.UC_X86_REG_SP))
                    value, dest = struct.unpack('<HH', uc.mem_read(at, 4))
                    stores.append((dest, value))
            pb = s.get('body_prev')
            if pb is not None and ctx['decoded_body'][pb].mnemonic.startswith('j') and ctx['decoded_body'][pb].mnemonic != 'jmp':
                edges_body.add((pb, ip))
            s['body_prev'] = ip
            seen_body.add(ip); s['last'] = None
            if ctx['decoded_body'][ip].mnemonic in E08.FLAG_WRITERS:
                s['writer'] = (cs, ip)
            s['steps'] += 1
            return
        if cs == SEG25 and (C.ENTRY <= ip < C.END or C.CLS_START <= ip < C.CLS_END):
            check(ip in own, f'{name}: fetch off 0C77/06FB decode {ip:04x}')
            if s['last'] is not None:
                prev = own[s['last']]
                if prev.mnemonic.startswith('j') and prev.mnemonic != 'jmp':
                    (edges if C.ENTRY <= s['last'] < C.END else edges_cls).add((s['last'], ip))
            (seen if C.ENTRY <= ip < C.END else seen_cls).add(ip); s['last'] = ip
            if own[ip].mnemonic in E08.FLAG_WRITERS:
                s['writer'] = (cs, ip)
        else:
            s['last'] = None
            if cs == SEG25 and A.ENTRY <= ip < A.END:
                check(ip in ctx['decoded'], f'{name}: fetch off 0A74 decode {ip:04x}')
                seen_0a74.add(ip)
                if ctx['decoded'][ip].mnemonic in E08.FLAG_WRITERS:
                    s['writer'] = (cs, ip)
            elif cs == A.RES_0802 and A.SEL_START <= ip < A.SEL_END:
                check(ip in ctx['decoded_094a'], f'{name}: fetch off 094A decode {ip:04x}')
            elif cs == E08.SEG3BD and E08.ENTRY <= ip < E08.END:
                if ctx['e08']['decoded'][ip].mnemonic in E08.FLAG_WRITERS:
                    s['writer'] = (cs, ip)
            elif (cs, ip) != A.STUB_0E08:
                s['writer'] = 'callee'
        s['steps'] += 1
        if s['steps'] > 150000000:
            s['stop'] = 'RUNAWAY'; uc.emu_stop()

    def intr(em, intno, user):
        ax = uc.reg_read(RR.UC_X86_REG_AX); ah, al = ax >> 8, ax & 0xFF; fl = uc.reg_read(RR.UC_X86_REG_EFLAGS)
        if intno == 0:
            s['stop'] = 'DIVIDE'; return uc.emu_stop()
        if intno == 0x16:
            check(ah in (0x00, 0x01), f'ENV refusal {name}: INT 16h AH {ah:#x}')
            if ah == 0x01:
                env.log.append(('16', 1, ahead[0] if ahead else None))
                if ahead:
                    uc.reg_write(RR.UC_X86_REG_AX, ahead[0]); uc.reg_write(RR.UC_X86_REG_EFLAGS, fl & ~0x40)
                else:
                    uc.reg_write(RR.UC_X86_REG_EFLAGS, fl | 0x40)
                return
            src = ahead if ahead else script
            check(bool(src), f'ENV refusal {name}: INT 16h AH 00h with the script empty')
            k = src.pop(0); env.log.append(('16', 0, k)); uc.reg_write(RR.UC_X86_REG_AX, k); return
        check(intno == 0x21, f'ENV refusal {name}: INT {intno:#x}')
        if ah == 0x2C:
            cx, dx = env.gettime(); uc.reg_write(RR.UC_X86_REG_CX, cx); uc.reg_write(RR.UC_X86_REG_DX, dx); return
        if ah in (0x25, 0x35):
            sp = uc.reg_read(RR.UC_X86_REG_SP); ss_ = uc.reg_read(RR.UC_X86_REG_SS)
            for k, v in ((2, fl & 0xFFFF), (4, uc.reg_read(RR.UC_X86_REG_CS)), (6, uc.reg_read(RR.UC_X86_REG_IP))):
                uc.mem_write(physical(ss_, (sp - k) & 0xFFFF), int(v).to_bytes(2, 'little'))
            out = env.dos(ah, al, dict(ds=uc.reg_read(RR.UC_X86_REG_DS), dx=uc.reg_read(RR.UC_X86_REG_DX)))
            for k, v in out.items():
                uc.reg_write(dict(es=RR.UC_X86_REG_ES, bx=RR.UC_X86_REG_BX)[k], v)
            return
        check(ah in (0x3D, 0x3E, 0x3F, 0x42), f'ENV refusal {name}: INT 21h AH {ah:#x}')
        ds_, dx_ = uc.reg_read(RR.UC_X86_REG_DS), uc.reg_read(RR.UC_X86_REG_DX)
        nm = bytes(backing[physical(ds_, dx_):physical(ds_, dx_) + 80]).split(b'\0')[0].decode('latin-1') if ah == 0x3D else None
        at = physical(ds_, dx_)

        def write(chunk):
            for k, v in enumerate(chunk):
                backing[(at + k) % SIZE] = v
        cf, ax_out, dx_out = fs.call(ah, al, uc.reg_read(RR.UC_X86_REG_BX), uc.reg_read(RR.UC_X86_REG_CX), dx_, nm, write)
        uc.reg_write(RR.UC_X86_REG_AX, ax_out)
        if dx_out is not None:
            uc.reg_write(RR.UC_X86_REG_DX, dx_out)
        uc.reg_write(RR.UC_X86_REG_EFLAGS, (fl | 1) if cf else (fl & ~1))

    def port_in(em, port, size, user):
        check(port == 0x61 and size == 1, f'ENV refusal {name}: IN {port:#x}')
        env.log.append(('in', port, env.in61)); return env.in61

    def port_out(em, port, size, value, user):
        check(port in (0x40, 0x43, 0x61, 0xC0) and size == 1, f'ENV refusal {name}: OUT {port:#x}')
        env.log.append(('out', port, value))
    uc.hook_add(UC_HOOK_CODE, code); uc.hook_add(UC_HOOK_INTR, intr)
    uc.hook_add(UC_HOOK_INSN, port_in, None, 1, 0, RR.UC_X86_INS_IN)
    uc.hook_add(UC_HOOK_INSN, port_out, None, 1, 0, RR.UC_X86_INS_OUT)
    uc.emu_start(physical(c.cs, c.ip), 2 * SIZE, count=300000000)
    check(s['stop'] in ('RETURN', 'RUNERROR', 'EXIT', 'BREAK', 'DIVIDE'), f'original stop {name}: {s["stop"]}')
    return dict(calls=calls, stores=stores, stop=s['stop'], writer=s['writer'], fs=fs, env=env, seen_body=seen_body, edges_body=edges_body, seen=seen, edges=edges, seen_cls=seen_cls,
                edges_cls=edges_cls, seen_0a74=seen_0a74, cpu=Cpu(*[uc.reg_read(r) & 0xFFFF for r in REGISTERS]),
                ram=bytes(backing))


def differential(ctx, reloc, stub, f, cases, build, sp_min, only=()):
    selected = [(n, o) for n, o in cases if not only or any(t in n for t in only)]
    check(bool(selected), 'empty selection')
    seen, edges, stores, stops = set(), set(), {}, {}
    splits = calls = 0
    for name, o in selected:
        tick = time.perf_counter()
        m, c, spec = build(ctx, reloc, stub, o)
        u = run_unicorn(name, ctx, m, c, spec)
        r = R.run_c(f, m, c, spec)
        d = r['diag']
        want = 'EXIT' if u['stop'] == 'BREAK' else u['stop']
        check(r['status'] == want, f'{name}: C {r["status"]} original {want} at {d.site:04X} status {d.status}')
        check(d.calls == len(u['calls']), f'{name}: number of composed calls')
        site = (0, 0) if want == 'RETURN' else (c.cs, u['calls'][-1] + 5)
        check((d.site_cs, d.site) == site, f'{name}: continuation')
        cpu = Cpu.from_buffer_copy(u['cpu'])
        if (r['cpu'].flags ^ cpu.flags) == 0x10 and r['cpu'].flags & 0x10 and u['writer'] in R.AF_SPLIT_WRITERS:
            cpu.flags |= 0x10
            splits += 1
        W.A716.compare_cpu(name, r['cpu'], cpu)
        W.A716.compare_ram(name, r['ram'], u['ram'])
        check(r['fs'].state() == u['fs'].state() and r['fs'].log == u['fs'].log, f'{name}: files')
        check(r['env'].log == u['env'].log, f'{name}: environment')
        if 'expected' in o:
            check(u['stores'] == o['expected'], f'{name}: original stores {u["stores"]} expected {o["expected"]}')
        stores[name] = [f'{a:04X}={v:04X}' for a, v in u['stores']]
        stops[want] = stops.get(want, 0) + 1
        calls += d.calls
        seen.update(u['seen_body'])
        edges.update(u['edges_body'])
        print(f'{name}: {want}, {d.calls} calls, {stores[name]}, {time.perf_counter()-tick:.3f}s', file=sys.stderr, flush=True)
    if only:
        return dict(only=only, stores=stores, end_states=stops)
    dec = ctx['decoded_body']
    cond = [i for i in dec.values() if i.mnemonic.startswith('j') and i.mnemonic != 'jmp']
    outcomes = {(i.address, t) for i in cond for t in (i.address + i.size, int(i.op_str, 16))}
    check(seen == set(dec), f'missing starts {set(dec) - seen}')
    check(edges == outcomes, f'outcome differences {outcomes ^ edges}')
    m, c, spec = build(ctx, reloc, stub, selected[0][1])
    for sp, cs in ((sp_min-1, SEG1C), (sp_min-2, SEG1C), (0xFFFD, SEG1C), (0xFFFE, SEG1C), (0xF000, 0xA000)):
        bad = Cpu.from_buffer_copy(c)
        bad.sp, bad.cs = sp, cs
        r = R.run_c(f, m, bad, spec)
        check(r['status'] == 'ARGUMENT' and bytes(r['cpu']) == bytes(bad) and r['ram'] == m, 'atomic refusal')
    r = R.run_c(f, m, c, spec, max_operands=1)
    d = r['diag']
    first_call = next(i.address for i in dec.values() if i.mnemonic == 'lcall')
    check(r['status'] == 'CALLEE' and d.calls == 1 and r['cpu'].ip == 0x0022 and
          (d.site_cs, d.site) == (c.cs, first_call + 5), 'operand budget stop')
    return dict(cases=len(selected), atomic_refusals='5/5', end_states=stops, calls_composed=calls,
                declared_af_splits=splits, callee_site_probes=1, starts=f'{len(seen)}/{len(dec)}',
                outcomes=f'{len(edges)}/{len(outcomes)}', stores=stores, cpu_words=14, ram_bytes=SIZE, flag_masks=0)
