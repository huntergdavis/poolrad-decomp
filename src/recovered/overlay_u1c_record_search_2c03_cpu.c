/* Generated U1C [2C03,2CCF), one case per instruction. See docs/re/OVL_001C_2C03_CPU.md. */
#include "poolrad/recovered/overlay_u1c_record_search_2c03_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_2C03_##s
typedef pr_u1c_2c03_status pr_status_t;
typedef pr_u1c_2c03_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_2c03_env *env;
    pr_u1c_2c03_diagnostic *d;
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

pr_u1c_2c03_status pr_u1c_record_search_2c03_cpu(uint8_t *b, size_t ram_size, pr_u1c_2c03_cpu *c,
                                             const pr_u1c_2c03_env *env, pr_u1c_2c03_diagnostic *d)
{
    pr_u1c_2c03_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x2C03u ||
        c->sp < PR_U1C_2C03_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x2C03: push(b,c,c->bp);c->ip=0x2C04u;break; /* push bp */
        case 0x2C04: c->bp=(uint16_t)(c->sp);c->ip=0x2C06u;break; /* mov bp, sp */
        case 0x2C06: c->sp=(uint16_t)(arith(c,c->sp,0x000Au,0u,16u,1u));c->ip=0x2C09u;break; /* sub sp, 0xa */
        case 0x2C09: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x03u));c->ip=0x2C0Bu;break; /* mov al, 3 */
        case 0x2C0B: push(b,c,c->ax);c->ip=0x2C0Cu;break; /* push ax */
        case 0x2C0C: push(b,c,c->cs);push(b,c,0x2C11u);c->cs=rd16(b,c->cs,0x2C0Fu);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2C11u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x2C11: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x2C13u;break; /* mov al, 1 */
        case 0x2C13: push(b,c,c->ax);c->ip=0x2C14u;break; /* push ax */
        case 0x2C14: push(b,c,c->cs);push(b,c,0x2C19u);c->cs=rd16(b,c->cs,0x2C17u);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2C19u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x2C19: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x2C1Cu;break; /* mov byte ptr [bp - 1], al */
        case 0x2C1C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7087u))));c->ip=0x2C1Fu;break; /* mov al, byte ptr [0x7087] */
        case 0x2C1F: push(b,c,c->ax);c->ip=0x2C20u;break; /* push ax */
        case 0x2C20: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7047u))));c->ip=0x2C23u;break; /* mov al, byte ptr [0x7047] */
        case 0x2C23: push(b,c,c->ax);c->ip=0x2C24u;break; /* push ax */
        case 0x2C24: push(b,c,c->cs);push(b,c,0x2C29u);c->cs=rd16(b,c->cs,0x2C27u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2C29u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x2C29: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint8_t)((uint8_t)c->ax));c->ip=0x2C2Cu;break; /* mov byte ptr [bp - 9], al */
        case 0x2C2C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7088u))));c->ip=0x2C2Fu;break; /* mov al, byte ptr [0x7088] */
        case 0x2C2F: push(b,c,c->ax);c->ip=0x2C30u;break; /* push ax */
        case 0x2C30: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7048u))));c->ip=0x2C33u;break; /* mov al, byte ptr [0x7048] */
        case 0x2C33: push(b,c,c->ax);c->ip=0x2C34u;break; /* push ax */
        case 0x2C34: push(b,c,c->cs);push(b,c,0x2C39u);c->cs=rd16(b,c->cs,0x2C37u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2C39u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x2C39: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint8_t)((uint8_t)c->ax));c->ip=0x2C3Cu;break; /* mov byte ptr [bp - 0xa], al */
        case 0x2C3C: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)(0x01u));c->ip=0x2C40u;break; /* mov byte ptr [bp - 2], 1 */
        case 0x2C40: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFDu),(uint8_t)(0x00u));c->ip=0x2C44u;break; /* mov byte ptr [bp - 3], 0 */
        case 0x2C44: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D96u)));c->ip=0x2C47u;break; /* mov ax, word ptr [0x5d96] */
        case 0x2C47: c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D98u)));c->ip=0x2C4Bu;break; /* mov dx, word ptr [0x5d98] */
        case 0x2C4B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint16_t)(c->ax));c->ip=0x2C4Eu;break; /* mov word ptr [bp - 7], ax */
        case 0x2C4E: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint16_t)(c->dx));c->ip=0x2C51u;break; /* mov word ptr [bp - 5], dx */
        case 0x2C51: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF9u)));c->ip=0x2C54u;break; /* mov ax, word ptr [bp - 7] */
        case 0x2C54: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0xFFFBu))),16u));c->ip=0x2C57u;break; /* or ax, word ptr [bp - 5] */
        case 0x2C57: if((c->flags&0x40u)){c->ip=0x2CA9u;}else c->ip=0x2C59u;break; /* je 0x2ca9 */
        case 0x2C59: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF8u)),0x00u,0u,8u,1u);c->ip=0x2C5Du;break; /* cmp byte ptr [bp - 8], 0 */
        case 0x2C5D: if(!(c->flags&0x40u)){c->ip=0x2CA9u;}else c->ip=0x2C5Fu;break; /* jne 0x2ca9 */
        case 0x2C5F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x2C62u;break; /* mov al, byte ptr [bp - 2] */
        case 0x2C62: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x2C64u;break; /* xor ah, ah */
        case 0x2C64: {uint16_t o=(uint16_t)(c->bp+0xFFF9u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2C67u;break; /* les di, ptr [bp - 7] */
        case 0x2C67: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x2C69u;break; /* add di, ax */
        case 0x2C69: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x2C6Du;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x2C6D: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu)),0u,8u,1u);c->ip=0x2C70u;break; /* cmp al, byte ptr [bp - 1] */
        case 0x2C70: if(!(c->flags&0x40u)){c->ip=0x2C78u;}else c->ip=0x2C72u;break; /* jne 0x2c78 */
        case 0x2C72: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint8_t)(0x01u));c->ip=0x2C76u;break; /* mov byte ptr [bp - 8], 1 */
        case 0x2C76: c->ip=0x2C8Bu;break; /* jmp 0x2c8b */
        case 0x2C78: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0x51u,0u,8u,1u);c->ip=0x2C7Cu;break; /* cmp byte ptr [bp - 2], 0x51 */
        case 0x2C7C: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x2C83u;}else c->ip=0x2C7Eu;break; /* ja 0x2c83 */
        case 0x2C7E: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),8u,0u)));c->ip=0x2C81u;break; /* inc byte ptr [bp - 2] */
        case 0x2C81: c->ip=0x2C8Bu;break; /* jmp 0x2c8b */
        case 0x2C83: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)(0xFFu));c->ip=0x2C87u;break; /* mov byte ptr [bp - 2], 0xff */
        case 0x2C87: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint8_t)(0x01u));c->ip=0x2C8Bu;break; /* mov byte ptr [bp - 8], 1 */
        case 0x2C8B: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF8u)),0x00u,0u,8u,1u);c->ip=0x2C8Fu;break; /* cmp byte ptr [bp - 8], 0 */
        case 0x2C8F: if((c->flags&0x40u)){c->ip=0x2C5Fu;}else c->ip=0x2C91u;break; /* je 0x2c5f */
        case 0x2C91: {uint16_t o=(uint16_t)(c->bp+0xFFF9u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2C94u;break; /* les di, ptr [bp - 7] */
        case 0x2C94: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0104u)));c->ip=0x2C99u;break; /* mov ax, word ptr es:[di + 0x104] */
        case 0x2C99: c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0106u)));c->ip=0x2C9Eu;break; /* mov dx, word ptr es:[di + 0x106] */
        case 0x2C9E: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint16_t)(c->ax));c->ip=0x2CA1u;break; /* mov word ptr [bp - 7], ax */
        case 0x2CA1: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint16_t)(c->dx));c->ip=0x2CA4u;break; /* mov word ptr [bp - 5], dx */
        case 0x2CA4: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFDu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu)),8u,0u)));c->ip=0x2CA7u;break; /* inc byte ptr [bp - 3] */
        case 0x2CA7: c->ip=0x2C51u;break; /* jmp 0x2c51 */
        case 0x2CA9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF7u))));c->ip=0x2CACu;break; /* mov al, byte ptr [bp - 9] */
        case 0x2CAC: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x2CAEu;break; /* xor ah, ah */
        case 0x2CAE: push(b,c,c->ax);c->ip=0x2CAFu;break; /* push ax */
        case 0x2CAF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x2CB2u;break; /* mov al, byte ptr [bp - 2] */
        case 0x2CB2: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x2CB4u;break; /* xor ah, ah */
        case 0x2CB4: push(b,c,c->ax);c->ip=0x2CB5u;break; /* push ax */
        case 0x2CB5: push(b,c,c->cs);push(b,c,0x2CBAu);c->cs=rd16(b,c->cs,0x2CB8u);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2CBAu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x2CBA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF6u))));c->ip=0x2CBDu;break; /* mov al, byte ptr [bp - 0xa] */
        case 0x2CBD: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x2CBFu;break; /* xor ah, ah */
        case 0x2CBF: push(b,c,c->ax);c->ip=0x2CC0u;break; /* push ax */
        case 0x2CC0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu))));c->ip=0x2CC3u;break; /* mov al, byte ptr [bp - 3] */
        case 0x2CC3: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x2CC5u;break; /* xor ah, ah */
        case 0x2CC5: push(b,c,c->ax);c->ip=0x2CC6u;break; /* push ax */
        case 0x2CC6: push(b,c,c->cs);push(b,c,0x2CCBu);c->cs=rd16(b,c->cs,0x2CC9u);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2CCBu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x2CCB: c->sp=(uint16_t)(c->bp);c->ip=0x2CCDu;break; /* mov sp, bp */
        case 0x2CCD: c->bp=(uint16_t)(pop(b,c));c->ip=0x2CCEu;break; /* pop bp */
        case 0x2CCE: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
