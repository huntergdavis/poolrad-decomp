#!/usr/bin/env python3
"""Regenerate src/recovered/overlay_u3ce_sprite_04fc_cpu.c and its header with emit_raw_cpu_c.py.

python3 tools/overlay/emit_ovl03ce_04fc.py [--check]   (--check compares instead of writing)
Needs the owner START.EXE and GAME.OVR under resources/. One generated case per original instruction for GAME.OVR
unit 3CEh [04FC,0640) (public entry 5): draw one table bitmap through a temporary copy. Its far calls compose the
credited resident models: 0464:248E (standalone pr_r0464_ctor_248e_cpu), 0464:15C7 (mirror, on a RAM-only bus),
SYSTEM Move 0AF8:1685 (the merged leaf), 0464:0D71 (sprite compositor) and 0464:2595 (bitmap release). Shared
arithmetic and flag helpers are taken verbatim from emit_ovl0025_0a74.py / emit_ovl03bd_0e08.py so helper bodies keep
their flag-census rows. Prints the undefined-flag observability report."""
import re
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from overlay_inventory import find_units, parse_mz
from emit_raw_cpu_c import Emitter

ROOT = Path(__file__).resolve().parents[2]
exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x3CE]
code = ovr[unit['ovr_offset']:unit['ovr_offset'] + unit['code_size']]
START, END = 0x04FC, 0x0640

CALLS = {0x248E: 'call_ctor_248e', 0x15C7: 'call_mirror_15c7', 0x1685: 'call_move_1685', 0x0D71: 'call_sprite_0d71',
         0x2595: 'call_release_2595'}
e = Emitter(code[START:END], START, END, CALLS)
assert len(e.ins) == 130, len(e.ins)
far = [(i.address, i.op_str) for i in e.ins if i.mnemonic == 'lcall']
assert far == [(0x0561, '0x464, 0x248e'), (0x0592, '0x464, 0x15c7'), (0x05B2, '0xaf8, 0x1685'), (0x05DC, '0xaf8, 0x1685'),
               (0x05FC, '0xaf8, 0x1685'), (0x062B, '0x464, 0xd71'), (0x0635, '0x464, 0x2595')], far
assert not [i for i in e.ins if i.mnemonic.startswith('j') and int(i.op_str, 16) <= i.address], 'no backward branch'
rep = e.undefined_report()
print(f'UNDEF 04FC: {len(rep)} producer(s)' + ''.join(f'; {a:04X} {m} {o} ({u}) -> {v or "not observed"}' for a, m, o, u, v in rep))
cases = '\n'.join(e.cases())
assert 'STATUS(LIMIT)' not in cases and 'pr_bus_out' not in cases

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

