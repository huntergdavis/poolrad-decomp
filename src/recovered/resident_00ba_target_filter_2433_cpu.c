/* Resident 00BA:+2433 target filtering, original instruction order. */
#include "poolrad/recovered/resident_00ba_target_filter_2433_cpu.h"
#include "poolrad/recovered/overlay_u3c6_slot_getters_cpu.h"
#include "poolrad/recovered/resident_00ba_zero_test_23b7_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include <limits.h>
#include <string.h>

#define MASK (PR_U3C2_0909_RAM_SIZE - 1u)
#define STATUS(s) PR_RES_2433_##s
typedef pr_res_2433_status pr_status_t;
typedef pr_u3c2_0909_cpu pr_cpu_t;
typedef struct { uint16_t pair_cs; size_t budget; } pr_run;

static size_t physical(uint16_t seg, uint16_t off) { return (((size_t)seg << 4u) + off) & MASK; }
static uint16_t word_at(uint8_t *b, size_t at)
{
    return (uint16_t)(b[at] | ((uint16_t)b[(at + 1u) & MASK] << 8u));
}
static uint8_t rd8(uint8_t *b, uint16_t seg, uint16_t off) { return b[physical(seg, off)]; }
static uint16_t rd16(uint8_t *b, uint16_t seg, uint16_t off) { return word_at(b, physical(seg, off)); }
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
static uint16_t incdec(pr_cpu_t *c, uint16_t v, unsigned bits, unsigned dec)
{
    uint16_t cf = c->flags & 1u; v = arith(c, v, 1u, 0u, bits, dec);
    c->flags = (uint16_t)((c->flags & ~1u) | cf); return v;
}
/* SHL/SHR, count masked to 5 bits; a zero count changes nothing. CF is the last bit out; OF is
 * MSB(v<<(n-1)) ^ MSB(result) for SHL and MSB(v>>(n-1)) ^ MSB(result) for SHR (architectural for n=1,
 * Unicorn's rule otherwise); AF := 0 in the tested Unicorn profile. */
static uint16_t shift(pr_cpu_t *c, uint16_t v, uint8_t n, unsigned bits, unsigned right)
{
    uint32_t mask = bits == 8u ? 0xFFu : 0xFFFFu, sign = bits == 8u ? 0x80u : 0x8000u, pre, res;
    n &= 0x1Fu;
    if (n == 0u) return v;
    v = (uint16_t)(v & mask);
    pre = right ? ((uint32_t)v >> (n - 1u)) : (((uint32_t)v << (n - 1u)) & mask);
    res = right ? (pre >> 1u) : ((pre << 1u) & mask);
    c->flags &= (uint16_t)~0x08D5u;
    if (right ? (pre & 1u) : (pre & sign)) c->flags |= 1u;
    if ((pre ^ res) & sign) c->flags |= 0x800u;
    szp(c, (uint16_t)res, bits); return (uint16_t)res;
}

static int bound(const uint8_t *ram, uint16_t seg, uint16_t off, uint16_t ip)
{
    size_t at = physical(seg, off);
    return ram[at] == 0xEAu &&
           (uint16_t)(ram[(at + 1u) & MASK] | (ram[(at + 2u) & MASK] << 8u)) == ip;
}

static void enter_bound(uint8_t *ram, pr_cpu_t *cpu, uint16_t entry)
{
    cpu->cs = rd16(ram, cpu->cs, (uint16_t)(cpu->ip + 3u));
    cpu->ip = entry;
}

static int getter(uint8_t *ram, pr_cpu_t *cpu, const pr_run *run)
{
    pr_u3c6_getter_cpu dep;
    uint16_t entry = cpu->ip == 0x005Cu ? 0x0BE7u :
                     cpu->ip == 0x0061u ? 0x0C0Fu : 0x0C37u;
    enter_bound(ram, cpu, entry);
    _Static_assert(sizeof dep == sizeof *cpu, "CPU layout");
    memcpy(&dep, cpu, sizeof dep);
    int status = pr_u3c6_slot_getter_cpu(ram, PR_U3C2_0909_RAM_SIZE, &dep, run->budget);
    memcpy(cpu, &dep, sizeof dep);
    return status ? STATUS(CALLEE) : STATUS(OK);
}

