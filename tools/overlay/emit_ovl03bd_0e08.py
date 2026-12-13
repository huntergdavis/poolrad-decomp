#!/usr/bin/env python3
"""Regenerate src/recovered/overlay_u3bd_wallset_0e08_cpu.c and its header with emit_raw_cpu_c.py.

python3 tools/overlay/emit_ovl03bd_0e08.py [--check]   (--check compares instead of writing)
Needs the owner START.EXE and GAME.OVR under resources/. One generated case per original instruction for GAME.OVR
unit 3BDh [0E08,109D) (LoadWallSet). Shared arithmetic helpers and call shims are taken verbatim from the merged
U40C:003B generator (emit_ovl040c_003b.py), so helper bodies keep their flag-census rows. Prints the undefined-flag
observability report."""
import re
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from overlay_inventory import find_units, parse_mz
from emit_raw_cpu_c import Emitter

ROOT = Path(__file__).resolve().parents[2]
exe = (ROOT / 'resources/DOS/POOLRAD/START.EXE').read_bytes()
ovr = (ROOT / 'resources/DOS/POOLRAD/GAME.OVR').read_bytes()
unit = {u['stub_para']: u for u in find_units(exe[parse_mz(exe)['header_bytes']:], ovr)}[0x3BD]
code = ovr[unit['ovr_offset']:unit['ovr_offset'] + unit['code_size']]
START, END = 0x0E08, 0x109D

CALLS = {0x1366: 'call_str_1366', 0x0B0B: 'call_strload_0b0b', 0x0B98: 'call_strcat_0b98', 0x0716: 'call_load_0716',
         0x00FF: 'call_mode_00ff', 0x0919: 'call_write_0919', 0x084A: 'call_writeln_084a', 0x0059: 'call_readkey_0059',
         0x0000: 'call_quit_0000', 0x1685: 'call_move_1685', 0x0254: 'call_freemem_0254', 0x0DC0: 'call_set_in_0dc0',
         0x0025: 'call_symbols_003b'}


class DivEmitter(Emitter):
    """The generic emitter plus DIV r/m16 (DX:AX / src; the arithmetic flags are left as they were: architecturally
    undefined, and overwritten by the next instruction on the only path, see the report)."""
    def case(self, i):
        if i.mnemonic == 'div':
            assert i.operands[0].size == 2
            nx = self.next[i.address]
            return (f'if(div16(c,{self.rd(i.operands[0], i)})){{c->ip=0x{i.address:04X}u;return STATUS(DIVIDE);}}'
                    f'c->ip=0x{nx:04X}u;')
        return super().case(i)


e = DivEmitter(code[START:END], START, END, CALLS)
for a, mn, ops, und, vis in e.undefined_report():
    print(f'UNDEF {a:04X} {mn} {ops}: {und} -> {vis if vis else "never observed (overwritten on every path)"}')
divs = [i for i in e.ins if i.mnemonic == 'div']
assert [(i.address, i.op_str) for i in divs] == [(0x0E8A, 'cx')] and e.next[0x0E8A] == 0x0E8C
assert [i.mnemonic for i in e.ins if i.address == 0x0E8C] == ['add'], 'DIV flags are overwritten by the next ADD'
print('UNDEF 0E8A div cx: SZAPCO -> never observed (ADD at 0E8C defines all six)')
cases = '\n'.join(e.cases())
assert len(e.ins) == 258, len(e.ins)

writer = (ROOT / 'tools/overlay/emit_ovl040c_003b.py').read_text()
wsrc = writer[writer.index("source = '''"):]
shims = wsrc[wsrc.index('/* Every shim is entered'):wsrc.index('static pr_status_t run_248e')]
needed = set(CALLS.values()) - {'call_symbols_003b'}
kept = []
for block in re.split(r'(?=^LEAF\(|^static int call_)', shims, flags=re.M):
    m = re.match(r'(?:LEAF\((call_[a-z0-9_]+)|static int (call_[a-z0-9_]+))', block)
    if m is None or (m.group(1) or m.group(2)) in needed:
        kept.append(block)
