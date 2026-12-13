#!/usr/bin/env python3
"""Regenerate src/recovered/overlay_u25_store_word_0c77_cpu.c and its header with emit_raw_cpu_c.py.

python3 tools/overlay/emit_ovl0025_0c77.py [--check]   (--check compares instead of writing)
Needs the owner START.EXE and GAME.OVR under resources/. One generated case per original instruction for GAME.OVR
unit 25h [0C77,0E0C) (public entry 10, the ECL store word) and the same unit's [06FB,0756) (the credited address-class
helper called at +0C81 by PUSH CS; CALL). The +0CD5 PUSH CS; CALL composes pr_u25_store_hook_0a74_cpu (with its own
0802:094A and U3BD:0E08 closure). Shared arithmetic and flag helpers are taken verbatim from emit_ovl0025_0a74.py /
emit_ovl03bd_0e08.py so helper bodies keep their flag-census rows. Prints the undefined-flag observability report."""
import re
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from overlay_inventory import find_units, parse_mz
from emit_raw_cpu_c import Emitter

ROOT = Path(__file__).resolve().parents[2]
exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x25]
code = ovr[unit['ovr_offset']:unit['ovr_offset'] + unit['code_size']]
START, END = 0x0C77, 0x0E0C
CLS_START, CLS_END = 0x06FB, 0x0756
# The 0D91 loop subtracts 4 from the unsigned word [BP+6] until it is 0..3, so it takes at most FFFFh/4 = 16383
# back-edges; the cap is one above that and LIMIT is unreachable (a proof, not a safety budget).
MAX_LOOPBACKS = 16384


class NearEmitter(Emitter):
    """Adds the in-unit near CALL (always preceded by PUSH CS here, so the callee's RETF returns to CS:next)."""
    def case(self, i):
        if i.mnemonic == 'call':
            t, nx = int(i.op_str, 16), i.address + i.size
            return (f'push(b,c,0x{nx:04X}u);c->ip=0x{t:04X}u;{{int s={self.calls[t]}(b,c,dg);if(s)return (pr_status_t)s;}}'
                    f'if(c->cs!=caller||c->ip!=0x{nx:04X}u)return STATUS(TRANSFER);')
        return super().case(i)


CALLS = {0x06FB: 'call_class_06fb', 0x0A74: 'call_store_hook_0a74'}
e = NearEmitter(code[START:END], START, END, CALLS)
e_06fb = Emitter(code[CLS_START:CLS_END], CLS_START, CLS_END, {})
assert len(e.ins) == 141, len(e.ins)
assert len(e_06fb.ins) == 28, len(e_06fb.ins)
calls = [(i.address, i.op_str) for i in e.ins if i.mnemonic == 'call']
assert calls == [(0x0C81, '0x6fb'), (0x0CD5, '0xa74')], calls
assert all(e.ins[k - 1].mnemonic == 'push' and e.ins[k - 1].op_str == 'cs'
           for k, i in enumerate(e.ins) if i.mnemonic == 'call'), 'every near call is PUSH CS; CALL'
for tag, em in (('0C77', e), ('06FB', e_06fb)):
    rep = em.undefined_report()
    seen = [r for r in rep if r[4]]
    assert not seen, (tag, seen)
    print(f'UNDEF {tag}: {len(rep)} producer(s), none observed' + ''.join(f'; {a:04X} {m} {o} ({u})' for a, m, o, u, _ in rep))
cases = '\n'.join(e.cases()).replace('++loops;', '++loops;dg->d->loopbacks=loops;')
cases_06fb = '\n'.join(e_06fb.cases())
assert cases.count('STATUS(LIMIT)') == 1 and 'loops' not in cases_06fb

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

