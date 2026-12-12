/* Generated U1C [16C9,178F), one case per instruction. See docs/re/OVL_001C_16C9_CPU.md. */
#include "poolrad/recovered/overlay_u1c_surprise_16c9_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_16C9_##s
typedef pr_u1c_16c9_status pr_status_t;
typedef pr_u1c_16c9_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_16c9_env *env;
    pr_u1c_16c9_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u9e_entry8_compose_cpu), "CPU14 layout");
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
/* MUL r/m16 (pinned MULW): DX:AX := AX * src; CF = OF = (DX != 0); SF/AF kept; ZF from AX; PF from all of DX:AX. */


static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

/* Every shim is entered with the far frame pushed and CS:IP at the stub. A non-success status keeps the CPU as the callee
 * left it and records the continuation (the return address on the stack at entry). */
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
static int call_loader_0000(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0000_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0000u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_load_operands_0000(b, RAM_SIZE, &in, r->env->system_cs, r->env->max_operands, r->env->max_string_iterations);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_0000_OK) return 0;
    return stop(r, s, s == PR_U25_0000_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
static int call_slot_0136(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_slot_value_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0136u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_slot_value_0136(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_SLOT_VALUE_OK) return 0;
    return stop(r, s, s == PR_U25_SLOT_VALUE_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
}
static int call_store_0c77(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    int s; enter(b, c, r);
    if (!stub(b, c, 0x0C77u)) return stop(r, -1, STATUS(CALLEE));
    s = (int)pr_u25_store_word_0c77_cpu(b, RAM_SIZE, c, &r->env->store, &r->d->store);
    if (s == PR_U25_0C77_OK) return 0;
    if (s == PR_U25_0C77_TRANSFER) return stop(r, s, STATUS(TRANSFER));
    return stop(r, s, s == PR_U25_0C77_EXIT ? STATUS(EXIT) : s == PR_U25_0C77_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}
static int call_dice_0de3(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u9e_entry8_compose_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0DE3u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    /* Both sites pass count 1. A byte count can never require more than 255 rolls. */
    s = (int)pr_u9e_entry8_fullstate_compose_0de3(b, RAM_SIZE, &in, 255u);
    memcpy(c, &in, sizeof in);
    if (s == PR_U9E_ENTRY8_COMPOSE_RETURNED) return 0;
    if (s == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER || s == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return stop(r, s, STATUS(TRANSFER));
    return stop(r, s, STATUS(CALLEE));
}

pr_u1c_16c9_status pr_u1c_surprise_16c9_cpu(uint8_t *b, size_t ram_size, pr_u1c_16c9_cpu *c,
                                             const pr_u1c_16c9_env *env, pr_u1c_16c9_diagnostic *d)
{
    pr_u1c_16c9_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    /* The counter runs from one through four, with three backward jumps. */
    size_t loops = 0, max_loopbacks = 3;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x16C9u ||
        c->sp < PR_U1C_16C9_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x16C9: push(b,c,c->bp);c->ip=0x16CAu;break; /* push bp */
        case 0x16CA: c->bp=(uint16_t)(c->sp);c->ip=0x16CCu;break; /* mov bp, sp */
        case 0x16CC: c->sp=(uint16_t)(arith(c,c->sp,0x000Au,0u,16u,1u));c->ip=0x16CFu;break; /* sub sp, 0xa */
        case 0x16CF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x04u));c->ip=0x16D1u;break; /* mov al, 4 */
        case 0x16D1: push(b,c,c->ax);c->ip=0x16D2u;break; /* push ax */
        case 0x16D2: push(b,c,c->cs);push(b,c,0x16D7u);c->cs=rd16(b,c->cs,0x16D5u);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x16D7u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x16D7: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)(0x00u));c->ip=0x16DBu;break; /* mov byte ptr [bp - 4], 0 */
        case 0x16DB: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFDu),(uint8_t)(0x01u));c->ip=0x16DFu;break; /* mov byte ptr [bp - 3], 1 */
        case 0x16DF: c->ip=0x16E4u;break; /* jmp 0x16e4 */
        case 0x16E1: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFDu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu)),8u,0u)));c->ip=0x16E4u;break; /* inc byte ptr [bp - 3] */
        case 0x16E4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu))));c->ip=0x16E7u;break; /* mov al, byte ptr [bp - 3] */
        case 0x16E7: push(b,c,c->ax);c->ip=0x16E8u;break; /* push ax */
        case 0x16E8: push(b,c,c->cs);push(b,c,0x16EDu);c->cs=rd16(b,c->cs,0x16EBu);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x16EDu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x16ED: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x16EFu;break; /* mov dl, al */
        case 0x16EF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu))));c->ip=0x16F2u;break; /* mov al, byte ptr [bp - 3] */
        case 0x16F2: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x16F4u;break; /* xor ah, ah */
        case 0x16F4: c->di=(uint16_t)(c->ax);c->ip=0x16F6u;break; /* mov di, ax */
        case 0x16F6: wr8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFF7u),(uint8_t)((uint8_t)c->dx));c->ip=0x16F9u;break; /* mov byte ptr [bp + di - 9], dl */
        case 0x16F9: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu)),0x04u,0u,8u,1u);c->ip=0x16FDu;break; /* cmp byte ptr [bp - 3], 4 */
        case 0x16FD: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x16FDu;return STATUS(LIMIT);}++loops;c->ip=0x16E1u;}else c->ip=0x16FFu;break; /* jne 0x16e1 */
        case 0x16FF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF8u))));c->ip=0x1702u;break; /* mov al, byte ptr [bp - 8] */
        case 0x1702: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1704u;break; /* xor ah, ah */
        case 0x1704: c->dx=(uint16_t)(c->ax);c->ip=0x1706u;break; /* mov dx, ax */
        case 0x1706: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu))));c->ip=0x1709u;break; /* mov al, byte ptr [bp - 5] */
        case 0x1709: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x170Bu;break; /* xor ah, ah */
        case 0x170B: c->ax=(uint16_t)(incdec(c,c->ax,16u,0u));c->ip=0x170Cu;break; /* inc ax */
        case 0x170C: c->ax=(uint16_t)(incdec(c,c->ax,16u,0u));c->ip=0x170Du;break; /* inc ax */
        case 0x170D: c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,1u));c->ip=0x170Fu;break; /* sub ax, dx */
        case 0x170F: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint8_t)((uint8_t)c->ax));c->ip=0x1712u;break; /* mov byte ptr [bp - 9], al */
        case 0x1712: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFAu))));c->ip=0x1715u;break; /* mov al, byte ptr [bp - 6] */
        case 0x1715: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1717u;break; /* xor ah, ah */
        case 0x1717: c->dx=(uint16_t)(c->ax);c->ip=0x1719u;break; /* mov dx, ax */
        case 0x1719: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u))));c->ip=0x171Cu;break; /* mov al, byte ptr [bp - 7] */
        case 0x171C: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x171Eu;break; /* xor ah, ah */
        case 0x171E: c->ax=(uint16_t)(incdec(c,c->ax,16u,0u));c->ip=0x171Fu;break; /* inc ax */
        case 0x171F: c->ax=(uint16_t)(incdec(c,c->ax,16u,0u));c->ip=0x1720u;break; /* inc ax */
        case 0x1720: c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,1u));c->ip=0x1722u;break; /* sub ax, dx */
        case 0x1722: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint8_t)((uint8_t)c->ax));c->ip=0x1725u;break; /* mov byte ptr [bp - 0xa], al */
        case 0x1725: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x1727u;break; /* mov al, 1 */
        case 0x1727: push(b,c,c->ax);c->ip=0x1728u;break; /* push ax */
        case 0x1728: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x06u));c->ip=0x172Au;break; /* mov al, 6 */
        case 0x172A: push(b,c,c->ax);c->ip=0x172Bu;break; /* push ax */
        case 0x172B: push(b,c,c->cs);push(b,c,0x1730u);c->cs=rd16(b,c->cs,0x172Eu);c->ip=0x0048u;{int s=call_dice_0de3(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1730u)return STATUS(TRANSFER);break; /* lcall 0xb0, 0x48 */
        case 0x1730: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x1733u;break; /* mov byte ptr [bp - 1], al */
        case 0x1733: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x1735u;break; /* mov al, 1 */
        case 0x1735: push(b,c,c->ax);c->ip=0x1736u;break; /* push ax */
        case 0x1736: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x06u));c->ip=0x1738u;break; /* mov al, 6 */
        case 0x1738: push(b,c,c->ax);c->ip=0x1739u;break; /* push ax */
        case 0x1739: push(b,c,c->cs);push(b,c,0x173Eu);c->cs=rd16(b,c->cs,0x173Cu);c->ip=0x0048u;{int s=call_dice_0de3(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x173Eu)return STATUS(TRANSFER);break; /* lcall 0xb0, 0x48 */
        case 0x173E: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)((uint8_t)c->ax));c->ip=0x1741u;break; /* mov byte ptr [bp - 2], al */
        case 0x1741: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF7u))));c->ip=0x1744u;break; /* mov al, byte ptr [bp - 9] */
        case 0x1744: c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));c->ip=0x1745u;break; /* cwde  */
        case 0x1745: c->dx=(uint16_t)(c->ax);c->ip=0x1747u;break; /* mov dx, ax */
        case 0x1747: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x174Au;break; /* mov al, byte ptr [bp - 1] */
        case 0x174A: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x174Cu;break; /* xor ah, ah */
        case 0x174C: (void)arith(c,c->ax,c->dx,0u,16u,1u);c->ip=0x174Eu;break; /* cmp ax, dx */
        case 0x174E: if((!(c->flags&0x40u)&&((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x1769u;}else c->ip=0x1750u;break; /* jg 0x1769 */
        case 0x1750: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF6u))));c->ip=0x1753u;break; /* mov al, byte ptr [bp - 0xa] */
        case 0x1753: c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));c->ip=0x1754u;break; /* cwde  */
        case 0x1754: c->dx=(uint16_t)(c->ax);c->ip=0x1756u;break; /* mov dx, ax */
        case 0x1756: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x1759u;break; /* mov al, byte ptr [bp - 2] */
        case 0x1759: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x175Bu;break; /* xor ah, ah */
        case 0x175B: (void)arith(c,c->ax,c->dx,0u,16u,1u);c->ip=0x175Du;break; /* cmp ax, dx */
        case 0x175D: if((!(c->flags&0x40u)&&((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x1765u;}else c->ip=0x175Fu;break; /* jg 0x1765 */
        case 0x175F: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)(0x03u));c->ip=0x1763u;break; /* mov byte ptr [bp - 4], 3 */
        case 0x1763: c->ip=0x1769u;break; /* jmp 0x1769 */
        case 0x1765: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)(0x01u));c->ip=0x1769u;break; /* mov byte ptr [bp - 4], 1 */
        case 0x1769: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF6u))));c->ip=0x176Cu;break; /* mov al, byte ptr [bp - 0xa] */
        case 0x176C: c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));c->ip=0x176Du;break; /* cwde  */
        case 0x176D: c->dx=(uint16_t)(c->ax);c->ip=0x176Fu;break; /* mov dx, ax */
        case 0x176F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x1772u;break; /* mov al, byte ptr [bp - 2] */
        case 0x1772: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1774u;break; /* xor ah, ah */
        case 0x1774: (void)arith(c,c->ax,c->dx,0u,16u,1u);c->ip=0x1776u;break; /* cmp ax, dx */
        case 0x1776: if((!(c->flags&0x40u)&&((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x177Cu;}else c->ip=0x1778u;break; /* jg 0x177c */
        case 0x1778: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)(0x02u));c->ip=0x177Cu;break; /* mov byte ptr [bp - 4], 2 */
        case 0x177C: c->ax=(uint16_t)(0x6DCBu);c->ip=0x177Fu;break; /* mov ax, 0x6dcb */
        case 0x177F: push(b,c,c->ax);c->ip=0x1780u;break; /* push ax */
        case 0x1780: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu))));c->ip=0x1783u;break; /* mov al, byte ptr [bp - 4] */
        case 0x1783: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1785u;break; /* xor ah, ah */
        case 0x1785: push(b,c,c->ax);c->ip=0x1786u;break; /* push ax */
        case 0x1786: push(b,c,c->cs);push(b,c,0x178Bu);c->cs=rd16(b,c->cs,0x1789u);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x178Bu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x178B: c->sp=(uint16_t)(c->bp);c->ip=0x178Du;break; /* mov sp, bp */
        case 0x178D: c->bp=(uint16_t)(pop(b,c));c->ip=0x178Eu;break; /* pop bp */
        case 0x178E: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