shims = ''.join(kept)
# The shim template is the body of a Python string literal in the 003B generator: undo its escapes.
shims = shims.replace('\\\\', '\\')
missing = sorted(n for n in needed if n not in shims)
assert not missing, missing

# The memory and flag helpers, verbatim (the same canonical bodies as the merged 003B generator, so the flag-census
# rows are shared; test_emitters_reproduce_sources requires each emitted flag helper to appear in this file).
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
helpers = HELPERS

header = '''#ifndef POOLRAD_RECOVERED_OVERLAY_U3BD_WALLSET_0E08_CPU_H
#define POOLRAD_RECOVERED_OVERLAY_U3BD_WALLSET_0E08_CPU_H
#include <stddef.h>
#include <stdint.h>
#include "poolrad/recovered/overlay_u40c_symbols_003b_cpu.h"

/* Raw-CPU, full-state model of GAME.OVR unit 3BDh +[0E08,109D) (661 bytes, 258 instructions, RETF 4), public entry 6
 * (stub 03D5:003E): LoadWallSet(id [BP+8] byte, slot [BP+6] byte). Generated by tools/overlay/emit_ovl03bd_0e08.py.
 * The earlier callback-boundary model overlay_u3bd_pieces.c is unchanged; this entry composes every callee.
 *   0E0F  slot outside 1..3: return at once.
 *   0E1E  name := CS:0DB4 "WALLDEF" + Str(DS:[5376],1); ext := CS:0DBC ".dax"; 0802:0716 loads block id into
 *         block [BP-6] of size [BP-2].
 *   0E75  size 0, or size/30Ch + slot > 4: 0464:00FF; Write(Output, CS:0DC1 "Unable to load wallset in LoadWallSet.");
 *         Writeln; ReadKey (0899:0059) into [BP-13h]; 0464:00FF; QUIT 0899:0000, which reaches Halt and NEVER returns
 *         (EXIT, never claimed as a return).
 *   0EC1  [BP-0Ah] := DS:[2722+2*slot] - DS:[2724]; copy loop: Move 30Ch bytes per record from the block to the far
 *         buffer DS:[6A58] + 30Ch*(slot+k-1) - 30Ch, k = 1.., while the byte offset < size (at most size/30Ch + 1
 *         records; with the 0E91 gate, at most 4); FreeMem the block; n := records.
 *   0F39  piece loop k = 1..n (16-bit counter; exits when k = n): for slot+k-1 in the CS:0DE8 set {1,2,3}, mark
 *         DS:[6AAE/6AB0 + 4*(slot+k-1)] := FFFFh and, rows 1..5 by columns 0..9Bh, add [BP-0Ah] to every buffer byte
 *         >= DS:[272C]; then U40C:003B (through the overlay stub 0428:0025) with (slot+k-1, id*10+k, id 0 read as 10)
 *         when n > 1, else (slot+k-1, id).
 *   1061  DS:[6AAE+4*slot] := id (10 read as 0), DS:[6AB0+4*slot] := slot; RETF 4.
 * Loop bounds come from the frame and counters (see docs/re/OVL_03BD_0E08_CPU.md); max_loopbacks is only a safety cap
 * (LIMIT, never a return). Every callee runs through its merged model on the same RAM: SYSTEM Str 1366, StrLoad 0B0B,
 * StrCat 0B98, Move 1685, FreeMem 0254, set IN 0DC0, Write 0919, Writeln 084A; 0802:0716 composed (file service,
 * prompts, QUIT), 0899:0059 ReadKey, 0899:0000 QUIT; 0464:00FF's raw model (re-proved in scope); U40C:003B (its
 * composed model, whose own closure includes 0464:0111/248E). The 0428:0025 stub must be a far JMP (EAh) to offset 003Bh
 * of the loaded unit 40Ch; its live segment selects the model's CS (the INT 3Fh overlay manager is not modelled).
 * Each callee must return to the instruction after its call (else TRANSFER). Far-call segment words are read live.
 * FLAT: exactly 1 MiB of A20-off ordinary RAM; no EGA; the A0000..AFFFF aperture is excluded by contract. Initial CS,
 * DS and SS outside 9001h..AFFFh. Immutable code. Entry IP 0E08h; entry SP in [PR_U3BD_0E08_SP_MIN, FFF8h], checked
 * atomically before any change (binding: the nested 003B/0716 entry floors). No interrupts, faults or code writes. */
#ifndef PR_U3BD_0E08_SP_MIN
#define PR_U3BD_0E08_SP_MIN SPMIN  /* the audit's SP scan alone overrides this */
#endif

typedef pr_u40c_003b_cpu pr_u3bd_0e08_cpu;

typedef struct {
    pr_u40c_003b_env common;    /* video, text, key, loader and heap cap: shared with the composed 003B */
    size_t max_loopbacks;       /* safety cap on this body's backward jumps (LIMIT); not a termination argument */
} pr_u3bd_0e08_env;

typedef enum {
    PR_U3BD_0E08_OK = 0,        /* RETF 4 executed */
    PR_U3BD_0E08_ARGUMENT,      /* null pointers, RAM size, IP, SP or segment window; nothing changed */
    PR_U3BD_0E08_CALLEE,        /* a callee stopped, or the overlay stub is not the expected far JMP */
    PR_U3BD_0E08_TRANSFER,      /* a callee returned somewhere other than the instruction after its call */
    PR_U3BD_0E08_EXIT,          /* Halt reached (QUIT, or inside ReadKey, the loader or 003B) */
    PR_U3BD_0E08_RUNERROR,      /* RunError entered (FreeMem, the loader or 003B) */
    PR_U3BD_0E08_LIMIT,         /* the safety cap on backward jumps was reached */
    PR_U3BD_0E08_PORT,          /* reserved: the body has no OUT */
    PR_U3BD_0E08_DIVIDE         /* reserved: the one DIV divides by the constant 30Ch with DX = 0 */
} pr_u3bd_0e08_status;

typedef struct {
    uint16_t site_cs, site;     /* continuation CS:IP of the stopping call (0:0 when none) */
    int status;                 /* that callee's own status, -1 when none */
    int service;                /* 00FF: Dos.Intr status; 0919/084A: the driver result; otherwise -1 */
    unsigned calls;             /* calls entered */
    size_t loopbacks;           /* backward jumps taken */
    pr_r0899_key_diagnostic key;
    pr_r0899_quit_diagnostic quit;
    pr_r0802_0716c_diagnostic load;
    pr_u40c_003b_diagnostic symbols;
} pr_u3bd_0e08_diagnostic;

pr_u3bd_0e08_status pr_u3bd_wallset_0e08_cpu(uint8_t *ram, size_t ram_size, pr_u3bd_0e08_cpu *cpu,
                                             const pr_u3bd_0e08_env *env, pr_u3bd_0e08_diagnostic *diagnostic);
#endif
'''

