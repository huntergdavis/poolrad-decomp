/* Generated U1C [01A3,0234), one case per instruction. See docs/re/OVL_001C_01A3_CPU.md. */
#include "poolrad/recovered/overlay_u1c_arith_01a3_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_01A3_##s
typedef pr_u1c_01a3_status pr_status_t;
typedef pr_u1c_01a3_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_01a3_env *env;
    pr_u1c_01a3_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu), "CPU14 layout");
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
static void mul16(pr_cpu_t *c, uint16_t src)
{
    uint32_t p = (uint32_t)c->ax * src;
    c->ax = (uint16_t)p; c->dx = (uint16_t)(p >> 16u);
    /* Pinned MULW: SF/AF kept, ZF from AX, PF is the even parity of all four bytes of DX:AX. */
    {
        uint32_t fold = p;
        fold ^= fold >> 16; fold ^= fold >> 8; fold ^= fold >> 4; fold ^= fold >> 2; fold ^= fold >> 1;
        c->flags = (uint16_t)((c->flags & ~0x0845u) | (c->dx != 0u ? 0x0801u : 0u) |
                                (c->ax == 0u ? 0x0040u : 0u) | ((fold & 1u) ? 0u : 0x0004u));
    }
}

/* DIV r/m16: DX:AX / src into AX (quotient) and DX (remainder). A zero divisor or a quotient above FFFFh is the #DE
 * fault, reported instead of delivered. Flags are kept (Unicorn's DIV leaves them unchanged). */
static int div16(pr_cpu_t *c, uint16_t src)
{
    uint32_t n = ((uint32_t)c->dx << 16) | c->ax;
    if (src == 0u || n / src > 0xFFFFu) return 1;
    c->ax = (uint16_t)(n / src); c->dx = (uint16_t)(n % src); return 0;
}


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

