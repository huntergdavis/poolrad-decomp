#!/usr/bin/env python3
"""Emit overlay_u1c_party_stats_1435_cpu from the shipped U1C body. Use --check to compare.
The flag helpers follow emit_ovl001c_0234.py verbatim. See docs/re/OVL_001C_1435_CPU.md.
"""
import re
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from overlay_inventory import find_units, parse_mz
from emit_raw_cpu_c import Emitter


class DivEmitter(Emitter):
    """The generic emitter plus the near CALL to the nested 13D7 and DIV r/m16, as in emit_ovl03bd_0e08.py. DX:AX / src; a zero divisor or a quotient
    above FFFFh is the #DE fault, reported as DIVIDE at the DIV (original: INT 0, runtime error 200). Flags kept."""
    def case(self, i):
        if i.mnemonic == 'div':
            assert i.operands[0].size == 2
            return (f'if(div16(c,{self.rd(i.operands[0], i)})){{c->ip=0x{i.address:04X}u;return STATUS(DIVIDE);}}'
                    f'c->ip=0x{self.next[i.address]:04X}u;')
        if i.mnemonic == 'call':
            assert i.op_str == '0x13d7', i.op_str
            nx = self.next[i.address]
            return (f'push(b,c,0x{nx:04X}u);c->ip=0x13D7u;{{int s=call_frame_13d7(b,c,dg);if(s)return (pr_status_t)s;}}'
                    f'if(c->cs!=caller||c->ip!=0x{nx:04X}u)return STATUS(TRANSFER);')
        return super().case(i)

ROOT = Path(__file__).resolve().parents[2]
exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x1C]
code = ovr[unit['ovr_offset']:unit['ovr_offset'] + unit['code_size']]
START, END = 0x1435, 0x1629
CALLS = {0x002A: 'call_loader_0000', 0x0025: 'call_slot_0136', 0x004D: 'call_word_06af', 0x2199: 'call_sidecar_2199'}
e = DivEmitter(code[START:END], START, END, CALLS)
assert len(e.ins) == 177, len(e.ins)
far = [(i.address, i.op_str) for i in e.ins if i.mnemonic == 'lcall']
assert far == [(0x143E, '0x2b, 0x2a'), (0x1463, '0x2b, 0x4d'), (0x1470, '0x2b, 0x25'), (0x147B, '0x2b, 0x25'), (0x148B, '0x2b, 0x4d'), (0x149B, '0x2b, 0x4d'), (0x14AB, '0x2b, 0x4d'), (0x14BB, '0x2b, 0x4d'), (0x14F9, '0xba, 0x2199')], far
rep = e.undefined_report()
assert not rep, rep
print('UNDEF 1435: none (0 undefined-flag producers)')
cases = '\n'.join(e.cases())
# RETF is a successful return, so there is no stopping call to report.
assert cases.count('return STATUS(OK);') == 1
cases = cases.replace('return STATUS(OK);', 'dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);')

