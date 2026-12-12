/* Generated U1C [1629,16C9), one case per instruction. See docs/re/OVL_001C_1629_CPU.md. */
#include "poolrad/recovered/overlay_u1c_party_surprise_1629_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_1629_##s
typedef pr_u1c_1629_status pr_status_t;
typedef pr_u1c_1629_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_1629_env *env;
    pr_u1c_1629_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu), "CPU14 layout");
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
static int call_word_06af(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0000_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x06AFu)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_word_06af(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    if (s == PR_U25_0000_OK) return 0;
    return stop(r, s, s == PR_U25_0000_TRANSFER ? STATUS(TRANSFER) : STATUS(CALLEE));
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

pr_u1c_1629_status pr_u1c_party_surprise_1629_cpu(uint8_t *b, size_t ram_size, pr_u1c_1629_cpu *c,
                                             const pr_u1c_1629_env *env, pr_u1c_1629_diagnostic *d)
{
    pr_u1c_1629_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x1629u ||
        c->sp < PR_U1C_1629_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x1629: push(b,c,c->bp);c->ip=0x162Au;break; /* push bp */
        case 0x162A: c->bp=(uint16_t)(c->sp);c->ip=0x162Cu;break; /* mov bp, sp */
        case 0x162C: c->sp=(uint16_t)(arith(c,c->sp,0x000Cu,0u,16u,1u));c->ip=0x162Fu;break; /* sub sp, 0xc */
        case 0x162F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x02u));c->ip=0x1631u;break; /* mov al, 2 */
        case 0x1631: push(b,c,c->ax);c->ip=0x1632u;break; /* push ax */
        case 0x1632: push(b,c,c->cs);push(b,c,0x1637u);c->cs=rd16(b,c->cs,0x1635u);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1637u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x1637: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D96u)));c->ip=0x163Au;break; /* mov ax, word ptr [0x5d96] */
        case 0x163A: c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D98u)));c->ip=0x163Eu;break; /* mov dx, word ptr [0x5d98] */
        case 0x163E: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x1641u;break; /* mov word ptr [bp - 4], ax */
        case 0x1641: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->dx));c->ip=0x1644u;break; /* mov word ptr [bp - 2], dx */
        case 0x1644: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint8_t)(0x00u));c->ip=0x1648u;break; /* mov byte ptr [bp - 5], 0 */
        case 0x1648: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint8_t)(0x00u));c->ip=0x164Cu;break; /* mov byte ptr [bp - 6], 0 */
        case 0x164C: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint8_t)(0x00u));c->ip=0x1650u;break; /* mov byte ptr [bp - 7], 0 */
        case 0x1650: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1653u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1653: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu))),16u));c->ip=0x1656u;break; /* or ax, word ptr [bp - 2] */
        case 0x1656: if((c->flags&0x40u)){c->ip=0x1689u;}else c->ip=0x1658u;break; /* je 0x1689 */
        case 0x1658: {uint16_t o=(uint16_t)(c->bp+0xFFFCu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x165Bu;break; /* les di, ptr [bp - 4] */
        case 0x165B: (void)arith(c,rd8(b,c->es,(uint16_t)(c->di+0x002Fu)),0x04u,0u,8u,1u);c->ip=0x1660u;break; /* cmp byte ptr es:[di + 0x2f], 4 */
        case 0x1660: if((c->flags&0x40u)){c->ip=0x166Cu;}else c->ip=0x1662u;break; /* je 0x166c */
        case 0x1662: {uint16_t o=(uint16_t)(c->bp+0xFFFCu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1665u;break; /* les di, ptr [bp - 4] */
        case 0x1665: (void)arith(c,rd8(b,c->es,(uint16_t)(c->di+0x002Fu)),0x0Au,0u,8u,1u);c->ip=0x166Au;break; /* cmp byte ptr es:[di + 0x2f], 0xa */
        case 0x166A: if(!(c->flags&0x40u)){c->ip=0x1674u;}else c->ip=0x166Cu;break; /* jne 0x1674 */
        case 0x166C: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint8_t)(0x01u));c->ip=0x1670u;break; /* mov byte ptr [bp - 5], 1 */
        case 0x1670: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint8_t)(0x01u));c->ip=0x1674u;break; /* mov byte ptr [bp - 7], 1 */
        case 0x1674: {uint16_t o=(uint16_t)(c->bp+0xFFFCu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1677u;break; /* les di, ptr [bp - 4] */
        case 0x1677: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0104u)));c->ip=0x167Cu;break; /* mov ax, word ptr es:[di + 0x104] */
        case 0x167C: c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0106u)));c->ip=0x1681u;break; /* mov dx, word ptr es:[di + 0x106] */
        case 0x1681: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x1684u;break; /* mov word ptr [bp - 4], ax */
        case 0x1684: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->dx));c->ip=0x1687u;break; /* mov word ptr [bp - 2], dx */
        case 0x1687: c->ip=0x1650u;break; /* jmp 0x1650 */
        case 0x1689: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7086u))));c->ip=0x168Cu;break; /* mov al, byte ptr [0x7086] */
        case 0x168C: push(b,c,c->ax);c->ip=0x168Du;break; /* push ax */
        case 0x168D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7046u))));c->ip=0x1690u;break; /* mov al, byte ptr [0x7046] */
        case 0x1690: push(b,c,c->ax);c->ip=0x1691u;break; /* push ax */
        case 0x1691: push(b,c,c->cs);push(b,c,0x1696u);c->cs=rd16(b,c->cs,0x1694u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1696u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x1696: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint16_t)(c->ax));c->ip=0x1699u;break; /* mov word ptr [bp - 9], ax */
        case 0x1699: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7087u))));c->ip=0x169Cu;break; /* mov al, byte ptr [0x7087] */
        case 0x169C: push(b,c,c->ax);c->ip=0x169Du;break; /* push ax */
        case 0x169D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7047u))));c->ip=0x16A0u;break; /* mov al, byte ptr [0x7047] */
        case 0x16A0: push(b,c,c->ax);c->ip=0x16A1u;break; /* push ax */
        case 0x16A1: push(b,c,c->cs);push(b,c,0x16A6u);c->cs=rd16(b,c->cs,0x16A4u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x16A6u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x16A6: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF5u),(uint16_t)(c->ax));c->ip=0x16A9u;break; /* mov word ptr [bp - 0xb], ax */
        case 0x16A9: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF7u)));c->ip=0x16ACu;break; /* push word ptr [bp - 9] */
        case 0x16AC: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu))));c->ip=0x16AFu;break; /* mov al, byte ptr [bp - 5] */
        case 0x16AF: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x16B1u;break; /* xor ah, ah */
        case 0x16B1: push(b,c,c->ax);c->ip=0x16B2u;break; /* push ax */
        case 0x16B2: push(b,c,c->cs);push(b,c,0x16B7u);c->cs=rd16(b,c->cs,0x16B5u);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x16B7u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x16B7: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF5u)));c->ip=0x16BAu;break; /* push word ptr [bp - 0xb] */
        case 0x16BA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFAu))));c->ip=0x16BDu;break; /* mov al, byte ptr [bp - 6] */
        case 0x16BD: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x16BFu;break; /* xor ah, ah */
        case 0x16BF: push(b,c,c->ax);c->ip=0x16C0u;break; /* push ax */
        case 0x16C0: push(b,c,c->cs);push(b,c,0x16C5u);c->cs=rd16(b,c->cs,0x16C3u);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x16C5u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x16C5: c->sp=(uint16_t)(c->bp);c->ip=0x16C7u;break; /* mov sp, bp */
        case 0x16C7: c->bp=(uint16_t)(pop(b,c));c->ip=0x16C8u;break; /* pop bp */
        case 0x16C8: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
