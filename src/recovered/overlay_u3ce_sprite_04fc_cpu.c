/* GAME.OVR unit 3CEh +04FC table bitmap draw, raw CPU (docs/re/OVL_03CE_04FC_CPU.md). Generated; one case per original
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
static size_t physical(uint16_t seg, uint16_t off) { return (((size_t)seg << 4u) + off) & MASK; }
static uint16_t word_at(const uint8_t *b, size_t at) { return (uint16_t)(b[at] | ((uint16_t)b[(at + 1u) & MASK] << 8u)); }
static uint8_t rd8(const uint8_t *b, uint16_t seg, uint16_t off) { return b[physical(seg, off)]; }
static uint16_t rd16(const uint8_t *b, uint16_t seg, uint16_t off) { return word_at(b, physical(seg, off)); }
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

/* Every shim is entered with the call frame pushed and CS:IP at the callee. A non-success status keeps the CPU as the
 * callee left it and records the continuation (the return address on the stack at entry). */
static void enter(const uint8_t *b, const pr_cpu_t *c, pr_run *r)
{
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
}
static int stop(pr_run *r, int status, int result) { r->d->status = status; return result; }
#define LEAF(name, T, call)                                                                                  \
    static int name(uint8_t *b, pr_cpu_t *c, pr_run *r)                                                     \
    {                                                                                                        \
        T in; int s; enter(b, c, r); memcpy(&in, c, sizeof in); s = (int)(call); memcpy(c, &in, sizeof in);   \
        return s != 0 ? stop(r, s, STATUS(CALLEE)) : 0;                                                      \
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
        case 0x04FC: push(b,c,c->bp);c->ip=0x04FDu;break; /* push bp */
        case 0x04FD: c->bp=(uint16_t)(c->sp);c->ip=0x04FFu;break; /* mov bp, sp */
        case 0x04FF: c->sp=(uint16_t)(arith(c,c->sp,0x0008u,0u,16u,1u));c->ip=0x0502u;break; /* sub sp, 8 */
        case 0x0502: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x0505u;break; /* mov al, byte ptr [bp + 8] */
        case 0x0505: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0507u;break; /* xor ah, ah */
        case 0x0507: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x0509u;break; /* shl ax, 1 */
        case 0x0509: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x050Bu;break; /* shl ax, 1 */
        case 0x050B: c->dx=(uint16_t)(c->ax);c->ip=0x050Du;break; /* mov dx, ax */
        case 0x050D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0510u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0510: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0512u;break; /* xor ah, ah */
        case 0x0512: c->di=(uint16_t)(c->ax);c->ip=0x0514u;break; /* mov di, ax */
        case 0x0514: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0516u;break; /* mov cl, 3 */
        case 0x0516: c->di=(uint16_t)(shift(c,c->di,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x0518u;break; /* shl di, cl */
        case 0x0518: c->di=(uint16_t)(arith(c,c->di,c->dx,0u,16u,0u));c->ip=0x051Au;break; /* add di, dx */
        case 0x051A: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(c->di+0x5E5Au)));c->ip=0x051Eu;break; /* mov ax, word ptr [di + 0x5e5a] */
        case 0x051E: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ds,(uint16_t)(c->di+0x5E5Cu))),16u));c->ip=0x0522u;break; /* or ax, word ptr [di + 0x5e5c] */
        case 0x0522: if(!(c->flags&0x40u)){c->ip=0x0527u;}else c->ip=0x0524u;break; /* jne 0x527 */
        case 0x0524: c->ip=0x063Au;break; /* jmp 0x63a */
        case 0x0527: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x052Au;break; /* mov al, byte ptr [bp + 8] */
        case 0x052A: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x052Cu;break; /* xor ah, ah */
        case 0x052C: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x052Eu;break; /* shl ax, 1 */
        case 0x052E: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x0530u;break; /* shl ax, 1 */
        case 0x0530: c->dx=(uint16_t)(c->ax);c->ip=0x0532u;break; /* mov dx, ax */
        case 0x0532: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0535u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0535: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0537u;break; /* xor ah, ah */
        case 0x0537: c->di=(uint16_t)(c->ax);c->ip=0x0539u;break; /* mov di, ax */
        case 0x0539: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x03u));c->ip=0x053Bu;break; /* mov cl, 3 */
        case 0x053B: c->di=(uint16_t)(shift(c,c->di,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x053Du;break; /* shl di, cl */
        case 0x053D: c->di=(uint16_t)(arith(c,c->di,c->dx,0u,16u,0u));c->ip=0x053Fu;break; /* add di, dx */
        case 0x053F: {uint16_t o=(uint16_t)(c->di+0x5E5Au);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0543u;break; /* les di, ptr [di + 0x5e5a] */
        case 0x0543: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->di));c->ip=0x0546u;break; /* mov word ptr [bp - 8], di */
        case 0x0546: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->es));c->ip=0x0549u;break; /* mov word ptr [bp - 6], es */
        case 0x0549: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x054Cu;break; /* les di, ptr [bp - 8] */
        case 0x054C: push(b,c,rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x054Fu;break; /* push word ptr es:[di] */
        case 0x054F: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0552u;break; /* les di, ptr [bp - 8] */
        case 0x0552: push(b,c,rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0556u;break; /* push word ptr es:[di + 2] */
        case 0x0556: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x0558u;break; /* mov al, 1 */
        case 0x0558: push(b,c,c->ax);c->ip=0x0559u;break; /* push ax */
        case 0x0559: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x055Bu;break; /* mov al, 1 */
        case 0x055B: push(b,c,c->ax);c->ip=0x055Cu;break; /* push ax */
        case 0x055C: c->di=(uint16_t)(c->bp+0xFFFCu);c->ip=0x055Fu;break; /* lea di, [bp - 4] */
        case 0x055F: push(b,c,c->ss);c->ip=0x0560u;break; /* push ss */
        case 0x0560: push(b,c,c->di);c->ip=0x0561u;break; /* push di */
        case 0x0561: push(b,c,c->cs);push(b,c,0x0566u);c->cs=rd16(b,c->cs,0x0564u);c->ip=0x248Eu;{int s=call_ctor_248e(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0566u)return STATUS(TRANSFER);break; /* lcall 0x464, 0x248e */
        case 0x0566: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0x000Au)),0x03u,0u,8u,1u);c->ip=0x056Au;break; /* cmp byte ptr [bp + 0xa], 3 */
        case 0x056A: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0599u;}else c->ip=0x056Cu;break; /* jbe 0x599 */
        case 0x056C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x056Fu;break; /* mov al, byte ptr [bp + 8] */
        case 0x056F: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0571u;break; /* xor ah, ah */
        case 0x0571: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x0573u;break; /* shl ax, 1 */
        case 0x0573: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x0575u;break; /* shl ax, 1 */
        case 0x0575: c->dx=(uint16_t)(c->ax);c->ip=0x0577u;break; /* mov dx, ax */
        case 0x0577: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x057Au;break; /* mov al, byte ptr [bp + 6] */
        case 0x057A: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x057Cu;break; /* xor ah, ah */
        case 0x057C: c->di=(uint16_t)(c->ax);c->ip=0x057Eu;break; /* mov di, ax */
        case 0x057E: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0580u;break; /* mov cl, 3 */
        case 0x0580: c->di=(uint16_t)(shift(c,c->di,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x0582u;break; /* shl di, cl */
        case 0x0582: c->di=(uint16_t)(arith(c,c->di,c->dx,0u,16u,0u));c->ip=0x0584u;break; /* add di, dx */
        case 0x0584: push(b,c,rd16(b,c->ds,(uint16_t)(c->di+0x5E5Cu)));c->ip=0x0588u;break; /* push word ptr [di + 0x5e5c] */
        case 0x0588: push(b,c,rd16(b,c->ds,(uint16_t)(c->di+0x5E5Au)));c->ip=0x058Cu;break; /* push word ptr [di + 0x5e5a] */
        case 0x058C: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x058Fu;break; /* push word ptr [bp - 2] */
        case 0x058F: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x0592u;break; /* push word ptr [bp - 4] */
        case 0x0592: push(b,c,c->cs);push(b,c,0x0597u);c->cs=rd16(b,c->cs,0x0595u);c->ip=0x15C7u;{int s=call_mirror_15c7(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0597u)return STATUS(TRANSFER);break; /* lcall 0x464, 0x15c7 */
        case 0x0597: c->ip=0x0601u;break; /* jmp 0x601 */
        case 0x0599: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x059Cu;break; /* les di, ptr [bp - 8] */
        case 0x059C: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x05A0u;break; /* add di, 0x17 */
        case 0x05A0: push(b,c,c->es);c->ip=0x05A1u;break; /* push es */
        case 0x05A1: push(b,c,c->di);c->ip=0x05A2u;break; /* push di */
        case 0x05A2: {uint16_t o=(uint16_t)(c->bp+0xFFFCu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05A5u;break; /* les di, ptr [bp - 4] */
        case 0x05A5: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x05A9u;break; /* add di, 0x17 */
        case 0x05A9: push(b,c,c->es);c->ip=0x05AAu;break; /* push es */
        case 0x05AA: push(b,c,c->di);c->ip=0x05ABu;break; /* push di */
        case 0x05AB: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05AEu;break; /* les di, ptr [bp - 8] */
        case 0x05AE: push(b,c,rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x05B2u;break; /* push word ptr es:[di + 0x11] */
        case 0x05B2: push(b,c,c->cs);push(b,c,0x05B7u);c->cs=rd16(b,c->cs,0x05B5u);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x05B7u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x05B7: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x4A1Eu)),0x01u,0u,8u,1u);c->ip=0x05BCu;break; /* cmp byte ptr [0x4a1e], 1 */
        case 0x05BC: if(!(c->flags&0x40u)){c->ip=0x05E3u;}else c->ip=0x05BEu;break; /* jne 0x5e3 */
        case 0x05BE: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05C1u;break; /* les di, ptr [bp - 8] */
        case 0x05C1: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05C5u;break; /* les di, ptr es:[di + 0x13] */
        case 0x05C5: push(b,c,c->es);c->ip=0x05C6u;break; /* push es */
        case 0x05C6: push(b,c,c->di);c->ip=0x05C7u;break; /* push di */
        case 0x05C7: {uint16_t o=(uint16_t)(c->bp+0xFFFCu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05CAu;break; /* les di, ptr [bp - 4] */
        case 0x05CA: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05CEu;break; /* les di, ptr es:[di + 0x13] */
        case 0x05CE: push(b,c,c->es);c->ip=0x05CFu;break; /* push es */
        case 0x05CF: push(b,c,c->di);c->ip=0x05D0u;break; /* push di */
        case 0x05D0: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05D3u;break; /* les di, ptr [bp - 8] */
        case 0x05D3: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x05D7u;break; /* mov ax, word ptr es:[di + 0x11] */
        case 0x05D7: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x05D9u;break; /* shr ax, 1 */
        case 0x05D9: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x05DBu;break; /* shr ax, 1 */
        case 0x05DB: push(b,c,c->ax);c->ip=0x05DCu;break; /* push ax */
        case 0x05DC: push(b,c,c->cs);push(b,c,0x05E1u);c->cs=rd16(b,c->cs,0x05DFu);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x05E1u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x05E1: c->ip=0x0601u;break; /* jmp 0x601 */
        case 0x05E3: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05E6u;break; /* les di, ptr [bp - 8] */
        case 0x05E6: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05EAu;break; /* les di, ptr es:[di + 0x13] */
        case 0x05EA: push(b,c,c->es);c->ip=0x05EBu;break; /* push es */
        case 0x05EB: push(b,c,c->di);c->ip=0x05ECu;break; /* push di */
        case 0x05EC: {uint16_t o=(uint16_t)(c->bp+0xFFFCu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05EFu;break; /* les di, ptr [bp - 4] */
        case 0x05EF: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05F3u;break; /* les di, ptr es:[di + 0x13] */
        case 0x05F3: push(b,c,c->es);c->ip=0x05F4u;break; /* push es */
        case 0x05F4: push(b,c,c->di);c->ip=0x05F5u;break; /* push di */
        case 0x05F5: {uint16_t o=(uint16_t)(c->bp+0xFFF8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05F8u;break; /* les di, ptr [bp - 8] */
        case 0x05F8: push(b,c,rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x05FCu;break; /* push word ptr es:[di + 0x11] */
        case 0x05FC: push(b,c,c->cs);push(b,c,0x0601u);c->cs=rd16(b,c->cs,0x05FFu);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0601u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x0601: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Eu))));c->ip=0x0604u;break; /* mov al, byte ptr [bp + 0xe] */
        case 0x0604: c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));c->ip=0x0605u;break; /* cwde  */
        case 0x0605: c->si=(uint16_t)(c->ax);c->ip=0x0607u;break; /* mov si, ax */
        case 0x0607: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x0609u;break; /* shl ax, 1 */
        case 0x0609: c->ax=(uint16_t)(arith(c,c->ax,c->si,0u,16u,0u));c->ip=0x060Bu;break; /* add ax, si */
        case 0x060B: push(b,c,c->ax);c->ip=0x060Cu;break; /* push ax */
        case 0x060C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Cu))));c->ip=0x060Fu;break; /* mov al, byte ptr [bp + 0xc] */
        case 0x060F: c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));c->ip=0x0610u;break; /* cwde  */
        case 0x0610: c->si=(uint16_t)(c->ax);c->ip=0x0612u;break; /* mov si, ax */
        case 0x0612: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x0614u;break; /* shl ax, 1 */
        case 0x0614: c->ax=(uint16_t)(arith(c,c->ax,c->si,0u,16u,0u));c->ip=0x0616u;break; /* add ax, si */
        case 0x0616: push(b,c,c->ax);c->ip=0x0617u;break; /* push ax */
        case 0x0617: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x00u));c->ip=0x0619u;break; /* mov al, 0 */
        case 0x0619: push(b,c,c->ax);c->ip=0x061Au;break; /* push ax */
        case 0x061A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x061Cu;break; /* mov al, 1 */
        case 0x061C: push(b,c,c->ax);c->ip=0x061Du;break; /* push ax */
        case 0x061D: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x0620u;break; /* push word ptr [bp - 2] */
        case 0x0620: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x0623u;break; /* push word ptr [bp - 4] */
        case 0x0623: push(b,c,rd16(b,c->ds,(uint16_t)(0x4A22u)));c->ip=0x0627u;break; /* push word ptr [0x4a22] */
        case 0x0627: push(b,c,rd16(b,c->ds,(uint16_t)(0x4A20u)));c->ip=0x062Bu;break; /* push word ptr [0x4a20] */
        case 0x062B: push(b,c,c->cs);push(b,c,0x0630u);c->cs=rd16(b,c->cs,0x062Eu);c->ip=0x0D71u;{int s=call_sprite_0d71(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0630u)return STATUS(TRANSFER);break; /* lcall 0x464, 0xd71 */
        case 0x0630: c->di=(uint16_t)(c->bp+0xFFFCu);c->ip=0x0633u;break; /* lea di, [bp - 4] */
        case 0x0633: push(b,c,c->ss);c->ip=0x0634u;break; /* push ss */
        case 0x0634: push(b,c,c->di);c->ip=0x0635u;break; /* push di */
        case 0x0635: push(b,c,c->cs);push(b,c,0x063Au);c->cs=rd16(b,c->cs,0x0638u);c->ip=0x2595u;{int s=call_release_2595(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x063Au)return STATUS(TRANSFER);break; /* lcall 0x464, 0x2595 */
        case 0x063A: c->sp=(uint16_t)(c->bp);c->ip=0x063Cu;break; /* mov sp, bp */
        case 0x063C: c->bp=(uint16_t)(pop(b,c));c->ip=0x063Du;break; /* pop bp */
        case 0x063D: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+10u);return STATUS(OK);break; /* retf 0xa */
        default: return STATUS(TRANSFER);
        }
    }
}
