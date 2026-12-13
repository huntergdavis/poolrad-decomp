/* Generated U5E [1351,1406), one case per instruction. See docs/re/OVL_005E_1351_CPU.md. */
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
        case 0x1351: push(b,c,c->bp);c->ip=0x1352u;break; /* push bp */
        case 0x1352: c->bp=(uint16_t)(c->sp);c->ip=0x1354u;break; /* mov bp, sp */
        case 0x1354: c->sp=(uint16_t)(arith(c,c->sp,0x000Au,0u,16u,1u));c->ip=0x1357u;break; /* sub sp, 0xa */
        case 0x1357: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)(0x0Du));c->ip=0x135Bu;break; /* mov byte ptr [bp - 4], 0xd */
        case 0x135B: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x135Eu;break; /* les di, ptr [bp + 6] */
        case 0x135E: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x1360u;break; /* xor ax, ax */
        case 0x1360: wr16(b,c->es,(uint16_t)(c->di),(uint16_t)(c->ax));c->ip=0x1363u;break; /* mov word ptr es:[di], ax */
        case 0x1363: wr16(b,c->es,(uint16_t)(c->di+0x0002u),(uint16_t)(c->ax));c->ip=0x1367u;break; /* mov word ptr es:[di + 2], ax */
        case 0x1367: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Cu)));c->ip=0x136Au;break; /* push word ptr [bp + 0xc] */
        case 0x136A: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Au)));c->ip=0x136Du;break; /* push word ptr [bp + 0xa] */
        case 0x136D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0xFFu));c->ip=0x136Fu;break; /* mov al, 0xff */
        case 0x136F: push(b,c,c->ax);c->ip=0x1370u;break; /* push ax */
        case 0x1370: push(b,c,c->cs);push(b,c,0x1375u);c->cs=rd16(b,c->cs,0x1373u);c->ip=0x2433u;{int s=call_target_filter_2433(b,c,r);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1375u)return STATUS(TRANSFER);break; /* lcall 0xba, 0x2433 */
        case 0x1375: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)((uint8_t)c->ax));c->ip=0x1378u;break; /* mov byte ptr [bp - 2], al */
        case 0x1378: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x00u));c->ip=0x137Cu;break; /* mov byte ptr [bp - 1], 0 */
        case 0x137C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x137Fu;break; /* mov al, byte ptr [bp - 2] */
        case 0x137F: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint8_t)((uint8_t)c->ax));c->ip=0x1382u;break; /* mov byte ptr [bp - 9], al */
        case 0x1382: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x1384u;break; /* mov al, 1 */
        case 0x1384: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF7u)),0u,8u,1u);c->ip=0x1387u;break; /* cmp al, byte ptr [bp - 9] */
        case 0x1387: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x13FDu;}else c->ip=0x1389u;break; /* ja 0x13fd */
        case 0x1389: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFDu),(uint8_t)((uint8_t)c->ax));c->ip=0x138Cu;break; /* mov byte ptr [bp - 3], al */
        case 0x138C: c->ip=0x1391u;break; /* jmp 0x1391 */
        case 0x138E: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFDu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu)),8u,0u)));c->ip=0x1391u;break; /* inc byte ptr [bp - 3] */
        case 0x1391: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu))));c->ip=0x1394u;break; /* mov al, byte ptr [bp - 3] */
        case 0x1394: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1396u;break; /* xor ah, ah */
        case 0x1396: c->di=(uint16_t)(c->ax);c->ip=0x1398u;break; /* mov di, ax */
        case 0x1398: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x6DE4u))));c->ip=0x139Cu;break; /* mov al, byte ptr [di + 0x6de4] */
        case 0x139C: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x139Eu;break; /* xor ah, ah */
        case 0x139E: c->di=(uint16_t)(c->ax);c->ip=0x13A0u;break; /* mov di, ax */
        case 0x13A0: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x13A2u;break; /* shl di, 1 */
        case 0x13A2: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x13A4u;break; /* shl di, 1 */
        case 0x13A4: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(c->di+0x65B9u)));c->ip=0x13A8u;break; /* mov ax, word ptr [di + 0x65b9] */
        case 0x13A8: c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(c->di+0x65BBu)));c->ip=0x13ACu;break; /* mov dx, word ptr [di + 0x65bb] */
        case 0x13AC: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x13AFu;break; /* mov word ptr [bp - 8], ax */
        case 0x13AF: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->dx));c->ip=0x13B2u;break; /* mov word ptr [bp - 6], dx */
        case 0x13B2: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13B5u;break; /* les di, ptr [bp - 8] */
        case 0x13B5: {uint16_t o=(uint16_t)(c->di+0x0108u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13BAu;break; /* les di, ptr es:[di + 0x108] */
        case 0x13BA: (void)arith(c,rd8(b,c->es,(uint16_t)(c->di+0x0010u)),0x00u,0u,8u,1u);c->ip=0x13BFu;break; /* cmp byte ptr es:[di + 0x10], 0 */
        case 0x13BF: if(!(c->flags&0x40u)){c->ip=0x13F5u;}else c->ip=0x13C1u;break; /* jne 0x13f5 */
        case 0x13C1: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13C4u;break; /* les di, ptr [bp - 8] */
        case 0x13C4: (void)arith(c,rd8(b,c->es,(uint16_t)(c->di+0x0076u)),0x00u,0u,8u,1u);c->ip=0x13C9u;break; /* cmp byte ptr es:[di + 0x76], 0 */
        case 0x13C9: if(((c->flags&0x40u)||((c->flags>>7)&1u)!=((c->flags>>11)&1u))){c->ip=0x13F5u;}else c->ip=0x13CBu;break; /* jle 0x13f5 */
        case 0x13CB: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13CEu;break; /* les di, ptr [bp - 8] */
        case 0x13CE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0076u))));c->ip=0x13D2u;break; /* mov al, byte ptr es:[di + 0x76] */
        case 0x13D2: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),0u,8u,1u);c->ip=0x13D5u;break; /* cmp al, byte ptr [bp - 4] */
        case 0x13D5: if((((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x13F5u;}else c->ip=0x13D7u;break; /* jge 0x13f5 */
        case 0x13D7: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13DAu;break; /* les di, ptr [bp - 8] */
        case 0x13DA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0076u))));c->ip=0x13DEu;break; /* mov al, byte ptr es:[di + 0x76] */
        case 0x13DE: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)((uint8_t)c->ax));c->ip=0x13E1u;break; /* mov byte ptr [bp - 4], al */
        case 0x13E1: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x13E4u;break; /* mov ax, word ptr [bp - 8] */
        case 0x13E4: c->dx=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x13E7u;break; /* mov dx, word ptr [bp - 6] */
        case 0x13E7: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13EAu;break; /* les di, ptr [bp + 6] */
        case 0x13EA: wr16(b,c->es,(uint16_t)(c->di),(uint16_t)(c->ax));c->ip=0x13EDu;break; /* mov word ptr es:[di], ax */
        case 0x13ED: wr16(b,c->es,(uint16_t)(c->di+0x0002u),(uint16_t)(c->dx));c->ip=0x13F1u;break; /* mov word ptr es:[di + 2], dx */
        case 0x13F1: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x01u));c->ip=0x13F5u;break; /* mov byte ptr [bp - 1], 1 */
        case 0x13F5: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu))));c->ip=0x13F8u;break; /* mov al, byte ptr [bp - 3] */
        case 0x13F8: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF7u)),0u,8u,1u);c->ip=0x13FBu;break; /* cmp al, byte ptr [bp - 9] */
        case 0x13FB: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x13FBu;r->d->site_cs=0u;r->d->site=0u;return STATUS(LIMIT);}++loops;c->ip=0x138Eu;}else c->ip=0x13FDu;break; /* jne 0x138e */
        case 0x13FD: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x1400u;break; /* mov al, byte ptr [bp - 1] */
        case 0x1400: c->sp=(uint16_t)(c->bp);c->ip=0x1402u;break; /* mov sp, bp */
        case 0x1402: c->bp=(uint16_t)(pop(b,c));c->ip=0x1403u;break; /* pop bp */
        case 0x1403: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+8u);r->d->site_cs=0u;r->d->site=0u;return STATUS(OK);break; /* retf 8 */
        default: return STATUS(TRANSFER);
        }
    }
}
