#!/usr/bin/env python3
"""Regenerate src/recovered/overlay_u1c_save_word_0292_cpu.c and its header with emit_raw_cpu_c.py.

python3 tools/overlay/emit_ovl001c_0292.py [--check]   (--check compares instead of writing)
Needs the owner START.EXE and GAME.OVR under resources/. One generated case per original instruction for GAME.OVR
unit 1Ch [0292,02E0) (the ECL two-operand save handler, reached by PUSH CS; CALL from U1C +2F86). Its far calls go
through the loaded U25 overlay stubs 002B:002A/004D/0025/0052/005C and compose the merged U25 entries
pr_u25_load_operands_0000, pr_u25_word_06af, pr_u25_slot_value_0136, pr_u25_store_word_0c77_cpu and
pr_u25_store_string_0f53_composed. Shared arithmetic
and flag helpers are taken verbatim from emit_ovl0025_0a74.py so helper bodies keep their flag-census rows."""
import re
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from overlay_inventory import find_units, parse_mz
from emit_raw_cpu_c import Emitter

ROOT = Path(__file__).resolve().parents[2]
exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x1C]
code = ovr[unit['ovr_offset']:unit['ovr_offset'] + unit['code_size']]
START, END = 0x0292, 0x02E0

CALLS = {0x002A: 'call_loader_0000', 0x0025: 'call_slot_0136', 0x004D: 'call_word_06af', 0x0052: 'call_store_0c77',
         0x005C: 'call_string_0f53'}
e = Emitter(code[START:END], START, END, CALLS)
assert len(e.ins) == 30, len(e.ins)
far = [(i.address, i.op_str) for i in e.ins if i.mnemonic == 'lcall']
assert far == [(0x029B, '0x2b, 0x2a'), (0x02A8, '0x2b, 0x4d'), (0x02BA, '0x2b, 0x25'), (0x02C8, '0x2b, 0x52'),
               (0x02D7, '0x2b, 0x5c')], far
assert not [i for i in e.ins if i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address], 'no backward branch'
rep = e.undefined_report()
assert not rep, rep
print('UNDEF 0292: none (0 undefined-flag producers)')
cases = '\n'.join(e.cases())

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

header = '''#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_SAVE_WORD_0292_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_SAVE_WORD_0292_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u25_loader_0000.h"
#include "poolrad/recovered/overlay_u25_slot_value_0136.h"
#include "poolrad/recovered/overlay_u25_store_word_0c77_cpu.h"
#include "poolrad/recovered/overlay_u25_store_string_0f53.h"

/* Raw-CPU, full-state model of GAME.OVR unit 1Ch +[0292,02E0) (78 bytes, 30 instructions, one conditional, no loop, RETF),
 * the ECL two-operand save handler, entered after a far call (PUSH CS; CALL from U1C +2F86) with SS:[SP] return IP and
 * [SP+2] return CS. Generated by tools/overlay/emit_ovl001c_0292.py. After PUSH BP; MOV BP,SP; SUB SP,4:
 *   0298  U25:0000(2): load two ECL operands (stub 002B:002A).
 *   02A0  [BP-4] := U25:06AF(DS:[7047], DS:[7087]), the second operand's raw word (stub 002B:004D).
 *   02B0  DS:[7006] < 80h: [BP-2] := U25:0136(1) (stub 002B:0025); U25:0C77(address [BP-4], value [BP-2]) (stub 002B:0052),
 *         the ECL store word with its composed 06FB / 0A74 / 0802:094A / U3BD:0E08 closure.
 *   02CF  DS:[7006] >= 80h (a string operand): U25:0F53(address [BP-4], DS:70C8) (stub 002B:005C), the ECL store string
 *         with SYSTEM StrStore and the in-place 06FB classifier.
 * Each LCALL's segment word is read live from CS:(site+3). Each named stub must be the loaded far JMP EA <entry> <segment>
 * to the expected U25 entry (else CALLEE, stopped before the jump); the INT 3Fh overlay manager is not modelled. Each callee
 * must return to the instruction after its call (else TRANSFER). FLAT: exactly 1 MiB of A20-off ordinary RAM; no EGA; the
 * A0000..AFFFF aperture is excluded by contract (operand stream, string and class windows, record and LoadWallSet operands
 * are ordinary RAM). Initial CS, DS and SS outside 9001h..AFFFh. Immutable code. Entry IP 0292h; entry SP in
 * [PR_U1C_0292_SP_MIN, FFFCh], checked atomically before any change. No loops, interrupts or code writes in this body. */
#ifndef PR_U1C_0292_SP_MIN
#define PR_U1C_0292_SP_MIN SPMIN  /* the audit's SP scan alone overrides this */
#endif

typedef pr_u25_0c77_cpu pr_u1c_0292_cpu;

typedef struct {
    uint16_t system_cs;            /* SYSTEM segment for U25:0000's string calls */
    size_t max_operands;           /* U25:0000 operand-header budget (OPERAND_LIMIT -> CALLEE) */
    size_t max_string_iterations;  /* U25:0000 string-core budget (STRING_LIMIT -> CALLEE) */
    pr_u25_0c77_env store;         /* the 0C77 / 0A74 / 0E08 environment */
    unsigned max_loopbacks_0f53;   /* U25:0F53 element-loop cap (its LIMIT -> CALLEE) */
} pr_u1c_0292_env;

typedef enum {
    PR_U1C_0292_OK = 0,        /* RETF executed */
    PR_U1C_0292_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U1C_0292_CALLEE,        /* a callee stopped (including a budget or 0F53 loop-cap stop), or a stub is not the expected far JMP */
    PR_U1C_0292_TRANSFER,      /* a callee returned somewhere other than the instruction after its call */
    PR_U1C_0292_EXIT,          /* Halt reached inside 0C77's LoadWallSet path */
    PR_U1C_0292_RUNERROR,      /* RunError entered inside 0C77's LoadWallSet path */
    PR_U1C_0292_LIMIT,         /* reserved: the generated body has no backward jump */
    PR_U1C_0292_PORT           /* reserved: the generated body has no OUT */
} pr_u1c_0292_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered */
    pr_u25_0c77_diagnostic store;
    int string_status;         /* 0F53's last StrStore status, -1 when none */
} pr_u1c_0292_diagnostic;

pr_u1c_0292_status pr_u1c_save_word_0292_cpu(uint8_t *ram, size_t ram_size, pr_u1c_0292_cpu *cpu,
                                             const pr_u1c_0292_env *env, pr_u1c_0292_diagnostic *diagnostic);
#endif
'''

