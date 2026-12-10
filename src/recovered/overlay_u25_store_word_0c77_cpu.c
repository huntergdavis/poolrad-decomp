/* GAME.OVR unit 25h +0C77 ECL store word, raw CPU (docs/re/OVL_0025_0C77_CPU.md). Generated; one case per original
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
/* INC/DEC: CF kept; AF from the low nibble; OF on the signed boundary; SZP from the result. */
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
        case 0x06FB: push(b,c,c->bp);c->ip=0x06FCu;break; /* push bp */
        case 0x06FC: c->bp=(uint16_t)(c->sp);c->ip=0x06FEu;break; /* mov bp, sp */
        case 0x06FE: c->sp=(uint16_t)(arith(c,c->sp,0x0002u,0u,16u,1u));c->ip=0x0701u;break; /* sub sp, 2 */
        case 0x0701: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x04u));c->ip=0x0705u;break; /* mov byte ptr [bp - 1], 4 */
        case 0x0705: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x4900u,0u,16u,1u);c->ip=0x070Au;break; /* cmp word ptr [bp + 6], 0x4900 */
        case 0x070A: if((c->flags&1u)){c->ip=0x0717u;}else c->ip=0x070Cu;break; /* jb 0x717 */
        case 0x070C: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x4CFFu,0u,16u,1u);c->ip=0x0711u;break; /* cmp word ptr [bp + 6], 0x4cff */
        case 0x0711: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0717u;}else c->ip=0x0713u;break; /* ja 0x717 */
        case 0x0713: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x00u));c->ip=0x0717u;break; /* mov byte ptr [bp - 1], 0 */
        case 0x0717: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x6B00u,0u,16u,1u);c->ip=0x071Cu;break; /* cmp word ptr [bp + 6], 0x6b00 */
        case 0x071C: if((c->flags&1u)){c->ip=0x0729u;}else c->ip=0x071Eu;break; /* jb 0x729 */
        case 0x071E: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x6EFFu,0u,16u,1u);c->ip=0x0723u;break; /* cmp word ptr [bp + 6], 0x6eff */
        case 0x0723: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0729u;}else c->ip=0x0725u;break; /* ja 0x729 */
        case 0x0725: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x01u));c->ip=0x0729u;break; /* mov byte ptr [bp - 1], 1 */
        case 0x0729: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x9700u,0u,16u,1u);c->ip=0x072Eu;break; /* cmp word ptr [bp + 6], 0x9700 */
        case 0x072E: if((c->flags&1u)){c->ip=0x073Bu;}else c->ip=0x0730u;break; /* jb 0x73b */
        case 0x0730: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x98FFu,0u,16u,1u);c->ip=0x0735u;break; /* cmp word ptr [bp + 6], 0x98ff */
        case 0x0735: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x073Bu;}else c->ip=0x0737u;break; /* ja 0x73b */
        case 0x0737: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x02u));c->ip=0x073Bu;break; /* mov byte ptr [bp - 1], 2 */
        case 0x073B: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x9900u,0u,16u,1u);c->ip=0x0740u;break; /* cmp word ptr [bp + 6], 0x9900 */
        case 0x0740: if((c->flags&1u)){c->ip=0x074Du;}else c->ip=0x0742u;break; /* jb 0x74d */
        case 0x0742: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0xB6FFu,0u,16u,1u);c->ip=0x0747u;break; /* cmp word ptr [bp + 6], 0xb6ff */
        case 0x0747: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x074Du;}else c->ip=0x0749u;break; /* ja 0x74d */
        case 0x0749: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x03u));c->ip=0x074Du;break; /* mov byte ptr [bp - 1], 3 */
        case 0x074D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x0750u;break; /* mov al, byte ptr [bp - 1] */
        case 0x0750: c->sp=(uint16_t)(c->bp);c->ip=0x0752u;break; /* mov sp, bp */
        case 0x0752: c->bp=(uint16_t)(pop(b,c));c->ip=0x0753u;break; /* pop bp */
        case 0x0753: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+2u);return STATUS(OK);break; /* retf 2 */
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
    const size_t max_loopbacks = 16384u;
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
        case 0x0C77: push(b,c,c->bp);c->ip=0x0C78u;break; /* push bp */
        case 0x0C78: c->bp=(uint16_t)(c->sp);c->ip=0x0C7Au;break; /* mov bp, sp */
        case 0x0C7A: c->sp=(uint16_t)(arith(c,c->sp,0x0002u,0u,16u,1u));c->ip=0x0C7Du;break; /* sub sp, 2 */
        case 0x0C7D: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0C80u;break; /* push word ptr [bp + 8] */
        case 0x0C80: push(b,c,c->cs);c->ip=0x0C81u;break; /* push cs */
        case 0x0C81: push(b,c,0x0C84u);c->ip=0x06FBu;{int s=call_class_06fb(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0C84u)return STATUS(TRANSFER);break; /* call 0x6fb */
        case 0x0C84: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x0C87u;break; /* mov byte ptr [bp - 1], al */
        case 0x0C87: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x0C8Au;break; /* mov al, byte ptr [bp - 1] */
        case 0x0C8A: (void)arith(c,(uint8_t)c->ax,0x00u,0u,8u,1u);c->ip=0x0C8Cu;break; /* cmp al, 0 */
        case 0x0C8C: if(!(c->flags&0x40u)){c->ip=0x0CB7u;}else c->ip=0x0C8Eu;break; /* jne 0xcb7 */
        case 0x0C8E: c->dx=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0C91u;break; /* mov dx, word ptr [bp + 6] */
        case 0x0C91: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0C94u;break; /* mov ax, word ptr [bp + 8] */
        case 0x0C94: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x0C96u;break; /* shl ax, 1 */
        case 0x0C96: {uint16_t o=(uint16_t)(0x49D2u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0C9Au;break; /* les di, ptr [0x49d2] */
        case 0x0C9A: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0C9Cu;break; /* add di, ax */
        case 0x0C9C: wr16(b,c->es,(uint16_t)(c->di+0x6E00u),(uint16_t)(c->dx));c->ip=0x0CA1u;break; /* mov word ptr es:[di + 0x6e00], dx */
        case 0x0CA1: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)),0x49FDu,0u,16u,1u);c->ip=0x0CA6u;break; /* cmp word ptr [bp + 8], 0x49fd */
        case 0x0CA6: if((c->flags&0x40u)){c->ip=0x0CAFu;}else c->ip=0x0CA8u;break; /* je 0xcaf */
        case 0x0CA8: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)),0x49FEu,0u,16u,1u);c->ip=0x0CADu;break; /* cmp word ptr [bp + 8], 0x49fe */
        case 0x0CAD: if(!(c->flags&0x40u)){c->ip=0x0CB4u;}else c->ip=0x0CAFu;break; /* jne 0xcb4 */
        case 0x0CAF: wr8(b,c->ds,(uint16_t)(0x84E8u),(uint8_t)(0x01u));c->ip=0x0CB4u;break; /* mov byte ptr [0x84e8], 1 */
        case 0x0CB4: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0CB7: (void)arith(c,(uint8_t)c->ax,0x01u,0u,8u,1u);c->ip=0x0CB9u;break; /* cmp al, 1 */
        case 0x0CB9: if(!(c->flags&0x40u)){c->ip=0x0CDBu;}else c->ip=0x0CBBu;break; /* jne 0xcdb */
        case 0x0CBB: c->dx=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0CBEu;break; /* mov dx, word ptr [bp + 6] */
        case 0x0CBE: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0CC1u;break; /* mov ax, word ptr [bp + 8] */
        case 0x0CC1: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x0CC3u;break; /* shl ax, 1 */
        case 0x0CC3: {uint16_t o=(uint16_t)(0x49D6u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0CC7u;break; /* les di, ptr [0x49d6] */
        case 0x0CC7: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0CC9u;break; /* add di, ax */
        case 0x0CC9: wr16(b,c->es,(uint16_t)(c->di+0x2A00u),(uint16_t)(c->dx));c->ip=0x0CCEu;break; /* mov word ptr es:[di + 0x2a00], dx */
        case 0x0CCE: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0CD1u;break; /* push word ptr [bp + 8] */
        case 0x0CD1: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0CD4u;break; /* push word ptr [bp + 6] */
        case 0x0CD4: push(b,c,c->cs);c->ip=0x0CD5u;break; /* push cs */
        case 0x0CD5: push(b,c,0x0CD8u);c->ip=0x0A74u;{int s=call_store_hook_0a74(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0CD8u)return STATUS(TRANSFER);break; /* call 0xa74 */
        case 0x0CD8: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0CDB: (void)arith(c,(uint8_t)c->ax,0x02u,0u,8u,1u);c->ip=0x0CDDu;break; /* cmp al, 2 */
        case 0x0CDD: if(!(c->flags&0x40u)){c->ip=0x0CF5u;}else c->ip=0x0CDFu;break; /* jne 0xcf5 */
        case 0x0CDF: c->dx=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0CE2u;break; /* mov dx, word ptr [bp + 6] */
        case 0x0CE2: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0CE5u;break; /* mov ax, word ptr [bp + 8] */
        case 0x0CE5: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x0CE7u;break; /* shl ax, 1 */
        case 0x0CE7: {uint16_t o=(uint16_t)(0x49DAu);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0CEBu;break; /* les di, ptr [0x49da] */
        case 0x0CEB: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0CEDu;break; /* add di, ax */
        case 0x0CED: wr16(b,c->es,(uint16_t)(c->di+0xD200u),(uint16_t)(c->dx));c->ip=0x0CF2u;break; /* mov word ptr es:[di - 0x2e00], dx */
        case 0x0CF2: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0CF5: (void)arith(c,(uint8_t)c->ax,0x03u,0u,8u,1u);c->ip=0x0CF7u;break; /* cmp al, 3 */
        case 0x0CF7: if(!(c->flags&0x40u)){c->ip=0x0D0Du;}else c->ip=0x0CF9u;break; /* jne 0xd0d */
        case 0x0CF9: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0CFCu;break; /* mov dl, byte ptr [bp + 6] */
        case 0x0CFC: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0CFFu;break; /* mov ax, word ptr [bp + 8] */
        case 0x0CFF: {uint16_t o=(uint16_t)(0x49DEu);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0D03u;break; /* les di, ptr [0x49de] */
        case 0x0D03: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0D05u;break; /* add di, ax */
        case 0x0D05: wr8(b,c->es,(uint16_t)(c->di+0x6700u),(uint8_t)((uint8_t)c->dx));c->ip=0x0D0Au;break; /* mov byte ptr es:[di + 0x6700], dl */
        case 0x0D0A: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0D0D: (void)arith(c,(uint8_t)c->ax,0x04u,0u,8u,1u);c->ip=0x0D0Fu;break; /* cmp al, 4 */
        case 0x0D0F: if((c->flags&0x40u)){c->ip=0x0D14u;}else c->ip=0x0D11u;break; /* je 0xd14 */
        case 0x0D11: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0D14: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)),0xBF68u,0u,16u,1u);c->ip=0x0D19u;break; /* cmp word ptr [bp + 8], 0xbf68 */
        case 0x0D19: if(!(c->flags&1u)){c->ip=0x0D5Bu;}else c->ip=0x0D1Bu;break; /* jae 0xd5b */
        case 0x0D1B: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0D1Eu;break; /* mov ax, word ptr [bp + 8] */
        case 0x0D1E: (void)arith(c,c->ax,0x00FBu,0u,16u,1u);c->ip=0x0D21u;break; /* cmp ax, 0xfb */
        case 0x0D21: if(!(c->flags&0x40u)){c->ip=0x0D25u;}else c->ip=0x0D23u;break; /* jne 0xd25 */
        case 0x0D23: c->ip=0x0D58u;break; /* jmp 0xd58 */
        case 0x0D25: (void)arith(c,c->ax,0x00FCu,0u,16u,1u);c->ip=0x0D28u;break; /* cmp ax, 0xfc */
        case 0x0D28: if(!(c->flags&0x40u)){c->ip=0x0D2Cu;}else c->ip=0x0D2Au;break; /* jne 0xd2c */
        case 0x0D2A: c->ip=0x0D58u;break; /* jmp 0xd58 */
        case 0x0D2C: (void)arith(c,c->ax,0x00B1u,0u,16u,1u);c->ip=0x0D2Fu;break; /* cmp ax, 0xb1 */
        case 0x0D2F: if(!(c->flags&0x40u)){c->ip=0x0D33u;}else c->ip=0x0D31u;break; /* jne 0xd33 */
        case 0x0D31: c->ip=0x0D58u;break; /* jmp 0xd58 */
        case 0x0D33: (void)arith(c,c->ax,0x03DEu,0u,16u,1u);c->ip=0x0D36u;break; /* cmp ax, 0x3de */
        case 0x0D36: if(!(c->flags&0x40u)){c->ip=0x0D40u;}else c->ip=0x0D38u;break; /* jne 0xd40 */
        case 0x0D38: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0D3Bu;break; /* mov ax, word ptr [bp + 6] */
        case 0x0D3B: wr16(b,c->ds,(uint16_t)(0x84CCu),(uint16_t)(c->ax));c->ip=0x0D3Eu;break; /* mov word ptr [0x84cc], ax */
        case 0x0D3E: c->ip=0x0D58u;break; /* jmp 0xd58 */
        case 0x0D40: (void)arith(c,c->ax,0x00B8u,0u,16u,1u);c->ip=0x0D43u;break; /* cmp ax, 0xb8 */
        case 0x0D43: if(!(c->flags&0x40u)){c->ip=0x0D4Du;}else c->ip=0x0D45u;break; /* jne 0xd4d */
        case 0x0D45: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0D48u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0D48: wr16(b,c->ds,(uint16_t)(0x84CEu),(uint16_t)(c->ax));c->ip=0x0D4Bu;break; /* mov word ptr [0x84ce], ax */
        case 0x0D4B: c->ip=0x0D58u;break; /* jmp 0xd58 */
        case 0x0D4D: (void)arith(c,c->ax,0x00B9u,0u,16u,1u);c->ip=0x0D50u;break; /* cmp ax, 0xb9 */
        case 0x0D50: if(!(c->flags&0x40u)){c->ip=0x0D58u;}else c->ip=0x0D52u;break; /* jne 0xd58 */
        case 0x0D52: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0D55u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0D55: wr16(b,c->ds,(uint16_t)(0x84D0u),(uint16_t)(c->ax));c->ip=0x0D58u;break; /* mov word ptr [0x84d0], ax */
        case 0x0D58: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0D5B: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0D5Eu;break; /* mov ax, word ptr [bp + 8] */
        case 0x0D5E: c->ax=(uint16_t)(arith(c,c->ax,0xBF68u,0u,16u,1u));c->ip=0x0D61u;break; /* sub ax, 0xbf68 */
        case 0x0D61: wr16(b,c->ss,(uint16_t)(c->bp+0x0008u),(uint16_t)(c->ax));c->ip=0x0D64u;break; /* mov word ptr [bp + 8], ax */
        case 0x0D64: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x0D67u;break; /* mov ax, word ptr [bp + 8] */
        case 0x0D67: (void)arith(c,c->ax,0x00E3u,0u,16u,1u);c->ip=0x0D6Au;break; /* cmp ax, 0xe3 */
        case 0x0D6A: if(!(c->flags&0x40u)){c->ip=0x0D7Au;}else c->ip=0x0D6Cu;break; /* jne 0xd7a */
        case 0x0D6C: wr8(b,c->ds,(uint16_t)(0x84E6u),(uint8_t)(0x01u));c->ip=0x0D71u;break; /* mov byte ptr [0x84e6], 1 */
        case 0x0D71: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0D74u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0D74: wr8(b,c->ds,(uint16_t)(0x6AADu),(uint8_t)((uint8_t)c->ax));c->ip=0x0D77u;break; /* mov byte ptr [0x6aad], al */
        case 0x0D77: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0D7A: (void)arith(c,c->ax,0x00E4u,0u,16u,1u);c->ip=0x0D7Du;break; /* cmp ax, 0xe4 */
        case 0x0D7D: if(!(c->flags&0x40u)){c->ip=0x0D8Cu;}else c->ip=0x0D7Fu;break; /* jne 0xd8c */
        case 0x0D7F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0D82u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0D82: wr8(b,c->ds,(uint16_t)(0x6AAEu),(uint8_t)((uint8_t)c->ax));c->ip=0x0D85u;break; /* mov byte ptr [0x6aae], al */
        case 0x0D85: wr8(b,c->ds,(uint16_t)(0x84E6u),(uint8_t)(0x01u));c->ip=0x0D8Au;break; /* mov byte ptr [0x84e6], 1 */
        case 0x0D8A: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0D8C: (void)arith(c,c->ax,0x00E5u,0u,16u,1u);c->ip=0x0D8Fu;break; /* cmp ax, 0xe5 */
        case 0x0D8F: if(!(c->flags&0x40u)){c->ip=0x0DDDu;}else c->ip=0x0D91u;break; /* jne 0xddd */
        case 0x0D91: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)(0x01u));c->ip=0x0D95u;break; /* mov byte ptr [bp - 2], 1 */
        case 0x0D95: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0D98u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0D98: (void)arith(c,c->ax,0x0000u,0u,16u,1u);c->ip=0x0D9Bu;break; /* cmp ax, 0 */
        case 0x0D9B: if(!(c->flags&0x40u)){c->ip=0x0DA4u;}else c->ip=0x0D9Du;break; /* jne 0xda4 */
        case 0x0D9D: wr8(b,c->ds,(uint16_t)(0x6AAFu),(uint8_t)(0x00u));c->ip=0x0DA2u;break; /* mov byte ptr [0x6aaf], 0 */
        case 0x0DA2: c->ip=0x0DD0u;break; /* jmp 0xdd0 */
        case 0x0DA4: (void)arith(c,c->ax,0x0001u,0u,16u,1u);c->ip=0x0DA7u;break; /* cmp ax, 1 */
        case 0x0DA7: if(!(c->flags&0x40u)){c->ip=0x0DB0u;}else c->ip=0x0DA9u;break; /* jne 0xdb0 */
        case 0x0DA9: wr8(b,c->ds,(uint16_t)(0x6AAFu),(uint8_t)(0x02u));c->ip=0x0DAEu;break; /* mov byte ptr [0x6aaf], 2 */
        case 0x0DAE: c->ip=0x0DD0u;break; /* jmp 0xdd0 */
        case 0x0DB0: (void)arith(c,c->ax,0x0002u,0u,16u,1u);c->ip=0x0DB3u;break; /* cmp ax, 2 */
        case 0x0DB3: if(!(c->flags&0x40u)){c->ip=0x0DBCu;}else c->ip=0x0DB5u;break; /* jne 0xdbc */
        case 0x0DB5: wr8(b,c->ds,(uint16_t)(0x6AAFu),(uint8_t)(0x04u));c->ip=0x0DBAu;break; /* mov byte ptr [0x6aaf], 4 */
        case 0x0DBA: c->ip=0x0DD0u;break; /* jmp 0xdd0 */
        case 0x0DBC: (void)arith(c,c->ax,0x0003u,0u,16u,1u);c->ip=0x0DBFu;break; /* cmp ax, 3 */
        case 0x0DBF: if(!(c->flags&0x40u)){c->ip=0x0DC8u;}else c->ip=0x0DC1u;break; /* jne 0xdc8 */
        case 0x0DC1: wr8(b,c->ds,(uint16_t)(0x6AAFu),(uint8_t)(0x06u));c->ip=0x0DC6u;break; /* mov byte ptr [0x6aaf], 6 */
        case 0x0DC6: c->ip=0x0DD0u;break; /* jmp 0xdd0 */
        case 0x0DC8: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)(0x00u));c->ip=0x0DCCu;break; /* mov byte ptr [bp - 2], 0 */
        case 0x0DCC: wr16(b,c->ss,(uint16_t)(c->bp+0x0006u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x0004u,0u,16u,1u)));c->ip=0x0DD0u;break; /* sub word ptr [bp + 6], 4 */
        case 0x0DD0: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0x01u,0u,8u,1u);c->ip=0x0DD4u;break; /* cmp byte ptr [bp - 2], 1 */
        case 0x0DD4: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x0DD4u;return STATUS(LIMIT);}++loops;dg->d->loopbacks=loops;c->ip=0x0D91u;}else c->ip=0x0DD6u;break; /* jne 0xd91 */
        case 0x0DD6: wr8(b,c->ds,(uint16_t)(0x84E6u),(uint8_t)(0x01u));c->ip=0x0DDBu;break; /* mov byte ptr [0x84e6], 1 */
        case 0x0DDB: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0DDD: (void)arith(c,c->ax,0x00F1u,0u,16u,1u);c->ip=0x0DE0u;break; /* cmp ax, 0xf1 */
        case 0x0DE0: if(!(c->flags&0x40u)){c->ip=0x0DEFu;}else c->ip=0x0DE2u;break; /* jne 0xdef */
        case 0x0DE2: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0DE5u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0DE5: wr8(b,c->ds,(uint16_t)(0x6F68u),(uint8_t)((uint8_t)c->ax));c->ip=0x0DE8u;break; /* mov byte ptr [0x6f68], al */
        case 0x0DE8: wr8(b,c->ds,(uint16_t)(0x84E5u),(uint8_t)(0x01u));c->ip=0x0DEDu;break; /* mov byte ptr [0x84e5], 1 */
        case 0x0DED: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0DEF: (void)arith(c,c->ax,0x00F7u,0u,16u,1u);c->ip=0x0DF2u;break; /* cmp ax, 0xf7 */
        case 0x0DF2: if(!(c->flags&0x40u)){c->ip=0x0E01u;}else c->ip=0x0DF4u;break; /* jne 0xe01 */
        case 0x0DF4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0DF7u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0DF7: wr8(b,c->ds,(uint16_t)(0x6F69u),(uint8_t)((uint8_t)c->ax));c->ip=0x0DFAu;break; /* mov byte ptr [0x6f69], al */
        case 0x0DFA: wr8(b,c->ds,(uint16_t)(0x84E5u),(uint8_t)(0x01u));c->ip=0x0DFFu;break; /* mov byte ptr [0x84e5], 1 */
        case 0x0DFF: c->ip=0x0E06u;break; /* jmp 0xe06 */
        case 0x0E01: (void)arith(c,c->ax,0x10BAu,0u,16u,1u);c->ip=0x0E04u;break; /* cmp ax, 0x10ba */
        case 0x0E04: if(!(c->flags&0x40u)){c->ip=0x0E06u;}else c->ip=0x0E06u;break; /* jne 0xe06 */
        case 0x0E06: c->sp=(uint16_t)(c->bp);c->ip=0x0E08u;break; /* mov sp, bp */
        case 0x0E08: c->bp=(uint16_t)(pop(b,c));c->ip=0x0E09u;break; /* pop bp */
        case 0x0E09: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+4u);return STATUS(OK);break; /* retf 4 */
        default: return STATUS(TRANSFER);
        }
    }
}