header = '''#ifndef POOLRAD_RECOVERED_OVERLAY_U3CE_SPRITE_04FC_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U3CE_SPRITE_04FC_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u40c_symbols_003b_cpu.h"
#include "poolrad/recovered/resident_0464_bitmap_release_2595_cpu.h"
#include "poolrad/recovered/resident_0464_mirror_15c7_cpu.h"
#include "poolrad/recovered/resident_0464_sprite_0d71_cpu.h"

/* Raw-CPU, full-state model of GAME.OVR unit 3CEh +[04FC,0640) (324 bytes, 130 instructions, RETF 0Ah, no loops), public
 * entry 5 (stub 03E9:0039), called far with the byte arguments [BP+6] = i, [BP+8] = j, [BP+0Ah] = mode and the signed
 * bytes [BP+0Ch] = x, [BP+0Eh] = y. Generated by tools/overlay/emit_ovl03ce_04fc.py; every callee is a real model on the
 * live 1 MiB RAM:
 *   0502  src := far DS:[5E5A + 8*i + 4*j]; nil -> return.
 *   0549  0464:248E(slot SS:[BP-4], flag 1, depth 1, src[0], src[2]): a new bitmap object tmp of src's dimensions.
 *   0566  mode > 3: 0464:15C7(tmp, src) (the mirror).
 *   0599  mode <= 3: Move(src+17h -> tmp+17h, src[11h]); then Move(src[13h] -> tmp[13h], src[11h]/4 when DS:[4A1E] = 1,
 *         else src[11h]) (the auxiliary plane).
 *   0601  0464:0D71(DS:[4A20] far, tmp, 1, 0, 3*x, 3*y) (draw tmp into the destination object); 0464:2595(&tmp) (release).
 * Far-call segment words are read live from CS:(site+3); each callee must return to the instruction after its call (else
 * TRANSFER). FLAT: exactly 1 MiB of A20-off ordinary RAM; no EGA (15C7 receives a RAM-only bus); the A0000..AFFFF
 * aperture is excluded by contract: the table, src, tmp, the heap, DS:[4A20]'s object and 0D71's save/dirty buffers are
 * ordinary RAM. Initial CS, DS and SS outside 9001h..AFFFh. Immutable code. Entry IP 04FCh; entry SP in
 * [PR_U3CE_04FC_SP_MIN, FFF2h], checked atomically before any change. No interrupts, faults, loops or code writes in this
 * body; callee loops are bounded by env->max_loopbacks (0D71, 15C7) and env->heap_steps (GetMem/FreeMem walks). */
#ifndef PR_U3CE_04FC_SP_MIN
#define PR_U3CE_04FC_SP_MIN SPMIN  /* the audit's SP scan alone overrides this */
#endif

typedef pr_u40c_003b_cpu pr_u3ce_04fc_cpu;

typedef struct {
    unsigned heap_steps;       /* per GetMem/FreeMem free-list walk (248E, 2595) */
    size_t max_loopbacks;      /* per 0D71 / 15C7 call */
} pr_u3ce_04fc_env;

typedef enum {
    PR_U3CE_04FC_OK = 0,       /* RETF 0Ah executed */
    PR_U3CE_04FC_ARGUMENT,     /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U3CE_04FC_CALLEE,       /* a callee stopped (including a callee LIMIT) */
    PR_U3CE_04FC_TRANSFER,     /* a callee returned somewhere other than the instruction after its call */
    PR_U3CE_04FC_RUNERROR,     /* RunError entered (GetMem in 248E, FreeMem in 2595) */
    PR_U3CE_04FC_LIMIT,        /* reserved: the generated body has no backward jump */
    PR_U3CE_04FC_PORT          /* reserved: the generated body has no OUT */
} pr_u3ce_04fc_status;

typedef struct {
    uint16_t site_cs, site;    /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                /* that callee's own status, -1 when none */
    unsigned calls;            /* calls entered */
    pr_u40c_003b_diagnostic ctor;
    pr_r0464_mirror_cpu_diagnostic mirror;
    pr_r0464_sprite_cpu_diagnostic sprite;
    pr_r0464_2595_diagnostic release;
} pr_u3ce_04fc_diagnostic;

pr_u3ce_04fc_status pr_u3ce_sprite_04fc_cpu(uint8_t *ram, size_t ram_size, pr_u3ce_04fc_cpu *cpu,
                                            const pr_u3ce_04fc_env *env, pr_u3ce_04fc_diagnostic *diagnostic);
#endif
'''