HELPERS = '''static size_t physical(uint16_t seg, uint16_t off) { return (((size_t)seg << 4u) + off) & MASK; }
static uint16_t word_at(const uint8_t *b, size_t at) { return (uint16_t)(b[at] | ((uint16_t)b[(at + 1u) & MASK] << 8u)); }
static uint8_t rd8(const uint8_t *b, uint16_t seg, uint16_t off) { return b[physical(seg, off)]; }
static uint16_t rd16(const uint8_t *b, uint16_t seg, uint16_t off) { return word_at(b, physical(seg, off)); }
static void wr8(uint8_t *b, uint16_t seg, uint16_t off, uint8_t v) { b[physical(seg, off)] = v; }
static void wr16(uint8_t *b, uint16_t seg, uint16_t off, uint16_t v)
{
    size_t at = physical(seg, off);
    b[at] = (uint8_t)v; b[(at + 1u) & MASK] = (uint8_t)(v >> 8u);
}
static void push(uint8_t *b, pr_cpu_t *c, uint16_t v) { c->sp = (uint16_t)(c->sp - 2u); wr16(b, c->ss, c->sp, v); }
static uint16_t pop(uint8_t *b, pr_cpu_t *c) { uint16_t v = rd16(b, c->ss, c->sp); c->sp = (uint16_t)(c->sp + 2u); return v; }
static void szp(pr_cpu_t *c, uint16_t r, unsigned bits)
{
    uint8_t p = (uint8_t)r;
    p ^= (uint8_t)(p >> 4u); p ^= (uint8_t)(p >> 2u); p ^= (uint8_t)(p >> 1u);
    if ((p & 1u) == 0u) c->flags |= 0x04u;
    if ((r & (bits == 8u ? 0xFFu : 0xFFFFu)) == 0u) c->flags |= 0x40u;
    if (r & (bits == 8u ? 0x80u : 0x8000u)) c->flags |= 0x80u;
}
static uint16_t arith(pr_cpu_t *c, uint16_t l, uint16_t r, unsigned carry, unsigned bits, unsigned sub)
{
    uint32_t mask = bits == 8u ? 0xFFu : 0xFFFFu, sign = bits == 8u ? 0x80u : 0x8000u;
    uint32_t wide = sub ? (uint32_t)l - r - carry : (uint32_t)l + r + carry;
    uint16_t res = (uint16_t)(wide & mask);
    c->flags &= (uint16_t)~0x08D5u;
    if (sub ? (uint32_t)l < (uint32_t)r + carry : wide > mask) c->flags |= 1u;
    if ((l ^ r ^ res) & 0x10u) c->flags |= 0x10u;
    if ((sub ? (l ^ r) & (l ^ res) : (uint16_t)~(l ^ r) & (l ^ res)) & sign) c->flags |= 0x800u;
    szp(c, res, bits); return res;
}
static uint16_t logic(pr_cpu_t *c, uint16_t v, unsigned bits)
{
    v = (uint16_t)(v & (bits == 8u ? 0xFFu : 0xFFFFu)); c->flags &= (uint16_t)~0x08D5u; szp(c, v, bits); return v;
}
/* INC/DEC: CF kept; AF from the low nibble; OF on the signed boundary; SZP from the result. */
static uint16_t incdec(pr_cpu_t *c, uint16_t v, unsigned bits, unsigned dec)
{
    uint16_t mask = bits == 8u ? 0xFFu : 0xFFFFu, sign = bits == 8u ? 0x80u : 0x8000u;
    uint16_t res = (uint16_t)((dec ? v - 1u : v + 1u) & mask);
    c->flags &= (uint16_t)~0x08D4u;
    if (dec ? (v & 0x0Fu) == 0u : (res & 0x0Fu) == 0u) c->flags |= 0x10u;
    if (dec ? (v & mask) == sign : res == sign) c->flags |= 0x800u;
    szp(c, res, bits); return res;
}
/* SHL/SHR, count masked to 5 bits; a zero count changes nothing. CF is the last bit out; OF is MSB(v<<(n-1)) ^
 * MSB(result) for SHL and MSB(v>>(n-1)) ^ MSB(result) for SHR; AF := 1 for a nonzero count (pinned). */
static uint16_t shift(pr_cpu_t *c, uint16_t v, uint8_t n, unsigned bits, unsigned right)
{
    uint32_t mask = bits == 8u ? 0xFFu : 0xFFFFu, sign = bits == 8u ? 0x80u : 0x8000u, pre, res;
    n &= 0x1Fu;
    if (n == 0u) return v;
    v = (uint16_t)(v & mask);
    pre = right ? ((uint32_t)v >> (n - 1u)) : (((uint32_t)v << (n - 1u)) & mask);
    res = right ? (pre >> 1u) : ((pre << 1u) & mask);
    c->flags &= (uint16_t)~0x08D5u;
    c->flags |= 0x10u;
    if (right ? (pre & 1u) : (pre & sign)) c->flags |= 1u;
    if ((pre ^ res) & sign) c->flags |= 0x800u;
    szp(c, (uint16_t)res, bits); return (uint16_t)res;
}
/* MUL r/m16 (pinned MULW): DX:AX := AX * src; CF = OF = (DX != 0); SF/AF kept; ZF from AX; PF from all of DX:AX. */
static void mul16(pr_cpu_t *c, uint16_t src)
{
    uint32_t p = (uint32_t)c->ax * src;
    c->ax = (uint16_t)p; c->dx = (uint16_t)(p >> 16u);
    /* Pinned MULW: SF/AF kept, ZF from AX, PF is the even parity of all four bytes of DX:AX. */
    {
        uint32_t fold = p;
        fold ^= fold >> 16; fold ^= fold >> 8; fold ^= fold >> 4; fold ^= fold >> 2; fold ^= fold >> 1;
        c->flags = (uint16_t)((c->flags & ~0x0845u) | (c->dx != 0u ? 0x0801u : 0u) |
                                (c->ax == 0u ? 0x0040u : 0u) | ((fold & 1u) ? 0u : 0x0004u));
    }
}

/* DIV r/m16: DX:AX / src into AX (quotient) and DX (remainder). A zero divisor or a quotient above FFFFh is the #DE
 * fault, reported instead of delivered. Flags are kept (Unicorn's DIV leaves them unchanged). */
static int div16(pr_cpu_t *c, uint16_t src)
{
    uint32_t n = ((uint32_t)c->dx << 16) | c->ax;
    if (src == 0u || n / src > 0xFFFFu) return 1;
    c->ax = (uint16_t)(n / src); c->dx = (uint16_t)(n % src); return 0;
}

'''

