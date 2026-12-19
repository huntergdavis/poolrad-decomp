#!/usr/bin/env python3
"""Regenerate src/recovered/overlay_u25_store_hook_0a74_cpu.c and its header with emit_raw_cpu_c.py.

python3 tools/overlay/emit_ovl0025_0a74.py [--check]   (--check compares instead of writing)
Needs the owner START.EXE and GAME.OVR under resources/. One generated case per original instruction for GAME.OVR
unit 25h [0A74,0C77) (the class-1 ECL store hook) and START.EXE resident 0802:[094A,095D) (the credited 19-byte DAX
disk-selector push called at +0C03). The three +0C26/+0C49/+0C6C wallset calls compose pr_u3bd_wallset_0e08_cpu
through the 03D5:003E overlay stub. Shared arithmetic and flag helpers are taken verbatim from emit_ovl03bd_0e08.py /
emit_ovl040c_003b.py so helper bodies keep their flag-census rows. Prints the undefined-flag observability report."""
import re
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from overlay_inventory import find_units, parse_mz
from resident_loader_map import unpack
from emit_raw_cpu_c import Emitter

ROOT = Path(__file__).resolve().parents[2]
exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x25]
code = ovr[unit['ovr_offset']:unit['ovr_offset'] + unit['code_size']]
image = bytes(unpack(exe)[0])
res0802 = image[0x802 * 16:0x802 * 16 + 0x0A00]
START, END = 0x0A74, 0x0C77
SEL_START, SEL_END = 0x094A, 0x095D

CALLS = {0x094A: 'call_selector_094a', 0x003E: 'call_wallset_0e08'}

e = Emitter(code[START:END], START, END, CALLS)
e_094a = Emitter(res0802[SEL_START:SEL_END], SEL_START, SEL_END, {})
for tag, em in (('0A74', e), ('094A', e_094a)):
    rep = em.undefined_report()
    assert not rep, (tag, rep)
    print(f'UNDEF {tag}: none (0 undefined-flag producers)')
cases = '\n'.join(e.cases())
cases_094a = '\n'.join(e_094a.cases())
assert len(e.ins) == 163, len(e.ins)
assert len(e_094a.ins) == 8, len(e_094a.ins)

# The memory and flag helpers, verbatim (the same canonical bodies as the merged 003B/0E08 generators, so the
# flag-census rows are shared; test_emitters_reproduce_sources requires each emitted flag helper to appear here).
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