source = '''/* GAME.OVR unit 3CEh +04FC table bitmap draw, raw CPU (docs/re/OVL_03CE_04FC_CPU.md). Generated; one case per original
 * instruction for U3CE:[04FC,0640); operands reread in source order. */
/* aperture: ram-only-bus */
#include "poolrad/recovered/overlay_u3ce_sprite_04fc_cpu.h"
#include <string.h>
#include "poolrad/recovered/memory_bus.h"
#include "poolrad/recovered/system_freemem_0254_cpu.h"
#include "poolrad/recovered/system_runtime_leaves_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U3CE_04FC_##s
typedef pr_u3ce_04fc_status pr_status_t;
typedef pr_u3ce_04fc_cpu pr_cpu_t;
typedef struct {
    const pr_u3ce_04fc_env *env;
    pr_u3ce_04fc_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_r0464_mirror_cpu) && sizeof(pr_cpu_t) == sizeof(pr_r0464_sprite_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_r0464_2595_cpu) && sizeof(pr_cpu_t) == sizeof(pr_system_leaf_cpu), "CPU14 layout");
HELPERS
static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

/* Every shim is entered with the call frame pushed and CS:IP at the callee. A non-success status keeps the CPU as the
 * callee left it and records the continuation (the return address on the stack at entry). */
static void enter(const uint8_t *b, const pr_cpu_t *c, pr_run *r)
{
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
}
static int stop(pr_run *r, int status, int result) { r->d->status = status; return result; }
#define LEAF(name, T, call)                                                                                  \\
    static int name(uint8_t *b, pr_cpu_t *c, pr_run *r)                                                     \\
    {                                                                                                        \\
        T in; int s; enter(b, c, r); memcpy(&in, c, sizeof in); s = (int)(call); memcpy(c, &in, sizeof in);   \\
        return s != 0 ? stop(r, s, STATUS(CALLEE)) : 0;                                                      \\
    }
LEAF(call_move_1685, pr_system_leaf_cpu, pr_system_move_1685(b, RAM_SIZE, &in))
/* The credited 248E through its standalone entry (it checks its own entry window). */
static int call_ctor_248e(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    int s; enter(b, c, r);
    s = (int)pr_r0464_ctor_248e_cpu(b, RAM_SIZE, c, r->env->heap_steps, &r->d->ctor);
    if (s == PR_U40C_003B_OK) return 0;
    return stop(r, s, s == PR_U40C_003B_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}
/* The credited 15C7 takes a bus and rejects an attached EGA: give it this body's RAM and nothing else. */
static int call_mirror_15c7(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_r0464_mirror_cpu in; int s; pr_bus ram_only; enter(b, c, r);
    memset(&ram_only, 0, sizeof ram_only); ram_only.ram = b;
    memcpy(&in, c, sizeof in);
    s = (int)pr_r0464_mirror_15c7_cpu(&ram_only, RAM_SIZE, &in, r->env->max_loopbacks, &r->d->mirror);
    memcpy(c, &in, sizeof in);
    return s != PR_R0464_MIRROR_CPU_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_sprite_0d71(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_r0464_sprite_cpu in; int s; enter(b, c, r);
    memcpy(&in, c, sizeof in);
    s = (int)pr_r0464_sprite_0d71_cpu(b, RAM_SIZE, &in, r->env->max_loopbacks, &r->d->sprite);
    memcpy(c, &in, sizeof in);
    return s != PR_R0464_SPRITE_CPU_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
/* The credited 2595 checks that its three FreeMem bindings target one SYSTEM segment; pass the live one. */
static int call_release_2595(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_r0464_2595_cpu in; int s; uint16_t sys = rd16(b, c->cs, 0x25F3u); enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_r0464_bitmap_release_2595_cpu(b, RAM_SIZE, &in, sys, r->env->heap_steps, &r->d->release);
    memcpy(c, &in, sizeof in);
    if (s == PR_R0464_2595_RETURNED) return 0;
    return stop(r, s, r->d->release.freemem_status == PR_SYSTEM_FREEMEM_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}

pr_u3ce_04fc_status pr_u3ce_sprite_04fc_cpu(uint8_t *b, size_t ram_size, pr_u3ce_04fc_cpu *c,
                                            const pr_u3ce_04fc_env *env, pr_u3ce_04fc_diagnostic *d)
{
    pr_u3ce_04fc_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x04FCu ||
        c->sp < PR_U3CE_04FC_SP_MIN || c->sp > 0xFFF2u ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1; run.d->release.freemem_status = -1;
    run.d->mirror.move_status = -1; run.d->sprite.move_status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
CASES
        default: return STATUS(TRANSFER);
        }
    }
}
'''

SP_MIN = '0x0052u'
header = header.replace('SPMIN', SP_MIN)
source = source.replace('HELPERS', HELPERS).replace('CASES', cases)
for name in ('mul16', 'shift', 'incdec', 'logic'):
    if name + '(c,' not in cases:
        source = re.sub(r'(/\*[^/]*?\*/\n)?static [a-z0-9_ ]+\*?' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
if 'wr8(' not in cases:   # this body stores no bytes; drop the one-line helper so -Werror stays clean
    source = re.sub(r'static void wr8\(.*?\n', '', source, count=1)
targets = {ROOT / 'include/poolrad/recovered/overlay_u3ce_sprite_04fc_cpu.h': header,
           ROOT / 'src/recovered/overlay_u3ce_sprite_04fc_cpu.c': source}
if '--check' in sys.argv:
    bad = [str(p) for p, text in targets.items() if not p.is_file() or p.read_bytes() != text.encode('utf-8')]
    print('EMIT_CHECK', 'MISMATCH ' + ', '.join(bad) if bad else 'OK'); sys.exit(1 if bad else 0)
for p, text in targets.items():
    p.write_bytes(text.encode('utf-8'))
print('cases', len(e.ins))
