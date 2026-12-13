#!/usr/bin/env python3
"""Emit overlay_u31_candidate_any_02eb_cpu from the shipped U31 body. Use --check to compare (byte-exact).
The flag helpers follow emit_ovl001c_0234.py verbatim. See docs/re/OVL_0031_02EB_CPU.md.
"""
import re
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from overlay_inventory import find_units, parse_mz
from emit_raw_cpu_c import Emitter


class NearCallEmitter(Emitter):
    """The generic emitter plus the one near CALL to +0255 (after PUSH BP / PUSH CS), composed as the merged entry."""
    def case(self, i):
        if i.mnemonic == 'call':
            assert i.op_str == '0x255', i.op_str
            nx = self.next[i.address]
            return (f'push(b,c,0x{nx:04X}u);c->ip=0x0255u;{{int s=call_candidate_0255(b,c,r);if(s)return (pr_status_t)s;}}'
                    f'if(c->cs!=caller||c->ip!=0x{nx:04X}u)return STATUS(TRANSFER);')
        return super().case(i)


ROOT = Path(__file__).resolve().parents[2]
exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x31]
code = ovr[unit['ovr_offset']:unit['ovr_offset'] + unit['code_size']]
START, END = 0x02EB, 0x03E4
CALLS = {0x0061: 'call_neighbor_1bf8', 0x002F: 'call_entry3_0729', 0x2433: 'call_target_filter_2433'}
e = NearCallEmitter(code[START:END], START, END, CALLS)
assert len(e.ins) == 97, len(e.ins)
far = [(i.address, i.op_str) for i in e.ins if i.mnemonic == 'lcall']
assert far == [(0x0335, '0x68, 0x61'), (0x034F, '0x96, 0x2f'), (0x0355, '0xba, 0x2433')], far
assert sorted(f for f in unit['fixups'] if START <= f < END) == [0x0338, 0x0352, 0x0358]
rep = e.undefined_report()
print('UNDEF 02EB:', [(hex(a), m, u, v) for a, m, _, u, v in rep])
assert all(not v for *_, v in rep), rep
cases = '\n'.join(e.cases())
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

header = '''#ifndef POOLRAD_RECOVERED_OVERLAY_U31_CANDIDATE_ANY_02EB_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U31_CANDIDATE_ANY_02EB_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u31_candidate_check_0255_cpu.h"
#include "poolrad/recovered/overlay_u5e_neighbor_1bf8.h"
#include "poolrad/recovered/overlay_u86_entry3_0729.h"
#include "poolrad/recovered/resident_00ba_target_filter_2433_cpu.h"

/* GAME.OVR U31 [02EB,03E4), candidate check over a target row. Enter from PUSH CS / CALL at +04EB or +062F with return
 * IP and CS, then [BP+6] (level byte), [BP+8] (row byte) and the far record argument [BP+0Ah], at SS:SP. Loaded EA stubs
 * only (0068:0061 -> U5E +1BF8, 0096:002F -> U86 +0729); the resident 00BA:2433 is a direct far call; +0255 is composed
 * at its near CALL. Original immutable code, 1 MiB flat A20-off RAM. No EGA aperture access (A0000..AFFFF), including
 * callees. CS, DS and SS outside 9001h..AFFFh. Entry SP in [00C4h, FFF4h]: RES_00BA:2433's 00B0h entry floor 14h below
 * entry is the binding minimum (U31 +0255 needs 00BCh, U5E +1BF8 0040h); the twelve-byte entry frame must not wrap.
 * See docs/re/OVL_0031_02EB_CPU.md. */
typedef pr_u31_0255_cpu pr_u31_02eb_cpu;

typedef struct {
    uint16_t pair_cs;                 /* loaded U3C6 segment (2433, +0255, +1BF8's slot getters) */
    uint16_t system_cs;               /* loaded SYSTEM segment (+1BF8's set IN) */
    size_t budget_2433;               /* RES_00BA:2433 host budget */
    size_t max_iterations_1bf8;       /* U5E +1BF8 host budget */
    size_t max_caller_iterations_0255, max_line_iterations_0255;  /* U31 +0255's U3C2 budgets */
    unsigned max_sort_loopbacks_0255;
    size_t max_loopbacks;             /* this body's one backward jump (LIMIT) */
} pr_u31_02eb_env;

typedef enum {
    PR_U31_02EB_OK = 0,    /* RETF 8 executed */
    PR_U31_02EB_ARGUMENT,  /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U31_02EB_CALLEE,    /* a callee stopped (budget, CODE or CALLEE), or a loaded stub is not the expected far JMP */
    PR_U31_02EB_TRANSFER,  /* nested transfer or unexpected return CS:IP */
    PR_U31_02EB_LIMIT      /* this body's back-edge budget exhausted */
} pr_u31_02eb_status;

typedef struct {
    uint16_t site_cs, site;  /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;              /* that callee's own status, -1 when none */
    unsigned calls;          /* calls entered (far and the near +0255) */
} pr_u31_02eb_diagnostic;

pr_u31_02eb_status pr_u31_candidate_any_02eb_cpu(uint8_t *ram, size_t ram_size, pr_u31_02eb_cpu *cpu,
                                                 const pr_u31_02eb_env *env, pr_u31_02eb_diagnostic *diagnostic);
#endif
'''