static int builder(uint8_t *ram, pr_cpu_t *cpu, const pr_run *run)
{
    enter_bound(ram, cpu, 0x0909u);
    return pr_u3c2_caller_0909(ram, PR_U3C2_0909_RAM_SIZE, cpu, run->pair_cs,
        run->budget, run->budget, (unsigned)run->budget) ? STATUS(CALLEE) : STATUS(OK);
}

static int field(uint8_t *ram, pr_cpu_t *cpu)
{
    pr_res_23b7_cpu dep;
    _Static_assert(sizeof dep == sizeof *cpu, "CPU layout");
    memcpy(&dep, cpu, sizeof dep);
    int status = pr_res_00ba_zero_test_23b7_cpu(ram, PR_U3C2_0909_RAM_SIZE, &dep);
    memcpy(cpu, &dep, sizeof dep);
    return status;
}

static int move(uint8_t *ram, pr_cpu_t *cpu, const pr_run *run)
{
    pr_system_leaf_cpu dep;
    (void)run;
    _Static_assert(sizeof dep == sizeof *cpu, "CPU layout");
    memcpy(&dep, cpu, sizeof dep);
    int status = pr_system_move_1685(ram, PR_U3C2_0909_RAM_SIZE, &dep);
    memcpy(cpu, &dep, sizeof dep);
    return status ? STATUS(CALLEE) : STATUS(OK);
}

