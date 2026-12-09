/* GAME.OVR unit 25h +0A74 ECL store hook, raw CPU (docs/re/OVL_0025_0A74_CPU.md). Generated; one case per original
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
static size_t physical(uint16_t seg, uint16_t off) { return (((size_t)seg << 4u) + off) & MASK; }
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
/* SHL/SHR, count masked to 5 bits; a zero count changes nothing. CF is the last bit out; OF is MSB(v<<(n-1)) ^
 * MSB(result) for SHL and MSB(v>>(n-1)) ^ MSB(result) for SHR; AF := 1 for a nonzero count (pinned). */
/* MUL r/m16 (pinned MULW): DX:AX := AX * src; CF = OF = (DX != 0); SF/AF kept; ZF from AX; PF from all of DX:AX. */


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
        case 0x094A: push(b,c,c->bp);c->ip=0x094Bu;break; /* push bp */
        case 0x094B: c->bp=(uint16_t)(c->sp);c->ip=0x094Du;break; /* mov bp, sp */
        case 0x094D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x5376u))));c->ip=0x0950u;break; /* mov al, byte ptr [0x5376] */
        case 0x0950: wr8(b,c->ds,(uint16_t)(0x5377u),(uint8_t)((uint8_t)c->ax));c->ip=0x0953u;break; /* mov byte ptr [0x5377], al */
        case 0x0953: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0956u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0956: wr8(b,c->ds,(uint16_t)(0x5376u),(uint8_t)((uint8_t)c->ax));c->ip=0x0959u;break; /* mov byte ptr [0x5376], al */
        case 0x0959: c->bp=(uint16_t)(pop(b,c));c->ip=0x095Au;break; /* pop bp */
        case 0x095A: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+2u);return STATUS(OK);break; /* retf 2 */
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
        case 0x0A74: push(b,c,c->bp);c->ip=0x0A75u;break; /* push bp */
        case 0x0A75: c->bp=(uint16_t)(c->sp);c->ip=0x0A77u;break; /* mov bp, sp */
        case 0x0A77: c->sp=(uint16_t)(arith(c,c->sp,0x0002u,0u,16u,1u));c->ip=0x0A7Au;break; /* sub sp, 2 */
        case 0x0A7A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0A7Du;break; /* mov ax, word ptr [bp + 8] */
        case 0x0A7D: c->ax=(uint16_t)(arith(c,c->ax,0x6B00u,0u,16u,1u));c->ip=0x0A80u;break; /* sub ax, 0x6b00 */
        case 0x0A80: wr16(b,c->ss,(uint16_t)(c->bp+0x0008u),(uint16_t)(c->ax));c->ip=0x0A83u;break; /* mov word ptr [bp + 8], ax */
        case 0x0A83: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0A86u;break; /* mov ax, word ptr [bp + 8] */
        case 0x0A86: (void)arith(c,c->ax,0x0000u,0u,16u,1u);c->ip=0x0A89u;break; /* cmp ax, 0 */
        case 0x0A89: if(!(c->flags&0x40u)){c->ip=0x0A99u;}else c->ip=0x0A8Bu;break; /* jne 0xa99 */
        case 0x0A8B: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x0000u,0u,16u,1u);c->ip=0x0A8Fu;break; /* cmp word ptr [bp + 6], 0 */
        case 0x0A8F: if(!(c->flags&0x40u)){c->ip=0x0A96u;}else c->ip=0x0A91u;break; /* jne 0xa96 */
        case 0x0A91: wr8(b,c->ds,(uint16_t)(0x84D3u),(uint8_t)(0x01u));c->ip=0x0A96u;break; /* mov byte ptr [0x84d3], 1 */
        case 0x0A96: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0A99: (void)arith(c,c->ax,0x0020u,0u,16u,1u);c->ip=0x0A9Cu;break; /* cmp ax, 0x20 */
        case 0x0A9C: if((c->flags&1u)){c->ip=0x0AC1u;}else c->ip=0x0A9Eu;break; /* jb 0xac1 */
        case 0x0A9E: (void)arith(c,c->ax,0x0070u,0u,16u,1u);c->ip=0x0AA1u;break; /* cmp ax, 0x70 */
        case 0x0AA1: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0AC1u;}else c->ip=0x0AA3u;break; /* ja 0xac1 */
        case 0x0AA3: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0AA6u;break; /* mov ax, word ptr [bp + 8] */
        case 0x0AA6: c->ax=(uint16_t)(arith(c,c->ax,0x001Fu,0u,16u,1u));c->ip=0x0AA9u;break; /* sub ax, 0x1f */
        case 0x0AA9: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x0AACu;break; /* mov byte ptr [bp - 1], al */
        case 0x0AAC: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0AAFu;break; /* mov dl, byte ptr [bp + 6] */
        case 0x0AAF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x0AB2u;break; /* mov al, byte ptr [bp - 1] */
        case 0x0AB2: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0AB4u;break; /* xor ah, ah */
        case 0x0AB4: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0AB8u;break; /* les di, ptr [0x5d92] */
        case 0x0AB8: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0ABAu;break; /* add di, ax */
        case 0x0ABA: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x0ABEu;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x0ABE: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0AC1: (void)arith(c,c->ax,0x00B8u,0u,16u,1u);c->ip=0x0AC4u;break; /* cmp ax, 0xb8 */
        case 0x0AC4: if(!(c->flags&0x40u)){c->ip=0x0AE0u;}else c->ip=0x0AC6u;break; /* jne 0xae0 */
        case 0x0AC6: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x00B2u,0u,16u,1u);c->ip=0x0ACBu;break; /* cmp word ptr [bp + 6], 0xb2 */
        case 0x0ACB: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0AD1u;}else c->ip=0x0ACDu;break; /* jbe 0xad1 */
        case 0x0ACD: wr16(b,c->ss,(uint16_t)(c->bp+0x0006u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x0032u,0u,16u,1u)));c->ip=0x0AD1u;break; /* sub word ptr [bp + 6], 0x32 */
        case 0x0AD1: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0AD4u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0AD4: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0AD8u;break; /* les di, ptr [0x5d92] */
        case 0x0AD8: wr8(b,c->es,(uint16_t)(c->di+0x0084u),(uint8_t)((uint8_t)c->ax));c->ip=0x0ADDu;break; /* mov byte ptr es:[di + 0x84], al */
        case 0x0ADD: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0AE0: (void)arith(c,c->ax,0x00BBu,0u,16u,1u);c->ip=0x0AE3u;break; /* cmp ax, 0xbb */
        case 0x0AE3: if(!(c->flags&0x40u)){c->ip=0x0AF4u;}else c->ip=0x0AE5u;break; /* jne 0xaf4 */
        case 0x0AE5: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0AE8u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0AE8: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0AECu;break; /* les di, ptr [0x5d92] */
        case 0x0AEC: wr16(b,c->es,(uint16_t)(c->di+0x0088u),(uint16_t)(c->ax));c->ip=0x0AF1u;break; /* mov word ptr es:[di + 0x88], ax */
        case 0x0AF1: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0AF4: (void)arith(c,c->ax,0x00BDu,0u,16u,1u);c->ip=0x0AF7u;break; /* cmp ax, 0xbd */
        case 0x0AF7: if(!(c->flags&0x40u)){c->ip=0x0B08u;}else c->ip=0x0AF9u;break; /* jne 0xb08 */
        case 0x0AF9: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0AFCu;break; /* mov ax, word ptr [bp + 6] */
        case 0x0AFC: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0B00u;break; /* les di, ptr [0x5d92] */
        case 0x0B00: wr16(b,c->es,(uint16_t)(c->di+0x008Au),(uint16_t)(c->ax));c->ip=0x0B05u;break; /* mov word ptr es:[di + 0x8a], ax */
        case 0x0B05: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0B08: (void)arith(c,c->ax,0x00BFu,0u,16u,1u);c->ip=0x0B0Bu;break; /* cmp ax, 0xbf */
        case 0x0B0B: if(!(c->flags&0x40u)){c->ip=0x0B1Cu;}else c->ip=0x0B0Du;break; /* jne 0xb1c */
        case 0x0B0D: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0B10u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0B10: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0B14u;break; /* les di, ptr [0x5d92] */
        case 0x0B14: wr16(b,c->es,(uint16_t)(c->di+0x008Cu),(uint16_t)(c->ax));c->ip=0x0B19u;break; /* mov word ptr es:[di + 0x8c], ax */
        case 0x0B19: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0B1C: (void)arith(c,c->ax,0x00C1u,0u,16u,1u);c->ip=0x0B1Fu;break; /* cmp ax, 0xc1 */
        case 0x0B1F: if(!(c->flags&0x40u)){c->ip=0x0B30u;}else c->ip=0x0B21u;break; /* jne 0xb30 */
        case 0x0B21: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0B24u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0B24: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0B28u;break; /* les di, ptr [0x5d92] */
        case 0x0B28: wr16(b,c->es,(uint16_t)(c->di+0x008Eu),(uint16_t)(c->ax));c->ip=0x0B2Du;break; /* mov word ptr es:[di + 0x8e], ax */
        case 0x0B2D: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0B30: (void)arith(c,c->ax,0x00C3u,0u,16u,1u);c->ip=0x0B33u;break; /* cmp ax, 0xc3 */
        case 0x0B33: if(!(c->flags&0x40u)){c->ip=0x0B44u;}else c->ip=0x0B35u;break; /* jne 0xb44 */
        case 0x0B35: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0B38u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0B38: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0B3Cu;break; /* les di, ptr [0x5d92] */
        case 0x0B3C: wr16(b,c->es,(uint16_t)(c->di+0x0090u),(uint16_t)(c->ax));c->ip=0x0B41u;break; /* mov word ptr es:[di + 0x90], ax */
        case 0x0B41: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0B44: (void)arith(c,c->ax,0x00F7u,0u,16u,1u);c->ip=0x0B47u;break; /* cmp ax, 0xf7 */
        case 0x0B47: if(!(c->flags&0x40u)){c->ip=0x0B58u;}else c->ip=0x0B49u;break; /* jne 0xb58 */
        case 0x0B49: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0B4Cu;break; /* mov ax, word ptr [bp + 6] */
        case 0x0B4C: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0B50u;break; /* les di, ptr [0x5d92] */
        case 0x0B50: wr16(b,c->es,(uint16_t)(c->di+0x00B8u),(uint16_t)(c->ax));c->ip=0x0B55u;break; /* mov word ptr es:[di + 0xb8], ax */
        case 0x0B55: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0B58: (void)arith(c,c->ax,0x00F9u,0u,16u,1u);c->ip=0x0B5Bu;break; /* cmp ax, 0xf9 */
        case 0x0B5B: if(!(c->flags&0x40u)){c->ip=0x0B6Cu;}else c->ip=0x0B5Du;break; /* jne 0xb6c */
        case 0x0B5D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0B60u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0B60: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0B64u;break; /* les di, ptr [0x5d92] */
        case 0x0B64: wr8(b,c->es,(uint16_t)(c->di+0x00BAu),(uint8_t)((uint8_t)c->ax));c->ip=0x0B69u;break; /* mov byte ptr es:[di + 0xba], al */
        case 0x0B69: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0B6C: (void)arith(c,c->ax,0x0100u,0u,16u,1u);c->ip=0x0B6Fu;break; /* cmp ax, 0x100 */
        case 0x0B6F: if(!(c->flags&0x40u)){c->ip=0x0BA1u;}else c->ip=0x0B71u;break; /* jne 0xba1 */
        case 0x0B71: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x0080u,0u,16u,1u);c->ip=0x0B76u;break; /* cmp word ptr [bp + 6], 0x80 */
        case 0x0B76: if((c->flags&1u)){c->ip=0x0B93u;}else c->ip=0x0B78u;break; /* jb 0xb93 */
        case 0x0B78: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0B7Cu;break; /* les di, ptr [0x5d92] */
        case 0x0B7C: wr8(b,c->es,(uint16_t)(c->di+0x010Du),(uint8_t)(0x00u));c->ip=0x0B82u;break; /* mov byte ptr es:[di + 0x10d], 0 */
        case 0x0B82: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x0087u,0u,16u,1u);c->ip=0x0B87u;break; /* cmp word ptr [bp + 6], 0x87 */
        case 0x0B87: if(!(c->flags&0x40u)){c->ip=0x0B93u;}else c->ip=0x0B89u;break; /* jne 0xb93 */
        case 0x0B89: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0B8Du;break; /* les di, ptr [0x5d92] */
        case 0x0B8D: wr8(b,c->es,(uint16_t)(c->di+0x010Cu),(uint8_t)(0x07u));c->ip=0x0B93u;break; /* mov byte ptr es:[di + 0x10c], 7 */
        case 0x0B93: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x0000u,0u,16u,1u);c->ip=0x0B97u;break; /* cmp word ptr [bp + 6], 0 */
        case 0x0B97: if(!(c->flags&0x40u)){c->ip=0x0B9Eu;}else c->ip=0x0B99u;break; /* jne 0xb9e */
        case 0x0B99: wr8(b,c->ds,(uint16_t)(0x84D2u),(uint8_t)(0x01u));c->ip=0x0B9Eu;break; /* mov byte ptr [0x84d2], 1 */
        case 0x0B9E: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0BA1: (void)arith(c,c->ax,0x010Cu,0u,16u,1u);c->ip=0x0BA4u;break; /* cmp ax, 0x10c */
        case 0x0BA4: if(!(c->flags&0x40u)){c->ip=0x0BFAu;}else c->ip=0x0BA6u;break; /* jne 0xbfa */
        case 0x0BA6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0BA9u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0BA9: (void)arith(c,c->ax,0x0000u,0u,16u,1u);c->ip=0x0BACu;break; /* cmp ax, 0 */
        case 0x0BAC: if(!(c->flags&0x40u)){c->ip=0x0BC4u;}else c->ip=0x0BAEu;break; /* jne 0xbc4 */
        case 0x0BAE: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0BB2u;break; /* les di, ptr [0x5d92] */
        case 0x0BB2: wr8(b,c->es,(uint16_t)(c->di+0x010Eu),(uint8_t)(0x00u));c->ip=0x0BB8u;break; /* mov byte ptr es:[di + 0x10e], 0 */
        case 0x0BB8: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0BBCu;break; /* les di, ptr [0x5d92] */
        case 0x0BBC: wr8(b,c->es,(uint16_t)(c->di+0x010Fu),(uint8_t)(0x00u));c->ip=0x0BC2u;break; /* mov byte ptr es:[di + 0x10f], 0 */
        case 0x0BC2: c->ip=0x0BF8u;break; /* jmp 0xbf8 */
        case 0x0BC4: (void)arith(c,c->ax,0x0080u,0u,16u,1u);c->ip=0x0BC7u;break; /* cmp ax, 0x80 */
        case 0x0BC7: if(!(c->flags&0x40u)){c->ip=0x0BDFu;}else c->ip=0x0BC9u;break; /* jne 0xbdf */
        case 0x0BC9: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0BCDu;break; /* les di, ptr [0x5d92] */
        case 0x0BCD: wr8(b,c->es,(uint16_t)(c->di+0x010Eu),(uint8_t)(0x00u));c->ip=0x0BD3u;break; /* mov byte ptr es:[di + 0x10e], 0 */
        case 0x0BD3: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0BD7u;break; /* les di, ptr [0x5d92] */
        case 0x0BD7: wr8(b,c->es,(uint16_t)(c->di+0x010Fu),(uint8_t)(0x01u));c->ip=0x0BDDu;break; /* mov byte ptr es:[di + 0x10f], 1 */
        case 0x0BDD: c->ip=0x0BF8u;break; /* jmp 0xbf8 */
        case 0x0BDF: (void)arith(c,c->ax,0x0081u,0u,16u,1u);c->ip=0x0BE2u;break; /* cmp ax, 0x81 */
        case 0x0BE2: if(!(c->flags&0x40u)){c->ip=0x0BF8u;}else c->ip=0x0BE4u;break; /* jne 0xbf8 */
        case 0x0BE4: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0BE8u;break; /* les di, ptr [0x5d92] */
        case 0x0BE8: wr8(b,c->es,(uint16_t)(c->di+0x010Eu),(uint8_t)(0x01u));c->ip=0x0BEEu;break; /* mov byte ptr es:[di + 0x10e], 1 */
        case 0x0BEE: {uint16_t o=(uint16_t)(0x5D92u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0BF2u;break; /* les di, ptr [0x5d92] */
        case 0x0BF2: wr8(b,c->es,(uint16_t)(c->di+0x010Fu),(uint8_t)(0x01u));c->ip=0x0BF8u;break; /* mov byte ptr es:[di + 0x10f], 1 */
        case 0x0BF8: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0BFA: (void)arith(c,c->ax,0x0312u,0u,16u,1u);c->ip=0x0BFDu;break; /* cmp ax, 0x312 */
        case 0x0BFD: if(!(c->flags&0x40u)){c->ip=0x0C0Au;}else c->ip=0x0BFFu;break; /* jne 0xc0a */
        case 0x0BFF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0C02u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0C02: push(b,c,c->ax);c->ip=0x0C03u;break; /* push ax */
        case 0x0C03: push(b,c,c->cs);push(b,c,0x0C08u);c->cs=rd16(b,c->cs,0x0C06u);c->ip=0x094Au;{int s=call_selector_094a(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0C08u)return STATUS(TRANSFER);break; /* lcall 0x802, 0x94a */
        case 0x0C08: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0C0A: (void)arith(c,c->ax,0x0322u,0u,16u,1u);c->ip=0x0C0Du;break; /* cmp ax, 0x322 */
        case 0x0C0D: if(!(c->flags&0x40u)){c->ip=0x0C2Du;}else c->ip=0x0C0Fu;break; /* jne 0xc2d */
        case 0x0C0F: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x0080u,0u,16u,1u);c->ip=0x0C14u;break; /* cmp word ptr [bp + 6], 0x80 */
        case 0x0C14: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0C2Bu;}else c->ip=0x0C16u;break; /* jbe 0xc2b */
        case 0x0C16: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0C19u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0C19: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&0x007Fu),16u));c->ip=0x0C1Cu;break; /* and ax, 0x7f */
        case 0x0C1C: wr16(b,c->ss,(uint16_t)(c->bp+0x0006u),(uint16_t)(c->ax));c->ip=0x0C1Fu;break; /* mov word ptr [bp + 6], ax */
        case 0x0C1F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0C22u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0C22: push(b,c,c->ax);c->ip=0x0C23u;break; /* push ax */
        case 0x0C23: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x0C25u;break; /* mov al, 1 */
        case 0x0C25: push(b,c,c->ax);c->ip=0x0C26u;break; /* push ax */
        case 0x0C26: push(b,c,c->cs);push(b,c,0x0C2Bu);c->cs=rd16(b,c->cs,0x0C29u);c->ip=0x003Eu;{int s=call_wallset_0e08(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0C2Bu)return STATUS(TRANSFER);break; /* lcall 0x3d5, 0x3e */
        case 0x0C2B: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0C2D: (void)arith(c,c->ax,0x0324u,0u,16u,1u);c->ip=0x0C30u;break; /* cmp ax, 0x324 */
        case 0x0C30: if(!(c->flags&0x40u)){c->ip=0x0C50u;}else c->ip=0x0C32u;break; /* jne 0xc50 */
        case 0x0C32: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x0080u,0u,16u,1u);c->ip=0x0C37u;break; /* cmp word ptr [bp + 6], 0x80 */
        case 0x0C37: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0C4Eu;}else c->ip=0x0C39u;break; /* jbe 0xc4e */
        case 0x0C39: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0C3Cu;break; /* mov ax, word ptr [bp + 6] */
        case 0x0C3C: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&0x007Fu),16u));c->ip=0x0C3Fu;break; /* and ax, 0x7f */
        case 0x0C3F: wr16(b,c->ss,(uint16_t)(c->bp+0x0006u),(uint16_t)(c->ax));c->ip=0x0C42u;break; /* mov word ptr [bp + 6], ax */
        case 0x0C42: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0C45u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0C45: push(b,c,c->ax);c->ip=0x0C46u;break; /* push ax */
        case 0x0C46: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x02u));c->ip=0x0C48u;break; /* mov al, 2 */
        case 0x0C48: push(b,c,c->ax);c->ip=0x0C49u;break; /* push ax */
        case 0x0C49: push(b,c,c->cs);push(b,c,0x0C4Eu);c->cs=rd16(b,c->cs,0x0C4Cu);c->ip=0x003Eu;{int s=call_wallset_0e08(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0C4Eu)return STATUS(TRANSFER);break; /* lcall 0x3d5, 0x3e */
        case 0x0C4E: c->ip=0x0C71u;break; /* jmp 0xc71 */
        case 0x0C50: (void)arith(c,c->ax,0x0326u,0u,16u,1u);c->ip=0x0C53u;break; /* cmp ax, 0x326 */
        case 0x0C53: if(!(c->flags&0x40u)){c->ip=0x0C71u;}else c->ip=0x0C55u;break; /* jne 0xc71 */
        case 0x0C55: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x0080u,0u,16u,1u);c->ip=0x0C5Au;break; /* cmp word ptr [bp + 6], 0x80 */
        case 0x0C5A: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0C71u;}else c->ip=0x0C5Cu;break; /* jbe 0xc71 */
        case 0x0C5C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0C5Fu;break; /* mov ax, word ptr [bp + 6] */
        case 0x0C5F: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&0x007Fu),16u));c->ip=0x0C62u;break; /* and ax, 0x7f */
        case 0x0C62: wr16(b,c->ss,(uint16_t)(c->bp+0x0006u),(uint16_t)(c->ax));c->ip=0x0C65u;break; /* mov word ptr [bp + 6], ax */
        case 0x0C65: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0C68u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0C68: push(b,c,c->ax);c->ip=0x0C69u;break; /* push ax */
        case 0x0C69: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0C6Bu;break; /* mov al, 3 */
        case 0x0C6B: push(b,c,c->ax);c->ip=0x0C6Cu;break; /* push ax */
        case 0x0C6C: push(b,c,c->cs);push(b,c,0x0C71u);c->cs=rd16(b,c->cs,0x0C6Fu);c->ip=0x003Eu;{int s=call_wallset_0e08(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0C71u)return STATUS(TRANSFER);break; /* lcall 0x3d5, 0x3e */
        case 0x0C71: c->sp=(uint16_t)(c->bp);c->ip=0x0C73u;break; /* mov sp, bp */
        case 0x0C73: c->bp=(uint16_t)(pop(b,c));c->ip=0x0C74u;break; /* pop bp */
        case 0x0C74: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+4u);return STATUS(OK);break; /* retf 4 */
        default: return STATUS(TRANSFER);
        }
    }
}