header = '''#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_PARTY_STATS_1435_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_PARTY_STATS_1435_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u25_loader_0000.h"
#include "poolrad/recovered/overlay_u25_slot_value_0136.h"
#include "poolrad/recovered/overlay_u25_store_word_0c77_cpu.h"
#include "poolrad/recovered/overlay_u1c_store_frame_13d7_cpu.h"
#include "poolrad/recovered/resident_00ba_sidecar_lookup_2199_cpu.h"

/* GAME.OVR U1C [1435,1629), ECL party statistics (sidecar count, minimum, maximum, average). Enter at +1435 from
 * PUSH CS / CALL at +3043 with return IP and CS at SS:SP. Loaded EA stubs only.
 * Original immutable code, 1 MiB flat A20-off RAM. No EGA aperture access (A0000..AFFFF), including
 * indirect windows and callees. CS, DS and SS outside 9001h..AFFFh.
 * Entry SP in [PR_U1C_1435_SP_MIN, FFFCh]. The deepest store is on the nested 13D7 path: saved BP, 1Ah local
 * bytes, PUSH BP / PUSH CS / return IP, 13D7's saved BP, two 0C77 arguments and its far frame (2Ch) above the
 * 0C77 floor 0C50h, which also meets 13D7's own 0C5Ah entry minimum.
 * See docs/re/OVL_001C_1435_CPU.md for fixture scope and callees. */
#ifndef PR_U1C_1435_SP_MIN
#define PR_U1C_1435_SP_MIN SPMIN
#endif

typedef pr_u25_0c77_cpu pr_u1c_1435_cpu;

typedef struct {
    uint16_t system_cs;            /* SYSTEM segment for U25:0000's string calls */
    size_t max_operands;           /* U25:0000 operand-header budget (OPERAND_LIMIT -> CALLEE) */
    size_t max_string_iterations;  /* U25:0000 string-core budget (STRING_LIMIT -> CALLEE) */
    pr_u25_0c77_env store;         /* max_loopbacks also bounds outer back-edges separately */
} pr_u1c_1435_env;

typedef enum {
    PR_U1C_1435_OK = 0,        /* RETF executed */
    PR_U1C_1435_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U1C_1435_CALLEE,        /* a callee stopped (including a budget stop), or a stub is not the expected far JMP */
    PR_U1C_1435_TRANSFER,      /* nested transfer or unexpected return CS:IP */
    PR_U1C_1435_EXIT,          /* exit-class stop in the store chain: Halt reached or Ctrl-Break */
    PR_U1C_1435_RUNERROR,      /* RunError entered inside 0C77's LoadWallSet path */
    PR_U1C_1435_LIMIT,         /* outer back-edge budget exhausted */
    PR_U1C_1435_PORT,          /* reserved: the generated body has no OUT */
    PR_U1C_1435_DIVIDE         /* DIV #DE at the DIV (original INT 0, runtime error 200); nothing delivered */
} pr_u1c_1435_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered */
    pr_u25_0c77_diagnostic store;
} pr_u1c_1435_diagnostic;

pr_u1c_1435_status pr_u1c_party_stats_1435_cpu(uint8_t *ram, size_t ram_size, pr_u1c_1435_cpu *cpu,
                                             const pr_u1c_1435_env *env, pr_u1c_1435_diagnostic *diagnostic);
#endif
'''