source = '''/* GAME.OVR unit 1Ch +0292 ECL two-operand save handler, raw CPU (docs/re/OVL_001C_0292_CPU.md). Generated; one case per
 * original instruction for U1C:[0292,02E0); operands reread in source order. */
#include "poolrad/recovered/overlay_u1c_save_word_0292_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_0292_##s
typedef pr_u1c_0292_status pr_status_t;
typedef pr_u1c_0292_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_0292_env *env;
    pr_u1c_0292_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) && sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_0f53_cpu), "CPU14 layout");
HELPERS
static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

/* Every shim is entered with the far frame pushed and CS:IP at the stub. A non-success status keeps the CPU as the callee
 * left it and records the continuation (the return address on the stack at entry). */
static void enter(const uint8_t *b, const pr_cpu_t *c, pr_run *r)
{
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
}
static int stop(pr_run *r, int status, int result) { r->d->status = status; return result; }
/* The loaded U25 stub at CS:IP must be EA <entry> <segment>; follow it (the far JMP pushes nothing). */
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
    return s != PR_U25_0000_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_slot_0136(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_slot_value_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0136u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_slot_value_0136(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    return s != PR_U25_SLOT_VALUE_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_word_06af(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0000_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x06AFu)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_word_06af(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    return s != PR_U25_0000_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_store_0c77(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    int s; enter(b, c, r);
    if (!stub(b, c, 0x0C77u)) return stop(r, -1, STATUS(CALLEE));
    s = (int)pr_u25_store_word_0c77_cpu(b, RAM_SIZE, c, &r->env->store, &r->d->store);
    if (s == PR_U25_0C77_OK) return 0;
    return stop(r, s, s == PR_U25_0C77_EXIT ? STATUS(EXIT) : s == PR_U25_0C77_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}
static int call_string_0f53(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0f53_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0F53u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_store_string_0f53_composed(b, RAM_SIZE, &in, r->env->max_loopbacks_0f53, &r->d->string_status);
    memcpy(c, &in, sizeof in);
    return s != PR_U25_0F53_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}

pr_u1c_0292_status pr_u1c_save_word_0292_cpu(uint8_t *b, size_t ram_size, pr_u1c_0292_cpu *c,
                                             const pr_u1c_0292_env *env, pr_u1c_0292_diagnostic *d)
{
    pr_u1c_0292_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0292u ||
        c->sp < PR_U1C_0292_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1; run.d->string_status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
CASES
        default: return STATUS(TRANSFER);
        }
    }
}
'''

SP_MIN = '0x0C5Eu'
header = header.replace('SPMIN', SP_MIN)
source = source.replace('HELPERS', HELPERS).replace('CASES', cases)
for name in ('mul16', 'shift', 'incdec', 'logic'):
    if name + '(c,' not in cases:
        source = re.sub(r'(/\*[^/]*?\*/\n)?static [a-z0-9_ ]+\*?' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
if 'wr8(' not in cases:   # this body stores no bytes; drop the one-line helper so -Werror stays clean
    source = re.sub(r'static void wr8\(.*?\n', '', source, count=1)
targets = {ROOT / 'include/poolrad/recovered/overlay_u1c_save_word_0292_cpu.h': header,
           ROOT / 'src/recovered/overlay_u1c_save_word_0292_cpu.c': source}
if '--check' in sys.argv:
    bad = [str(p) for p, text in targets.items() if not p.is_file() or p.read_text() != text]
    print('EMIT_CHECK', 'MISMATCH ' + ', '.join(bad) if bad else 'OK'); sys.exit(1 if bad else 0)
for p, text in targets.items():
    p.write_text(text)
print('cases', len(e.ins))