header = '''#ifndef POOLRAD_RECOVERED_OVERLAY_U25_STORE_HOOK_0A74_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U25_STORE_HOOK_0A74_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u3bd_wallset_0e08_cpu.h"

/* Raw-CPU, full-state model of GAME.OVR unit 25h +[0A74,0C77) (515 bytes, 163 instructions, RETF 4, no loops), the
 * private class-1 ECL store hook called via PUSH CS; CALL +0A74 from U25:0C77 with (address [BP+8] word, value [BP+6]
 * word). Generated by tools/overlay/emit_ovl0025_0a74.py. Earlier callback-boundary overlay_ecl_store_hook.c (#90) and
 * overlay_u25_store_word_0c77.c are unchanged; this entry composes every callee on the live 1 MiB RAM:
 *   0A7D  rel := [BP+8] - 6B00h (stored back to [BP+8]).
 *   0A86  rel = 0: if value = 0, DS:[84D3] := 1.
 *   0A99  20h <= rel <= 70h: active character record ES:DI := DS:[5D92]; ES:[DI + 17h + (uint8_t)(rel - 1Fh)] := low(value).
 *   0AC1  rel = B8h: if value > B2h, [BP+6] -= 32h; record[84h] := low([BP+6]).
 *   0AE0  rel in {BBh, BDh, BFh, C1h, C3h}: word record[88h..90h] := value; rel = F7h: word record[B8h] := value.
 *   0B58  rel = F9h: byte record[BAh] := low(value).
 *   0B6C  rel = 100h: if value >= 80h, record[10Dh] := 0 (and if value = 87h, record[10Ch] := 7); if value = 0, DS:[84D2] := 1.
 *   0BA1  rel = 10Ch: value 0 -> record[10Eh..10Fh] := (0,0); 80h -> (0,1); 81h -> (1,1).
 *   0BFA  rel = 312h: 0802:094A (credited DAX disk-selector push, re-emitted here as 8 raw-CPU instructions from
 *         START.EXE 0802:[094A,095D)): DS:[5377] := DS:[5376]; DS:[5376] := low(value).
 *   0C0A  rel in {322h, 324h, 326h} (slots 1, 2, 3): if value > 80h, [BP+6] := value & 7Fh and U3BD:0E08 LoadWallSet
 *         runs through the 03D5:003E overlay stub with (id = [BP+6], slot = 1..3).
 * The 03D5:003E stub must be a far JMP (EAh) to offset 0E08h of the loaded unit 3BDh; its live segment selects 0E08's
 * CS (the INT 3Fh overlay manager is not modelled). Each callee must return to the instruction after its call (else
 * TRANSFER). Far-call segment words are read live from CS:(site+3). The +0C03 target segment must hold the unmodified
 * START.EXE resident 0802:[094A,095D) bytes: those 8 instructions are re-emitted here as cases (route (a)), while the
 * audit's oracle executes the loaded bytes.
 * FLAT: exactly 1 MiB of A20-off ordinary RAM; no EGA; the A0000..AFFFF aperture is excluded by contract. Initial CS,
 * DS and SS outside 9001h..AFFFh; the active character record DS:[5D92] (when dereferenced) and LoadWallSet's far
 * buffer/heap operands lie in ordinary RAM outside A0000..AFFFF. Immutable code. Entry IP 0A74h; entry SP in
 * [PR_U25_0A74_SP_MIN, FFF8h], checked atomically before any change (binding: 0E08's 0C38h floor plus this body's 0Ch
 * frame above the LoadWallSet call). No interrupts, faults, loops or code writes. */
#ifndef PR_U25_0A74_SP_MIN
#define PR_U25_0A74_SP_MIN SPMIN  /* the audit's SP scan alone overrides this */
#endif

typedef pr_u3bd_0e08_cpu pr_u25_0a74_cpu;
typedef pr_u3bd_0e08_env pr_u25_0a74_env;

typedef enum {
    PR_U25_0A74_OK = 0,        /* RETF 4 executed */
    PR_U25_0A74_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U25_0A74_CALLEE,        /* a callee stopped, or the overlay stub is not the expected far JMP */
    PR_U25_0A74_TRANSFER,      /* a callee returned somewhere other than the instruction after its call */
    PR_U25_0A74_EXIT,          /* Halt reached inside LoadWallSet (QUIT, ReadKey, loader or 003B) */
    PR_U25_0A74_RUNERROR,      /* RunError entered inside LoadWallSet (FreeMem, loader or 003B) */
    PR_U25_0A74_LIMIT,         /* reserved: the generated 0A74 and 094A bodies have no backward jumps */
    PR_U25_0A74_PORT           /* reserved: the generated 0A74 and 094A bodies have no OUT */
} pr_u25_0a74_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered (094A + 0E08) */
    pr_u3bd_0e08_diagnostic wallset;
} pr_u25_0a74_diagnostic;

pr_u25_0a74_status pr_u25_store_hook_0a74_cpu(uint8_t *ram, size_t ram_size, pr_u25_0a74_cpu *cpu,
                                              const pr_u25_0a74_env *env, pr_u25_0a74_diagnostic *diagnostic);
#endif
'''