source = '''/* Generated U1C [1435,1629), one case per instruction. See docs/re/OVL_001C_1435_CPU.md. */
#include "poolrad/recovered/overlay_u1c_party_stats_1435_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_1435_##s
typedef pr_u1c_1435_status pr_status_t;
typedef pr_u1c_1435_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_1435_env *env;
    pr_u1c_1435_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_res_2199_cpu), "CPU14 layout");
HELPERS
static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

/* Every shim is entered with the far frame pushed and CS:IP at the stub. A non-success status keeps the CPU as the callee
 * left it and records the continuation (the return address on the stack at entry). */
static void enter(const uint8_t *b, const pr_cpu_t *c, pr_run *r)
{
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
}
static int stop(pr_run *r, int status, int result) { r->d->status = status; return result; }
/* The loaded overlay stub at CS:IP must be EA <entry> <segment>; follow it (the far JMP pushes nothing). */
static int stub(const uint8_t *b, pr_cpu_t *c, uint16_t entry)
{
    uint16_t s = c->cs, at = c->ip;
    if (!plain_segment(s) || rd8(b, s, at) != 0xEAu || rd16(b, s, (uint16_t)(at + 1u)) != entry) return 0;
    c->cs = rd16(b, s, (uint16_t)(at + 3u)); c->ip = entry; return 1;
}
static int call_loader_0000(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0000_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0000u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_load_operands_0000(b, RAM_SIZE, &in, r->env->system_cs, r->env->max_operands, r->env->max_string_iterations);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_0000_OK) return 0;
    return stop(r, s, s == PR_U25_0000_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
static int call_slot_0136(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_slot_value_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0136u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_slot_value_0136(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_SLOT_VALUE_OK) return 0;
    return stop(r, s, s == PR_U25_SLOT_VALUE_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
static int call_word_06af(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0000_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x06AFu)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_word_06af(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_0000_OK) return 0;
    return stop(r, s, s == PR_U25_0000_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
static int call_store_0c77(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    int s; enter(b, c, r);
    if (!stub(b, c, 0x0C77u)) return stop(r, -1, STATUS(CALLEE));
    s = (int)pr_u25_store_word_0c77_cpu(b, RAM_SIZE, c, &r->env->store, &r->d->store);
    if (s == PR_U25_0C77_OK) return 0;
    if (s == PR_U25_0C77_TRANSFER) return stop(r, s, STATUS(TRANSFER));
    return stop(r, s, s == PR_U25_0C77_EXIT ? STATUS(EXIT) : s == PR_U25_0C77_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}

/* RES_00BA:2199 (sidecar lookup) is a direct far call into the loaded resident segment. Its loop budget is the
 * store environment's max_loopbacks (LIMIT -> CALLEE). */
static int call_sidecar_2199(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_res_2199_cpu in; int s; enter(b, c, r);
    memcpy(&in, c, sizeof in);
    s = (int)pr_res_00ba_2199_cpu(b, RAM_SIZE, &in, (unsigned)r->env->store.max_loopbacks);
    memcpy(c, &in, sizeof in);
    return s != PR_RES_2199_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
/* The nested 13D7 (PUSH BP / PUSH CS already executed, return IP pushed) is the composed generated entry. Its four
 * 0C77 calls count as this body's calls; a stop inside it reports its stopping site and status. */
static int call_frame_13d7(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u1c_13d7_env env; pr_u1c_13d7_diagnostic d; int s;
    env.system_cs = r->env->system_cs; env.max_operands = r->env->max_operands;
    env.max_string_iterations = r->env->max_string_iterations; env.store = r->env->store;
    s = (int)pr_u1c_store_frame_13d7_cpu(b, RAM_SIZE, c, &env, &d);
    r->d->calls += d.calls; r->d->store = d.store;
    if (s == PR_U1C_13D7_OK) return 0;
    r->d->site_cs = d.site_cs; r->d->site = d.site; r->d->status = d.status;
    if (s == PR_U1C_13D7_TRANSFER) return STATUS(TRANSFER);
    if (s == PR_U1C_13D7_EXIT) return STATUS(EXIT);
    if (s == PR_U1C_13D7_RUNERROR) return STATUS(RUNERROR);
    return STATUS(CALLEE);
}

pr_u1c_1435_status pr_u1c_party_stats_1435_cpu(uint8_t *b, size_t ram_size, pr_u1c_1435_cpu *c,
                                             const pr_u1c_1435_env *env, pr_u1c_1435_diagnostic *d)
{
    pr_u1c_1435_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    size_t loops = 0, max_loopbacks;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x1435u ||
        c->sp < PR_U1C_1435_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    max_loopbacks = env->store.max_loopbacks;
    for (;;) {
        switch (c->ip) {
CASES
        default: return STATUS(TRANSFER);
        }
    }
}
'''

