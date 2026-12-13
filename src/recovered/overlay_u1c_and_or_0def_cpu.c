/* GAME.OVR unit 1Ch +0DEF ECL AND / OR, raw CPU (docs/re/OVL_001C_0DEF_CPU.md). Generated; one case per
 * original instruction for U1C:[0DEF,0E5E); operands reread in source order. */
#include "poolrad/recovered/overlay_u1c_and_or_0def_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_0DEF_##s
typedef pr_u1c_0def_status pr_status_t;
typedef pr_u1c_0def_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_0def_env *env;
    pr_u1c_0def_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) && sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_18eb_cpu), "CPU14 layout");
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
static int call_compare_18eb(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_18eb_cpu in; pr_u25_18eb_status s; enter(b, c, r);
    if (!stub(b, c, 0x18EBu)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = pr_u25_compare_words_18eb_cpu(b, RAM_SIZE, &in);
    memcpy(c, &in, sizeof in);
    switch (s) {
    case PR_U25_18EB_RETURNED:
        return 0;
    case PR_U25_18EB_ARGUMENT:
    case PR_U25_18EB_CODE:
        break;
    case PR_U25_18EB_TRANSFER:
        return stop(r, s, STATUS(TRANSFER));
    }
    return stop(r, s, STATUS(CALLEE));
}

pr_u1c_0def_status pr_u1c_and_or_0def_cpu(uint8_t *b, size_t ram_size, pr_u1c_0def_cpu *c,
                                             const pr_u1c_0def_env *env, pr_u1c_0def_diagnostic *d)
{
    pr_u1c_0def_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0DEFu ||
        c->sp < PR_U1C_0DEF_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x0DEF: push(b,c,c->bp);c->ip=0x0DF0u;break; /* push bp */
        case 0x0DF0: c->bp=(uint16_t)(c->sp);c->ip=0x0DF2u;break; /* mov bp, sp */
        case 0x0DF2: c->sp=(uint16_t)(arith(c,c->sp,0x0008u,0u,16u,1u));c->ip=0x0DF5u;break; /* sub sp, 8 */
        case 0x0DF5: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0DF7u;break; /* mov al, 3 */
        case 0x0DF7: push(b,c,c->ax);c->ip=0x0DF8u;break; /* push ax */
        case 0x0DF8: push(b,c,c->cs);push(b,c,0x0DFDu);c->cs=rd16(b,c->cs,0x0DFBu);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0DFDu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x0DFD: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x0DFFu;break; /* mov al, 1 */
        case 0x0DFF: push(b,c,c->ax);c->ip=0x0E00u;break; /* push ax */
        case 0x0E00: push(b,c,c->cs);push(b,c,0x0E05u);c->cs=rd16(b,c->cs,0x0E03u);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E05u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x0E05: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x0E08u;break; /* mov word ptr [bp - 6], ax */
        case 0x0E08: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x02u));c->ip=0x0E0Au;break; /* mov al, 2 */
        case 0x0E0A: push(b,c,c->ax);c->ip=0x0E0Bu;break; /* push ax */
        case 0x0E0B: push(b,c,c->cs);push(b,c,0x0E10u);c->cs=rd16(b,c->cs,0x0E0Eu);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E10u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x0E10: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x0E13u;break; /* mov word ptr [bp - 4], ax */
        case 0x0E13: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7088u))));c->ip=0x0E16u;break; /* mov al, byte ptr [0x7088] */
        case 0x0E16: push(b,c,c->ax);c->ip=0x0E17u;break; /* push ax */
        case 0x0E17: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7048u))));c->ip=0x0E1Au;break; /* mov al, byte ptr [0x7048] */
        case 0x0E1A: push(b,c,c->ax);c->ip=0x0E1Bu;break; /* push ax */
        case 0x0E1B: push(b,c,c->cs);push(b,c,0x0E20u);c->cs=rd16(b,c->cs,0x0E1Eu);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E20u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x0E20: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x0E23u;break; /* mov word ptr [bp - 2], ax */
        case 0x0E23: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x6F7Fu)),0x2Fu,0u,8u,1u);c->ip=0x0E28u;break; /* cmp byte ptr [0x6f7f], 0x2f */
        case 0x0E28: if(!(c->flags&0x40u)){c->ip=0x0E35u;}else c->ip=0x0E2Au;break; /* jne 0xe35 */
        case 0x0E2A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x0E2Du;break; /* mov ax, word ptr [bp - 6] */
        case 0x0E2D: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu))),16u));c->ip=0x0E30u;break; /* and ax, word ptr [bp - 4] */
        case 0x0E30: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint8_t)((uint8_t)c->ax));c->ip=0x0E33u;break; /* mov byte ptr [bp - 7], al */
        case 0x0E33: c->ip=0x0E3Eu;break; /* jmp 0xe3e */
        case 0x0E35: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x0E38u;break; /* mov ax, word ptr [bp - 6] */
        case 0x0E38: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu))),16u));c->ip=0x0E3Bu;break; /* or ax, word ptr [bp - 4] */
        case 0x0E3B: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint8_t)((uint8_t)c->ax));c->ip=0x0E3Eu;break; /* mov byte ptr [bp - 7], al */
        case 0x0E3E: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0E40u;break; /* xor ax, ax */
        case 0x0E40: push(b,c,c->ax);c->ip=0x0E41u;break; /* push ax */
        case 0x0E41: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u))));c->ip=0x0E44u;break; /* mov al, byte ptr [bp - 7] */
        case 0x0E44: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0E46u;break; /* xor ah, ah */
        case 0x0E46: push(b,c,c->ax);c->ip=0x0E47u;break; /* push ax */
        case 0x0E47: push(b,c,c->cs);push(b,c,0x0E4Cu);c->cs=rd16(b,c->cs,0x0E4Au);c->ip=0x0070u;{int s=call_compare_18eb(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E4Cu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x70 */
        case 0x0E4C: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x0E4Fu;break; /* push word ptr [bp - 2] */
        case 0x0E4F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u))));c->ip=0x0E52u;break; /* mov al, byte ptr [bp - 7] */
        case 0x0E52: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0E54u;break; /* xor ah, ah */
        case 0x0E54: push(b,c,c->ax);c->ip=0x0E55u;break; /* push ax */
        case 0x0E55: push(b,c,c->cs);push(b,c,0x0E5Au);c->cs=rd16(b,c->cs,0x0E58u);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E5Au)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x0E5A: c->sp=(uint16_t)(c->bp);c->ip=0x0E5Cu;break; /* mov sp, bp */
        case 0x0E5C: c->bp=(uint16_t)(pop(b,c));c->ip=0x0E5Du;break; /* pop bp */
        case 0x0E5D: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