header = '''#ifndef POOLRAD_RECOVERED_OVERLAY_U25_STORE_WORD_0C77_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U25_STORE_WORD_0C77_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u25_store_hook_0a74_cpu.h"

/* Raw-CPU, full-state model of GAME.OVR unit 25h +[0C77,0E0C) (405 bytes, 141 instructions, RETF 4), public entry 10:
 * the ECL store word, called far with (address [BP+8] word, value [BP+6] word). Generated by
 * tools/overlay/emit_ovl0025_0c77.py. The earlier bounded overlay_u25_store_word_0c77.c is unchanged; this entry composes
 * every callee on the live 1 MiB RAM:
 *   0C7D  class := U25:06FB(address) (re-emitted here as 28 raw-CPU instructions from unit 25h [06FB,0756), reached by
 *         PUSH CS; CALL): 0 for 4900h..4CFFh, 1 for 6B00h..6EFFh, 2 for 9700h..98FFh, 3 for 9900h..B6FFh, else 4.
 *   0C8C  class 0: word (DS:[49D2] far) + 2*address + 6E00h := value; address 49FDh or 49FEh sets DS:[84E8] := 1.
 *   0CB7  class 1: word (DS:[49D6] far) + 2*address + 2A00h := value, then U25:0A74(address, value) by PUSH CS; CALL
 *         (the composed pr_u25_store_hook_0a74_cpu, with 0802:094A and U3BD:0E08 LoadWallSet).
 *   0CDB  class 2: word (DS:[49DA] far) + 2*address - 2E00h := value.
 *   0CF5  class 3: byte (DS:[49DE] far) + address + 6700h := low(value).
 *   0D14  class 4, address < BF68h: 3DEh -> DS:[84CC] := value; B8h -> DS:[84CE]; B9h -> DS:[84D0]; others none.
 *   0D5B  class 4, rel := address - BF68h (stored to [BP+8]): E3h -> DS:[84E6] := 1, DS:[6AAD] := low(value);
 *         E4h -> DS:[6AAE] := low(value), DS:[84E6] := 1; E5h -> DS:[6AAF] := 2*(value mod 4) (the 0D91 loop subtracts
 *         4 from [BP+6] until it is 0..3), DS:[84E6] := 1; F1h -> DS:[6F68] := low(value), DS:[84E5] := 1;
 *         F7h -> DS:[6F69] := low(value), DS:[84E5] := 1; others (including 10BAh) none.
 * All far-pointer offsets wrap at 16 bits. Each callee must return to the instruction after its call (else TRANSFER).
 * FLAT: exactly 1 MiB of A20-off ordinary RAM; no EGA; the A0000..AFFFF aperture is excluded by contract. Initial CS,
 * DS and SS outside 9001h..AFFFh; the window targets DS:[49D2/49D6/49DA/49DE], the record DS:[5D92] and LoadWallSet's
 * far buffer/heap operands lie in ordinary RAM outside A0000..AFFFF. Immutable code. Entry IP 0C77h; entry SP in
 * [PR_U25_0C77_SP_MIN, FFF8h], checked atomically before any change (binding: 0A74's 0C44h floor plus this body's 0Ch
 * frame above the store-hook call). No interrupts, faults or code writes; the one loop is bounded (above). */
#ifndef PR_U25_0C77_SP_MIN
#define PR_U25_0C77_SP_MIN SPMIN  /* the audit's SP scan alone overrides this */
#endif

typedef pr_u25_0a74_cpu pr_u25_0c77_cpu;
typedef pr_u25_0a74_env pr_u25_0c77_env;

typedef enum {
    PR_U25_0C77_OK = 0,        /* RETF 4 executed */
    PR_U25_0C77_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U25_0C77_CALLEE,        /* a callee stopped */
    PR_U25_0C77_TRANSFER,      /* a callee returned somewhere other than the instruction after its call */
    PR_U25_0C77_EXIT,          /* Halt reached inside LoadWallSet (QUIT, ReadKey, loader or 003B) */
    PR_U25_0C77_RUNERROR,      /* RunError entered inside LoadWallSet (FreeMem, loader or 003B) */
    PR_U25_0C77_LIMIT,         /* unreachable: the 0D91 loop takes at most 16383 back-edges; the cap is 16384 */
    PR_U25_0C77_PORT           /* reserved: the generated 0C77 and 06FB bodies have no OUT */
} pr_u25_0c77_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered (06FB + 0A74) */
    size_t loopbacks;          /* 0D91 back-edges taken */
    pr_u25_0a74_diagnostic hook;
} pr_u25_0c77_diagnostic;

pr_u25_0c77_status pr_u25_store_word_0c77_cpu(uint8_t *ram, size_t ram_size, pr_u25_0c77_cpu *cpu,
                                              const pr_u25_0c77_env *env, pr_u25_0c77_diagnostic *diagnostic);
#endif
'''