SP_MIN = '0x0C7Cu'
cases = cases.replace('return STATUS(LIMIT);', 'dg->d->site_cs=0u;dg->d->site=0u;return STATUS(LIMIT);')
header = header.replace('SPMIN', SP_MIN)
source = source.replace('HELPERS', HELPERS).replace('CASES', cases)
for name in ('mul16', 'shift', 'incdec', 'logic'):
    if name + '(c,' not in cases:
        source = re.sub(r'(/\*[^/]*?\*/\n)?static [a-z0-9_ ]+\*?' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
if 'wr8(' not in cases:   # this body stores no bytes; drop the one-line helper so -Werror stays clean
    source = re.sub(r'static void wr8\(.*?\n', '', source, count=1)
# prune.py: emit-time pruning of unused shims, helpers and loop budget
for name in sorted(n for n in set(re.findall(r'static int (call_\w+)\(', source)) - set(CALLS.values()) if n + '(' not in cases):
    source = re.sub(r'static int ' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
for name in ('arith', 'szp'):
    if name + '(c,' not in cases and name + '(c, ' not in source.replace('static uint16_t ' + name, ''):
        source = re.sub(r'static (?:uint16_t|void) ' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
if not any(i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address for i in e.ins if i.op_str.startswith('0x')):
    source = source.replace('    size_t loops = 0, max_loopbacks;\n', '    /* No backward jump in this body: no loop budget. */\n')
    source = source.replace('    max_loopbacks = env->store.max_loopbacks;\n', '')
targets = {ROOT / 'include/poolrad/recovered/overlay_u1c_party_stats_1435_cpu.h': header,
           ROOT / 'src/recovered/overlay_u1c_party_stats_1435_cpu.c': source}
if '--check' in sys.argv:
    bad = [str(p) for p, text in targets.items() if not p.is_file() or p.read_bytes() != text.encode('utf-8')]
    print('EMIT_CHECK', 'MISMATCH ' + ', '.join(bad) if bad else 'OK'); sys.exit(1 if bad else 0)
for p, text in targets.items():
    p.write_bytes(text.encode('utf-8'))
print('cases', len(e.ins))