source = '''/* Generated U31 [02EB,03E4), one case per instruction. See docs/re/OVL_0031_02EB_CPU.md. */
#include "poolrad/recovered/overlay_u31_candidate_any_02eb_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U31_02EB_##s
typedef pr_u31_02eb_status pr_status_t;
typedef pr_u31_02eb_cpu pr_cpu_t;
typedef struct {
    const pr_u31_02eb_env *env;
    pr_u31_02eb_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u5e_1bf8_cpu) && sizeof(pr_cpu_t) == sizeof(pr_u86_0729_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u3c2_0909_cpu), "CPU14 layout");
HELPERS
static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

/* Every far shim is entered with the far frame pushed and CS:IP at the call target. */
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
static int call_neighbor_1bf8(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u5e_1bf8_cpu in; pr_u5e_1bf8_layout layout; int s; enter(b, c, r);
    if (!stub(b, c, 0x1BF8u)) return stop(r, -1, STATUS(CALLEE));
    layout.slots_cs = r->env->pair_cs; layout.system_cs = r->env->system_cs;
    memcpy(&in, c, sizeof in);
    s = (int)pr_u5e_neighbor_1bf8(b, RAM_SIZE, &in, &layout, r->env->max_iterations_1bf8);
    memcpy(c, &in, sizeof in);
    if (s == PR_U5E_1BF8_OK) return 0;
    return stop(r, s, s == PR_U5E_1BF8_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
static int call_entry3_0729(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u86_0729_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0729u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u86_entry3_0729(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    if (s == PR_U86_0729_OK) return 0;
    return stop(r, s, s == PR_U86_0729_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
/* RES_00BA:2433 is a direct far call into the loaded resident segment. */
static int call_target_filter_2433(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u3c2_0909_cpu in; int s; enter(b, c, r);
    memcpy(&in, c, sizeof in);
    s = (int)pr_res_00ba_target_filter_2433_cpu(b, RAM_SIZE, &in, r->env->pair_cs, r->env->budget_2433);
    memcpy(c, &in, sizeof in);
    if (s == PR_RES_2433_OK) return 0;
    return stop(r, s, s == PR_RES_2433_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
/* The near CALL +0255 (PUSH BP / PUSH CS already executed, return IP pushed) runs the merged composed entry. */
static int call_candidate_0255(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u31_0255_callee callee = PR_U31_0255_NO_CALLEE; int s, cs = 0; enter(b, c, r);
    s = (int)pr_u31_candidate_check_0255_cpu(b, RAM_SIZE, c, r->env->pair_cs, r->env->max_caller_iterations_0255,
                                             r->env->max_line_iterations_0255, r->env->max_sort_loopbacks_0255, &callee, &cs);
    if (s == PR_U31_0255_OK) return 0;
    return stop(r, s, s == PR_U31_0255_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}

pr_u31_02eb_status pr_u31_candidate_any_02eb_cpu(uint8_t *b, size_t ram_size, pr_u31_02eb_cpu *c,
                                                 const pr_u31_02eb_env *env, pr_u31_02eb_diagnostic *d)
{
    pr_u31_02eb_diagnostic fallback;
    pr_run run, *r = &run;
    uint16_t caller;
    size_t loops = 0, max_loopbacks;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x02EBu ||
        c->sp < 0x00C4u || c->sp > 0xFFF4u ||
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
targets = {ROOT / 'include/poolrad/recovered/overlay_u31_candidate_any_02eb_cpu.h': header,
           ROOT / 'src/recovered/overlay_u31_candidate_any_02eb_cpu.c': source}
if '--check' in sys.argv:
    bad = [str(p) for p, text in targets.items() if not p.is_file() or p.read_bytes() != text.encode('utf-8')]
    print('EMIT_CHECK', 'MISMATCH ' + ', '.join(bad) if bad else 'OK'); sys.exit(1 if bad else 0)
for p, text in targets.items():
    p.write_bytes(text.encode('utf-8'))
print('cases', len(e.ins))