pr_u1c_01a3_status pr_u1c_arith_01a3_cpu(uint8_t *b, size_t ram_size, pr_u1c_01a3_cpu *c,
                                             const pr_u1c_01a3_env *env, pr_u1c_01a3_diagnostic *d)
{
    pr_u1c_01a3_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    size_t loops = 0, max_loopbacks;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x01A3u ||
        c->sp < PR_U1C_01A3_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    max_loopbacks = env->store.max_loopbacks;
    for (;;) {
        switch (c->ip) {
        case 0x01A3: push(b,c,c->bp);c->ip=0x01A4u;break; /* push bp */
        case 0x01A4: c->bp=(uint16_t)(c->sp);c->ip=0x01A6u;break; /* mov bp, sp */
        case 0x01A6: c->sp=(uint16_t)(arith(c,c->sp,0x000Au,0u,16u,1u));c->ip=0x01A9u;break; /* sub sp, 0xa */
        case 0x01A9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x03u));c->ip=0x01ABu;break; /* mov al, 3 */
        case 0x01AB: push(b,c,c->ax);c->ip=0x01ACu;break; /* push ax */
        case 0x01AC: push(b,c,c->cs);push(b,c,0x01B1u);c->cs=rd16(b,c->cs,0x01AFu);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x01B1u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x01B1: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint8_t)(0x01u));c->ip=0x01B5u;break; /* mov byte ptr [bp - 7], 1 */
        case 0x01B5: c->ip=0x01BAu;break; /* jmp 0x1ba */
        case 0x01B7: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u)),8u,0u)));c->ip=0x01BAu;break; /* inc byte ptr [bp - 7] */
        case 0x01BA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u))));c->ip=0x01BDu;break; /* mov al, byte ptr [bp - 7] */
        case 0x01BD: push(b,c,c->ax);c->ip=0x01BEu;break; /* push ax */
        case 0x01BE: push(b,c,c->cs);push(b,c,0x01C3u);c->cs=rd16(b,c->cs,0x01C1u);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x01C3u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x01C3: c->dx=(uint16_t)(c->ax);c->ip=0x01C5u;break; /* mov dx, ax */
        case 0x01C5: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u))));c->ip=0x01C8u;break; /* mov al, byte ptr [bp - 7] */
        case 0x01C8: c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));c->ip=0x01C9u;break; /* cwde  */
        case 0x01C9: c->di=(uint16_t)(c->ax);c->ip=0x01CBu;break; /* mov di, ax */
        case 0x01CB: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x01CDu;break; /* shl di, 1 */
        case 0x01CD: wr16(b,c->ss,(uint16_t)(c->bp+c->di+0xFFF8u),(uint16_t)(c->dx));c->ip=0x01D0u;break; /* mov word ptr [bp + di - 8], dx */
        case 0x01D0: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF9u)),0x02u,0u,8u,1u);c->ip=0x01D4u;break; /* cmp byte ptr [bp - 7], 2 */
        case 0x01D4: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x01D4u;dg->d->site_cs=0u;dg->d->site=0u;return STATUS(LIMIT);}++loops;c->ip=0x01B7u;}else c->ip=0x01D6u;break; /* jne 0x1b7 */
        case 0x01D6: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7088u))));c->ip=0x01D9u;break; /* mov al, byte ptr [0x7088] */
        case 0x01D9: push(b,c,c->ax);c->ip=0x01DAu;break; /* push ax */
        case 0x01DA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7048u))));c->ip=0x01DDu;break; /* mov al, byte ptr [0x7048] */
        case 0x01DD: push(b,c,c->ax);c->ip=0x01DEu;break; /* push ax */
        case 0x01DE: push(b,c,c->cs);push(b,c,0x01E3u);c->cs=rd16(b,c->cs,0x01E1u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x01E3u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x01E3: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x01E6u;break; /* mov word ptr [bp - 2], ax */
        case 0x01E6: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6F7Fu))));c->ip=0x01E9u;break; /* mov al, byte ptr [0x6f7f] */
        case 0x01E9: (void)arith(c,(uint8_t)c->ax,0x04u,0u,8u,1u);c->ip=0x01EBu;break; /* cmp al, 4 */
        case 0x01EB: if(!(c->flags&0x40u)){c->ip=0x01F8u;}else c->ip=0x01EDu;break; /* jne 0x1f8 */
        case 0x01ED: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x01F0u;break; /* mov ax, word ptr [bp - 6] */
        case 0x01F0: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),0u,16u,0u));c->ip=0x01F3u;break; /* add ax, word ptr [bp - 4] */
        case 0x01F3: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint16_t)(c->ax));c->ip=0x01F6u;break; /* mov word ptr [bp - 9], ax */
        case 0x01F6: c->ip=0x0225u;break; /* jmp 0x225 */
        case 0x01F8: (void)arith(c,(uint8_t)c->ax,0x05u,0u,8u,1u);c->ip=0x01FAu;break; /* cmp al, 5 */
        case 0x01FA: if(!(c->flags&0x40u)){c->ip=0x0207u;}else c->ip=0x01FCu;break; /* jne 0x207 */
        case 0x01FC: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x01FFu;break; /* mov ax, word ptr [bp - 4] */
        case 0x01FF: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)),0u,16u,1u));c->ip=0x0202u;break; /* sub ax, word ptr [bp - 6] */
        case 0x0202: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint16_t)(c->ax));c->ip=0x0205u;break; /* mov word ptr [bp - 9], ax */
        case 0x0205: c->ip=0x0225u;break; /* jmp 0x225 */
        case 0x0207: (void)arith(c,(uint8_t)c->ax,0x06u,0u,8u,1u);c->ip=0x0209u;break; /* cmp al, 6 */
        case 0x0209: if(!(c->flags&0x40u)){c->ip=0x0218u;}else c->ip=0x020Bu;break; /* jne 0x218 */
        case 0x020B: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x020Eu;break; /* mov ax, word ptr [bp - 6] */
        case 0x020E: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0210u;break; /* xor dx, dx */
        case 0x0210: if(div16(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)))){c->ip=0x0210u;return STATUS(DIVIDE);}c->ip=0x0213u;break; /* div word ptr [bp - 4] */
        case 0x0213: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint16_t)(c->ax));c->ip=0x0216u;break; /* mov word ptr [bp - 9], ax */
        case 0x0216: c->ip=0x0225u;break; /* jmp 0x225 */
        case 0x0218: (void)arith(c,(uint8_t)c->ax,0x07u,0u,8u,1u);c->ip=0x021Au;break; /* cmp al, 7 */
        case 0x021A: if(!(c->flags&0x40u)){c->ip=0x0225u;}else c->ip=0x021Cu;break; /* jne 0x225 */
        case 0x021C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x021Fu;break; /* mov ax, word ptr [bp - 6] */
        case 0x021F: mul16(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x0222u;break; /* mul word ptr [bp - 4] */
        case 0x0222: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint16_t)(c->ax));c->ip=0x0225u;break; /* mov word ptr [bp - 9], ax */
        case 0x0225: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x0228u;break; /* push word ptr [bp - 2] */
        case 0x0228: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF7u)));c->ip=0x022Bu;break; /* push word ptr [bp - 9] */
        case 0x022B: push(b,c,c->cs);push(b,c,0x0230u);c->cs=rd16(b,c->cs,0x022Eu);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0230u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x0230: c->sp=(uint16_t)(c->bp);c->ip=0x0232u;break; /* mov sp, bp */
        case 0x0232: c->bp=(uint16_t)(pop(b,c));c->ip=0x0233u;break; /* pop bp */
        case 0x0233: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
