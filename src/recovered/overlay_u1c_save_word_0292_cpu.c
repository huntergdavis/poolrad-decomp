/* GAME.OVR unit 1Ch +0292 ECL two-operand save handler, raw CPU (docs/re/OVL_001C_0292_CPU.md). Generated; one case per
 * original instruction for U1C:[0292,02E0); operands reread in source order. */
#include "poolrad/recovered/overlay_u1c_save_word_0292_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_0292_##s
typedef pr_u1c_0292_status pr_status_t;
typedef pr_u1c_0292_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_0292_env *env;
    pr_u1c_0292_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) && sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_0f53_cpu), "CPU14 layout");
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
static int call_string_0f53(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u25_0f53_cpu in; int s; enter(b, c, r);
    if (!stub(b, c, 0x0F53u)) return stop(r, -1, STATUS(CALLEE));
    memcpy(&in, c, sizeof in);
    s = (int)pr_u25_store_string_0f53_composed(b, RAM_SIZE, &in, r->env->max_loopbacks_0f53, &r->d->string_status);
    memcpy(c, &in, sizeof in);
    return s != PR_U25_0F53_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}

pr_u1c_0292_status pr_u1c_save_word_0292_cpu(uint8_t *b, size_t ram_size, pr_u1c_0292_cpu *c,
                                             const pr_u1c_0292_env *env, pr_u1c_0292_diagnostic *d)
{
    pr_u1c_0292_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0292u ||
        c->sp < PR_U1C_0292_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1; run.d->string_status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x0292: push(b,c,c->bp);c->ip=0x0293u;break; /* push bp */
        case 0x0293: c->bp=(uint16_t)(c->sp);c->ip=0x0295u;break; /* mov bp, sp */
        case 0x0295: c->sp=(uint16_t)(arith(c,c->sp,0x0004u,0u,16u,1u));c->ip=0x0298u;break; /* sub sp, 4 */
        case 0x0298: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x02u));c->ip=0x029Au;break; /* mov al, 2 */
        case 0x029A: push(b,c,c->ax);c->ip=0x029Bu;break; /* push ax */
        case 0x029B: push(b,c,c->cs);push(b,c,0x02A0u);c->cs=rd16(b,c->cs,0x029Eu);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x02A0u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x02A0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7087u))));c->ip=0x02A3u;break; /* mov al, byte ptr [0x7087] */
        case 0x02A3: push(b,c,c->ax);c->ip=0x02A4u;break; /* push ax */
        case 0x02A4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7047u))));c->ip=0x02A7u;break; /* mov al, byte ptr [0x7047] */
        case 0x02A7: push(b,c,c->ax);c->ip=0x02A8u;break; /* push ax */
        case 0x02A8: push(b,c,c->cs);push(b,c,0x02ADu);c->cs=rd16(b,c->cs,0x02ABu);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x02ADu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x02AD: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x02B0u;break; /* mov word ptr [bp - 4], ax */
        case 0x02B0: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x7006u)),0x80u,0u,8u,1u);c->ip=0x02B5u;break; /* cmp byte ptr [0x7006], 0x80 */
        case 0x02B5: if(!(c->flags&1u)){c->ip=0x02CFu;}else c->ip=0x02B7u;break; /* jae 0x2cf */
        case 0x02B7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x02B9u;break; /* mov al, 1 */
        case 0x02B9: push(b,c,c->ax);c->ip=0x02BAu;break; /* push ax */
        case 0x02BA: push(b,c,c->cs);push(b,c,0x02BFu);c->cs=rd16(b,c->cs,0x02BDu);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x02BFu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x02BF: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x02C2u;break; /* mov word ptr [bp - 2], ax */
        case 0x02C2: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x02C5u;break; /* push word ptr [bp - 4] */
        case 0x02C5: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x02C8u;break; /* push word ptr [bp - 2] */
        case 0x02C8: push(b,c,c->cs);push(b,c,0x02CDu);c->cs=rd16(b,c->cs,0x02CBu);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x02CDu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x02CD: c->ip=0x02DCu;break; /* jmp 0x2dc */
        case 0x02CF: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x02D2u;break; /* push word ptr [bp - 4] */
        case 0x02D2: c->di=(uint16_t)(0x70C8u);c->ip=0x02D5u;break; /* mov di, 0x70c8 */
        case 0x02D5: push(b,c,c->ds);c->ip=0x02D6u;break; /* push ds */
        case 0x02D6: push(b,c,c->di);c->ip=0x02D7u;break; /* push di */
        case 0x02D7: push(b,c,c->cs);push(b,c,0x02DCu);c->cs=rd16(b,c->cs,0x02DAu);c->ip=0x005Cu;{int s=call_string_0f53(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x02DCu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x5c */
        case 0x02DC: c->sp=(uint16_t)(c->bp);c->ip=0x02DEu;break; /* mov sp, bp */
        case 0x02DE: c->bp=(uint16_t)(pop(b,c));c->ip=0x02DFu;break; /* pop bp */
        case 0x02DF: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