pr_res_2433_status pr_res_00ba_target_filter_2433_cpu(
    uint8_t *b, size_t size, pr_cpu_t *c, uint16_t pair_cs, size_t max_loopbacks)
{
    if (!b || !c || size != PR_U3C2_0909_RAM_SIZE || c->ip != 0x2433u ||
        c->sp < 0x00B0u || c->sp > 0xFFF6u || !max_loopbacks ||
        max_loopbacks > UINT_MAX)
        return STATUS(ARGUMENT);

    const uint16_t caller = c->cs;
    const pr_run run = {pair_cs, max_loopbacks};
    const pr_run *dg = &run;
    size_t loops = 0;
    if (!bound(b, rd16(b,caller,0x2442u), 0x005Cu, 0x0BE7u) ||
        !bound(b, rd16(b,caller,0x244Eu), 0x0061u, 0x0C0Fu) ||
        !bound(b, rd16(b,caller,0x2463u), 0x0066u, 0x0C37u) ||
        !bound(b, rd16(b,caller,0x2471u), 0x003Eu, 0x0909u))
        return STATUS(ARGUMENT);

    for (;;) {
        switch (c->ip) {
        case 0x2433: push(b,c,c->bp);c->ip=0x2434u;break; /* push bp */
        case 0x2434: c->bp=(uint16_t)(c->sp);c->ip=0x2436u;break; /* mov bp, sp */
        case 0x2436: c->sp=(uint16_t)(arith(c,c->sp,0x0006u,0u,16u,1u));c->ip=0x2439u;break; /* sub sp, 6 */
        case 0x2439: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Au)));c->ip=0x243Cu;break; /* push word ptr [bp + 0xa] */
        case 0x243C: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x243Fu;break; /* push word ptr [bp + 8] */
        case 0x243F: push(b,c,c->cs);push(b,c,0x2444u);c->cs=rd16(b,c->cs,0x2442u);c->ip=0x005Cu;{int s=getter(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2444u)return STATUS(TRANSFER);break; /* lcall 0x3e0, 0x5c */
        case 0x2444: push(b,c,c->ax);c->ip=0x2445u;break; /* push ax */
        case 0x2445: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Au)));c->ip=0x2448u;break; /* push word ptr [bp + 0xa] */
        case 0x2448: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x244Bu;break; /* push word ptr [bp + 8] */
        case 0x244B: push(b,c,c->cs);push(b,c,0x2450u);c->cs=rd16(b,c->cs,0x244Eu);c->ip=0x0061u;{int s=getter(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2450u)return STATUS(TRANSFER);break; /* lcall 0x3e0, 0x61 */
        case 0x2450: push(b,c,c->ax);c->ip=0x2451u;break; /* push ax */
        case 0x2451: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x2454u;break; /* mov al, byte ptr [bp + 6] */
        case 0x2454: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x2456u;break; /* xor ah, ah */
        case 0x2456: push(b,c,c->ax);c->ip=0x2457u;break; /* push ax */
        case 0x2457: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0xFFu));c->ip=0x2459u;break; /* mov al, 0xff */
        case 0x2459: push(b,c,c->ax);c->ip=0x245Au;break; /* push ax */
        case 0x245A: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Au)));c->ip=0x245Du;break; /* push word ptr [bp + 0xa] */
        case 0x245D: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x2460u;break; /* push word ptr [bp + 8] */
        case 0x2460: push(b,c,c->cs);push(b,c,0x2465u);c->cs=rd16(b,c->cs,0x2463u);c->ip=0x0066u;{int s=getter(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2465u)return STATUS(TRANSFER);break; /* lcall 0x3e0, 0x66 */
        case 0x2465: push(b,c,c->ax);c->ip=0x2466u;break; /* push ax */
        case 0x2466: push(b,c,rd16(b,c->ds,(uint16_t)(0x6718u)));c->ip=0x246Au;break; /* push word ptr [0x6718] */
        case 0x246A: push(b,c,rd16(b,c->ds,(uint16_t)(0x6716u)));c->ip=0x246Eu;break; /* push word ptr [0x6716] */
        case 0x246E: push(b,c,c->cs);push(b,c,0x2473u);c->cs=rd16(b,c->cs,0x2471u);c->ip=0x003Eu;{int s=builder(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2473u)return STATUS(TRANSFER);break; /* lcall 0x3db, 0x3e */
        case 0x2473: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x671Au))));c->ip=0x2476u;break; /* mov al, byte ptr [0x671a] */
        case 0x2476: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)((uint8_t)c->ax));c->ip=0x2479u;break; /* mov byte ptr [bp - 2], al */
        case 0x2479: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFDu),(uint8_t)(0x00u));c->ip=0x247Du;break; /* mov byte ptr [bp - 3], 0 */
        case 0x247D: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0x00u,0u,8u,1u);c->ip=0x2481u;break; /* cmp byte ptr [bp - 2], 0 */
        case 0x2481: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x2486u;}else c->ip=0x2483u;break; /* ja 0x2486 */
        case 0x2483: c->ip=0x2513u;break; /* jmp 0x2513 */
        case 0x2486: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x2489u;break; /* mov al, byte ptr [bp - 2] */
        case 0x2489: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint8_t)((uint8_t)c->ax));c->ip=0x248Cu;break; /* mov byte ptr [bp - 5], al */
        case 0x248C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x248Eu;break; /* mov al, 1 */
        case 0x248E: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu)),0u,8u,1u);c->ip=0x2491u;break; /* cmp al, byte ptr [bp - 5] */
        case 0x2491: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x2507u;}else c->ip=0x2493u;break; /* ja 0x2507 */
        case 0x2493: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)((uint8_t)c->ax));c->ip=0x2496u;break; /* mov byte ptr [bp - 4], al */
        case 0x2496: c->ip=0x249Bu;break; /* jmp 0x249b */
        case 0x2498: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),8u,0u)));c->ip=0x249Bu;break; /* inc byte ptr [bp - 4] */
        case 0x249B: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Au)));c->ip=0x249Eu;break; /* push word ptr [bp + 0xa] */
        case 0x249E: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x0008u)));c->ip=0x24A1u;break; /* push word ptr [bp + 8] */
        case 0x24A1: push(b,c,c->cs);c->ip=0x24A2u;break; /* push cs */
        case 0x24A2: push(b,c,0x24A5u); c->ip=0x23B7u; if(field(b,c)) return STATUS(CALLEE); if(c->cs!=caller || c->ip!=0x24A5u) return STATUS(TRANSFER);break; /* call 0x23b7 */
        case 0x24A5: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x24A7u;break; /* mov dl, al */
        case 0x24A7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu))));c->ip=0x24AAu;break; /* mov al, byte ptr [bp - 4] */
        case 0x24AA: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x24ACu;break; /* xor ah, ah */
        case 0x24AC: c->di=(uint16_t)(c->ax);c->ip=0x24AEu;break; /* mov di, ax */
        case 0x24AE: c->si=(uint16_t)(c->di);c->ip=0x24B0u;break; /* mov si, di */
        case 0x24B0: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x24B2u;break; /* shl di, 1 */
        case 0x24B2: c->di=(uint16_t)(arith(c,c->di,c->si,0u,16u,0u));c->ip=0x24B4u;break; /* add di, si */
        case 0x24B4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x6718u))));c->ip=0x24B8u;break; /* mov al, byte ptr [di + 0x6718] */
        case 0x24B8: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x24BAu;break; /* xor ah, ah */
        case 0x24BA: c->di=(uint16_t)(c->ax);c->ip=0x24BCu;break; /* mov di, ax */
        case 0x24BC: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x24BEu;break; /* shl di, 1 */
        case 0x24BE: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x24C0u;break; /* shl di, 1 */
        case 0x24C0: {uint16_t o=(uint16_t)(c->di+0x65B9u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x24C4u;break; /* les di, ptr [di + 0x65b9] */
        case 0x24C4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x010Eu))));c->ip=0x24C9u;break; /* mov al, byte ptr es:[di + 0x10e] */
        case 0x24C9: (void)arith(c,(uint8_t)c->ax,(uint8_t)c->dx,0u,8u,1u);c->ip=0x24CBu;break; /* cmp al, dl */
        case 0x24CB: if(!(c->flags&0x40u)){c->ip=0x24FFu;}else c->ip=0x24CDu;break; /* jne 0x24ff */
        case 0x24CD: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFDu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu)),8u,0u)));c->ip=0x24D0u;break; /* inc byte ptr [bp - 3] */
        case 0x24D0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu))));c->ip=0x24D3u;break; /* mov al, byte ptr [bp - 4] */
        case 0x24D3: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x24D5u;break; /* xor ah, ah */
        case 0x24D5: c->di=(uint16_t)(c->ax);c->ip=0x24D7u;break; /* mov di, ax */
        case 0x24D7: c->si=(uint16_t)(c->di);c->ip=0x24D9u;break; /* mov si, di */
        case 0x24D9: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x24DBu;break; /* shl di, 1 */
        case 0x24DB: c->di=(uint16_t)(arith(c,c->di,c->si,0u,16u,0u));c->ip=0x24DDu;break; /* add di, si */
        case 0x24DD: c->di=(uint16_t)(arith(c,c->di,0x6718u,0u,16u,0u));c->ip=0x24E1u;break; /* add di, 0x6718 */
        case 0x24E1: push(b,c,c->ds);c->ip=0x24E2u;break; /* push ds */
        case 0x24E2: push(b,c,c->di);c->ip=0x24E3u;break; /* push di */
        case 0x24E3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu))));c->ip=0x24E6u;break; /* mov al, byte ptr [bp - 3] */
        case 0x24E6: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x24E8u;break; /* xor ah, ah */
        case 0x24E8: c->di=(uint16_t)(c->ax);c->ip=0x24EAu;break; /* mov di, ax */
        case 0x24EA: c->si=(uint16_t)(c->di);c->ip=0x24ECu;break; /* mov si, di */
        case 0x24EC: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x24EEu;break; /* shl di, 1 */
        case 0x24EE: c->di=(uint16_t)(arith(c,c->di,c->si,0u,16u,0u));c->ip=0x24F0u;break; /* add di, si */
        case 0x24F0: c->di=(uint16_t)(arith(c,c->di,0x6718u,0u,16u,0u));c->ip=0x24F4u;break; /* add di, 0x6718 */
        case 0x24F4: push(b,c,c->ds);c->ip=0x24F5u;break; /* push ds */
        case 0x24F5: push(b,c,c->di);c->ip=0x24F6u;break; /* push di */
        case 0x24F6: c->ax=(uint16_t)(0x0003u);c->ip=0x24F9u;break; /* mov ax, 3 */
        case 0x24F9: push(b,c,c->ax);c->ip=0x24FAu;break; /* push ax */
        case 0x24FA: push(b,c,c->cs);push(b,c,0x24FFu);c->cs=rd16(b,c->cs,0x24FDu);c->ip=0x1685u;{int s=move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x24FFu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x24FF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu))));c->ip=0x2502u;break; /* mov al, byte ptr [bp - 4] */
        case 0x2502: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu)),0u,8u,1u);c->ip=0x2505u;break; /* cmp al, byte ptr [bp - 5] */
        case 0x2505: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x2505u;return STATUS(LIMIT);}++loops;c->ip=0x2498u;}else c->ip=0x2507u;break; /* jne 0x2498 */
        case 0x2507: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu))));c->ip=0x250Au;break; /* mov al, byte ptr [bp - 3] */
        case 0x250A: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)((uint8_t)c->ax));c->ip=0x250Du;break; /* mov byte ptr [bp - 2], al */
        case 0x250D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu))));c->ip=0x2510u;break; /* mov al, byte ptr [bp - 3] */
        case 0x2510: wr8(b,c->ds,(uint16_t)(0x671Au),(uint8_t)((uint8_t)c->ax));c->ip=0x2513u;break; /* mov byte ptr [0x671a], al */
        case 0x2513: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x2516u;break; /* mov al, byte ptr [bp - 2] */
        case 0x2516: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x2519u;break; /* mov byte ptr [bp - 1], al */
        case 0x2519: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x251Cu;break; /* mov al, byte ptr [bp - 2] */
        case 0x251C: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint8_t)((uint8_t)c->ax));c->ip=0x251Fu;break; /* mov byte ptr [bp - 5], al */
        case 0x251F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x2521u;break; /* mov al, 1 */
        case 0x2521: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu)),0u,8u,1u);c->ip=0x2524u;break; /* cmp al, byte ptr [bp - 5] */
        case 0x2524: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x2552u;}else c->ip=0x2526u;break; /* ja 0x2552 */
        case 0x2526: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)((uint8_t)c->ax));c->ip=0x2529u;break; /* mov byte ptr [bp - 4], al */
        case 0x2529: c->ip=0x252Eu;break; /* jmp 0x252e */
        case 0x252B: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),8u,0u)));c->ip=0x252Eu;break; /* inc byte ptr [bp - 4] */
        case 0x252E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu))));c->ip=0x2531u;break; /* mov al, byte ptr [bp - 4] */
        case 0x2531: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x2533u;break; /* xor ah, ah */
        case 0x2533: c->di=(uint16_t)(c->ax);c->ip=0x2535u;break; /* mov di, ax */
        case 0x2535: c->si=(uint16_t)(c->di);c->ip=0x2537u;break; /* mov si, di */
        case 0x2537: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x2539u;break; /* shl di, 1 */
        case 0x2539: c->di=(uint16_t)(arith(c,c->di,c->si,0u,16u,0u));c->ip=0x253Bu;break; /* add di, si */
        case 0x253B: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x6718u))));c->ip=0x253Fu;break; /* mov dl, byte ptr [di + 0x6718] */
        case 0x253F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu))));c->ip=0x2542u;break; /* mov al, byte ptr [bp - 4] */
        case 0x2542: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x2544u;break; /* xor ah, ah */
        case 0x2544: c->di=(uint16_t)(c->ax);c->ip=0x2546u;break; /* mov di, ax */
        case 0x2546: wr8(b,c->ds,(uint16_t)(c->di+0x6DE4u),(uint8_t)((uint8_t)c->dx));c->ip=0x254Au;break; /* mov byte ptr [di + 0x6de4], dl */
        case 0x254A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu))));c->ip=0x254Du;break; /* mov al, byte ptr [bp - 4] */
        case 0x254D: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu)),0u,8u,1u);c->ip=0x2550u;break; /* cmp al, byte ptr [bp - 5] */
        case 0x2550: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x2550u;return STATUS(LIMIT);}++loops;c->ip=0x252Bu;}else c->ip=0x2552u;break; /* jne 0x252b */
        case 0x2552: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x2555u;break; /* mov al, byte ptr [bp - 1] */
        case 0x2555: c->sp=(uint16_t)(c->bp);c->ip=0x2557u;break; /* mov sp, bp */
        case 0x2557: c->bp=(uint16_t)(pop(b,c));c->ip=0x2558u;break; /* pop bp */
        case 0x2558: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+6u);return STATUS(OK);break; /* retf 6 */
        default: return STATUS(TRANSFER);
        }
    }
}
