/* START.EXE resident 0464:0D71 sprite compositor, raw CPU (docs/re/RES_0464_SPRITE_0D71_CPU.md).
 * One case per original instruction; operands are reread from the bus in source order. */
#include "poolrad/recovered/resident_0464_sprite_0d71_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include "poolrad/recovered/system_longmul_0a5b_cpu.h"
#include <string.h>
#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)
#define STATUS(s) PR_R0464_SPRITE_CPU_##s
typedef pr_r0464_sprite_cpu_status pr_status_t;
static size_t physical(uint16_t seg, uint16_t off) { return (((size_t)seg << 4u) + off) & MASK; }
static uint16_t word_at(uint8_t *b, size_t at)
{
    return (uint16_t)(b[at] | ((uint16_t)b[(at + 1u) & MASK] << 8u));
}
static uint8_t rd8(uint8_t *b, uint16_t seg, uint16_t off) { return b[physical(seg, off)]; }
static uint16_t rd16(uint8_t *b, uint16_t seg, uint16_t off) { return word_at(b, physical(seg, off)); }
static void wr8(uint8_t *b, uint16_t seg, uint16_t off, uint8_t v) { b[physical(seg, off)] = v; }
static void wr16(uint8_t *b, uint16_t seg, uint16_t off, uint16_t v)
{
    size_t at = physical(seg, off);
    b[at] = (uint8_t)v; b[(at + 1u) & MASK] = (uint8_t)(v >> 8u);
}
static void push(uint8_t *b, pr_r0464_sprite_cpu *c, uint16_t v) { c->sp = (uint16_t)(c->sp - 2u); wr16(b, c->ss, c->sp, v); }
static uint16_t pop(uint8_t *b, pr_r0464_sprite_cpu *c) { uint16_t v = rd16(b, c->ss, c->sp); c->sp = (uint16_t)(c->sp + 2u); return v; }
static void szp(pr_r0464_sprite_cpu *c, uint16_t r, unsigned bits)
{
    uint8_t p = (uint8_t)r;
    p ^= (uint8_t)(p >> 4u); p ^= (uint8_t)(p >> 2u); p ^= (uint8_t)(p >> 1u);
    if ((p & 1u) == 0u) c->flags |= 0x04u;
    if ((r & (bits == 8u ? 0xFFu : 0xFFFFu)) == 0u) c->flags |= 0x40u;
    if (r & (bits == 8u ? 0x80u : 0x8000u)) c->flags |= 0x80u;
}
static uint16_t arith(pr_r0464_sprite_cpu *c, uint16_t l, uint16_t r, unsigned carry, unsigned bits, unsigned sub)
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
static uint16_t logic(pr_r0464_sprite_cpu *c, uint16_t v, unsigned bits)
{
    v = (uint16_t)(v & (bits == 8u ? 0xFFu : 0xFFFFu)); c->flags &= (uint16_t)~0x08D5u; szp(c, v, bits); return v;
}
static uint16_t incdec(pr_r0464_sprite_cpu *c, uint16_t v, unsigned bits, unsigned dec)
{
    uint16_t cf = c->flags & 1u; v = arith(c, v, 1u, 0u, bits, dec);
    c->flags = (uint16_t)((c->flags & ~1u) | cf); return v;
}
/* SHL/SHR, count masked to 5 bits; a zero count changes nothing. CF is the last bit out; OF is
 * MSB(v<<(n-1)) ^ MSB(result) for SHL and MSB(v>>(n-1)) ^ MSB(result) for SHR (architectural for n=1,
 * Unicorn's rule otherwise); AF := 0 (Unicorn). The report in the doc shows where these are observed. */
static uint16_t shift(pr_r0464_sprite_cpu *c, uint16_t v, uint8_t n, unsigned bits, unsigned right)
{
    uint32_t mask = bits == 8u ? 0xFFu : 0xFFFFu, sign = bits == 8u ? 0x80u : 0x8000u, pre, res;
    n &= 0x1Fu;
    if (n == 0u) return v;
    v = (uint16_t)(v & mask);
    pre = right ? ((uint32_t)v >> (n - 1u)) : (((uint32_t)v << (n - 1u)) & mask);
    res = right ? (pre >> 1u) : ((pre << 1u) & mask);
    c->flags &= (uint16_t)~0x08D5u;
    c->flags |= 0x10u; /* pinned: AF = (count & 1Fh) != 0 */
    if (right ? (pre & 1u) : (pre & sign)) c->flags |= 1u;
    if ((pre ^ res) & sign) c->flags |= 0x800u;
    szp(c, (uint16_t)res, bits); return (uint16_t)res;
}
/* MUL r/m16: DX:AX := AX * src; CF = OF = (DX != 0); SF/ZF/PF from AX (PF from its low byte); AF := 0. */
static void mul16(pr_r0464_sprite_cpu *c, uint16_t src)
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
static int call_longmul(uint8_t *b, pr_r0464_sprite_cpu *c, pr_r0464_sprite_cpu_diagnostic *diag)
{
    pr_system_longmul_cpu inner;
    _Static_assert(sizeof inner == sizeof *c, "CPU layout");
    memcpy(&inner, c, sizeof inner);
    const pr_system_longmul_status status = pr_system_longmul_0a5b(b, PR_SYSTEM_LEAF_RAM_SIZE, &inner);
    memcpy(c, &inner, sizeof inner);
    diag->multiply_calls += 1;
    return status != PR_SYSTEM_LONGMUL_RETURNED ? STATUS(CALLEE) : 0;
}

/* The original far-call frame is live for the recovered SYSTEM Move. */
static int call_move(uint8_t *b, pr_r0464_sprite_cpu *c, pr_r0464_sprite_cpu_diagnostic *diag)
{
    pr_system_leaf_cpu inner; int status;
    _Static_assert(sizeof inner == sizeof *c, "CPU layout");
    memcpy(&inner, c, sizeof inner);
    status = (int)pr_system_move_1685(b, PR_SYSTEM_LEAF_RAM_SIZE, &inner);
    memcpy(c, &inner, sizeof inner);
    diag->move_calls += 1; diag->move_status = status;
    return status != 0 ? STATUS(CALLEE) : 0;
}