source = '''/* GAME.OVR unit 3BDh +0E08 LoadWallSet, raw CPU (docs/re/OVL_03BD_0E08_CPU.md). Generated; one case per original
 * instruction; operands reread in source order. */
#include "poolrad/recovered/overlay_u3bd_wallset_0e08_cpu.h"
#include "poolrad/recovered/resident_0899_quit_0000_cpu.h"
#include "poolrad/recovered/system_freemem_0254_cpu.h"
#include "poolrad/recovered/system_runtime_leaves_cpu.h"
#include "poolrad/recovered/system_str_1366_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U3BD_0E08_##s
typedef pr_u3bd_0e08_status pr_status_t;
typedef pr_u3bd_0e08_cpu pr_cpu_t;
typedef struct {
    const pr_u40c_003b_env *env;
    pr_u3bd_0e08_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_system_leaf_cpu) && sizeof(pr_cpu_t) == sizeof(pr_r0464_video_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_system_text_cpu) && sizeof(pr_cpu_t) == sizeof(pr_r0899_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_r0802_0716c_cpu) && sizeof(pr_cpu_t) == sizeof(pr_system_freemem_cpu),
               "CPU14 layout");
HELPERS
/* DIV r/m16: DX:AX / src into AX (quotient) and DX (remainder); a zero divisor or a quotient above FFFFh is the #DE
 * fault, reported instead of delivered. Flags are architecturally undefined and kept (never observed here). */
static int div16(pr_cpu_t *c, uint16_t src)
{
    uint32_t n = ((uint32_t)c->dx << 16) | c->ax;
    if (src == 0u || n / src > 0xFFFFu) return 1;
    c->ax = (uint16_t)(n / src); c->dx = (uint16_t)(n % src); return 0;
}
SHIMS
/* U40C:003B through the loaded overlay stub: the 0428:0025 stub must be EA 3B 00 seg (far JMP); the JMP pushes nothing,
 * so 003B's RETF 4 returns straight to this body's continuation. */
static int call_symbols_003b(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u40c_003b_cpu in; int s; uint16_t stub = c->cs;
    enter(b, c, r);
    if (rd8(b, stub, 0x0025u) != 0xEAu || rd16(b, stub, 0x0026u) != 0x003Bu) return stop(r, -1, STATUS(CALLEE));
    c->cs = rd16(b, stub, 0x0028u); c->ip = 0x003Bu;
    memcpy(&in, c, sizeof in);
    s = (int)pr_u40c_symbols_003b_cpu(b, RAM_SIZE, &in, r->env, &r->d->symbols);
    memcpy(c, &in, sizeof in);
    if (s == PR_U40C_003B_OK) return 0;
    return stop(r, s, s == PR_U40C_003B_EXIT ? STATUS(EXIT) : s == PR_U40C_003B_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}

static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

pr_u3bd_0e08_status pr_u3bd_wallset_0e08_cpu(uint8_t *b, size_t ram_size, pr_u3bd_0e08_cpu *c,
                                             const pr_u3bd_0e08_env *env, pr_u3bd_0e08_diagnostic *d)
{
    pr_u3bd_0e08_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    size_t loops = 0u, max_loopbacks;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0E08u ||
        c->sp < PR_U3BD_0E08_SP_MIN || c->sp > 0xFFF8u ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = &env->common; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1; run.d->service = -1;
    max_loopbacks = env->max_loopbacks;
    caller = c->cs;
    for (;;) {
        run.d->loopbacks = loops;
        switch (c->ip) {
CASES
        default: return STATUS(TRANSFER);
        }
    }
}
'''
SP_MIN = '0x0C38u'
header = header.replace('SPMIN', SP_MIN)
source = source.replace('HELPERS', helpers).replace('SHIMS', shims).replace('CASES', cases)
for name in ('mul16', 'shift', 'incdec', 'logic'):
    if name + '(c,' not in cases:
        source = re.sub(r'(/\*[^/]*?\*/\n)?static [a-z0-9_ ]+\*?' + name + r'\(.*?\n}\n', '', source, count=1, flags=re.S)
targets = {ROOT / 'include/poolrad/recovered/overlay_u3bd_wallset_0e08_cpu.h': header,
           ROOT / 'src/recovered/overlay_u3bd_wallset_0e08_cpu.c': source}
if '--check' in sys.argv:
    bad = [str(p) for p, text in targets.items() if not p.is_file() or p.read_bytes() != text.encode('utf-8')]
    print('EMIT_CHECK', 'MISMATCH ' + ', '.join(bad) if bad else 'OK'); sys.exit(1 if bad else 0)
for p, text in targets.items():
    p.write_bytes(text.encode('utf-8'))
print('cases', len(e.ins))