source = '''/* GAME.OVR unit 25h +0C77 ECL store word, raw CPU (docs/re/OVL_0025_0C77_CPU.md). Generated; one case per original
 * instruction for U25:[0C77,0E0C) and U25:[06FB,0756); operands reread in source order. */
#include "poolrad/recovered/overlay_u25_store_word_0c77_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U25_0C77_##s
typedef pr_u25_0c77_status pr_status_t;
typedef pr_u25_0c77_cpu pr_cpu_t;
typedef struct {
    const pr_u25_0c77_env *env;
    pr_u25_0c77_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0a74_cpu), "CPU14 layout");
HELPERS
static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

/* Every shim is entered with the call frame (CS, then IP) pushed and IP at the callee. A non-success status keeps the
 * CPU as the callee left it and records the continuation (the return address on the stack at entry). */
static void enter(const uint8_t *b, const pr_cpu_t *c, pr_run *r)
{
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
}
static int stop(pr_run *r, int status, int result) { r->d->status = status; return result; }

static pr_status_t run_06fb(uint8_t *b, pr_cpu_t *c)
{
    for (;;) {
        switch (c->ip) {
CASES_06FB
        default: return STATUS(TRANSFER);
        }
    }
}

/* Credited U25:06FB (address class, 91 bytes / 28 instructions, RETF 2), re-emitted directly from GAME.OVR unit 25h
 * [06FB,0756) on the live CPU/RAM frame in the caller's CS; coexists with the u25_06d3_06fb models and with
 * overlay_u25_store_word_0c77.c's internal classifier. */
static int call_class_06fb(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    int s;
    enter(b, c, r);
    s = (int)run_06fb(b, c);
    return s ? stop(r, -1, s) : 0;
}

/* U25:0A74 store hook (composed pr_u25_store_hook_0a74_cpu, which checks its own entry window; this body's SP floor
 * guarantees it accepts). Its RETF 4 pops the PUSH CS; CALL frame and both arguments. */
static int call_store_hook_0a74(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    int s;
    enter(b, c, r);
    s = (int)pr_u25_store_hook_0a74_cpu(b, RAM_SIZE, c, r->env, &r->d->hook);
    if (s == PR_U25_0A74_OK) return 0;
    return stop(r, s, s == PR_U25_0A74_EXIT ? STATUS(EXIT) : s == PR_U25_0A74_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}

pr_u25_0c77_status pr_u25_store_word_0c77_cpu(uint8_t *b, size_t ram_size, pr_u25_0c77_cpu *c,
                                              const pr_u25_0c77_env *env, pr_u25_0c77_diagnostic *d)
{
    pr_u25_0c77_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    size_t loops = 0u;
    const size_t max_loopbacks = MAXLOOPSu;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0C77u ||
        c->sp < PR_U25_0C77_SP_MIN || c->sp > 0xFFF8u ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
CASES
        default: return STATUS(TRANSFER);
        }
    }
}
'''

SP_MIN = '0x0C50u'
header = header.replace('SPMIN', SP_MIN)
source = (source.replace('HELPERS', HELPERS).replace('CASES_06FB', cases_06fb).replace('CASES', cases)
          .replace('MAXLOOPS', str(MAX_LOOPBACKS)))
for name in ('mul16', 'shift', 'incdec', 'logic'):
    if name + '(c,' not in (cases + cases_06fb):
        source = re.sub(r'(/\*[^/]*?\*/\n)?static [a-z0-9_ ]+\*?' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
targets = {ROOT / 'include/poolrad/recovered/overlay_u25_store_word_0c77_cpu.h': header,
           ROOT / 'src/recovered/overlay_u25_store_word_0c77_cpu.c': source}
if '--check' in sys.argv:
    bad = [str(p) for p, text in targets.items() if not p.is_file() or p.read_bytes() != text.encode('utf-8')]
    print('EMIT_CHECK', 'MISMATCH ' + ', '.join(bad) if bad else 'OK'); sys.exit(1 if bad else 0)
for p, text in targets.items():
    p.write_bytes(text.encode('utf-8'))
print('cases', len(e.ins), 'cases_06fb', len(e_06fb.ins))
