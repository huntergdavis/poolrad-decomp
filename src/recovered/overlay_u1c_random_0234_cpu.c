/* GAME.OVR unit 1Ch +0234 ECL two-operand random handler, raw CPU (docs/re/OVL_001C_0234_CPU.md). Generated; one case per
 * original instruction for U1C:[0234,0292); operands reread in source order. */
#include "poolrad/recovered/overlay_u1c_random_0234_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_0234_##s
typedef pr_u1c_0234_status pr_status_t;
typedef pr_u1c_0234_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_0234_env *env;
    pr_u1c_0234_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) && sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_system_11c0_cpu) && sizeof(pr_cpu_t) == sizeof(pr_system_real_cpu), "CPU14 layout");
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
/* The loaded U25 stub at CS:IP must be EA <entry> <segment>; follow it (the far JMP pushes nothing). */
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
    return s != PR_U25_0000_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_slot_0136(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_slot_value_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0136u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_slot_value_0136(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    return s != PR_U25_SLOT_VALUE_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_word_06af(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0000_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x06AFu)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_word_06af(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    return s != PR_U25_0000_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_store_0c77(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    int s; enter(b, c, r);
    if (!stub(b, c, 0x0C77u)) return stop(r, -1, STATUS(CALLEE));
    s = (int)pr_u25_store_word_0c77_cpu(b, RAM_SIZE, c, &r->env->store, &r->d->store);
    if (s == PR_U25_0C77_OK) return 0;
    return stop(r, s, s == PR_U25_0C77_EXIT ? STATUS(EXIT) : s == PR_U25_0C77_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}
static int call_random_11c0(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_system_11c0_cpu in; int s; enter(b, c, r);
    memcpy(&in, c, sizeof in); s = (int)pr_system_random_fullstate_11c0(b, RAM_SIZE, &in); memcpy(c, &in, sizeof in);
    return s != PR_SYSTEM_11C0_RETURNED ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_real_119a(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_system_real_cpu in; int s; enter(b, c, r);
    memcpy(&in, c, sizeof in); s = (int)pr_system_real_from_long_119a(b, RAM_SIZE, &in); memcpy(c, &in, sizeof in);
    if (s == PR_SYSTEM_REAL_RETURNED) return 0;
    return stop(r, s, s == PR_SYSTEM_REAL_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}
static int call_real_119e(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_system_real_cpu in; int s; enter(b, c, r);
    memcpy(&in, c, sizeof in); s = (int)pr_system_real_trunc_119e(b, RAM_SIZE, &in); memcpy(c, &in, sizeof in);
    if (s == PR_SYSTEM_REAL_RETURNED) return 0;
    return stop(r, s, s == PR_SYSTEM_REAL_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}

pr_u1c_0234_status pr_u1c_random_0234_cpu(uint8_t *b, size_t ram_size, pr_u1c_0234_cpu *c,
                                             const pr_u1c_0234_env *env, pr_u1c_0234_diagnostic *d)
{
    pr_u1c_0234_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0234u ||
        c->sp < PR_U1C_0234_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x0234: push(b,c,c->bp);c->ip=0x0235u;break; /* push bp */
        case 0x0235: c->bp=(uint16_t)(c->sp);c->ip=0x0237u;break; /* mov bp, sp */
        case 0x0237: c->sp=(uint16_t)(arith(c,c->sp,0x0004u,0u,16u,1u));c->ip=0x023Au;break; /* sub sp, 4 */
        case 0x023A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x02u));c->ip=0x023Cu;break; /* mov al, 2 */
        case 0x023C: push(b,c,c->ax);c->ip=0x023Du;break; /* push ax */
        case 0x023D: push(b,c,c->cs);push(b,c,0x0242u);c->cs=rd16(b,c->cs,0x0240u);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0242u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x0242: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x0244u;break; /* mov al, 1 */
        case 0x0244: push(b,c,c->ax);c->ip=0x0245u;break; /* push ax */
        case 0x0245: push(b,c,c->cs);push(b,c,0x024Au);c->cs=rd16(b,c->cs,0x0248u);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x024Au)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x024A: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x024Du;break; /* mov byte ptr [bp - 1], al */
        case 0x024D: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu)),0xFFu,0u,8u,1u);c->ip=0x0251u;break; /* cmp byte ptr [bp - 1], 0xff */
        case 0x0251: if(!(c->flags&1u)){c->ip=0x0256u;}else c->ip=0x0253u;break; /* jae 0x256 */
        case 0x0253: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu)),8u,0u)));c->ip=0x0256u;break; /* inc byte ptr [bp - 1] */
        case 0x0256: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7087u))));c->ip=0x0259u;break; /* mov al, byte ptr [0x7087] */
        case 0x0259: push(b,c,c->ax);c->ip=0x025Au;break; /* push ax */
        case 0x025A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7047u))));c->ip=0x025Du;break; /* mov al, byte ptr [0x7047] */
        case 0x025D: push(b,c,c->ax);c->ip=0x025Eu;break; /* push ax */
        case 0x025E: push(b,c,c->cs);push(b,c,0x0263u);c->cs=rd16(b,c->cs,0x0261u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0263u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x0263: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x0266u;break; /* mov word ptr [bp - 4], ax */
        case 0x0266: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x0269u;break; /* mov al, byte ptr [bp - 1] */
        case 0x0269: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x026Bu;break; /* xor ah, ah */
        case 0x026B: push(b,c,c->ax);c->ip=0x026Cu;break; /* push ax */
        case 0x026C: push(b,c,c->cs);push(b,c,0x0271u);c->cs=rd16(b,c->cs,0x026Fu);c->ip=0x11C0u;{int s=call_random_11c0(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0271u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x11c0 */
        case 0x0271: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0273u;break; /* xor dx, dx */
        case 0x0273: push(b,c,c->cs);push(b,c,0x0278u);c->cs=rd16(b,c->cs,0x0276u);c->ip=0x119Au;{int s=call_real_119a(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0278u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x119a */
        case 0x0278: push(b,c,c->cs);push(b,c,0x027Du);c->cs=rd16(b,c->cs,0x027Bu);c->ip=0x119Eu;{int s=call_real_119e(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x027Du)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x119e */
        case 0x027D: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)((uint8_t)c->ax));c->ip=0x0280u;break; /* mov byte ptr [bp - 2], al */
        case 0x0280: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x0283u;break; /* push word ptr [bp - 4] */
        case 0x0283: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x0286u;break; /* mov al, byte ptr [bp - 2] */
        case 0x0286: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0288u;break; /* xor ah, ah */
        case 0x0288: push(b,c,c->ax);c->ip=0x0289u;break; /* push ax */
        case 0x0289: push(b,c,c->cs);push(b,c,0x028Eu);c->cs=rd16(b,c->cs,0x028Cu);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x028Eu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x028E: c->sp=(uint16_t)(c->bp);c->ip=0x0290u;break; /* mov sp, bp */
        case 0x0290: c->bp=(uint16_t)(pop(b,c));c->ip=0x0291u;break; /* pop bp */
        case 0x0291: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
