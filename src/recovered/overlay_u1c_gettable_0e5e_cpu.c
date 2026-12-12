/* GAME.OVR unit 1Ch +0E5E ECL GETTABLE, raw CPU (docs/re/OVL_001C_0E5E_CPU.md). Generated; one case per
 * original instruction for U1C:[0E5E,0EBC); operands reread in source order. */
#include "poolrad/recovered/overlay_u1c_gettable_0e5e_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_0E5E_##s
typedef pr_u1c_0e5e_status pr_status_t;
typedef pr_u1c_0e5e_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_0e5e_env *env;
    pr_u1c_0e5e_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) && sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_load_word_cpu), "CPU14 layout");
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
    switch (s) {
    case PR_U25_0000_OK:
        return 0;
    case PR_U25_0000_ARGUMENT:
    case PR_U25_0000_OPERAND_LIMIT:
    case PR_U25_0000_STRING_LIMIT:
    case PR_U25_0000_CALLEE:
        break;
    case PR_U25_0000_TRANSFER:
        return stop(r, s, STATUS(TRANSFER));
    }
    return stop(r, s, STATUS(CALLEE));
}
static int call_slot_0136(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_slot_value_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0136u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_slot_value_0136(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    switch (s) {
    case PR_U25_SLOT_VALUE_OK:
        return 0;
    case PR_U25_SLOT_VALUE_ARGUMENT:
    case PR_U25_SLOT_VALUE_CALLEE:
        break;
    case PR_U25_SLOT_VALUE_TRANSFER:
        return stop(r, s, STATUS(TRANSFER));
    }
    return stop(r, s, STATUS(CALLEE));
}
static int call_word_06af(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0000_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x06AFu)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_word_06af(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    switch (s) {
    case PR_U25_0000_OK:
        return 0;
    case PR_U25_0000_ARGUMENT:
    case PR_U25_0000_OPERAND_LIMIT:
    case PR_U25_0000_STRING_LIMIT:
    case PR_U25_0000_CALLEE:
        break;
    case PR_U25_0000_TRANSFER:
        return stop(r, s, STATUS(TRANSFER));
    }
    return stop(r, s, STATUS(CALLEE));
}
static int call_store_0c77(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    int s; enter(b, c, r);
    if (!stub(b, c, 0x0C77u)) return stop(r, -1, STATUS(CALLEE));
    s = (int)pr_u25_store_word_0c77_cpu(b, RAM_SIZE, c, &r->env->store, &r->d->store);
    switch (s) {
    case PR_U25_0C77_OK:
        return 0;
    case PR_U25_0C77_ARGUMENT:
    case PR_U25_0C77_CALLEE:
    case PR_U25_0C77_LIMIT:
    case PR_U25_0C77_PORT:
        break;
    case PR_U25_0C77_TRANSFER:
        return stop(r, s, STATUS(TRANSFER));
    case PR_U25_0C77_EXIT:
        return stop(r, s, STATUS(EXIT));
    case PR_U25_0C77_RUNERROR:
        return stop(r, s, STATUS(RUNERROR));
    }
    return stop(r, s, STATUS(CALLEE));
}
static int call_load_0e0c(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_load_word_cpu in; pr_u25_load_word_status s; enter(b, c, r);
    if (!stub(b, c, 0x0E0Cu)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = pr_u25_load_word_0e0c(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    switch (s) {
    case PR_U25_LOAD_WORD_OK:
        return 0;
    case PR_U25_LOAD_WORD_ARGUMENT:
        break;
    case PR_U25_LOAD_WORD_TRANSFER:
        return stop(r, s, STATUS(TRANSFER));
    }
    return stop(r, s, STATUS(CALLEE));
}

pr_u1c_0e5e_status pr_u1c_gettable_0e5e_cpu(uint8_t *b, size_t ram_size, pr_u1c_0e5e_cpu *c,
                                             const pr_u1c_0e5e_env *env, pr_u1c_0e5e_diagnostic *d)
{
    pr_u1c_0e5e_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0E5Eu ||
        c->sp < PR_U1C_0E5E_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x0E5E: push(b,c,c->bp);c->ip=0x0E5Fu;break; /* push bp */
        case 0x0E5F: c->bp=(uint16_t)(c->sp);c->ip=0x0E61u;break; /* mov bp, sp */
        case 0x0E61: c->sp=(uint16_t)(arith(c,c->sp,0x000Au,0u,16u,1u));c->ip=0x0E64u;break; /* sub sp, 0xa */
        case 0x0E64: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0E66u;break; /* mov al, 3 */
        case 0x0E66: push(b,c,c->ax);c->ip=0x0E67u;break; /* push ax */
        case 0x0E67: push(b,c,c->cs);push(b,c,0x0E6Cu);c->cs=rd16(b,c->cs,0x0E6Au);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E6Cu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x0E6C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7086u))));c->ip=0x0E6Fu;break; /* mov al, byte ptr [0x7086] */
        case 0x0E6F: push(b,c,c->ax);c->ip=0x0E70u;break; /* push ax */
        case 0x0E70: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7046u))));c->ip=0x0E73u;break; /* mov al, byte ptr [0x7046] */
        case 0x0E73: push(b,c,c->ax);c->ip=0x0E74u;break; /* push ax */
        case 0x0E74: push(b,c,c->cs);push(b,c,0x0E79u);c->cs=rd16(b,c->cs,0x0E77u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E79u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x0E79: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x0E7Cu;break; /* mov word ptr [bp - 2], ax */
        case 0x0E7C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x02u));c->ip=0x0E7Eu;break; /* mov al, 2 */
        case 0x0E7E: push(b,c,c->ax);c->ip=0x0E7Fu;break; /* push ax */
        case 0x0E7F: push(b,c,c->cs);push(b,c,0x0E84u);c->cs=rd16(b,c->cs,0x0E82u);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E84u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x0E84: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint8_t)((uint8_t)c->ax));c->ip=0x0E87u;break; /* mov byte ptr [bp - 9], al */
        case 0x0E87: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7088u))));c->ip=0x0E8Au;break; /* mov al, byte ptr [0x7088] */
        case 0x0E8A: push(b,c,c->ax);c->ip=0x0E8Bu;break; /* push ax */
        case 0x0E8B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7048u))));c->ip=0x0E8Eu;break; /* mov al, byte ptr [0x7048] */
        case 0x0E8E: push(b,c,c->ax);c->ip=0x0E8Fu;break; /* push ax */
        case 0x0E8F: push(b,c,c->cs);push(b,c,0x0E94u);c->cs=rd16(b,c->cs,0x0E92u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E94u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x0E94: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x0E97u;break; /* mov word ptr [bp - 4], ax */
        case 0x0E97: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF7u))));c->ip=0x0E9Au;break; /* mov al, byte ptr [bp - 9] */
        case 0x0E9A: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0E9Cu;break; /* xor ah, ah */
        case 0x0E9C: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,0u));c->ip=0x0E9Fu;break; /* add ax, word ptr [bp - 2] */
        case 0x0E9F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x0EA2u;break; /* mov word ptr [bp - 6], ax */
        case 0x0EA2: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x0EA5u;break; /* push word ptr [bp - 6] */
        case 0x0EA5: push(b,c,c->cs);push(b,c,0x0EAAu);c->cs=rd16(b,c->cs,0x0EA8u);c->ip=0x0057u;{int s=call_load_0e0c(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0EAAu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x57 */
        case 0x0EAA: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x0EADu;break; /* mov word ptr [bp - 8], ax */
        case 0x0EAD: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x0EB0u;break; /* push word ptr [bp - 4] */
        case 0x0EB0: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x0EB3u;break; /* push word ptr [bp - 8] */
        case 0x0EB3: push(b,c,c->cs);push(b,c,0x0EB8u);c->cs=rd16(b,c->cs,0x0EB6u);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0EB8u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x0EB8: c->sp=(uint16_t)(c->bp);c->ip=0x0EBAu;break; /* mov sp, bp */
        case 0x0EBA: c->bp=(uint16_t)(pop(b,c));c->ip=0x0EBBu;break; /* pop bp */
        case 0x0EBB: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
