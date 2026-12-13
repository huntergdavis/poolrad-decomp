/* Generated U31 [02EB,03E4), one case per instruction. See docs/re/OVL_0031_02EB_CPU.md. */
#include "poolrad/recovered/overlay_u31_candidate_any_02eb_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U31_02EB_##s
typedef pr_u31_02eb_status pr_status_t;
typedef pr_u31_02eb_cpu pr_cpu_t;
typedef struct {
    const pr_u31_02eb_env *env;
    pr_u31_02eb_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u5e_1bf8_cpu) && sizeof(pr_cpu_t) == sizeof(pr_u86_0729_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u3c2_0909_cpu), "CPU14 layout");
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

/* Every far shim is entered with the far frame pushed and CS:IP at the call target. */
static void enter(const uint8_t *b, const pr_cpu_t *c, pr_run *r)
{
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
}
static int stop(pr_run *r, int status, int result) { r->d->status = status; return result; }
/* The loaded overlay stub at CS:IP must be EA <entry> <segment>; follow it (the far JMP pushes nothing). */
static int stub(const uint8_t *b, pr_cpu_t *c, uint16_t entry)
{
    uint16_t s = c->cs, at = c->ip;
    if (!plain_segment(s) || rd8(b, s, at) != 0xEAu || rd16(b, s, (uint16_t)(at + 1u)) != entry) return 0;
    c->cs = rd16(b, s, (uint16_t)(at + 3u)); c->ip = entry; return 1;
}
static int call_neighbor_1bf8(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u5e_1bf8_cpu in; pr_u5e_1bf8_layout layout; int s; enter(b, c, r);
    if (!stub(b, c, 0x1BF8u)) return stop(r, -1, STATUS(CALLEE));
    layout.slots_cs = r->env->pair_cs; layout.system_cs = r->env->system_cs;
    memcpy(&in, c, sizeof in);
    s = (int)pr_u5e_neighbor_1bf8(b, RAM_SIZE, &in, &layout, r->env->max_iterations_1bf8);
    memcpy(c, &in, sizeof in);
    if (s == PR_U5E_1BF8_OK) return 0;
    return stop(r, s, s == PR_U5E_1BF8_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
static int call_entry3_0729(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u86_0729_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0729u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u86_entry3_0729(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    if (s == PR_U86_0729_OK) return 0;
    return stop(r, s, s == PR_U86_0729_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
/* RES_00BA:2433 is a direct far call into the loaded resident segment. */
static int call_target_filter_2433(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u3c2_0909_cpu in; int s; enter(b, c, r);
    memcpy(&in, c, sizeof in);
    s = (int)pr_res_00ba_target_filter_2433_cpu(b, RAM_SIZE, &in, r->env->pair_cs, r->env->budget_2433);
    memcpy(c, &in, sizeof in);
    if (s == PR_RES_2433_OK) return 0;
    return stop(r, s, s == PR_RES_2433_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
/* The near CALL +0255 (PUSH BP / PUSH CS already executed, return IP pushed) runs the merged composed entry. */
static int call_candidate_0255(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u31_0255_callee callee = PR_U31_0255_NO_CALLEE; int s, cs = 0; enter(b, c, r);
    s = (int)pr_u31_candidate_check_0255_cpu(b, RAM_SIZE, c, r->env->pair_cs, r->env->max_caller_iterations_0255,
                                             r->env->max_line_iterations_0255, r->env->max_sort_loopbacks_0255, &callee, &cs);
    if (s == PR_U31_0255_OK) return 0;
    return stop(r, s, s == PR_U31_0255_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}

pr_u31_02eb_status pr_u31_candidate_any_02eb_cpu(uint8_t *b, size_t ram_size, pr_u31_02eb_cpu *c,
                                                 const pr_u31_02eb_env *env, pr_u31_02eb_diagnostic *d)
{
    pr_u31_02eb_diagnostic fallback;
    pr_run run, *r = &run;
    uint16_t caller;
    size_t loops = 0, max_loopbacks;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x02EBu ||
        c->sp < 0x00C4u || c->sp > 0xFFF4u ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    max_loopbacks = env->max_loopbacks;
    for (;;) {
        switch (c->ip) {
        case 0x02EB: push(b,c,c->bp);c->ip=0x02ECu;break; /* push bp */
        case 0x02EC: c->bp=(uint16_t)(c->sp);c->ip=0x02EEu;break; /* mov bp, sp */
        case 0x02EE: c->sp=(uint16_t)(arith(c,c->sp,0x0008u,0u,16u,1u));c->ip=0x02F1u;break; /* sub sp, 8 */
        case 0x02F1: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x00u));c->ip=0x02F5u;break; /* mov byte ptr [bp - 1], 0 */
        case 0x02F5: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x02F8u;break; /* mov al, byte ptr [bp + 8] */
        case 0x02F8: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x02FAu;break; /* xor ah, ah */
        case 0x02FA: c->di=(uint16_t)(c->ax);c->ip=0x02FCu;break; /* mov di, ax */
        case 0x02FC: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x04u));c->ip=0x02FEu;break; /* mov cl, 4 */
        case 0x02FE: c->di=(uint16_t)(shift(c,c->di,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x0300u;break; /* shl di, cl */
        case 0x0300: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x3207u))));c->ip=0x0304u;break; /* mov al, byte ptr [di + 0x3207] */
        case 0x0304: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0x0006u)),0u,8u,1u);c->ip=0x0307u;break; /* cmp al, byte ptr [bp + 6] */
        case 0x0307: if(!(c->flags&1u)){c->ip=0x030Cu;}else c->ip=0x0309u;break; /* jae 0x30c */
        case 0x0309: c->ip=0x03DBu;break; /* jmp 0x3db */
        case 0x030C: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0x0008u)),0x03u,0u,8u,1u);c->ip=0x0310u;break; /* cmp byte ptr [bp + 8], 3 */
        case 0x0310: if((c->flags&0x40u)){c->ip=0x0324u;}else c->ip=0x0312u;break; /* je 0x324 */
        case 0x0312: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x0315u;break; /* mov al, byte ptr [bp + 8] */
        case 0x0315: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0317u;break; /* xor ah, ah */
        case 0x0317: c->di=(uint16_t)(c->ax);c->ip=0x0319u;break; /* mov di, ax */
        case 0x0319: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x04u));c->ip=0x031Bu;break; /* mov cl, 4 */
        case 0x031B: c->di=(uint16_t)(shift(c,c->di,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x031Du;break; /* shl di, cl */
        case 0x031D: (void)arith(c,rd8(b,c->ds,(uint16_t)(c->di+0x3208u)),0x00u,0u,8u,1u);c->ip=0x0322u;break; /* cmp byte ptr [di + 0x3208], 0 */
        case 0x0322: if((c->flags&0x40u)){c->ip=0x033Eu;}else c->ip=0x0324u;break; /* je 0x33e */
        case 0x0324: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0x0008u)),0x03u,0u,8u,1u);c->ip=0x0328u;break; /* cmp byte ptr [bp + 8], 3 */
        case 0x0328: if(!(c->flags&0x40u)){c->ip=0x0345u;}else c->ip=0x032Au;break; /* jne 0x345 */
        case 0x032A: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Cu)));c->ip=0x032Du;break; /* push word ptr [bp + 0xc] */
        case 0x032D: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Au)));c->ip=0x0330u;break; /* push word ptr [bp + 0xa] */
        case 0x0330: c->di=(uint16_t)(c->bp+0xFFFBu);c->ip=0x0333u;break; /* lea di, [bp - 5] */
        case 0x0333: push(b,c,c->ss);c->ip=0x0334u;break; /* push ss */
        case 0x0334: push(b,c,c->di);c->ip=0x0335u;break; /* push di */
        case 0x0335: push(b,c,c->cs);push(b,c,0x033Au);c->cs=rd16(b,c->cs,0x0338u);c->ip=0x0061u;{int s=call_neighbor_1bf8(b,c,r);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x033Au)return STATUS(TRANSFER);break; /* lcall 0x68, 0x61 */
        case 0x033A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->ax),8u)));c->ip=0x033Cu;break; /* or al, al */
        case 0x033C: if((c->flags&0x40u)){c->ip=0x0345u;}else c->ip=0x033Eu;break; /* je 0x345 */
        case 0x033E: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x01u));c->ip=0x0342u;break; /* mov byte ptr [bp - 1], 1 */
        case 0x0342: c->ip=0x03DBu;break; /* jmp 0x3db */
        case 0x0345: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Cu)));c->ip=0x0348u;break; /* push word ptr [bp + 0xc] */
        case 0x0348: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Au)));c->ip=0x034Bu;break; /* push word ptr [bp + 0xa] */
        case 0x034B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x034Eu;break; /* mov al, byte ptr [bp + 8] */
        case 0x034E: push(b,c,c->ax);c->ip=0x034Fu;break; /* push ax */
        case 0x034F: push(b,c,c->cs);push(b,c,0x0354u);c->cs=rd16(b,c->cs,0x0352u);c->ip=0x002Fu;{int s=call_entry3_0729(b,c,r);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0354u)return STATUS(TRANSFER);break; /* lcall 0x96, 0x2f */
        case 0x0354: push(b,c,c->ax);c->ip=0x0355u;break; /* push ax */
        case 0x0355: push(b,c,c->cs);push(b,c,0x035Au);c->cs=rd16(b,c->cs,0x0358u);c->ip=0x2433u;{int s=call_target_filter_2433(b,c,r);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x035Au)return STATUS(TRANSFER);break; /* lcall 0xba, 0x2433 */
        case 0x035A: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint8_t)((uint8_t)c->ax));c->ip=0x035Du;break; /* mov byte ptr [bp - 6], al */
        case 0x035D: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFAu)),0x00u,0u,8u,1u);c->ip=0x0361u;break; /* cmp byte ptr [bp - 6], 0 */
        case 0x0361: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x03DBu;}else c->ip=0x0363u;break; /* jbe 0x3db */
        case 0x0363: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x0366u;break; /* mov al, byte ptr [bp + 8] */
        case 0x0366: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0368u;break; /* xor ah, ah */
        case 0x0368: c->di=(uint16_t)(c->ax);c->ip=0x036Au;break; /* mov di, ax */
        case 0x036A: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x04u));c->ip=0x036Cu;break; /* mov cl, 4 */
        case 0x036C: c->di=(uint16_t)(shift(c,c->di,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x036Eu;break; /* shl di, cl */
        case 0x036E: (void)arith(c,rd8(b,c->ds,(uint16_t)(c->di+0x3209u)),0x00u,0u,8u,1u);c->ip=0x0373u;break; /* cmp byte ptr [di + 0x3209], 0 */
        case 0x0373: if(!(c->flags&0x40u)){c->ip=0x037Bu;}else c->ip=0x0375u;break; /* jne 0x37b */
        case 0x0375: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x01u));c->ip=0x0379u;break; /* mov byte ptr [bp - 1], 1 */
        case 0x0379: c->ip=0x03DBu;break; /* jmp 0x3db */
        case 0x037B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFAu))));c->ip=0x037Eu;break; /* mov al, byte ptr [bp - 6] */
        case 0x037E: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint8_t)((uint8_t)c->ax));c->ip=0x0381u;break; /* mov byte ptr [bp - 8], al */
        case 0x0381: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x0383u;break; /* mov al, 1 */
        case 0x0383: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF8u)),0u,8u,1u);c->ip=0x0386u;break; /* cmp al, byte ptr [bp - 8] */
        case 0x0386: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x03D7u;}else c->ip=0x0388u;break; /* ja 0x3d7 */
        case 0x0388: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint8_t)((uint8_t)c->ax));c->ip=0x038Bu;break; /* mov byte ptr [bp - 7], al */
        case 0x038B: c->ip=0x0390u;break; /* jmp 0x390 */
        case 0x038D: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u)),8u,0u)));c->ip=0x0390u;break; /* inc byte ptr [bp - 7] */
        case 0x0390: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u))));c->ip=0x0393u;break; /* mov al, byte ptr [bp - 7] */
        case 0x0393: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0395u;break; /* xor ah, ah */
        case 0x0395: c->di=(uint16_t)(c->ax);c->ip=0x0397u;break; /* mov di, ax */
        case 0x0397: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x6DE4u))));c->ip=0x039Bu;break; /* mov al, byte ptr [di + 0x6de4] */
        case 0x039B: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x039Du;break; /* xor ah, ah */
        case 0x039D: c->di=(uint16_t)(c->ax);c->ip=0x039Fu;break; /* mov di, ax */
        case 0x039F: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x03A1u;break; /* shl di, 1 */
        case 0x03A1: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x03A3u;break; /* shl di, 1 */
        case 0x03A3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x5F27u))));c->ip=0x03A7u;break; /* mov al, byte ptr [di + 0x5f27] */
        case 0x03A7: push(b,c,c->ax);c->ip=0x03A8u;break; /* push ax */
        case 0x03A8: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u))));c->ip=0x03ABu;break; /* mov al, byte ptr [bp - 7] */
        case 0x03AB: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x03ADu;break; /* xor ah, ah */
        case 0x03AD: c->di=(uint16_t)(c->ax);c->ip=0x03AFu;break; /* mov di, ax */
        case 0x03AF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x6DE4u))));c->ip=0x03B3u;break; /* mov al, byte ptr [di + 0x6de4] */
        case 0x03B3: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x03B5u;break; /* xor ah, ah */
        case 0x03B5: c->di=(uint16_t)(c->ax);c->ip=0x03B7u;break; /* mov di, ax */
        case 0x03B7: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x03B9u;break; /* shl di, 1 */
        case 0x03B9: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x03BBu;break; /* shl di, 1 */
        case 0x03BB: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x5F28u))));c->ip=0x03BFu;break; /* mov al, byte ptr [di + 0x5f28] */
        case 0x03BF: push(b,c,c->ax);c->ip=0x03C0u;break; /* push ax */
        case 0x03C0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x03C3u;break; /* mov al, byte ptr [bp + 8] */
        case 0x03C3: push(b,c,c->ax);c->ip=0x03C4u;break; /* push ax */
        case 0x03C4: push(b,c,c->bp);c->ip=0x03C5u;break; /* push bp */
        case 0x03C5: push(b,c,c->cs);c->ip=0x03C6u;break; /* push cs */
        case 0x03C6: push(b,c,0x03C9u);c->ip=0x0255u;{int s=call_candidate_0255(b,c,r);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x03C9u)return STATUS(TRANSFER);break; /* call 0x255 */
        case 0x03C9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->ax),8u)));c->ip=0x03CBu;break; /* or al, al */
        case 0x03CB: if((c->flags&0x40u)){c->ip=0x03CFu;}else c->ip=0x03CDu;break; /* je 0x3cf */
        case 0x03CD: c->ip=0x03DBu;break; /* jmp 0x3db */
        case 0x03CF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u))));c->ip=0x03D2u;break; /* mov al, byte ptr [bp - 7] */
        case 0x03D2: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF8u)),0u,8u,1u);c->ip=0x03D5u;break; /* cmp al, byte ptr [bp - 8] */
        case 0x03D5: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x03D5u;r->d->site_cs=0u;r->d->site=0u;return STATUS(LIMIT);}++loops;c->ip=0x038Du;}else c->ip=0x03D7u;break; /* jne 0x38d */
        case 0x03D7: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(0x01u));c->ip=0x03DBu;break; /* mov byte ptr [bp - 1], 1 */
        case 0x03DB: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x03DEu;break; /* mov al, byte ptr [bp - 1] */
        case 0x03DE: c->sp=(uint16_t)(c->bp);c->ip=0x03E0u;break; /* mov sp, bp */
        case 0x03E0: c->bp=(uint16_t)(pop(b,c));c->ip=0x03E1u;break; /* pop bp */
        case 0x03E1: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+8u);r->d->site_cs=0u;r->d->site=0u;return STATUS(OK);break; /* retf 8 */
        default: return STATUS(TRANSFER);
        }
    }
}
