#!/usr/bin/env python3
"""Emit GETTABLE U1C:0E5E raw CPU C/H from the pinned GAME.OVR body; --check only compares."""
from hashlib import sha256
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
START, END = 0x0E5E, 0x0EBC
body = code[START:END]
assert sha256(body).hexdigest() == '30aabe87e9b1c4ac74b51cc202f2657be9ca70e40df0f76d55b2f0010c554db1'
CALLS = {0x002A: 'call_loader_0000', 0x0025: 'call_slot_0136', 0x004D: 'call_word_06af',
         0x0057: 'call_load_0e0c', 0x0052: 'call_store_0c77'}
e = Emitter(body, START, END, CALLS)
assert len(e.ins) == 35
assert [(i.address, i.op_str) for i in e.ins if i.mnemonic == 'lcall'] == [
    (0x0E67, '0x2b, 0x2a'), (0x0E74, '0x2b, 0x4d'), (0x0E7F, '0x2b, 0x25'),
    (0x0E8F, '0x2b, 0x4d'), (0x0EA5, '0x2b, 0x57'), (0x0EB3, '0x2b, 0x52')]
assert not [i for i in e.ins if i.mnemonic.startswith(('j', 'loop'))]
assert not e.undefined_report(), e.undefined_report()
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

'''

header = '''#ifndef POOLRAD_RECOVERED_OVERLAY_U1C_GETTABLE_0E5E_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U1C_GETTABLE_0E5E_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u25_loader_0000.h"
#include "poolrad/recovered/overlay_u25_slot_value_0136.h"
#include "poolrad/recovered/overlay_u25_store_word_0c77_cpu.h"
#include "poolrad/recovered/overlay_u25_load_word_0e0c.h"

/* GAME.OVR unit 1Ch [0E5E,0EBC): ECL GETTABLE (2Ah), 94 bytes and 35 instructions. Generated by
 * tools/overlay/emit_ovl001c_0e5e.py. Enter at 0E5Eh with a far return frame; RETF has no argument cleanup.
 * Loads three operands. Address = raw slot-1 word + zero-extended low byte of slot value 2, modulo 65536;
 * loads the element through U25:0E0C, then stores its word to the raw slot-3 address through U25:0C77.
 * The named U25 stubs must be loaded far JMPs to their expected entries; INT 3Fh is not modeled. Each
 * far-call segment is read from CS:(site+3). Callees use the same RAM and their existing contracts
 * (including finite party lists for the load-word hook and the store's budgets).
 * Exactly 1 MiB of A20-off ordinary RAM, immutable code, no EGA aperture access, initial CS/DS/SS outside
 * 9001h..AFFFh. Entry SP in [PR_U1C_0E5E_SP_MIN, FFFCh]; invalid entry is refused before changes. */
#ifndef PR_U1C_0E5E_SP_MIN
#define PR_U1C_0E5E_SP_MIN SPMIN  /* the audit's SP scan alone overrides this */
#endif

typedef pr_u25_0c77_cpu pr_u1c_0e5e_cpu;

typedef struct {
    uint16_t system_cs;            /* SYSTEM segment for U25:0000's string calls */
    size_t max_operands;           /* U25:0000 operand-header budget (OPERAND_LIMIT -> CALLEE) */
    size_t max_string_iterations;  /* U25:0000 string-core budget (STRING_LIMIT -> CALLEE) */
    pr_u25_0c77_env store;         /* the 0C77 / 0A74 / 0E08 environment */
} pr_u1c_0e5e_env;

typedef enum {
    PR_U1C_0E5E_OK = 0,        /* RETF executed */
    PR_U1C_0E5E_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U1C_0E5E_CALLEE,        /* a callee stopped (including a budget stop), or a stub is not the expected far JMP */
    PR_U1C_0E5E_TRANSFER,      /* a nested transfer, or a callee returned to the wrong continuation */
    PR_U1C_0E5E_EXIT,          /* Halt reached inside 0C77's LoadWallSet path */
    PR_U1C_0E5E_RUNERROR,      /* RunError entered inside 0C77's LoadWallSet path */
    PR_U1C_0E5E_LIMIT,         /* reserved: the generated body has no backward jump */
    PR_U1C_0E5E_PORT           /* reserved: the generated body has no OUT */
} pr_u1c_0e5e_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered */
    pr_u25_0c77_diagnostic store;
} pr_u1c_0e5e_diagnostic;

pr_u1c_0e5e_status pr_u1c_gettable_0e5e_cpu(uint8_t *ram, size_t ram_size, pr_u1c_0e5e_cpu *cpu,
                                             const pr_u1c_0e5e_env *env, pr_u1c_0e5e_diagnostic *diagnostic);
#endif
'''

source = '''/* GAME.OVR unit 1Ch +0E5E ECL GETTABLE, raw CPU (docs/re/OVL_001C_0E5E_CPU.md). Generated; one case per
 * original instruction for U1C:[0E5E,0EBC); operands reread in source order. */
#include "poolrad/recovered/overlay_u1c_gettable_0e5e_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_0E5E_##s
typedef pr_u1c_0e5e_status pr_status_t;
typedef pr_u1c_0e5e_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_0e5e_env *env;
    pr_u1c_0e5e_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) && sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_load_word_cpu), "CPU14 layout");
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
static int call_load_0e0c(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_load_word_cpu in; pr_u25_load_word_status s; enter(b, c, r);
    if (!stub(b, c, 0x0E0Cu)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = pr_u25_load_word_0e0c(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_LOAD_WORD_OK) return 0;
    return stop(r, s, s == PR_U25_LOAD_WORD_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}

pr_u1c_0e5e_status pr_u1c_gettable_0e5e_cpu(uint8_t *b, size_t ram_size, pr_u1c_0e5e_cpu *c,
                                             const pr_u1c_0e5e_env *env, pr_u1c_0e5e_diagnostic *d)
{
    pr_u1c_0e5e_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0E5Eu ||
        c->sp < PR_U1C_0E5E_SP_MIN || c->sp > 0xFFFCu ||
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

SP_MIN = '0x0C64u'
header = header.replace('SPMIN', SP_MIN)
source = source.replace('HELPERS', HELPERS).replace('CASES', cases)
for name in ('mul16', 'shift', 'incdec', 'logic'):
    if name + '(c,' not in cases:
        source = re.sub(r'(/\*[^/]*?\*/\n)?static [a-z0-9_ ]+\*?' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
if 'wr8(' not in cases:   # this body stores no bytes; drop the one-line helper so -Werror stays clean
    source = re.sub(r'static void wr8\(.*?\n', '', source, count=1)
targets = {ROOT / 'include/poolrad/recovered/overlay_u1c_gettable_0e5e_cpu.h': header,
           ROOT / 'src/recovered/overlay_u1c_gettable_0e5e_cpu.c': source}
if '--check' in sys.argv:
    bad = [str(p) for p, text in targets.items() if not p.is_file() or p.read_text() != text]
    print('EMIT_CHECK', 'MISMATCH ' + ', '.join(bad) if bad else 'OK'); sys.exit(1 if bad else 0)
for p, text in targets.items():
    p.write_text(text)
print('cases', len(e.ins))