pr_r0464_sprite_cpu_status pr_r0464_sprite_0d71_cpu(uint8_t *ram, size_t ram_size, pr_r0464_sprite_cpu *c,
                                                 size_t max_loopbacks, pr_r0464_sprite_cpu_diagnostic *d)
{
    pr_r0464_sprite_cpu_diagnostic fallback = {0, 0, -1};
    uint16_t caller; size_t loops = 0;
    if (ram == NULL || c == NULL || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || c->ip != 0x0D71u)
        return STATUS(ARGUMENT);
    pr_r0464_sprite_cpu_diagnostic *dg = d != NULL ? d : &fallback;
    *dg = fallback;
    uint8_t *b = ram;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x0D71: push(b,c,c->bp);c->ip=0x0D72u;break; /* push bp */
        case 0x0D72: c->bp=(uint16_t)(c->sp);c->ip=0x0D74u;break; /* mov bp, sp */
        case 0x0D74: c->sp=(uint16_t)(arith(c,c->sp,0x0024u,0u,16u,1u));c->ip=0x0D77u;break; /* sub sp, 0x24 */
        case 0x0D77: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x000Au)));c->ip=0x0D7Au;break; /* mov ax, word ptr [bp + 0xa] */
        case 0x0D7A: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0x000Cu))),16u));c->ip=0x0D7Du;break; /* or ax, word ptr [bp + 0xc] */
        case 0x0D7D: if((c->flags&0x40u)){c->ip=0x0D87u;}else c->ip=0x0D7Fu;break; /* je 0xd87 */
        case 0x0D7F: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x0D82u;break; /* mov ax, word ptr [bp + 6] */
        case 0x0D82: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0x0008u))),16u));c->ip=0x0D85u;break; /* or ax, word ptr [bp + 8] */
        case 0x0D85: if(!(c->flags&0x40u)){c->ip=0x0D8Au;}else c->ip=0x0D87u;break; /* jne 0xd8a */
        case 0x0D87: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x0D8A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Eu))));c->ip=0x0D8Du;break; /* mov al, byte ptr [bp + 0xe] */
        case 0x0D8D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0x01u),8u)));c->ip=0x0D8Fu;break; /* and al, 1 */
        case 0x0D8F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->ax),8u)));c->ip=0x0D91u;break; /* or al, al */
        case 0x0D91: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0DA0u;}else c->ip=0x0D93u;break; /* jbe 0xda0 */
        case 0x0D93: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0D96u;break; /* les di, ptr [bp + 0xa] */
        case 0x0D96: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x0D9Au;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x0D9A: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x0D9Eu;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x0D9E: if(!(c->flags&0x40u)){c->ip=0x0DA4u;}else c->ip=0x0DA0u;break; /* jne 0xda4 */
        case 0x0DA0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x00u));c->ip=0x0DA2u;break; /* mov al, 0 */
        case 0x0DA2: c->ip=0x0DA6u;break; /* jmp 0xda6 */
        case 0x0DA4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x0DA6u;break; /* mov al, 1 */
        case 0x0DA6: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE0u),(uint8_t)((uint8_t)c->ax));c->ip=0x0DA9u;break; /* mov byte ptr [bp - 0x20], al */
        case 0x0DA9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Eu))));c->ip=0x0DACu;break; /* mov al, byte ptr [bp + 0xe] */
        case 0x0DAC: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0x04u),8u)));c->ip=0x0DAEu;break; /* and al, 4 */
        case 0x0DAE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->ax),8u)));c->ip=0x0DB0u;break; /* or al, al */
        case 0x0DB0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x00u));c->ip=0x0DB2u;break; /* mov al, 0 */
        case 0x0DB2: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0DB5u;}else c->ip=0x0DB4u;break; /* jbe 0xdb5 */
        case 0x0DB4: c->ax=(uint16_t)(incdec(c,c->ax,16u,0u));c->ip=0x0DB5u;break; /* inc ax */
        case 0x0DB5: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDFu),(uint8_t)((uint8_t)c->ax));c->ip=0x0DB8u;break; /* mov byte ptr [bp - 0x21], al */
        case 0x0DB8: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x5370u)),0x00u,0u,8u,1u);c->ip=0x0DBDu;break; /* cmp byte ptr [0x5370], 0 */
        case 0x0DBD: if(!(c->flags&0x40u)){c->ip=0x0DC2u;}else c->ip=0x0DBFu;break; /* jne 0xdc2 */
        case 0x0DBF: c->ip=0x0FCAu;break; /* jmp 0xfca */
        case 0x0DC2: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0014u)),0x0000u,0u,16u,1u);c->ip=0x0DC6u;break; /* cmp word ptr [bp + 0x14], 0 */
        case 0x0DC6: if((((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x0DE9u;}else c->ip=0x0DC8u;break; /* jge 0xde9 */
        case 0x0DC8: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0014u)));c->ip=0x0DCBu;break; /* mov ax, word ptr [bp + 0x14] */
        case 0x0DCB: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0DCCu;break; /* cdq  */
        case 0x0DCC: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->dx),16u));c->ip=0x0DCEu;break; /* xor ax, dx */
        case 0x0DCE: c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,1u));c->ip=0x0DD0u;break; /* sub ax, dx */
        case 0x0DD0: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x0DD3u;break; /* mov word ptr [bp - 2], ax */
        case 0x0DD3: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x0DD6u;break; /* mov ax, word ptr [bp - 2] */
        case 0x0DD6: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0DD9u;break; /* les di, ptr [bp + 0xa] */
        case 0x0DD9: (void)arith(c,c->ax,rd16(b,c->es,(uint16_t)(c->di+0x0002u)),0u,16u,1u);c->ip=0x0DDDu;break; /* cmp ax, word ptr es:[di + 2] */
        case 0x0DDD: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0DE2u;}else c->ip=0x0DDFu;break; /* jbe 0xde2 */
        case 0x0DDF: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x0DE2: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0DE4u;break; /* xor ax, ax */
        case 0x0DE4: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x0DE7u;break; /* mov word ptr [bp - 6], ax */
        case 0x0DE7: c->ip=0x0E03u;break; /* jmp 0xe03 */
        case 0x0DE9: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0DEBu;break; /* xor ax, ax */
        case 0x0DEB: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x0DEEu;break; /* mov word ptr [bp - 2], ax */
        case 0x0DEE: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0014u)));c->ip=0x0DF1u;break; /* mov ax, word ptr [bp + 0x14] */
        case 0x0DF1: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x0DF4u;break; /* mov word ptr [bp - 6], ax */
        case 0x0DF4: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x0DF7u;break; /* mov ax, word ptr [bp - 6] */
        case 0x0DF7: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0DFAu;break; /* les di, ptr [bp + 6] */
        case 0x0DFA: (void)arith(c,c->ax,rd16(b,c->es,(uint16_t)(c->di+0x0002u)),0u,16u,1u);c->ip=0x0DFEu;break; /* cmp ax, word ptr es:[di + 2] */
        case 0x0DFE: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0E03u;}else c->ip=0x0E00u;break; /* jbe 0xe03 */
        case 0x0E00: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x0E03: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0E06u;break; /* les di, ptr [bp + 0xa] */
        case 0x0E06: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0E0Au;break; /* mov ax, word ptr es:[di + 2] */
        case 0x0E0A: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0E0Cu;break; /* xor dx, dx */
        case 0x0E0C: c->cx=(uint16_t)(c->ax);c->ip=0x0E0Eu;break; /* mov cx, ax */
        case 0x0E0E: c->bx=(uint16_t)(c->dx);c->ip=0x0E10u;break; /* mov bx, dx */
        case 0x0E10: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0014u)));c->ip=0x0E13u;break; /* mov ax, word ptr [bp + 0x14] */
        case 0x0E13: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0E14u;break; /* cdq  */
        case 0x0E14: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,0u));c->ip=0x0E16u;break; /* add ax, cx */
        case 0x0E16: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,0u));c->ip=0x0E18u;break; /* adc dx, bx */
        case 0x0E18: c->cx=(uint16_t)(c->ax);c->ip=0x0E1Au;break; /* mov cx, ax */
        case 0x0E1A: c->bx=(uint16_t)(c->dx);c->ip=0x0E1Cu;break; /* mov bx, dx */
        case 0x0E1C: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0E1Fu;break; /* les di, ptr [bp + 6] */
        case 0x0E1F: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0E23u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x0E23: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0E25u;break; /* xor dx, dx */
        case 0x0E25: (void)arith(c,c->dx,c->bx,0u,16u,1u);c->ip=0x0E27u;break; /* cmp dx, bx */
        case 0x0E27: if((((c->flags>>7)&1u)!=((c->flags>>11)&1u))){c->ip=0x0E2Fu;}else c->ip=0x0E29u;break; /* jl 0xe2f */
        case 0x0E29: if((!(c->flags&0x40u)&&((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x0E6Eu;}else c->ip=0x0E2Bu;break; /* jg 0xe6e */
        case 0x0E2B: (void)arith(c,c->ax,c->cx,0u,16u,1u);c->ip=0x0E2Du;break; /* cmp ax, cx */
        case 0x0E2D: if(!(c->flags&1u)){c->ip=0x0E6Eu;}else c->ip=0x0E2Fu;break; /* jae 0xe6e */
        case 0x0E2F: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0E32u;break; /* les di, ptr [bp + 6] */
        case 0x0E32: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0E36u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x0E36: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0E38u;break; /* xor dx, dx */
        case 0x0E38: push(b,c,c->dx);c->ip=0x0E39u;break; /* push dx */
        case 0x0E39: push(b,c,c->ax);c->ip=0x0E3Au;break; /* push ax */
        case 0x0E3A: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0E3Du;break; /* les di, ptr [bp + 0xa] */
        case 0x0E3D: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0E41u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x0E41: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0E43u;break; /* xor dx, dx */
        case 0x0E43: c->cx=(uint16_t)(c->ax);c->ip=0x0E45u;break; /* mov cx, ax */
        case 0x0E45: c->bx=(uint16_t)(c->dx);c->ip=0x0E47u;break; /* mov bx, dx */
        case 0x0E47: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0014u)));c->ip=0x0E4Au;break; /* mov ax, word ptr [bp + 0x14] */
        case 0x0E4A: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0E4Bu;break; /* cdq  */
        case 0x0E4B: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,0u));c->ip=0x0E4Du;break; /* add ax, cx */
        case 0x0E4D: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,0u));c->ip=0x0E4Fu;break; /* adc dx, bx */
        case 0x0E4F: c->cx=(uint16_t)(pop(b,c));c->ip=0x0E50u;break; /* pop cx */
        case 0x0E50: c->bx=(uint16_t)(pop(b,c));c->ip=0x0E51u;break; /* pop bx */
        case 0x0E51: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,1u));c->ip=0x0E53u;break; /* sub ax, cx */
        case 0x0E53: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,1u));c->ip=0x0E55u;break; /* sbb dx, bx */
        case 0x0E55: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x0E58u;break; /* mov word ptr [bp - 4], ax */
        case 0x0E58: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x0E5Bu;break; /* mov ax, word ptr [bp - 4] */
        case 0x0E5B: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0E5Eu;break; /* les di, ptr [bp + 0xa] */
        case 0x0E5E: (void)arith(c,c->ax,rd16(b,c->es,(uint16_t)(c->di+0x0002u)),0u,16u,1u);c->ip=0x0E62u;break; /* cmp ax, word ptr es:[di + 2] */
        case 0x0E62: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0E67u;}else c->ip=0x0E64u;break; /* jbe 0xe67 */
        case 0x0E64: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x0E67: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0E69u;break; /* xor ax, ax */
        case 0x0E69: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x0E6Cu;break; /* mov word ptr [bp - 8], ax */
        case 0x0E6C: c->ip=0x0EABu;break; /* jmp 0xeab */
        case 0x0E6E: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0E70u;break; /* xor ax, ax */
        case 0x0E70: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x0E73u;break; /* mov word ptr [bp - 4], ax */
        case 0x0E73: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0E76u;break; /* les di, ptr [bp + 0xa] */
        case 0x0E76: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0E7Au;break; /* mov ax, word ptr es:[di + 2] */
        case 0x0E7A: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0E7Cu;break; /* xor dx, dx */
        case 0x0E7C: c->cx=(uint16_t)(c->ax);c->ip=0x0E7Eu;break; /* mov cx, ax */
        case 0x0E7E: c->bx=(uint16_t)(c->dx);c->ip=0x0E80u;break; /* mov bx, dx */
        case 0x0E80: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0014u)));c->ip=0x0E83u;break; /* mov ax, word ptr [bp + 0x14] */
        case 0x0E83: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0E84u;break; /* cdq  */
        case 0x0E84: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,0u));c->ip=0x0E86u;break; /* add ax, cx */
        case 0x0E86: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,0u));c->ip=0x0E88u;break; /* adc dx, bx */
        case 0x0E88: c->cx=(uint16_t)(c->ax);c->ip=0x0E8Au;break; /* mov cx, ax */
        case 0x0E8A: c->bx=(uint16_t)(c->dx);c->ip=0x0E8Cu;break; /* mov bx, dx */
        case 0x0E8C: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0E8Fu;break; /* les di, ptr [bp + 6] */
        case 0x0E8F: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0E93u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x0E93: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0E95u;break; /* xor dx, dx */
        case 0x0E95: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,1u));c->ip=0x0E97u;break; /* sub ax, cx */
        case 0x0E97: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,1u));c->ip=0x0E99u;break; /* sbb dx, bx */
        case 0x0E99: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x0E9Cu;break; /* mov word ptr [bp - 8], ax */
        case 0x0E9C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x0E9Fu;break; /* mov ax, word ptr [bp - 8] */
        case 0x0E9F: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0EA2u;break; /* les di, ptr [bp + 6] */
        case 0x0EA2: (void)arith(c,c->ax,rd16(b,c->es,(uint16_t)(c->di+0x0002u)),0u,16u,1u);c->ip=0x0EA6u;break; /* cmp ax, word ptr es:[di + 2] */
        case 0x0EA6: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0EABu;}else c->ip=0x0EA8u;break; /* jbe 0xeab */
        case 0x0EA8: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x0EAB: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x0012u)),0x0000u,0u,16u,1u);c->ip=0x0EAFu;break; /* cmp word ptr [bp + 0x12], 0 */
        case 0x0EAF: if((((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x0F23u;}else c->ip=0x0EB1u;break; /* jge 0xf23 */
        case 0x0EB1: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0EB4u;break; /* les di, ptr [bp + 0xa] */
        case 0x0EB4: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0EB8u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x0EB8: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0EBAu;break; /* xor dx, dx */
        case 0x0EBA: c->cx=(uint16_t)(c->ax);c->ip=0x0EBCu;break; /* mov cx, ax */
        case 0x0EBC: c->bx=(uint16_t)(c->dx);c->ip=0x0EBEu;break; /* mov bx, dx */
        case 0x0EBE: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0012u)));c->ip=0x0EC1u;break; /* mov ax, word ptr [bp + 0x12] */
        case 0x0EC1: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0EC2u;break; /* cdq  */
        case 0x0EC2: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->dx),16u));c->ip=0x0EC4u;break; /* xor ax, dx */
        case 0x0EC4: c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,1u));c->ip=0x0EC6u;break; /* sub ax, dx */
        case 0x0EC6: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0EC7u;break; /* cdq  */
        case 0x0EC7: push(b,c,c->cs);push(b,c,0x0ECCu);c->cs=rd16(b,c->cs,0x0ECAu);c->ip=0x0A5Bu;{int s=call_longmul(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0ECCu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xa5b */
        case 0x0ECC: c->cx=(uint16_t)(0x0008u);c->ip=0x0ECFu;break; /* mov cx, 8 */
        case 0x0ECF: c->bx=(uint16_t)(logic(c,(uint16_t)(c->bx^c->bx),16u));c->ip=0x0ED1u;break; /* xor bx, bx */
        case 0x0ED1: push(b,c,c->cs);push(b,c,0x0ED6u);c->cs=rd16(b,c->cs,0x0ED4u);c->ip=0x0A5Bu;{int s=call_longmul(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0ED6u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xa5b */
        case 0x0ED6: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(c->ax));c->ip=0x0ED9u;break; /* mov word ptr [bp - 0x10], ax */
        case 0x0ED9: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0EDBu;break; /* xor ax, ax */
        case 0x0EDB: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(c->ax));c->ip=0x0EDEu;break; /* mov word ptr [bp - 0x12], ax */
        case 0x0EDE: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0EE0u;break; /* xor ax, ax */
        case 0x0EE0: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE3u),(uint16_t)(c->ax));c->ip=0x0EE3u;break; /* mov word ptr [bp - 0x1d], ax */
        case 0x0EE3: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0012u)));c->ip=0x0EE6u;break; /* mov ax, word ptr [bp + 0x12] */
        case 0x0EE6: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0EE7u;break; /* cdq  */
        case 0x0EE7: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->dx),16u));c->ip=0x0EE9u;break; /* xor ax, dx */
        case 0x0EE9: c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,1u));c->ip=0x0EEBu;break; /* sub ax, dx */
        case 0x0EEB: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0EEDu;break; /* mov cl, 3 */
        case 0x0EED: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x0EEFu;break; /* shl ax, cl */
        case 0x0EEF: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0EF0u;break; /* cdq  */
        case 0x0EF0: c->cx=(uint16_t)(c->ax);c->ip=0x0EF2u;break; /* mov cx, ax */
        case 0x0EF2: c->bx=(uint16_t)(c->dx);c->ip=0x0EF4u;break; /* mov bx, dx */
        case 0x0EF4: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0EF7u;break; /* les di, ptr [bp + 0xa] */
        case 0x0EF7: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0EFAu;break; /* mov ax, word ptr es:[di] */
        case 0x0EFA: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0EFBu;break; /* dec ax */
        case 0x0EFB: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0EFDu;break; /* xor dx, dx */
        case 0x0EFD: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,1u));c->ip=0x0EFFu;break; /* sub ax, cx */
        case 0x0EFF: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,1u));c->ip=0x0F01u;break; /* sbb dx, bx */
        case 0x0F01: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint16_t)(c->ax));c->ip=0x0F04u;break; /* mov word ptr [bp - 0x16], ax */
        case 0x0F04: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0F07u;break; /* les di, ptr [bp + 0xa] */
        case 0x0F07: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x0F0Bu;break; /* mov ax, word ptr es:[di + 0x11] */
        case 0x0F0B: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0F0Cu;break; /* dec ax */
        case 0x0F0C: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),0u,16u,1u);c->ip=0x0F0Fu;break; /* cmp ax, word ptr [bp - 0x10] */
        case 0x0F0F: if((c->flags&1u)){c->ip=0x0F1Du;}else c->ip=0x0F11u;break; /* jb 0xf1d */
        case 0x0F11: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0F14u;break; /* les di, ptr [bp + 0xa] */
        case 0x0F14: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0F17u;break; /* mov ax, word ptr es:[di] */
        case 0x0F17: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0F18u;break; /* dec ax */
        case 0x0F18: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEAu)),0u,16u,1u);c->ip=0x0F1Bu;break; /* cmp ax, word ptr [bp - 0x16] */
        case 0x0F1B: if(!(c->flags&1u)){c->ip=0x0F20u;}else c->ip=0x0F1Du;break; /* jae 0xf20 */
        case 0x0F1D: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x0F20: c->ip=0x0FC8u;break; /* jmp 0xfc8 */
        case 0x0F23: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0F25u;break; /* xor ax, ax */
        case 0x0F25: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(c->ax));c->ip=0x0F28u;break; /* mov word ptr [bp - 0x10], ax */
        case 0x0F28: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0012u)));c->ip=0x0F2Bu;break; /* mov ax, word ptr [bp + 0x12] */
        case 0x0F2B: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0F2Du;break; /* mov cl, 3 */
        case 0x0F2D: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x0F2Fu;break; /* shl ax, cl */
        case 0x0F2F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE3u),(uint16_t)(c->ax));c->ip=0x0F32u;break; /* mov word ptr [bp - 0x1d], ax */
        case 0x0F32: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x0F35u;break; /* mov ax, word ptr [bp - 0x1d] */
        case 0x0F35: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0F38u;break; /* les di, ptr [bp + 6] */
        case 0x0F38: mul16(c,rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0F3Cu;break; /* mul word ptr es:[di + 2] */
        case 0x0F3C: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(c->ax));c->ip=0x0F3Fu;break; /* mov word ptr [bp - 0x12], ax */
        case 0x0F3F: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0F42u;break; /* les di, ptr [bp + 0xa] */
        case 0x0F42: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0F45u;break; /* mov ax, word ptr es:[di] */
        case 0x0F45: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0F46u;break; /* dec ax */
        case 0x0F46: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint16_t)(c->ax));c->ip=0x0F49u;break; /* mov word ptr [bp - 0x16], ax */
        case 0x0F49: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0F4Cu;break; /* les di, ptr [bp + 0xa] */
        case 0x0F4C: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0F4Fu;break; /* mov ax, word ptr es:[di] */
        case 0x0F4F: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0F51u;break; /* xor dx, dx */
        case 0x0F51: push(b,c,c->dx);c->ip=0x0F52u;break; /* push dx */
        case 0x0F52: push(b,c,c->ax);c->ip=0x0F53u;break; /* push ax */
        case 0x0F53: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0012u)));c->ip=0x0F56u;break; /* mov ax, word ptr [bp + 0x12] */
        case 0x0F56: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0F58u;break; /* mov cl, 3 */
        case 0x0F58: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x0F5Au;break; /* shl ax, cl */
        case 0x0F5A: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0F5Bu;break; /* cdq  */
        case 0x0F5B: c->cx=(uint16_t)(pop(b,c));c->ip=0x0F5Cu;break; /* pop cx */
        case 0x0F5C: c->bx=(uint16_t)(pop(b,c));c->ip=0x0F5Du;break; /* pop bx */
        case 0x0F5D: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,0u));c->ip=0x0F5Fu;break; /* add ax, cx */
        case 0x0F5F: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,0u));c->ip=0x0F61u;break; /* adc dx, bx */
        case 0x0F61: c->cx=(uint16_t)(c->ax);c->ip=0x0F63u;break; /* mov cx, ax */
        case 0x0F63: c->bx=(uint16_t)(c->dx);c->ip=0x0F65u;break; /* mov bx, dx */
        case 0x0F65: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0F68u;break; /* les di, ptr [bp + 6] */
        case 0x0F68: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0F6Bu;break; /* mov ax, word ptr es:[di] */
        case 0x0F6B: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0F6Du;break; /* xor dx, dx */
        case 0x0F6D: (void)arith(c,c->dx,c->bx,0u,16u,1u);c->ip=0x0F6Fu;break; /* cmp dx, bx */
        case 0x0F6F: if((((c->flags>>7)&1u)!=((c->flags>>11)&1u))){c->ip=0x0F77u;}else c->ip=0x0F71u;break; /* jl 0xf77 */
        case 0x0F71: if((!(c->flags&0x40u)&&((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x0F95u;}else c->ip=0x0F73u;break; /* jg 0xf95 */
        case 0x0F73: (void)arith(c,c->ax,c->cx,0u,16u,1u);c->ip=0x0F75u;break; /* cmp ax, cx */
        case 0x0F75: if(!(c->flags&1u)){c->ip=0x0F95u;}else c->ip=0x0F77u;break; /* jae 0xf95 */
        case 0x0F77: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0012u)));c->ip=0x0F7Au;break; /* mov ax, word ptr [bp + 0x12] */
        case 0x0F7A: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0F7Cu;break; /* mov cl, 3 */
        case 0x0F7C: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x0F7Eu;break; /* shl ax, cl */
        case 0x0F7E: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x0F7Fu;break; /* cdq  */
        case 0x0F7F: c->cx=(uint16_t)(c->ax);c->ip=0x0F81u;break; /* mov cx, ax */
        case 0x0F81: c->bx=(uint16_t)(c->dx);c->ip=0x0F83u;break; /* mov bx, dx */
        case 0x0F83: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0F86u;break; /* les di, ptr [bp + 6] */
        case 0x0F86: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0F89u;break; /* mov ax, word ptr es:[di] */
        case 0x0F89: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0F8Au;break; /* dec ax */
        case 0x0F8A: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0F8Cu;break; /* xor dx, dx */
        case 0x0F8C: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,1u));c->ip=0x0F8Eu;break; /* sub ax, cx */
        case 0x0F8E: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,1u));c->ip=0x0F90u;break; /* sbb dx, bx */
        case 0x0F90: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint16_t)(c->ax));c->ip=0x0F93u;break; /* mov word ptr [bp - 0x16], ax */
        case 0x0F93: c->ip=0x0F9Fu;break; /* jmp 0xf9f */
        case 0x0F95: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0F98u;break; /* les di, ptr [bp + 0xa] */
        case 0x0F98: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0F9Bu;break; /* mov ax, word ptr es:[di] */
        case 0x0F9B: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0F9Cu;break; /* dec ax */
        case 0x0F9C: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint16_t)(c->ax));c->ip=0x0F9Fu;break; /* mov word ptr [bp - 0x16], ax */
        case 0x0F9F: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0FA2u;break; /* les di, ptr [bp + 0xa] */
        case 0x0FA2: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x0FA6u;break; /* mov ax, word ptr es:[di + 0x11] */
        case 0x0FA6: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0FA7u;break; /* dec ax */
        case 0x0FA7: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),0u,16u,1u);c->ip=0x0FAAu;break; /* cmp ax, word ptr [bp - 0x10] */
        case 0x0FAA: if((c->flags&1u)){c->ip=0x0FC5u;}else c->ip=0x0FACu;break; /* jb 0xfc5 */
        case 0x0FAC: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0FAFu;break; /* les di, ptr [bp + 6] */
        case 0x0FAF: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x0FB3u;break; /* mov ax, word ptr es:[di + 0x11] */
        case 0x0FB3: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0FB4u;break; /* dec ax */
        case 0x0FB4: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),0u,16u,1u);c->ip=0x0FB7u;break; /* cmp ax, word ptr [bp - 0x12] */
        case 0x0FB7: if((c->flags&1u)){c->ip=0x0FC5u;}else c->ip=0x0FB9u;break; /* jb 0xfc5 */
        case 0x0FB9: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0FBCu;break; /* les di, ptr [bp + 0xa] */
        case 0x0FBC: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0FBFu;break; /* mov ax, word ptr es:[di] */
        case 0x0FBF: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0FC0u;break; /* dec ax */
        case 0x0FC0: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEAu)),0u,16u,1u);c->ip=0x0FC3u;break; /* cmp ax, word ptr [bp - 0x16] */
        case 0x0FC3: if(!(c->flags&1u)){c->ip=0x0FC8u;}else c->ip=0x0FC5u;break; /* jae 0xfc8 */
        case 0x0FC5: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x0FC8: c->ip=0x1029u;break; /* jmp 0x1029 */
        case 0x0FCA: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0FCCu;break; /* xor ax, ax */
        case 0x0FCC: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x0FCFu;break; /* mov word ptr [bp - 2], ax */
        case 0x0FCF: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0FD1u;break; /* xor ax, ax */
        case 0x0FD1: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x0FD4u;break; /* mov word ptr [bp - 4], ax */
        case 0x0FD4: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0FD6u;break; /* xor ax, ax */
        case 0x0FD6: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(c->ax));c->ip=0x0FD9u;break; /* mov word ptr [bp - 0x10], ax */
        case 0x0FD9: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0012u)));c->ip=0x0FDCu;break; /* mov ax, word ptr [bp + 0x12] */
        case 0x0FDC: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x03u));c->ip=0x0FDEu;break; /* mov cl, 3 */
        case 0x0FDE: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x0FE0u;break; /* shl ax, cl */
        case 0x0FE0: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE3u),(uint16_t)(c->ax));c->ip=0x0FE3u;break; /* mov word ptr [bp - 0x1d], ax */
        case 0x0FE3: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x0FE6u;break; /* mov ax, word ptr [bp - 0x1d] */
        case 0x0FE6: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0FE9u;break; /* les di, ptr [bp + 6] */
        case 0x0FE9: mul16(c,rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0FEDu;break; /* mul word ptr es:[di + 2] */
        case 0x0FED: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(c->ax));c->ip=0x0FF0u;break; /* mov word ptr [bp - 0x12], ax */
        case 0x0FF0: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0FF3u;break; /* les di, ptr [bp + 0xa] */
        case 0x0FF3: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0FF6u;break; /* mov ax, word ptr es:[di] */
        case 0x0FF6: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0FF7u;break; /* dec ax */
        case 0x0FF7: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint16_t)(c->ax));c->ip=0x0FFAu;break; /* mov word ptr [bp - 0x16], ax */
        case 0x0FFA: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0014u)));c->ip=0x0FFDu;break; /* mov ax, word ptr [bp + 0x14] */
        case 0x0FFD: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x1000u;break; /* mov word ptr [bp - 6], ax */
        case 0x1000: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1003u;break; /* les di, ptr [bp + 0xa] */
        case 0x1003: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x1007u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x1007: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x1009u;break; /* xor dx, dx */
        case 0x1009: c->cx=(uint16_t)(c->ax);c->ip=0x100Bu;break; /* mov cx, ax */
        case 0x100B: c->bx=(uint16_t)(c->dx);c->ip=0x100Du;break; /* mov bx, dx */
        case 0x100D: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0014u)));c->ip=0x1010u;break; /* mov ax, word ptr [bp + 0x14] */
        case 0x1010: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x1011u;break; /* cdq  */
        case 0x1011: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,0u));c->ip=0x1013u;break; /* add ax, cx */
        case 0x1013: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,0u));c->ip=0x1015u;break; /* adc dx, bx */
        case 0x1015: c->cx=(uint16_t)(c->ax);c->ip=0x1017u;break; /* mov cx, ax */
        case 0x1017: c->bx=(uint16_t)(c->dx);c->ip=0x1019u;break; /* mov bx, dx */
        case 0x1019: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x101Cu;break; /* les di, ptr [bp + 6] */
        case 0x101C: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x1020u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x1020: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x1022u;break; /* xor dx, dx */
        case 0x1022: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,1u));c->ip=0x1024u;break; /* sub ax, cx */
        case 0x1024: c->dx=(uint16_t)(arith(c,c->dx,c->bx,(c->flags&1u),16u,1u));c->ip=0x1026u;break; /* sbb dx, bx */
        case 0x1026: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x1029u;break; /* mov word ptr [bp - 8], ax */
        case 0x1029: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x4A1Eu))));c->ip=0x102Cu;break; /* mov al, byte ptr [0x4a1e] */
        case 0x102C: (void)arith(c,(uint8_t)c->ax,0x00u,0u,8u,1u);c->ip=0x102Eu;break; /* cmp al, 0 */
        case 0x102E: if((c->flags&0x40u)){c->ip=0x1037u;}else c->ip=0x1030u;break; /* je 0x1037 */
        case 0x1030: (void)arith(c,(uint8_t)c->ax,0x02u,0u,8u,1u);c->ip=0x1032u;break; /* cmp al, 2 */
        case 0x1032: if((c->flags&0x40u)){c->ip=0x1037u;}else c->ip=0x1034u;break; /* je 0x1037 */
        case 0x1034: c->ip=0x1271u;break; /* jmp 0x1271 */
        case 0x1037: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x4A1Eu)),0x00u,0u,8u,1u);c->ip=0x103Cu;break; /* cmp byte ptr [0x4a1e], 0 */
        case 0x103C: if(!(c->flags&0x40u)){c->ip=0x10A2u;}else c->ip=0x103Eu;break; /* jne 0x10a2 */
        case 0x103E: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x1041u;break; /* mov ax, word ptr [bp - 6] */
        case 0x1041: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1043u;break; /* shl ax, 1 */
        case 0x1043: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE1u),(uint16_t)(c->ax));c->ip=0x1046u;break; /* mov word ptr [bp - 0x1f], ax */
        case 0x1046: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1049u;break; /* les di, ptr [bp + 0xa] */
        case 0x1049: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x104Du;break; /* mov ax, word ptr es:[di + 2] */
        case 0x104D: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,1u));c->ip=0x1050u;break; /* sub ax, word ptr [bp - 2] */
        case 0x1050: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),0u,16u,1u));c->ip=0x1053u;break; /* sub ax, word ptr [bp - 4] */
        case 0x1053: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1055u;break; /* shl ax, 1 */
        case 0x1055: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF2u),(uint16_t)(c->ax));c->ip=0x1058u;break; /* mov word ptr [bp - 0xe], ax */
        case 0x1058: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x105Bu;break; /* mov ax, word ptr [bp - 2] */
        case 0x105B: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x105Du;break; /* shl ax, 1 */
        case 0x105D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x1060u;break; /* mov word ptr [bp - 2], ax */
        case 0x1060: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1063u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1063: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1065u;break; /* shl ax, 1 */
        case 0x1065: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x1068u;break; /* mov word ptr [bp - 4], ax */
        case 0x1068: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x106Bu;break; /* mov ax, word ptr [bp - 6] */
        case 0x106B: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x106Du;break; /* shl ax, 1 */
        case 0x106D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x1070u;break; /* mov word ptr [bp - 6], ax */
        case 0x1070: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x1073u;break; /* mov ax, word ptr [bp - 8] */
        case 0x1073: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1075u;break; /* shl ax, 1 */
        case 0x1075: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x1078u;break; /* mov word ptr [bp - 8], ax */
        case 0x1078: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x107Bu;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x107B: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x107Du;break; /* shl ax, 1 */
        case 0x107D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(c->ax));c->ip=0x1080u;break; /* mov word ptr [bp - 0x10], ax */
        case 0x1080: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x1083u;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x1083: wr16(b,c->ss,(uint16_t)(c->bp+0xFFECu),(uint16_t)(c->ax));c->ip=0x1086u;break; /* mov word ptr [bp - 0x14], ax */
        case 0x1086: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0010u))));c->ip=0x1089u;break; /* mov al, byte ptr [bp + 0x10] */
        case 0x1089: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x108Bu;break; /* xor ah, ah */
        case 0x108B: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x108Eu;break; /* les di, ptr [bp + 0xa] */
        case 0x108E: mul16(c,rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x1092u;break; /* mul word ptr es:[di + 0x11] */
        case 0x1092: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),0u,16u,0u));c->ip=0x1095u;break; /* add ax, word ptr [bp - 0x10] */
        case 0x1095: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(c->ax));c->ip=0x1098u;break; /* mov word ptr [bp - 0x10], ax */
        case 0x1098: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x109Bu;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x109B: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x109Du;break; /* shl ax, 1 */
        case 0x109D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(c->ax));c->ip=0x10A0u;break; /* mov word ptr [bp - 0x12], ax */
        case 0x10A0: c->ip=0x1114u;break; /* jmp 0x1114 */
        case 0x10A2: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x10A5u;break; /* mov ax, word ptr [bp - 6] */
        case 0x10A5: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10A7u;break; /* shl ax, 1 */
        case 0x10A7: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10A9u;break; /* shl ax, 1 */
        case 0x10A9: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE1u),(uint16_t)(c->ax));c->ip=0x10ACu;break; /* mov word ptr [bp - 0x1f], ax */
        case 0x10AC: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x10AFu;break; /* les di, ptr [bp + 0xa] */
        case 0x10AF: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x10B3u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x10B3: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,1u));c->ip=0x10B6u;break; /* sub ax, word ptr [bp - 2] */
        case 0x10B6: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),0u,16u,1u));c->ip=0x10B9u;break; /* sub ax, word ptr [bp - 4] */
        case 0x10B9: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10BBu;break; /* shl ax, 1 */
        case 0x10BB: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10BDu;break; /* shl ax, 1 */
        case 0x10BD: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF2u),(uint16_t)(c->ax));c->ip=0x10C0u;break; /* mov word ptr [bp - 0xe], ax */
        case 0x10C0: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x10C3u;break; /* mov ax, word ptr [bp - 2] */
        case 0x10C3: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10C5u;break; /* shl ax, 1 */
        case 0x10C5: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10C7u;break; /* shl ax, 1 */
        case 0x10C7: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x10CAu;break; /* mov word ptr [bp - 2], ax */
        case 0x10CA: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x10CDu;break; /* mov ax, word ptr [bp - 4] */
        case 0x10CD: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10CFu;break; /* shl ax, 1 */
        case 0x10CF: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10D1u;break; /* shl ax, 1 */
        case 0x10D1: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x10D4u;break; /* mov word ptr [bp - 4], ax */
        case 0x10D4: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x10D7u;break; /* mov ax, word ptr [bp - 6] */
        case 0x10D7: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10D9u;break; /* shl ax, 1 */
        case 0x10D9: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10DBu;break; /* shl ax, 1 */
        case 0x10DB: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x10DEu;break; /* mov word ptr [bp - 6], ax */
        case 0x10DE: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x10E1u;break; /* mov ax, word ptr [bp - 8] */
        case 0x10E1: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10E3u;break; /* shl ax, 1 */
        case 0x10E3: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10E5u;break; /* shl ax, 1 */
        case 0x10E5: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x10E8u;break; /* mov word ptr [bp - 8], ax */
        case 0x10E8: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x10EBu;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x10EB: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10EDu;break; /* shl ax, 1 */
        case 0x10ED: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x10EFu;break; /* shl ax, 1 */
        case 0x10EF: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(c->ax));c->ip=0x10F2u;break; /* mov word ptr [bp - 0x10], ax */
        case 0x10F2: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x10F5u;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x10F5: wr16(b,c->ss,(uint16_t)(c->bp+0xFFECu),(uint16_t)(c->ax));c->ip=0x10F8u;break; /* mov word ptr [bp - 0x14], ax */
        case 0x10F8: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0010u))));c->ip=0x10FBu;break; /* mov al, byte ptr [bp + 0x10] */
        case 0x10FB: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x10FDu;break; /* xor ah, ah */
        case 0x10FD: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1100u;break; /* les di, ptr [bp + 0xa] */
        case 0x1100: mul16(c,rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x1104u;break; /* mul word ptr es:[di + 0x11] */
        case 0x1104: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),0u,16u,0u));c->ip=0x1107u;break; /* add ax, word ptr [bp - 0x10] */
        case 0x1107: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(c->ax));c->ip=0x110Au;break; /* mov word ptr [bp - 0x10], ax */
        case 0x110A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x110Du;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x110D: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x110Fu;break; /* shl ax, 1 */
        case 0x110F: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1111u;break; /* shl ax, 1 */
        case 0x1111: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(c->ax));c->ip=0x1114u;break; /* mov word ptr [bp - 0x12], ax */
        case 0x1114: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEAu)));c->ip=0x1117u;break; /* mov ax, word ptr [bp - 0x16] */
        case 0x1117: wr16(b,c->ss,(uint16_t)(c->bp+0xFFDDu),(uint16_t)(c->ax));c->ip=0x111Au;break; /* mov word ptr [bp - 0x23], ax */
        case 0x111A: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x111Cu;break; /* xor ax, ax */
        case 0x111C: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFDDu)),0u,16u,1u);c->ip=0x111Fu;break; /* cmp ax, word ptr [bp - 0x23] */
        case 0x111F: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x1124u;}else c->ip=0x1121u;break; /* jbe 0x1124 */
        case 0x1121: c->ip=0x126Eu;break; /* jmp 0x126e */
        case 0x1124: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(c->ax));c->ip=0x1127u;break; /* mov word ptr [bp - 0x18], ax */
        case 0x1127: c->ip=0x112Cu;break; /* jmp 0x112c */
        case 0x1129: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)),16u,0u)));c->ip=0x112Cu;break; /* inc word ptr [bp - 0x18] */
        case 0x112C: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x112Fu;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x112F: wr8(b,c->ds,(uint16_t)(c->di+0x4A28u),(uint8_t)(0x01u));c->ip=0x1134u;break; /* mov byte ptr [di + 0x4a28], 1 */
        case 0x1134: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x1137u;break; /* mov ax, word ptr [bp - 2] */
        case 0x1137: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),c->ax,0u,16u,0u)));c->ip=0x113Au;break; /* add word ptr [bp - 0x10], ax */
        case 0x113A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x113Du;break; /* mov ax, word ptr [bp - 2] */
        case 0x113D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFECu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFECu)),c->ax,0u,16u,0u)));c->ip=0x1140u;break; /* add word ptr [bp - 0x14], ax */
        case 0x1140: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x1143u;break; /* mov ax, word ptr [bp - 6] */
        case 0x1143: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),c->ax,0u,16u,0u)));c->ip=0x1146u;break; /* add word ptr [bp - 0x12], ax */
        case 0x1146: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1149u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1149: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x114Bu;break; /* shl di, 1 */
        case 0x114B: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(c->di+0x4C20u)));c->ip=0x114Fu;break; /* mov ax, word ptr [di + 0x4c20] */
        case 0x114F: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),0u,16u,1u);c->ip=0x1152u;break; /* cmp ax, word ptr [bp - 0x12] */
        case 0x1152: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x116Cu;}else c->ip=0x1154u;break; /* jbe 0x116c */
        case 0x1154: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE1u)));c->ip=0x1157u;break; /* mov ax, word ptr [bp - 0x1f] */
        case 0x1157: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x115Au;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x115A: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x115Cu;break; /* shl di, 1 */
        case 0x115C: wr16(b,c->ds,(uint16_t)(c->di+0x4AD0u),(uint16_t)(c->ax));c->ip=0x1160u;break; /* mov word ptr [di + 0x4ad0], ax */
        case 0x1160: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x1163u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x1163: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1166u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1166: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x1168u;break; /* shl di, 1 */
        case 0x1168: wr16(b,c->ds,(uint16_t)(c->di+0x4C20u),(uint16_t)(c->ax));c->ip=0x116Cu;break; /* mov word ptr [di + 0x4c20], ax */
        case 0x116C: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDFu)),0x00u,0u,8u,1u);c->ip=0x1170u;break; /* cmp byte ptr [bp - 0x21], 0 */
        case 0x1170: if((c->flags&0x40u)){c->ip=0x1197u;}else c->ip=0x1172u;break; /* je 0x1197 */
        case 0x1172: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x1175u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x1175: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1178u;break; /* les di, ptr [bp + 6] */
        case 0x1178: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x117Au;break; /* add di, ax */
        case 0x117A: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x117Eu;break; /* add di, 0x17 */
        case 0x117E: push(b,c,c->es);c->ip=0x117Fu;break; /* push es */
        case 0x117F: push(b,c,c->di);c->ip=0x1180u;break; /* push di */
        case 0x1180: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFECu)));c->ip=0x1183u;break; /* mov ax, word ptr [bp - 0x14] */
        case 0x1183: {uint16_t o=(uint16_t)(0x4A24u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1187u;break; /* les di, ptr [0x4a24] */
        case 0x1187: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1189u;break; /* add di, ax */
        case 0x1189: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x118Du;break; /* add di, 0x17 */
        case 0x118D: push(b,c,c->es);c->ip=0x118Eu;break; /* push es */
        case 0x118E: push(b,c,c->di);c->ip=0x118Fu;break; /* push di */
        case 0x118F: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x1192u;break; /* push word ptr [bp - 0xe] */
        case 0x1192: push(b,c,c->cs);push(b,c,0x1197u);c->cs=rd16(b,c->cs,0x1195u);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1197u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x1197: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x119Au;break; /* mov ax, word ptr [bp - 0xe] */
        case 0x119A: wr16(b,c->ss,(uint16_t)(c->bp+0xFFECu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFECu)),c->ax,0u,16u,0u)));c->ip=0x119Du;break; /* add word ptr [bp - 0x14], ax */
        case 0x119D: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),0x00u,0u,8u,1u);c->ip=0x11A1u;break; /* cmp byte ptr [bp - 0x20], 0 */
        case 0x11A1: if((c->flags&0x40u)){c->ip=0x1202u;}else c->ip=0x11A3u;break; /* je 0x1202 */
        case 0x11A3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF2u))));c->ip=0x11A6u;break; /* mov al, byte ptr [bp - 0xe] */
        case 0x11A6: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDCu),(uint8_t)((uint8_t)c->ax));c->ip=0x11A9u;break; /* mov byte ptr [bp - 0x24], al */
        case 0x11A9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x11ABu;break; /* mov al, 1 */
        case 0x11AB: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDCu)),0u,8u,1u);c->ip=0x11AEu;break; /* cmp al, byte ptr [bp - 0x24] */
        case 0x11AE: if((!(c->flags&0x40u)&&((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x1200u;}else c->ip=0x11B0u;break; /* jg 0x1200 */
        case 0x11B0: wr8(b,c->ds,(uint16_t)(0x70C7u),(uint8_t)((uint8_t)c->ax));c->ip=0x11B3u;break; /* mov byte ptr [0x70c7], al */
        case 0x11B3: c->ip=0x11B9u;break; /* jmp 0x11b9 */
        case 0x11B5: wr8(b,c->ds,(uint16_t)(0x70C7u),(uint8_t)(incdec(c,rd8(b,c->ds,(uint16_t)(0x70C7u)),8u,0u)));c->ip=0x11B9u;break; /* inc byte ptr [0x70c7] */
        case 0x11B9: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x11BCu;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x11BC: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x11BFu;break; /* les di, ptr [bp + 0xa] */
        case 0x11BF: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x11C1u;break; /* add di, ax */
        case 0x11C1: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x11C5u;break; /* mov cl, byte ptr es:[di + 0x17] */
        case 0x11C5: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x11C8u;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x11C8: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x11CBu;break; /* les di, ptr [bp + 0xa] */
        case 0x11CB: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x11CFu;break; /* les di, ptr es:[di + 0x13] */
        case 0x11CF: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x11D1u;break; /* add di, ax */
        case 0x11D1: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di))));c->ip=0x11D4u;break; /* mov dl, byte ptr es:[di] */
        case 0x11D4: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x11D7u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x11D7: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x11DAu;break; /* les di, ptr [bp + 6] */
        case 0x11DA: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x11DCu;break; /* add di, ax */
        case 0x11DC: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x11E0u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x11E0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&(uint8_t)c->dx),8u)));c->ip=0x11E2u;break; /* and al, dl */
        case 0x11E2: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->cx),8u)));c->ip=0x11E4u;break; /* or al, cl */
        case 0x11E4: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x11E6u;break; /* mov dl, al */
        case 0x11E6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x11E9u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x11E9: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x11ECu;break; /* les di, ptr [bp + 6] */
        case 0x11EC: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x11EEu;break; /* add di, ax */
        case 0x11EE: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x11F2u;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x11F2: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),16u,0u)));c->ip=0x11F5u;break; /* inc word ptr [bp - 0x10] */
        case 0x11F5: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),16u,0u)));c->ip=0x11F8u;break; /* inc word ptr [bp - 0x12] */
        case 0x11F8: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x70C7u))));c->ip=0x11FBu;break; /* mov al, byte ptr [0x70c7] */
        case 0x11FB: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDCu)),0u,8u,1u);c->ip=0x11FEu;break; /* cmp al, byte ptr [bp - 0x24] */
        case 0x11FE: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x11FEu;return STATUS(LIMIT);}++loops;c->ip=0x11B5u;}else c->ip=0x1200u;break; /* jne 0x11b5 */
        case 0x1200: c->ip=0x1232u;break; /* jmp 0x1232 */
        case 0x1202: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x1205u;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x1205: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1208u;break; /* les di, ptr [bp + 0xa] */
        case 0x1208: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x120Au;break; /* add di, ax */
        case 0x120A: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x120Eu;break; /* add di, 0x17 */
        case 0x120E: push(b,c,c->es);c->ip=0x120Fu;break; /* push es */
        case 0x120F: push(b,c,c->di);c->ip=0x1210u;break; /* push di */
        case 0x1210: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x1213u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x1213: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1216u;break; /* les di, ptr [bp + 6] */
        case 0x1216: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1218u;break; /* add di, ax */
        case 0x1218: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x121Cu;break; /* add di, 0x17 */
        case 0x121C: push(b,c,c->es);c->ip=0x121Du;break; /* push es */
        case 0x121D: push(b,c,c->di);c->ip=0x121Eu;break; /* push di */
        case 0x121E: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x1221u;break; /* push word ptr [bp - 0xe] */
        case 0x1221: push(b,c,c->cs);push(b,c,0x1226u);c->cs=rd16(b,c->cs,0x1224u);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1226u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x1226: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x1229u;break; /* mov ax, word ptr [bp - 0xe] */
        case 0x1229: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),c->ax,0u,16u,0u)));c->ip=0x122Cu;break; /* add word ptr [bp - 0x10], ax */
        case 0x122C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x122Fu;break; /* mov ax, word ptr [bp - 0xe] */
        case 0x122F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),c->ax,0u,16u,0u)));c->ip=0x1232u;break; /* add word ptr [bp - 0x12], ax */
        case 0x1232: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x1235u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x1235: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x1236u;break; /* dec ax */
        case 0x1236: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1239u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1239: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x123Bu;break; /* shl di, 1 */
        case 0x123B: (void)arith(c,c->ax,rd16(b,c->ds,(uint16_t)(c->di+0x4D70u)),0u,16u,1u);c->ip=0x123Fu;break; /* cmp ax, word ptr [di + 0x4d70] */
        case 0x123F: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x124Eu;}else c->ip=0x1241u;break; /* jbe 0x124e */
        case 0x1241: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x1244u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x1244: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x1245u;break; /* dec ax */
        case 0x1245: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1248u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1248: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x124Au;break; /* shl di, 1 */
        case 0x124A: wr16(b,c->ds,(uint16_t)(c->di+0x4D70u),(uint16_t)(c->ax));c->ip=0x124Eu;break; /* mov word ptr [di + 0x4d70], ax */
        case 0x124E: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1251u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1251: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),c->ax,0u,16u,0u)));c->ip=0x1254u;break; /* add word ptr [bp - 0x10], ax */
        case 0x1254: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1257u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1257: wr16(b,c->ss,(uint16_t)(c->bp+0xFFECu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFECu)),c->ax,0u,16u,0u)));c->ip=0x125Au;break; /* add word ptr [bp - 0x14], ax */
        case 0x125A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x125Du;break; /* mov ax, word ptr [bp - 8] */
        case 0x125D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),c->ax,0u,16u,0u)));c->ip=0x1260u;break; /* add word ptr [bp - 0x12], ax */
        case 0x1260: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE3u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)),16u,0u)));c->ip=0x1263u;break; /* inc word ptr [bp - 0x1d] */
        case 0x1263: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x1266u;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x1266: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFDDu)),0u,16u,1u);c->ip=0x1269u;break; /* cmp ax, word ptr [bp - 0x23] */
        case 0x1269: if((c->flags&0x40u)){c->ip=0x126Eu;}else c->ip=0x126Bu;break; /* je 0x126e */
        case 0x126B: if(loops==max_loopbacks){c->ip=0x126Bu;return STATUS(LIMIT);}++loops;c->ip=0x1129u;break; /* jmp 0x1129 */
        case 0x126E: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x1271: (void)arith(c,(uint8_t)c->ax,0x01u,0u,8u,1u);c->ip=0x1273u;break; /* cmp al, 1 */
        case 0x1273: if((c->flags&0x40u)){c->ip=0x1278u;}else c->ip=0x1275u;break; /* je 0x1278 */
        case 0x1275: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x1278: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x127Bu;break; /* mov ax, word ptr [bp - 6] */
        case 0x127B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE1u),(uint16_t)(c->ax));c->ip=0x127Eu;break; /* mov word ptr [bp - 0x1f], ax */
        case 0x127E: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1281u;break; /* les di, ptr [bp + 0xa] */
        case 0x1281: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x1285u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x1285: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,1u));c->ip=0x1288u;break; /* sub ax, word ptr [bp - 2] */
        case 0x1288: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),0u,16u,1u));c->ip=0x128Bu;break; /* sub ax, word ptr [bp - 4] */
        case 0x128B: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x128Du;break; /* shl ax, 1 */
        case 0x128D: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x128Fu;break; /* shl ax, 1 */
        case 0x128F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF2u),(uint16_t)(c->ax));c->ip=0x1292u;break; /* mov word ptr [bp - 0xe], ax */
        case 0x1292: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x1295u;break; /* mov ax, word ptr [bp - 2] */
        case 0x1295: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1297u;break; /* shl ax, 1 */
        case 0x1297: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1299u;break; /* shl ax, 1 */
        case 0x1299: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x129Cu;break; /* mov word ptr [bp - 2], ax */
        case 0x129C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x129Fu;break; /* mov ax, word ptr [bp - 4] */
        case 0x129F: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x12A1u;break; /* shl ax, 1 */
        case 0x12A1: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x12A3u;break; /* shl ax, 1 */
        case 0x12A3: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x12A6u;break; /* mov word ptr [bp - 4], ax */
        case 0x12A6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x12A9u;break; /* mov ax, word ptr [bp - 6] */
        case 0x12A9: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x12ABu;break; /* shl ax, 1 */
        case 0x12AB: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x12ADu;break; /* shl ax, 1 */
        case 0x12AD: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x12B0u;break; /* mov word ptr [bp - 6], ax */
        case 0x12B0: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x12B3u;break; /* mov ax, word ptr [bp - 8] */
        case 0x12B3: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x12B5u;break; /* shl ax, 1 */
        case 0x12B5: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x12B7u;break; /* shl ax, 1 */
        case 0x12B7: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x12BAu;break; /* mov word ptr [bp - 8], ax */
        case 0x12BA: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x12BDu;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x12BD: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x12BFu;break; /* shl ax, 1 */
        case 0x12BF: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x12C1u;break; /* shl ax, 1 */
        case 0x12C1: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(c->ax));c->ip=0x12C4u;break; /* mov word ptr [bp - 0x10], ax */
        case 0x12C4: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x12C7u;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x12C7: wr16(b,c->ss,(uint16_t)(c->bp+0xFFECu),(uint16_t)(c->ax));c->ip=0x12CAu;break; /* mov word ptr [bp - 0x14], ax */
        case 0x12CA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0010u))));c->ip=0x12CDu;break; /* mov al, byte ptr [bp + 0x10] */
        case 0x12CD: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x12CFu;break; /* xor ah, ah */
        case 0x12CF: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x12D2u;break; /* les di, ptr [bp + 0xa] */
        case 0x12D2: mul16(c,rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x12D6u;break; /* mul word ptr es:[di + 0x11] */
        case 0x12D6: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),0u,16u,0u));c->ip=0x12D9u;break; /* add ax, word ptr [bp - 0x10] */
        case 0x12D9: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(c->ax));c->ip=0x12DCu;break; /* mov word ptr [bp - 0x10], ax */
        case 0x12DC: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x12DFu;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x12DF: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x12E1u;break; /* shr ax, 1 */
        case 0x12E1: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x12E3u;break; /* shr ax, 1 */
        case 0x12E3: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint16_t)(c->ax));c->ip=0x12E6u;break; /* mov word ptr [bp - 0x1a], ax */
        case 0x12E6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x12E9u;break; /* mov ax, word ptr [bp - 2] */
        case 0x12E9: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x12EBu;break; /* shr ax, 1 */
        case 0x12EB: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x12EDu;break; /* shr ax, 1 */
        case 0x12ED: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(c->ax));c->ip=0x12F0u;break; /* mov word ptr [bp - 0xa], ax */
        case 0x12F0: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x12F3u;break; /* mov ax, word ptr [bp - 4] */
        case 0x12F3: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x12F5u;break; /* shr ax, 1 */
        case 0x12F5: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x12F7u;break; /* shr ax, 1 */
        case 0x12F7: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(c->ax));c->ip=0x12FAu;break; /* mov word ptr [bp - 0xc], ax */
        case 0x12FA: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE5u),(uint8_t)(0x04u));c->ip=0x12FEu;break; /* mov byte ptr [bp - 0x1b], 4 */
        case 0x12FE: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x1301u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x1301: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1303u;break; /* shl ax, 1 */
        case 0x1303: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1305u;break; /* shl ax, 1 */
        case 0x1305: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(c->ax));c->ip=0x1308u;break; /* mov word ptr [bp - 0x12], ax */
        case 0x1308: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEAu)));c->ip=0x130Bu;break; /* mov ax, word ptr [bp - 0x16] */
        case 0x130B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFDDu),(uint16_t)(c->ax));c->ip=0x130Eu;break; /* mov word ptr [bp - 0x23], ax */
        case 0x130E: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x1310u;break; /* xor ax, ax */
        case 0x1310: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFDDu)),0u,16u,1u);c->ip=0x1313u;break; /* cmp ax, word ptr [bp - 0x23] */
        case 0x1313: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x1318u;}else c->ip=0x1315u;break; /* jbe 0x1318 */
        case 0x1315: c->ip=0x147Eu;break; /* jmp 0x147e */
        case 0x1318: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(c->ax));c->ip=0x131Bu;break; /* mov word ptr [bp - 0x18], ax */
        case 0x131B: c->ip=0x1320u;break; /* jmp 0x1320 */
        case 0x131D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)),16u,0u)));c->ip=0x1320u;break; /* inc word ptr [bp - 0x18] */
        case 0x1320: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1323u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1323: wr8(b,c->ds,(uint16_t)(c->di+0x4A28u),(uint8_t)(0x01u));c->ip=0x1328u;break; /* mov byte ptr [di + 0x4a28], 1 */
        case 0x1328: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x132Bu;break; /* mov ax, word ptr [bp - 2] */
        case 0x132B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),c->ax,0u,16u,0u)));c->ip=0x132Eu;break; /* add word ptr [bp - 0x10], ax */
        case 0x132E: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)));c->ip=0x1331u;break; /* mov ax, word ptr [bp - 0xa] */
        case 0x1331: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE6u)),c->ax,0u,16u,0u)));c->ip=0x1334u;break; /* add word ptr [bp - 0x1a], ax */
        case 0x1334: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x1337u;break; /* mov ax, word ptr [bp - 2] */
        case 0x1337: wr16(b,c->ss,(uint16_t)(c->bp+0xFFECu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFECu)),c->ax,0u,16u,0u)));c->ip=0x133Au;break; /* add word ptr [bp - 0x14], ax */
        case 0x133A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x133Du;break; /* mov ax, word ptr [bp - 6] */
        case 0x133D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),c->ax,0u,16u,0u)));c->ip=0x1340u;break; /* add word ptr [bp - 0x12], ax */
        case 0x1340: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1343u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1343: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x1345u;break; /* shl di, 1 */
        case 0x1345: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(c->di+0x4C20u)));c->ip=0x1349u;break; /* mov ax, word ptr [di + 0x4c20] */
        case 0x1349: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),0u,16u,1u);c->ip=0x134Cu;break; /* cmp ax, word ptr [bp - 0x12] */
        case 0x134C: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x1366u;}else c->ip=0x134Eu;break; /* jbe 0x1366 */
        case 0x134E: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE1u)));c->ip=0x1351u;break; /* mov ax, word ptr [bp - 0x1f] */
        case 0x1351: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1354u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1354: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x1356u;break; /* shl di, 1 */
        case 0x1356: wr16(b,c->ds,(uint16_t)(c->di+0x4AD0u),(uint16_t)(c->ax));c->ip=0x135Au;break; /* mov word ptr [di + 0x4ad0], ax */
        case 0x135A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x135Du;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x135D: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1360u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1360: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x1362u;break; /* shl di, 1 */
        case 0x1362: wr16(b,c->ds,(uint16_t)(c->di+0x4C20u),(uint16_t)(c->ax));c->ip=0x1366u;break; /* mov word ptr [di + 0x4c20], ax */
        case 0x1366: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDFu)),0x00u,0u,8u,1u);c->ip=0x136Au;break; /* cmp byte ptr [bp - 0x21], 0 */
        case 0x136A: if((c->flags&0x40u)){c->ip=0x1391u;}else c->ip=0x136Cu;break; /* je 0x1391 */
        case 0x136C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x136Fu;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x136F: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1372u;break; /* les di, ptr [bp + 6] */
        case 0x1372: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1374u;break; /* add di, ax */
        case 0x1374: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x1378u;break; /* add di, 0x17 */
        case 0x1378: push(b,c,c->es);c->ip=0x1379u;break; /* push es */
        case 0x1379: push(b,c,c->di);c->ip=0x137Au;break; /* push di */
        case 0x137A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFECu)));c->ip=0x137Du;break; /* mov ax, word ptr [bp - 0x14] */
        case 0x137D: {uint16_t o=(uint16_t)(0x4A24u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1381u;break; /* les di, ptr [0x4a24] */
        case 0x1381: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1383u;break; /* add di, ax */
        case 0x1383: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x1387u;break; /* add di, 0x17 */
        case 0x1387: push(b,c,c->es);c->ip=0x1388u;break; /* push es */
        case 0x1388: push(b,c,c->di);c->ip=0x1389u;break; /* push di */
        case 0x1389: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x138Cu;break; /* push word ptr [bp - 0xe] */
        case 0x138C: push(b,c,c->cs);push(b,c,0x1391u);c->cs=rd16(b,c->cs,0x138Fu);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1391u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x1391: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x1394u;break; /* mov ax, word ptr [bp - 0xe] */
        case 0x1394: wr16(b,c->ss,(uint16_t)(c->bp+0xFFECu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFECu)),c->ax,0u,16u,0u)));c->ip=0x1397u;break; /* add word ptr [bp - 0x14], ax */
        case 0x1397: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),0x00u,0u,8u,1u);c->ip=0x139Bu;break; /* cmp byte ptr [bp - 0x20], 0 */
        case 0x139B: if((c->flags&0x40u)){c->ip=0x140Cu;}else c->ip=0x139Du;break; /* je 0x140c */
        case 0x139D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF2u))));c->ip=0x13A0u;break; /* mov al, byte ptr [bp - 0xe] */
        case 0x13A0: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDCu),(uint8_t)((uint8_t)c->ax));c->ip=0x13A3u;break; /* mov byte ptr [bp - 0x24], al */
        case 0x13A3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x13A5u;break; /* mov al, 1 */
        case 0x13A5: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDCu)),0u,8u,1u);c->ip=0x13A8u;break; /* cmp al, byte ptr [bp - 0x24] */
        case 0x13A8: if((!(c->flags&0x40u)&&((c->flags>>7)&1u)==((c->flags>>11)&1u))){c->ip=0x140Au;}else c->ip=0x13AAu;break; /* jg 0x140a */
        case 0x13AA: wr8(b,c->ds,(uint16_t)(0x70C7u),(uint8_t)((uint8_t)c->ax));c->ip=0x13ADu;break; /* mov byte ptr [0x70c7], al */
        case 0x13AD: c->ip=0x13B3u;break; /* jmp 0x13b3 */
        case 0x13AF: wr8(b,c->ds,(uint16_t)(0x70C7u),(uint8_t)(incdec(c,rd8(b,c->ds,(uint16_t)(0x70C7u)),8u,0u)));c->ip=0x13B3u;break; /* inc byte ptr [0x70c7] */
        case 0x13B3: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x13B6u;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x13B6: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13B9u;break; /* les di, ptr [bp + 0xa] */
        case 0x13B9: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x13BBu;break; /* add di, ax */
        case 0x13BB: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x13BFu;break; /* mov cl, byte ptr es:[di + 0x17] */
        case 0x13BF: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE6u)));c->ip=0x13C2u;break; /* mov ax, word ptr [bp - 0x1a] */
        case 0x13C2: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13C5u;break; /* les di, ptr [bp + 0xa] */
        case 0x13C5: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13C9u;break; /* les di, ptr es:[di + 0x13] */
        case 0x13C9: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x13CBu;break; /* add di, ax */
        case 0x13CB: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di))));c->ip=0x13CEu;break; /* mov dl, byte ptr es:[di] */
        case 0x13CE: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x13D1u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x13D1: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13D4u;break; /* les di, ptr [bp + 6] */
        case 0x13D4: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x13D6u;break; /* add di, ax */
        case 0x13D6: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x13DAu;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x13DA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&(uint8_t)c->dx),8u)));c->ip=0x13DCu;break; /* and al, dl */
        case 0x13DC: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->cx),8u)));c->ip=0x13DEu;break; /* or al, cl */
        case 0x13DE: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x13E0u;break; /* mov dl, al */
        case 0x13E0: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x13E3u;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x13E3: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13E6u;break; /* les di, ptr [bp + 6] */
        case 0x13E6: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x13E8u;break; /* add di, ax */
        case 0x13E8: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x13ECu;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x13EC: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),16u,0u)));c->ip=0x13EFu;break; /* inc word ptr [bp - 0x10] */
        case 0x13EF: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE5u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE5u)),8u,1u)));c->ip=0x13F2u;break; /* dec byte ptr [bp - 0x1b] */
        case 0x13F2: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE5u)),0x00u,0u,8u,1u);c->ip=0x13F6u;break; /* cmp byte ptr [bp - 0x1b], 0 */
        case 0x13F6: if(!(c->flags&0x40u)){c->ip=0x13FFu;}else c->ip=0x13F8u;break; /* jne 0x13ff */
        case 0x13F8: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE5u),(uint8_t)(0x04u));c->ip=0x13FCu;break; /* mov byte ptr [bp - 0x1b], 4 */
        case 0x13FC: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE6u)),16u,0u)));c->ip=0x13FFu;break; /* inc word ptr [bp - 0x1a] */
        case 0x13FF: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),16u,0u)));c->ip=0x1402u;break; /* inc word ptr [bp - 0x12] */
        case 0x1402: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x70C7u))));c->ip=0x1405u;break; /* mov al, byte ptr [0x70c7] */
        case 0x1405: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDCu)),0u,8u,1u);c->ip=0x1408u;break; /* cmp al, byte ptr [bp - 0x24] */
        case 0x1408: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x1408u;return STATUS(LIMIT);}++loops;c->ip=0x13AFu;}else c->ip=0x140Au;break; /* jne 0x13af */
        case 0x140A: c->ip=0x143Cu;break; /* jmp 0x143c */
        case 0x140C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)));c->ip=0x140Fu;break; /* mov ax, word ptr [bp - 0x10] */
        case 0x140F: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1412u;break; /* les di, ptr [bp + 0xa] */
        case 0x1412: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1414u;break; /* add di, ax */
        case 0x1414: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x1418u;break; /* add di, 0x17 */
        case 0x1418: push(b,c,c->es);c->ip=0x1419u;break; /* push es */
        case 0x1419: push(b,c,c->di);c->ip=0x141Au;break; /* push di */
        case 0x141A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x141Du;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x141D: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1420u;break; /* les di, ptr [bp + 6] */
        case 0x1420: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1422u;break; /* add di, ax */
        case 0x1422: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x1426u;break; /* add di, 0x17 */
        case 0x1426: push(b,c,c->es);c->ip=0x1427u;break; /* push es */
        case 0x1427: push(b,c,c->di);c->ip=0x1428u;break; /* push di */
        case 0x1428: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x142Bu;break; /* push word ptr [bp - 0xe] */
        case 0x142B: push(b,c,c->cs);push(b,c,0x1430u);c->cs=rd16(b,c->cs,0x142Eu);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1430u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x1430: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x1433u;break; /* mov ax, word ptr [bp - 0xe] */
        case 0x1433: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),c->ax,0u,16u,0u)));c->ip=0x1436u;break; /* add word ptr [bp - 0x10], ax */
        case 0x1436: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF2u)));c->ip=0x1439u;break; /* mov ax, word ptr [bp - 0xe] */
        case 0x1439: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),c->ax,0u,16u,0u)));c->ip=0x143Cu;break; /* add word ptr [bp - 0x12], ax */
        case 0x143C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x143Fu;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x143F: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x1440u;break; /* dec ax */
        case 0x1440: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1443u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1443: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x1445u;break; /* shl di, 1 */
        case 0x1445: (void)arith(c,c->ax,rd16(b,c->ds,(uint16_t)(c->di+0x4D70u)),0u,16u,1u);c->ip=0x1449u;break; /* cmp ax, word ptr [di + 0x4d70] */
        case 0x1449: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x1458u;}else c->ip=0x144Bu;break; /* jbe 0x1458 */
        case 0x144B: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)));c->ip=0x144Eu;break; /* mov ax, word ptr [bp - 0x12] */
        case 0x144E: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x144Fu;break; /* dec ax */
        case 0x144F: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)));c->ip=0x1452u;break; /* mov di, word ptr [bp - 0x1d] */
        case 0x1452: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x1454u;break; /* shl di, 1 */
        case 0x1454: wr16(b,c->ds,(uint16_t)(c->di+0x4D70u),(uint16_t)(c->ax));c->ip=0x1458u;break; /* mov word ptr [di + 0x4d70], ax */
        case 0x1458: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x145Bu;break; /* mov ax, word ptr [bp - 4] */
        case 0x145B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),c->ax,0u,16u,0u)));c->ip=0x145Eu;break; /* add word ptr [bp - 0x10], ax */
        case 0x145E: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)));c->ip=0x1461u;break; /* mov ax, word ptr [bp - 0xc] */
        case 0x1461: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE6u)),c->ax,0u,16u,0u)));c->ip=0x1464u;break; /* add word ptr [bp - 0x1a], ax */
        case 0x1464: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1467u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1467: wr16(b,c->ss,(uint16_t)(c->bp+0xFFECu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFECu)),c->ax,0u,16u,0u)));c->ip=0x146Au;break; /* add word ptr [bp - 0x14], ax */
        case 0x146A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x146Du;break; /* mov ax, word ptr [bp - 8] */
        case 0x146D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEEu)),c->ax,0u,16u,0u)));c->ip=0x1470u;break; /* add word ptr [bp - 0x12], ax */
        case 0x1470: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE3u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE3u)),16u,0u)));c->ip=0x1473u;break; /* inc word ptr [bp - 0x1d] */
        case 0x1473: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x1476u;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x1476: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFDDu)),0u,16u,1u);c->ip=0x1479u;break; /* cmp ax, word ptr [bp - 0x23] */
        case 0x1479: if((c->flags&0x40u)){c->ip=0x147Eu;}else c->ip=0x147Bu;break; /* je 0x147e */
        case 0x147B: if(loops==max_loopbacks){c->ip=0x147Bu;return STATUS(LIMIT);}++loops;c->ip=0x131Du;break; /* jmp 0x131d */
        case 0x147E: c->sp=(uint16_t)(c->bp);c->ip=0x1480u;break; /* mov sp, bp */
        case 0x1480: c->bp=(uint16_t)(pop(b,c));c->ip=0x1481u;break; /* pop bp */
        case 0x1481: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+16u);return STATUS(OK);break; /* retf 0x10 */
        default: return STATUS(TRANSFER);
        }
    }
}
