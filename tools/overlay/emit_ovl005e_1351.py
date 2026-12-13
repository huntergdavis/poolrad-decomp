#!/usr/bin/env python3
"""Emit overlay_u5e_slot_minimum_1351_cpu from the shipped U5E body. Use --check to compare (byte-exact).
The flag helpers follow emit_ovl001c_0234.py verbatim. See docs/re/OVL_005E_1351_CPU.md.
"""
import re
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from overlay_inventory import find_units, parse_mz
from emit_raw_cpu_c import Emitter

ROOT = Path(__file__).resolve().parents[2]
exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x5E]
code = ovr[unit['ovr_offset']:unit['ovr_offset'] + unit['code_size']]
START, END = 0x1351, 0x1406
CALLS = {0x2433: 'call_target_filter_2433'}
e = Emitter(code[START:END], START, END, CALLS)
assert len(e.ins) == 62, len(e.ins)
far = [(i.address, i.op_str) for i in e.ins if i.mnemonic == 'lcall']
assert far == [(0x1370, '0xba, 0x2433')], far
assert sorted(f for f in unit['fixups'] if START <= f < END) == [0x1373]
rep = e.undefined_report()
assert [(a, m, u) for a, m, _, u, _ in rep] == [(0x13A0, 'shl', 'A'), (0x13A2, 'shl', 'A')] and all(not v for *_, v in rep), rep
print('UNDEF 1351: two SHL producers (A) -> never observed (MOV/CMP before any reader)')
cases = '\n'.join(e.cases())
# RETF 8 is a successful return, so there is no stopping call to report.
assert cases.count('return STATUS(OK);') == 1
cases = cases.replace('return STATUS(OK);', 'r->d->site_cs=0u;r->d->site=0u;return STATUS(OK);')
cases = cases.replace('return STATUS(LIMIT);', 'r->d->site_cs=0u;r->d->site=0u;return STATUS(LIMIT);')
cases = cases.replace('(b,c,dg)', '(b,c,r)')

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

'''

header = '''#ifndef POOLRAD_RECOVERED_OVERLAY_U5E_SLOT_MINIMUM_1351_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U5E_SLOT_MINIMUM_1351_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/resident_00ba_target_filter_2433_cpu.h"

/* GAME.OVR U5E [1351,1406), slot minimum after the resident target filter. Public entry 10 (far) and a near caller at
 * +120A; enter with return IP and CS, then the out far pointer [BP+6] and the filter's far argument [BP+0Ah], at SS:SP.
 * Original immutable code, 1 MiB flat A20-off RAM. No EGA aperture access (A0000..AFFFF), including the slot records,
 * their +108 targets and the callee. CS, DS and SS outside 9001h..AFFFh.
 * Entry SP in [00C6h, FFF4h]: RES_00BA:2433's 00B0h entry floor plus saved BP, 0Ah local bytes, three argument words and
 * the far frame (16h); the twelve-byte entry frame must not wrap. See docs/re/OVL_005E_1351_CPU.md. */
typedef pr_u3c2_0909_cpu pr_u5e_1351_cpu;

typedef struct {
    uint16_t pair_cs;      /* the loaded U3C6 segment RES_00BA:2433 composes */
    size_t budget_2433;    /* RES_00BA:2433's host budget (LIMIT -> CALLEE) */
    size_t max_loopbacks;  /* bound on this body's one backward jump (LIMIT) */
} pr_u5e_1351_env;

typedef enum {
    PR_U5E_1351_OK = 0,    /* RETF 8 executed */
    PR_U5E_1351_ARGUMENT,  /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U5E_1351_CALLEE,    /* RES_00BA:2433 stopped (budget or callee), or its argument check refused */
    PR_U5E_1351_TRANSFER,  /* nested transfer or unexpected return CS:IP */
    PR_U5E_1351_LIMIT      /* this body's back-edge budget exhausted */
} pr_u5e_1351_status;

typedef struct {
    uint16_t site_cs, site;  /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;              /* that callee's own status, -1 when none */
    unsigned calls;          /* calls entered */
} pr_u5e_1351_diagnostic;

pr_u5e_1351_status pr_u5e_slot_minimum_1351_cpu(uint8_t *ram, size_t ram_size, pr_u5e_1351_cpu *cpu,
                                                const pr_u5e_1351_env *env, pr_u5e_1351_diagnostic *diagnostic);
#endif
'''

source = '''/* Generated U5E [1351,1406), one case per instruction. See docs/re/OVL_005E_1351_CPU.md. */
#include "poolrad/recovered/overlay_u5e_slot_minimum_1351_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U5E_1351_##s
typedef pr_u5e_1351_status pr_status_t;
typedef pr_u5e_1351_cpu pr_cpu_t;
typedef struct {
    const pr_u5e_1351_env *env;
    pr_u5e_1351_diagnostic *d;
} pr_run;
HELPERS
static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

/* RES_00BA:2433 is a direct far call into the loaded resident segment (relocated segment word at +1373). */
static int call_target_filter_2433(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    int s;
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
    s = (int)pr_res_00ba_target_filter_2433_cpu(b, RAM_SIZE, c, r->env->pair_cs, r->env->budget_2433);
    if (s == PR_RES_2433_OK) return 0;
    r->d->status = s;
    return s == PR_RES_2433_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE);
}

pr_u5e_1351_status pr_u5e_slot_minimum_1351_cpu(uint8_t *b, size_t ram_size, pr_u5e_1351_cpu *c,
                                                const pr_u5e_1351_env *env, pr_u5e_1351_diagnostic *d)
{
    pr_u5e_1351_diagnostic fallback;
    pr_run run, *r = &run;
    uint16_t caller;
    size_t loops = 0, max_loopbacks;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x1351u ||
        c->sp < 0x00C6u || c->sp > 0xFFF4u ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    max_loopbacks = env->max_loopbacks;
    for (;;) {
        switch (c->ip) {
CASES
        default: return STATUS(TRANSFER);
        }
    }
}
'''

source = source.replace('HELPERS', HELPERS).replace('CASES', cases)
for name in ('mul16', 'shift', 'incdec', 'logic', 'arith'):
    if name + '(c,' not in cases:
        source = re.sub(r'(/\*[^/]*?\*/\n)?static [a-z0-9_ ]+\*?' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
if 'wr8(' not in cases:
    source = re.sub(r'static void wr8\(.*?\n', '', source, count=1)
targets = {ROOT / 'include/poolrad/recovered/overlay_u5e_slot_minimum_1351_cpu.h': header,
           ROOT / 'src/recovered/overlay_u5e_slot_minimum_1351_cpu.c': source}
if '--check' in sys.argv:
    bad = [str(p) for p, text in targets.items() if not p.is_file() or p.read_bytes() != text.encode('utf-8')]
    print('EMIT_CHECK', 'MISMATCH ' + ', '.join(bad) if bad else 'OK'); sys.exit(1 if bad else 0)
for p, text in targets.items():
    p.write_bytes(text.encode('utf-8'))
print('cases', len(e.ins))