source = '''/* GAME.OVR unit 25h +0A74 ECL store hook, raw CPU (docs/re/OVL_0025_0A74_CPU.md). Generated; one case per original
 * instruction for U25:[0A74,0C77) and resident 0802:[094A,095D); operands reread in source order. */
#include "poolrad/recovered/overlay_u25_store_hook_0a74_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U25_0A74_##s
typedef pr_u25_0a74_status pr_status_t;
typedef pr_u25_0a74_cpu pr_cpu_t;
typedef struct {
    const pr_u25_0a74_env *env;
    pr_u25_0a74_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u3bd_0e08_cpu), "CPU14 layout");
HELPERS
static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

/* Every shim is entered with the call frame pushed and CS:IP at the callee. A non-success status keeps the CPU as the
 * callee left it and records the continuation (the return address on the stack at entry). */
static void enter(const uint8_t *b, const pr_cpu_t *c, pr_run *r)
{
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
}
static int stop(pr_run *r, int status, int result) { r->d->status = status; return result; }

static pr_status_t run_094a(uint8_t *b, pr_cpu_t *c)
{
    for (;;) {
        switch (c->ip) {
CASES_094A
        default: return STATUS(TRANSFER);
        }
    }
}

/* Credited 0802:094A (DAX disk-selector push, 19 bytes / 8 instructions), re-emitted directly from START.EXE
 * 0802:[094A,095D) on the live CPU/RAM frame; coexists with resident_dax_selector_push.c and
 * overlay_u25_store_word_0c77.c's internal static helper. */
static int call_selector_094a(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    enter(b, c, r);
    if (!plain_segment(c->cs)) return stop(r, -1, STATUS(CALLEE));
    return (int)run_094a(b, c);
}

/* Credited U3BD:0E08 LoadWallSet through the loaded overlay stub: the 03D5:003E stub must be EA 08 0E seg (far JMP);
 * the JMP pushes nothing, so 0E08's RETF 4 returns straight to this body's continuation. */
static int call_wallset_0e08(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u3bd_0e08_cpu in; int s; uint16_t stub = c->cs;
    enter(b, c, r);
    if (!plain_segment(stub) || rd8(b, stub, 0x003Eu) != 0xEAu || rd16(b, stub, 0x003Fu) != 0x0E08u)
        return stop(r, -1, STATUS(CALLEE));
    c->cs = rd16(b, stub, 0x0041u); c->ip = 0x0E08u;
    memcpy(&in, c, sizeof in);
    s = (int)pr_u3bd_wallset_0e08_cpu(b, RAM_SIZE, &in, r->env, &r->d->wallset);
    memcpy(c, &in, sizeof in);
    if (s == PR_U3BD_0E08_OK) return 0;
    return stop(r, s, s == PR_U3BD_0E08_EXIT ? STATUS(EXIT) : s == PR_U3BD_0E08_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}

pr_u25_0a74_status pr_u25_store_hook_0a74_cpu(uint8_t *b, size_t ram_size, pr_u25_0a74_cpu *c,
                                              const pr_u25_0a74_env *env, pr_u25_0a74_diagnostic *d)
{
    pr_u25_0a74_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0A74u ||
        c->sp < PR_U25_0A74_SP_MIN || c->sp > 0xFFF8u ||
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

SP_MIN = '0x0C44u'
header = header.replace('SPMIN', SP_MIN)
source = source.replace('HELPERS', HELPERS).replace('CASES_094A', cases_094a).replace('CASES', cases)
for name in ('mul16', 'shift', 'incdec', 'logic'):
    if name + '(c,' not in (cases + cases_094a):
        source = re.sub(r'(/\*[^/]*?\*/\n)?static [a-z0-9_ ]+\*?' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
targets = {ROOT / 'include/poolrad/recovered/overlay_u25_store_hook_0a74_cpu.h': header,
           ROOT / 'src/recovered/overlay_u25_store_hook_0a74_cpu.c': source}
if '--check' in sys.argv:
    bad = [str(p) for p, text in targets.items() if not p.is_file() or p.read_bytes() != text.encode('utf-8')]
    print('EMIT_CHECK', 'MISMATCH ' + ', '.join(bad) if bad else 'OK'); sys.exit(1 if bad else 0)
for p, text in targets.items():
    p.write_bytes(text.encode('utf-8'))
print('cases', len(e.ins), 'cases_094a', len(e_094a.ins))
