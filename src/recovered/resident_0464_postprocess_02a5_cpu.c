/* Resident 0464:02A5 block postprocessor with private 007B closure. */
#include "poolrad/recovered/resident_464_bitmask_frame.h"
#include "poolrad/recovered/resident_0464_postprocess_02a5_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include <string.h>
#define MASK (PR_BUS_RAM_SIZE - 1u)
#define STATUS(s) PR_R0464_POSTPROCESS_CPU_##s
typedef pr_r0464_postprocess_cpu_status pr_status_t;
static size_t physical(uint16_t seg, uint16_t off) { return (((size_t)seg << 4u) + off) & MASK; }
static uint16_t word_at(pr_bus *b, size_t at)
{
    return (uint16_t)(pr_bus_read8(b, at) | ((uint16_t)pr_bus_read8(b, (at + 1u) & MASK) << 8u));
}
static uint8_t rd8(pr_bus *b, uint16_t seg, uint16_t off) { return pr_bus_read8(b, physical(seg, off)); }
static uint16_t rd16(pr_bus *b, uint16_t seg, uint16_t off) { return word_at(b, physical(seg, off)); }
static void wr8(pr_bus *b, uint16_t seg, uint16_t off, uint8_t v) { pr_bus_write8(b, physical(seg, off), v); }
static void wr16(pr_bus *b, uint16_t seg, uint16_t off, uint16_t v)
{
    size_t at = physical(seg, off);
    pr_bus_write8(b, at, (uint8_t)v); pr_bus_write8(b, (at + 1u) & MASK, (uint8_t)(v >> 8u));
}
static void push(pr_bus *b, pr_r0464_postprocess_cpu *c, uint16_t v) { c->sp = (uint16_t)(c->sp - 2u); wr16(b, c->ss, c->sp, v); }
static uint16_t pop(pr_bus *b, pr_r0464_postprocess_cpu *c) { uint16_t v = rd16(b, c->ss, c->sp); c->sp = (uint16_t)(c->sp + 2u); return v; }
static void szp(pr_r0464_postprocess_cpu *c, uint16_t r, unsigned bits)
{
    uint8_t p = (uint8_t)r;
    p ^= (uint8_t)(p >> 4u); p ^= (uint8_t)(p >> 2u); p ^= (uint8_t)(p >> 1u);
    if ((p & 1u) == 0u) c->flags |= 0x04u;
    if ((r & (bits == 8u ? 0xFFu : 0xFFFFu)) == 0u) c->flags |= 0x40u;
    if (r & (bits == 8u ? 0x80u : 0x8000u)) c->flags |= 0x80u;
}
static uint16_t arith(pr_r0464_postprocess_cpu *c, uint16_t l, uint16_t r, unsigned carry, unsigned bits, unsigned sub)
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
static uint16_t logic(pr_r0464_postprocess_cpu *c, uint16_t v, unsigned bits)
{
    v = (uint16_t)(v & (bits == 8u ? 0xFFu : 0xFFFFu)); c->flags &= (uint16_t)~0x08D5u; szp(c, v, bits); return v;
}
static uint16_t incdec(pr_r0464_postprocess_cpu *c, uint16_t v, unsigned bits, unsigned dec)
{
    uint16_t cf = c->flags & 1u; v = arith(c, v, 1u, 0u, bits, dec);
    c->flags = (uint16_t)((c->flags & ~1u) | cf); return v;
}
/* SHL/SHR, count masked to 5 bits; a zero count changes nothing. CF is the last bit out; OF is
 * MSB(v<<(n-1)) ^ MSB(result) for SHL and MSB(v>>(n-1)) ^ MSB(result) for SHR (architectural for n=1,
 * the pinned oracle rule otherwise). */
static uint16_t shift(pr_r0464_postprocess_cpu *c, uint16_t v, uint8_t n, unsigned bits, unsigned right)
{
    uint32_t mask = bits == 8u ? 0xFFu : 0xFFFFu, sign = bits == 8u ? 0x80u : 0x8000u, pre, res;
    n &= 0x1Fu;
    if (n == 0u) return v;
    v = (uint16_t)(v & mask);
    pre = right ? ((uint32_t)v >> (n - 1u)) : (((uint32_t)v << (n - 1u)) & mask);
    res = right ? (pre >> 1u) : ((pre << 1u) & mask);
    c->flags &= (uint16_t)~0x08D5u;
    c->flags |= 0x10u; /* Pinned oracle convention for nonzero counts. */
    if (right ? (pre & 1u) : (pre & sign)) c->flags |= 1u;
    if ((pre ^ res) & sign) c->flags |= 0x800u;
    szp(c, (uint16_t)res, bits); return (uint16_t)res;
}
/* SYSTEM Move 0AF8:1685 on the flat RAM (its accepted raw model). Entered with the far frame pushed. */
static int call_move(pr_bus *b, pr_r0464_postprocess_cpu *c, pr_r0464_postprocess_cpu_diagnostic *diag)
{
    pr_system_leaf_cpu inner; int status;
    _Static_assert(sizeof inner == sizeof *c, "CPU layout");
    memcpy(&inner, c, sizeof inner);
    status = (int)(inner.ip == 0x0A3Fu ? pr_system_move_0a3f(b->ram, PR_BUS_RAM_SIZE, &inner) : pr_system_move_1685(b->ram, PR_BUS_RAM_SIZE, &inner));
    memcpy(c, &inner, sizeof inner);
    diag->move_calls += 1; diag->move_status = status;
    return status != 0 ? STATUS(CALLEE) : 0;
}

static int call_bitmask(pr_bus *bus, pr_r0464_postprocess_cpu *cpu)
{
    pr_slot_a_directory_state state = {
        .ram = bus->ram,
        .ram_size = PR_BUS_RAM_SIZE,
        .cpu = {
            .ax = cpu->ax,
            .bx = cpu->bx,
            .cx = cpu->cx,
            .dx = cpu->dx,
            .si = cpu->si,
            .di = cpu->di,
            .bp = cpu->bp,
            .sp = cpu->sp,
            .cs = cpu->cs,
            .ip = cpu->ip,
            .ds = cpu->ds,
            .es = cpu->es,
            .ss = cpu->ss,
            .flags = cpu->flags,
        },
    };
    if (!pr_r464_bitmask_frame(&state)) return 0;
    cpu->ax = state.cpu.ax;
    cpu->cx = state.cpu.cx;
    cpu->di = state.cpu.di;
    cpu->cs = state.cpu.cs;
    cpu->ip = state.cpu.ip;
    cpu->sp = state.cpu.sp;
    cpu->flags = state.cpu.flags;
    return 1;
}

pr_r0464_postprocess_cpu_status pr_r0464_postprocess_02a5_cpu(pr_bus *b, size_t ram_size, pr_r0464_postprocess_cpu *c,
                                                 size_t max_loopbacks, pr_r0464_postprocess_cpu_diagnostic *d)
{
    pr_r0464_postprocess_cpu_diagnostic fallback = {0, -1};
    uint16_t caller; size_t loops = 0;
    if (b == NULL || b->ram == NULL || c == NULL || ram_size != PR_BUS_RAM_SIZE || b->ega != NULL || c->ip != 0x02A5u)
        return STATUS(ARGUMENT);
    pr_r0464_postprocess_cpu_diagnostic *dg = d != NULL ? d : &fallback;
    *dg = fallback;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x007B: push(b,c,c->bp);c->ip=0x007Cu;break; /* push bp */
        case 0x007C: c->bp=(uint16_t)(c->sp);c->ip=0x007Eu;break; /* mov bp, sp */
        case 0x007E: c->sp=(uint16_t)(arith(c,c->sp,0x000Au,0u,16u,1u));c->ip=0x0081u;break; /* sub sp, 0xa */
        case 0x0081: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0084u;break; /* les di, ptr [bp + 6] */
        case 0x0084: push(b,c,c->es);c->ip=0x0085u;break; /* push es */
        case 0x0085: push(b,c,c->di);c->ip=0x0086u;break; /* push di */
        case 0x0086: c->di=(uint16_t)(c->bp+0xFFF7u);c->ip=0x0089u;break; /* lea di, [bp - 9] */
        case 0x0089: push(b,c,c->ss);c->ip=0x008Au;break; /* push ss */
        case 0x008A: push(b,c,c->di);c->ip=0x008Bu;break; /* push di */
        case 0x008B: c->ax=(uint16_t)(0x0008u);c->ip=0x008Eu;break; /* mov ax, 8 */
        case 0x008E: push(b,c,c->ax);c->ip=0x008Fu;break; /* push ax */
        case 0x008F: push(b,c,c->cs);push(b,c,0x0094u);c->cs=rd16(b,c->cs,0x0092u);c->ip=0x0A3Fu;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0094u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xa3f */
        case 0x0094: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Au))));c->ip=0x0097u;break; /* mov al, byte ptr [bp + 0xa] */
        case 0x0097: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(shift(c,(uint8_t)c->ax,(uint8_t)(0x01u),8u,1u)));c->ip=0x0099u;break; /* shr al, 1 */
        case 0x0099: if(!(c->flags&1u)){c->ip=0x00AEu;}else c->ip=0x009Bu;break; /* jae 0xae */
        case 0x009B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Au))));c->ip=0x009Eu;break; /* mov al, byte ptr [bp + 0xa] */
        case 0x009E: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x00A0u;break; /* xor ah, ah */
        case 0x00A0: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x00A2u;break; /* shr ax, 1 */
        case 0x00A2: c->di=(uint16_t)(c->ax);c->ip=0x00A4u;break; /* mov di, ax */
        case 0x00A4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFF7u))));c->ip=0x00A7u;break; /* mov al, byte ptr [bp + di - 9] */
        case 0x00A7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0x0Fu),8u)));c->ip=0x00A9u;break; /* and al, 0xf */
        case 0x00A9: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x00ACu;break; /* mov byte ptr [bp - 1], al */
        case 0x00AC: c->ip=0x00C6u;break; /* jmp 0xc6 */
        case 0x00AE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Au))));c->ip=0x00B1u;break; /* mov al, byte ptr [bp + 0xa] */
        case 0x00B1: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x00B3u;break; /* xor ah, ah */
        case 0x00B3: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x00B5u;break; /* shr ax, 1 */
        case 0x00B5: c->di=(uint16_t)(c->ax);c->ip=0x00B7u;break; /* mov di, ax */
        case 0x00B7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFF7u))));c->ip=0x00BAu;break; /* mov al, byte ptr [bp + di - 9] */
        case 0x00BA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0xF0u),8u)));c->ip=0x00BCu;break; /* and al, 0xf0 */
        case 0x00BC: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x00BEu;break; /* xor ah, ah */
        case 0x00BE: c->cx=(uint16_t)(0x0004u);c->ip=0x00C1u;break; /* mov cx, 4 */
        /* Even selector: the pinned original emulator clears undefined AF here. */
        case 0x00C1: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->flags &= (uint16_t)~0x10u;c->ip=0x00C3u;break; /* shr ax, cl */
        case 0x00C3: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x00C6u;break; /* mov byte ptr [bp - 1], al */
        case 0x00C6: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x00C9u;break; /* mov al, byte ptr [bp - 1] */
        case 0x00C9: c->sp=(uint16_t)(c->bp);c->ip=0x00CBu;break; /* mov sp, bp */
        case 0x00CB: c->bp=(uint16_t)(pop(b,c));c->ip=0x00CCu;break; /* pop bp */
        case 0x00CC: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+6u);if(c->cs!=caller)return STATUS(TRANSFER);break; /* retf 6 */
        case 0x02A5: push(b,c,c->bp);c->ip=0x02A6u;break; /* push bp */
        case 0x02A6: c->bp=(uint16_t)(c->sp);c->ip=0x02A8u;break; /* mov bp, sp */
        case 0x02A8: c->sp=(uint16_t)(arith(c,c->sp,0x002Eu,0u,16u,1u));c->ip=0x02ABu;break; /* sub sp, 0x2e */
        case 0x02AB: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x02AEu;break; /* mov ax, word ptr [bp + 6] */
        case 0x02AE: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0x0008u))),16u));c->ip=0x02B1u;break; /* or ax, word ptr [bp + 8] */
        case 0x02B1: if(!(c->flags&0x40u)){c->ip=0x02B6u;}else c->ip=0x02B3u;break; /* jne 0x2b6 */
        case 0x02B3: c->ip=0x08CEu;break; /* jmp 0x8ce */
        case 0x02B6: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x02B9u;break; /* les di, ptr [bp + 6] */
        case 0x02B9: wr16(b,c->ss,(uint16_t)(c->bp+0xFFD8u),(uint16_t)(c->di));c->ip=0x02BCu;break; /* mov word ptr [bp - 0x28], di */
        case 0x02BC: wr16(b,c->ss,(uint16_t)(c->bp+0xFFDAu),(uint16_t)(c->es));c->ip=0x02BFu;break; /* mov word ptr [bp - 0x26], es */
        case 0x02BF: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x02C1u;break; /* xor ax, ax */
        case 0x02C1: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE4u),(uint16_t)(c->ax));c->ip=0x02C4u;break; /* mov word ptr [bp - 0x1c], ax */
        case 0x02C4: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x02C6u;break; /* xor ax, ax */
        case 0x02C6: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE2u),(uint16_t)(c->ax));c->ip=0x02C9u;break; /* mov word ptr [bp - 0x1e], ax */
        case 0x02C9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x4A1Eu))));c->ip=0x02CCu;break; /* mov al, byte ptr [0x4a1e] */
        case 0x02CC: (void)arith(c,(uint8_t)c->ax,0x00u,0u,8u,1u);c->ip=0x02CEu;break; /* cmp al, 0 */
        case 0x02CE: if((c->flags&0x40u)){c->ip=0x02D3u;}else c->ip=0x02D0u;break; /* je 0x2d3 */
        case 0x02D0: c->ip=0x05EFu;break; /* jmp 0x5ef */
        case 0x02D3: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x02D6u;break; /* les di, ptr [bp - 0x28] */
        case 0x02D6: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0008u))));c->ip=0x02DAu;break; /* mov al, byte ptr es:[di + 8] */
        case 0x02DA: wr8(b,c->ss,(uint16_t)(c->bp+0xFFD7u),(uint8_t)((uint8_t)c->ax));c->ip=0x02DDu;break; /* mov byte ptr [bp - 0x29], al */
        case 0x02DD: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x02DFu;break; /* mov al, 1 */
        case 0x02DF: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFD7u)),0u,8u,1u);c->ip=0x02E2u;break; /* cmp al, byte ptr [bp - 0x29] */
        case 0x02E2: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x02E7u;}else c->ip=0x02E4u;break; /* jbe 0x2e7 */
        case 0x02E4: c->ip=0x05ECu;break; /* jmp 0x5ec */
        case 0x02E7: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint8_t)((uint8_t)c->ax));c->ip=0x02EAu;break; /* mov byte ptr [bp - 0x16], al */
        case 0x02EA: c->ip=0x02EFu;break; /* jmp 0x2ef */
        case 0x02EC: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEAu)),8u,0u)));c->ip=0x02EFu;break; /* inc byte ptr [bp - 0x16] */
        case 0x02EF: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x02F2u;break; /* les di, ptr [bp - 0x28] */
        case 0x02F2: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x02F5u;break; /* mov ax, word ptr es:[di] */
        case 0x02F5: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x02F6u;break; /* dec ax */
        case 0x02F6: wr16(b,c->ss,(uint16_t)(c->bp+0xFFD5u),(uint16_t)(c->ax));c->ip=0x02F9u;break; /* mov word ptr [bp - 0x2b], ax */
        case 0x02F9: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x02FBu;break; /* xor ax, ax */
        case 0x02FB: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD5u)),0u,16u,1u);c->ip=0x02FEu;break; /* cmp ax, word ptr [bp - 0x2b] */
        case 0x02FE: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0303u;}else c->ip=0x0300u;break; /* jbe 0x303 */
        case 0x0300: c->ip=0x05E1u;break; /* jmp 0x5e1 */
        case 0x0303: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint16_t)(c->ax));c->ip=0x0306u;break; /* mov word ptr [bp - 0x1a], ax */
        case 0x0306: c->ip=0x030Bu;break; /* jmp 0x30b */
        case 0x0308: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE6u)),16u,0u)));c->ip=0x030Bu;break; /* inc word ptr [bp - 0x1a] */
        case 0x030B: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x030Eu;break; /* les di, ptr [bp - 0x28] */
        case 0x030E: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0312u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x0312: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0313u;break; /* dec ax */
        case 0x0313: wr16(b,c->ss,(uint16_t)(c->bp+0xFFD3u),(uint16_t)(c->ax));c->ip=0x0316u;break; /* mov word ptr [bp - 0x2d], ax */
        case 0x0316: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0318u;break; /* xor ax, ax */
        case 0x0318: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD3u)),0u,16u,1u);c->ip=0x031Bu;break; /* cmp ax, word ptr [bp - 0x2d] */
        case 0x031B: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0320u;}else c->ip=0x031Du;break; /* jbe 0x320 */
        case 0x031D: c->ip=0x05D6u;break; /* jmp 0x5d6 */
        case 0x0320: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(c->ax));c->ip=0x0323u;break; /* mov word ptr [bp - 0x18], ax */
        case 0x0323: c->ip=0x0328u;break; /* jmp 0x328 */
        case 0x0325: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)),16u,0u)));c->ip=0x0328u;break; /* inc word ptr [bp - 0x18] */
        case 0x0328: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x000Eu)));c->ip=0x032Bu;break; /* mov ax, word ptr [bp + 0xe] */
        case 0x032B: {uint16_t o=(uint16_t)(c->bp+0x0010u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x032Eu;break; /* les di, ptr [bp + 0x10] */
        case 0x032E: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0330u;break; /* add di, ax */
        case 0x0330: push(b,c,c->es);c->ip=0x0331u;break; /* push es */
        case 0x0331: push(b,c,c->di);c->ip=0x0332u;break; /* push di */
        case 0x0332: c->di=(uint16_t)(c->bp+0xFFEBu);c->ip=0x0335u;break; /* lea di, [bp - 0x15] */
        case 0x0335: push(b,c,c->ss);c->ip=0x0336u;break; /* push ss */
        case 0x0336: push(b,c,c->di);c->ip=0x0337u;break; /* push di */
        case 0x0337: c->ax=(uint16_t)(0x0004u);c->ip=0x033Au;break; /* mov ax, 4 */
        case 0x033A: push(b,c,c->ax);c->ip=0x033Bu;break; /* push ax */
        case 0x033B: push(b,c,c->cs);push(b,c,0x0340u);c->cs=rd16(b,c->cs,0x033Eu);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0340u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x0340: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0343u;break; /* les di, ptr [bp - 0x28] */
        case 0x0343: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x0347u;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x0347: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x034Bu;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x034B: if((c->flags&0x40u)){c->ip=0x03C8u;}else c->ip=0x034Du;break; /* je 0x3c8 */
        case 0x034D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Au))));c->ip=0x0350u;break; /* mov al, byte ptr [bp + 0xa] */
        case 0x0350: push(b,c,c->ax);c->ip=0x0351u;break; /* push ax */
        case 0x0351: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEDu)));c->ip=0x0354u;break; /* push word ptr [bp - 0x13] */
        case 0x0354: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)));c->ip=0x0357u;break; /* push word ptr [bp - 0x15] */
        case 0x0357: push(b,c,c->cs);c->ip=0x0358u;break; /* push cs */
        case 0x0358: push(b,c,0x35Bu);c->ip=0;if(!call_bitmask(b,c))return STATUS(CALLEE);if(c->cs!=caller||c->ip!=0x35Bu)return STATUS(TRANSFER);break; /* call 0 */
        case 0x035B: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE1u),(uint8_t)((uint8_t)c->ax));c->ip=0x035Eu;break; /* mov byte ptr [bp - 0x1f], al */
        case 0x035E: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDEu),(uint8_t)(0x80u));c->ip=0x0362u;break; /* mov byte ptr [bp - 0x22], 0x80 */
        case 0x0362: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDFu),(uint8_t)(0x01u));c->ip=0x0366u;break; /* mov byte ptr [bp - 0x21], 1 */
        case 0x0366: c->ip=0x036Bu;break; /* jmp 0x36b */
        case 0x0368: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDFu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDFu)),8u,0u)));c->ip=0x036Bu;break; /* inc byte ptr [bp - 0x21] */
        case 0x036B: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE0u),(uint8_t)(0x04u));c->ip=0x036Fu;break; /* mov byte ptr [bp - 0x20], 4 */
        case 0x036F: c->ip=0x0374u;break; /* jmp 0x374 */
        case 0x0371: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE0u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),8u,0u)));c->ip=0x0374u;break; /* inc byte ptr [bp - 0x20] */
        case 0x0374: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFDEu))));c->ip=0x0377u;break; /* mov al, byte ptr [bp - 0x22] */
        case 0x0377: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&rd8(b,c->ss,(uint16_t)(c->bp+0xFFE1u))),8u)));c->ip=0x037Au;break; /* and al, byte ptr [bp - 0x1f] */
        case 0x037A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->ax),8u)));c->ip=0x037Cu;break; /* or al, al */
        case 0x037C: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x03AFu;}else c->ip=0x037Eu;break; /* jbe 0x3af */
        case 0x037E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x0381u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x0381: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0383u;break; /* xor ah, ah */
        case 0x0383: c->di=(uint16_t)(c->ax);c->ip=0x0385u;break; /* mov di, ax */
        case 0x0385: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0387u;break; /* shl di, 1 */
        case 0x0387: c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(c->di+0x25E5u)));c->ip=0x038Bu;break; /* mov dx, word ptr [di + 0x25e5] */
        case 0x038B: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE2u)));c->ip=0x038Eu;break; /* mov ax, word ptr [bp - 0x1e] */
        case 0x038E: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0391u;break; /* les di, ptr [bp - 0x28] */
        case 0x0391: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0395u;break; /* les di, ptr es:[di + 0x13] */
        case 0x0395: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0397u;break; /* add di, ax */
        case 0x0397: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di))));c->ip=0x039Au;break; /* mov al, byte ptr es:[di] */
        case 0x039A: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x039Cu;break; /* xor ah, ah */
        case 0x039C: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|c->dx),16u));c->ip=0x039Eu;break; /* or ax, dx */
        case 0x039E: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x03A0u;break; /* mov dl, al */
        case 0x03A0: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE2u)));c->ip=0x03A3u;break; /* mov ax, word ptr [bp - 0x1e] */
        case 0x03A3: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x03A6u;break; /* les di, ptr [bp - 0x28] */
        case 0x03A6: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x03AAu;break; /* les di, ptr es:[di + 0x13] */
        case 0x03AA: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x03ACu;break; /* add di, ax */
        case 0x03AC: wr8(b,c->es,(uint16_t)(c->di),(uint8_t)((uint8_t)c->dx));c->ip=0x03AFu;break; /* mov byte ptr es:[di], dl */
        case 0x03AF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFDEu))));c->ip=0x03B2u;break; /* mov al, byte ptr [bp - 0x22] */
        case 0x03B2: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x03B4u;break; /* xor ah, ah */
        case 0x03B4: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x03B6u;break; /* shr ax, 1 */
        case 0x03B6: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDEu),(uint8_t)((uint8_t)c->ax));c->ip=0x03B9u;break; /* mov byte ptr [bp - 0x22], al */
        case 0x03B9: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),0x07u,0u,8u,1u);c->ip=0x03BDu;break; /* cmp byte ptr [bp - 0x20], 7 */
        case 0x03BD: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x03BDu;return STATUS(LIMIT);}++loops;c->ip=0x0371u;}else c->ip=0x03BFu;break; /* jne 0x371 */
        case 0x03BF: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE2u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE2u)),16u,0u)));c->ip=0x03C2u;break; /* inc word ptr [bp - 0x1e] */
        case 0x03C2: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDFu)),0x02u,0u,8u,1u);c->ip=0x03C6u;break; /* cmp byte ptr [bp - 0x21], 2 */
        case 0x03C6: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x03C6u;return STATUS(LIMIT);}++loops;c->ip=0x0368u;}else c->ip=0x03C8u;break; /* jne 0x368 */
        case 0x03C8: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE0u),(uint8_t)(0x00u));c->ip=0x03CCu;break; /* mov byte ptr [bp - 0x20], 0 */
        case 0x03CC: c->ip=0x03D1u;break; /* jmp 0x3d1 */
        case 0x03CE: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE0u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),8u,0u)));c->ip=0x03D1u;break; /* inc byte ptr [bp - 0x20] */
        case 0x03D1: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x03D4u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x03D4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(shift(c,(uint8_t)c->ax,(uint8_t)(0x01u),8u,1u)));c->ip=0x03D6u;break; /* shr al, 1 */
        case 0x03D6: if(!(c->flags&1u)){c->ip=0x0427u;}else c->ip=0x03D8u;break; /* jae 0x427 */
        case 0x03D8: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x03DBu;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x03DB: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x03DDu;break; /* xor ah, ah */
        case 0x03DD: push(b,c,c->ax);c->ip=0x03DEu;break; /* push ax */
        case 0x03DE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x03E1u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x03E1: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x03E3u;break; /* xor ah, ah */
        case 0x03E3: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x03E5u;break; /* shr ax, 1 */
        case 0x03E5: c->di=(uint16_t)(c->ax);c->ip=0x03E7u;break; /* mov di, ax */
        case 0x03E7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFEBu))));c->ip=0x03EAu;break; /* mov al, byte ptr [bp + di - 0x15] */
        case 0x03EA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0x0Fu),8u)));c->ip=0x03ECu;break; /* and al, 0xf */
        case 0x03EC: push(b,c,c->ax);c->ip=0x03EDu;break; /* push ax */
        case 0x03ED: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x03F0u;break; /* les di, ptr [bp - 0x28] */
        case 0x03F0: c->di=(uint16_t)(arith(c,c->di,0x0009u,0u,16u,0u));c->ip=0x03F4u;break; /* add di, 9 */
        case 0x03F4: push(b,c,c->es);c->ip=0x03F5u;break; /* push es */
        case 0x03F5: push(b,c,c->di);c->ip=0x03F6u;break; /* push di */
        case 0x03F6: push(b,c,c->cs);c->ip=0x03F7u;break; /* push cs */
        case 0x03F7: push(b,c,0x3FAu);c->ip=0x7Bu;break; /* call 0x7b */
        case 0x03FA: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x03FCu;break; /* xor ah, ah */
        case 0x03FC: c->di=(uint16_t)(c->ax);c->ip=0x03FEu;break; /* mov di, ax */
        case 0x03FE: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0400u;break; /* shl di, 1 */
        case 0x0400: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0402u;break; /* shl di, 1 */
        case 0x0402: c->ax=(uint16_t)(pop(b,c));c->ip=0x0403u;break; /* pop ax */
        case 0x0403: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0405u;break; /* add di, ax */
        case 0x0405: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x25FAu))));c->ip=0x0409u;break; /* mov dl, byte ptr [di + 0x25fa] */
        case 0x0409: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x040Cu;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x040C: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x040Fu;break; /* les di, ptr [bp - 0x28] */
        case 0x040F: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0411u;break; /* add di, ax */
        case 0x0411: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x0415u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x0415: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->dx),8u)));c->ip=0x0417u;break; /* or al, dl */
        case 0x0417: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x0419u;break; /* mov dl, al */
        case 0x0419: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x041Cu;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x041C: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x041Fu;break; /* les di, ptr [bp - 0x28] */
        case 0x041F: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0421u;break; /* add di, ax */
        case 0x0421: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x0425u;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x0425: c->ip=0x047Bu;break; /* jmp 0x47b */
        case 0x0427: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x042Au;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x042A: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x042Cu;break; /* xor ah, ah */
        case 0x042C: push(b,c,c->ax);c->ip=0x042Du;break; /* push ax */
        case 0x042D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x0430u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x0430: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0432u;break; /* xor ah, ah */
        case 0x0432: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x0434u;break; /* shr ax, 1 */
        case 0x0434: c->di=(uint16_t)(c->ax);c->ip=0x0436u;break; /* mov di, ax */
        case 0x0436: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFEBu))));c->ip=0x0439u;break; /* mov al, byte ptr [bp + di - 0x15] */
        case 0x0439: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0xF0u),8u)));c->ip=0x043Bu;break; /* and al, 0xf0 */
        case 0x043B: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x043Du;break; /* xor ah, ah */
        case 0x043D: c->cx=(uint16_t)(0x0004u);c->ip=0x0440u;break; /* mov cx, 4 */
        case 0x0440: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->ip=0x0442u;break; /* shr ax, cl */
        case 0x0442: push(b,c,c->ax);c->ip=0x0443u;break; /* push ax */
        case 0x0443: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0446u;break; /* les di, ptr [bp - 0x28] */
        case 0x0446: c->di=(uint16_t)(arith(c,c->di,0x0009u,0u,16u,0u));c->ip=0x044Au;break; /* add di, 9 */
        case 0x044A: push(b,c,c->es);c->ip=0x044Bu;break; /* push es */
        case 0x044B: push(b,c,c->di);c->ip=0x044Cu;break; /* push di */
        case 0x044C: push(b,c,c->cs);c->ip=0x044Du;break; /* push cs */
        case 0x044D: push(b,c,0x450u);c->ip=0x7Bu;break; /* call 0x7b */
        case 0x0450: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0452u;break; /* xor ah, ah */
        case 0x0452: c->di=(uint16_t)(c->ax);c->ip=0x0454u;break; /* mov di, ax */
        case 0x0454: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0456u;break; /* shl di, 1 */
        case 0x0456: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0458u;break; /* shl di, 1 */
        case 0x0458: c->ax=(uint16_t)(pop(b,c));c->ip=0x0459u;break; /* pop ax */
        case 0x0459: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x045Bu;break; /* add di, ax */
        case 0x045B: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x25FAu))));c->ip=0x045Fu;break; /* mov dl, byte ptr [di + 0x25fa] */
        case 0x045F: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x0462u;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x0462: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0465u;break; /* les di, ptr [bp - 0x28] */
        case 0x0465: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0467u;break; /* add di, ax */
        case 0x0467: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x046Bu;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x046B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->dx),8u)));c->ip=0x046Du;break; /* or al, dl */
        case 0x046D: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x046Fu;break; /* mov dl, al */
        case 0x046F: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x0472u;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x0472: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0475u;break; /* les di, ptr [bp - 0x28] */
        case 0x0475: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0477u;break; /* add di, ax */
        case 0x0477: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x047Bu;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x047B: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),0x03u,0u,8u,1u);c->ip=0x047Fu;break; /* cmp byte ptr [bp - 0x20], 3 */
        case 0x047F: if((c->flags&0x40u)){c->ip=0x0484u;}else c->ip=0x0481u;break; /* je 0x484 */
        case 0x0481: if(loops==max_loopbacks){c->ip=0x0481u;return STATUS(LIMIT);}++loops;c->ip=0x03CEu;break; /* jmp 0x3ce */
        case 0x0484: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0487u;break; /* les di, ptr [bp - 0x28] */
        case 0x0487: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x048Bu;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x048B: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x048Fu;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x048F: if((c->flags&0x40u)){c->ip=0x04C2u;}else c->ip=0x0491u;break; /* je 0x4c2 */
        case 0x0491: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE2u)));c->ip=0x0494u;break; /* mov ax, word ptr [bp - 0x1e] */
        case 0x0494: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0495u;break; /* dec ax */
        case 0x0495: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0496u;break; /* dec ax */
        case 0x0496: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0499u;break; /* les di, ptr [bp - 0x28] */
        case 0x0499: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x049Du;break; /* les di, ptr es:[di + 0x13] */
        case 0x049D: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x049Fu;break; /* add di, ax */
        case 0x049F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di))));c->ip=0x04A2u;break; /* mov al, byte ptr es:[di] */
        case 0x04A2: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)((uint8_t)~(uint8_t)c->ax));c->ip=0x4A4u;break; /* not al */
        case 0x04A4: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x04A6u;break; /* mov dl, al */
        case 0x04A6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x04A9u;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x04A9: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x04ACu;break; /* les di, ptr [bp - 0x28] */
        case 0x04AC: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x04AEu;break; /* add di, ax */
        case 0x04AE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x04B2u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x04B2: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&(uint8_t)c->dx),8u)));c->ip=0x04B4u;break; /* and al, dl */
        case 0x04B4: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x04B6u;break; /* mov dl, al */
        case 0x04B6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x04B9u;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x04B9: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x04BCu;break; /* les di, ptr [bp - 0x28] */
        case 0x04BC: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x04BEu;break; /* add di, ax */
        case 0x04BE: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x04C2u;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x04C2: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE4u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)),16u,0u)));c->ip=0x04C5u;break; /* inc word ptr [bp - 0x1c] */
        case 0x04C5: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE0u),(uint8_t)(0x04u));c->ip=0x04C9u;break; /* mov byte ptr [bp - 0x20], 4 */
        case 0x04C9: c->ip=0x04CEu;break; /* jmp 0x4ce */
        case 0x04CB: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE0u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),8u,0u)));c->ip=0x04CEu;break; /* inc byte ptr [bp - 0x20] */
        case 0x04CE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x04D1u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x04D1: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(shift(c,(uint8_t)c->ax,(uint8_t)(0x01u),8u,1u)));c->ip=0x04D3u;break; /* shr al, 1 */
        case 0x04D3: if(!(c->flags&1u)){c->ip=0x0527u;}else c->ip=0x04D5u;break; /* jae 0x527 */
        case 0x04D5: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x04D8u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x04D8: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x04DAu;break; /* xor ah, ah */
        case 0x04DA: c->ax=(uint16_t)(arith(c,c->ax,0x0004u,0u,16u,1u));c->ip=0x04DDu;break; /* sub ax, 4 */
        case 0x04DD: push(b,c,c->ax);c->ip=0x04DEu;break; /* push ax */
        case 0x04DE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x04E1u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x04E1: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x04E3u;break; /* xor ah, ah */
        case 0x04E3: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x04E5u;break; /* shr ax, 1 */
        case 0x04E5: c->di=(uint16_t)(c->ax);c->ip=0x04E7u;break; /* mov di, ax */
        case 0x04E7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFEBu))));c->ip=0x04EAu;break; /* mov al, byte ptr [bp + di - 0x15] */
        case 0x04EA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0x0Fu),8u)));c->ip=0x04ECu;break; /* and al, 0xf */
        case 0x04EC: push(b,c,c->ax);c->ip=0x04EDu;break; /* push ax */
        case 0x04ED: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x04F0u;break; /* les di, ptr [bp - 0x28] */
        case 0x04F0: c->di=(uint16_t)(arith(c,c->di,0x0009u,0u,16u,0u));c->ip=0x04F4u;break; /* add di, 9 */
        case 0x04F4: push(b,c,c->es);c->ip=0x04F5u;break; /* push es */
        case 0x04F5: push(b,c,c->di);c->ip=0x04F6u;break; /* push di */
        case 0x04F6: push(b,c,c->cs);c->ip=0x04F7u;break; /* push cs */
        case 0x04F7: push(b,c,0x4FAu);c->ip=0x7Bu;break; /* call 0x7b */
        case 0x04FA: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x04FCu;break; /* xor ah, ah */
        case 0x04FC: c->di=(uint16_t)(c->ax);c->ip=0x04FEu;break; /* mov di, ax */
        case 0x04FE: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0500u;break; /* shl di, 1 */
        case 0x0500: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0502u;break; /* shl di, 1 */
        case 0x0502: c->ax=(uint16_t)(pop(b,c));c->ip=0x0503u;break; /* pop ax */
        case 0x0503: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0505u;break; /* add di, ax */
        case 0x0505: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x25FAu))));c->ip=0x0509u;break; /* mov dl, byte ptr [di + 0x25fa] */
        case 0x0509: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x050Cu;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x050C: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x050Fu;break; /* les di, ptr [bp - 0x28] */
        case 0x050F: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0511u;break; /* add di, ax */
        case 0x0511: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x0515u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x0515: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->dx),8u)));c->ip=0x0517u;break; /* or al, dl */
        case 0x0517: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x0519u;break; /* mov dl, al */
        case 0x0519: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x051Cu;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x051C: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x051Fu;break; /* les di, ptr [bp - 0x28] */
        case 0x051F: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0521u;break; /* add di, ax */
        case 0x0521: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x0525u;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x0525: c->ip=0x057Eu;break; /* jmp 0x57e */
        case 0x0527: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x052Au;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x052A: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x052Cu;break; /* xor ah, ah */
        case 0x052C: c->ax=(uint16_t)(arith(c,c->ax,0x0004u,0u,16u,1u));c->ip=0x052Fu;break; /* sub ax, 4 */
        case 0x052F: push(b,c,c->ax);c->ip=0x0530u;break; /* push ax */
        case 0x0530: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x0533u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x0533: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0535u;break; /* xor ah, ah */
        case 0x0535: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x0537u;break; /* shr ax, 1 */
        case 0x0537: c->di=(uint16_t)(c->ax);c->ip=0x0539u;break; /* mov di, ax */
        case 0x0539: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFEBu))));c->ip=0x053Cu;break; /* mov al, byte ptr [bp + di - 0x15] */
        case 0x053C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0xF0u),8u)));c->ip=0x053Eu;break; /* and al, 0xf0 */
        case 0x053E: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0540u;break; /* xor ah, ah */
        case 0x0540: c->cx=(uint16_t)(0x0004u);c->ip=0x0543u;break; /* mov cx, 4 */
        case 0x0543: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->ip=0x0545u;break; /* shr ax, cl */
        case 0x0545: push(b,c,c->ax);c->ip=0x0546u;break; /* push ax */
        case 0x0546: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0549u;break; /* les di, ptr [bp - 0x28] */
        case 0x0549: c->di=(uint16_t)(arith(c,c->di,0x0009u,0u,16u,0u));c->ip=0x054Du;break; /* add di, 9 */
        case 0x054D: push(b,c,c->es);c->ip=0x054Eu;break; /* push es */
        case 0x054E: push(b,c,c->di);c->ip=0x054Fu;break; /* push di */
        case 0x054F: push(b,c,c->cs);c->ip=0x0550u;break; /* push cs */
        case 0x0550: push(b,c,0x553u);c->ip=0x7Bu;break; /* call 0x7b */
        case 0x0553: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0555u;break; /* xor ah, ah */
        case 0x0555: c->di=(uint16_t)(c->ax);c->ip=0x0557u;break; /* mov di, ax */
        case 0x0557: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0559u;break; /* shl di, 1 */
        case 0x0559: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x055Bu;break; /* shl di, 1 */
        case 0x055B: c->ax=(uint16_t)(pop(b,c));c->ip=0x055Cu;break; /* pop ax */
        case 0x055C: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x055Eu;break; /* add di, ax */
        case 0x055E: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x25FAu))));c->ip=0x0562u;break; /* mov dl, byte ptr [di + 0x25fa] */
        case 0x0562: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x0565u;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x0565: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0568u;break; /* les di, ptr [bp - 0x28] */
        case 0x0568: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x056Au;break; /* add di, ax */
        case 0x056A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x056Eu;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x056E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->dx),8u)));c->ip=0x0570u;break; /* or al, dl */
        case 0x0570: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x0572u;break; /* mov dl, al */
        case 0x0572: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x0575u;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x0575: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0578u;break; /* les di, ptr [bp - 0x28] */
        case 0x0578: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x057Au;break; /* add di, ax */
        case 0x057A: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x057Eu;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x057E: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),0x07u,0u,8u,1u);c->ip=0x0582u;break; /* cmp byte ptr [bp - 0x20], 7 */
        case 0x0582: if((c->flags&0x40u)){c->ip=0x0587u;}else c->ip=0x0584u;break; /* je 0x587 */
        case 0x0584: if(loops==max_loopbacks){c->ip=0x0584u;return STATUS(LIMIT);}++loops;c->ip=0x04CBu;break; /* jmp 0x4cb */
        case 0x0587: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x058Au;break; /* les di, ptr [bp - 0x28] */
        case 0x058A: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x058Eu;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x058E: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x0592u;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x0592: if((c->flags&0x40u)){c->ip=0x05C4u;}else c->ip=0x0594u;break; /* je 0x5c4 */
        case 0x0594: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE2u)));c->ip=0x0597u;break; /* mov ax, word ptr [bp - 0x1e] */
        case 0x0597: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0598u;break; /* dec ax */
        case 0x0598: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x059Bu;break; /* les di, ptr [bp - 0x28] */
        case 0x059B: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x059Fu;break; /* les di, ptr es:[di + 0x13] */
        case 0x059F: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x05A1u;break; /* add di, ax */
        case 0x05A1: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di))));c->ip=0x05A4u;break; /* mov al, byte ptr es:[di] */
        case 0x05A4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)((uint8_t)~(uint8_t)c->ax));c->ip=0x5A6u;break; /* not al */
        case 0x05A6: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x05A8u;break; /* mov dl, al */
        case 0x05A8: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x05ABu;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x05AB: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05AEu;break; /* les di, ptr [bp - 0x28] */
        case 0x05AE: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x05B0u;break; /* add di, ax */
        case 0x05B0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x05B4u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x05B4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&(uint8_t)c->dx),8u)));c->ip=0x05B6u;break; /* and al, dl */
        case 0x05B6: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x05B8u;break; /* mov dl, al */
        case 0x05B8: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x05BBu;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x05BB: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05BEu;break; /* les di, ptr [bp - 0x28] */
        case 0x05BE: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x05C0u;break; /* add di, ax */
        case 0x05C0: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x05C4u;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x05C4: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE4u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)),16u,0u)));c->ip=0x05C7u;break; /* inc word ptr [bp - 0x1c] */
        case 0x05C7: wr16(b,c->ss,(uint16_t)(c->bp+0x000Eu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Eu)),0x0004u,0u,16u,0u)));c->ip=0x05CBu;break; /* add word ptr [bp + 0xe], 4 */
        case 0x05CB: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x05CEu;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x05CE: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD3u)),0u,16u,1u);c->ip=0x05D1u;break; /* cmp ax, word ptr [bp - 0x2d] */
        case 0x05D1: if((c->flags&0x40u)){c->ip=0x05D6u;}else c->ip=0x05D3u;break; /* je 0x5d6 */
        case 0x05D3: if(loops==max_loopbacks){c->ip=0x05D3u;return STATUS(LIMIT);}++loops;c->ip=0x0325u;break; /* jmp 0x325 */
        case 0x05D6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE6u)));c->ip=0x05D9u;break; /* mov ax, word ptr [bp - 0x1a] */
        case 0x05D9: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD5u)),0u,16u,1u);c->ip=0x05DCu;break; /* cmp ax, word ptr [bp - 0x2b] */
        case 0x05DC: if((c->flags&0x40u)){c->ip=0x05E1u;}else c->ip=0x05DEu;break; /* je 0x5e1 */
        case 0x05DE: if(loops==max_loopbacks){c->ip=0x05DEu;return STATUS(LIMIT);}++loops;c->ip=0x0308u;break; /* jmp 0x308 */
        case 0x05E1: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEAu))));c->ip=0x05E4u;break; /* mov al, byte ptr [bp - 0x16] */
        case 0x05E4: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFD7u)),0u,8u,1u);c->ip=0x05E7u;break; /* cmp al, byte ptr [bp - 0x29] */
        case 0x05E7: if((c->flags&0x40u)){c->ip=0x05ECu;}else c->ip=0x05E9u;break; /* je 0x5ec */
        case 0x05E9: if(loops==max_loopbacks){c->ip=0x05E9u;return STATUS(LIMIT);}++loops;c->ip=0x02ECu;break; /* jmp 0x2ec */
        case 0x05EC: c->ip=0x08CEu;break; /* jmp 0x8ce */
        case 0x05EF: (void)arith(c,(uint8_t)c->ax,0x01u,0u,8u,1u);c->ip=0x05F1u;break; /* cmp al, 1 */
        case 0x05F1: if((c->flags&0x40u)){c->ip=0x05F6u;}else c->ip=0x05F3u;break; /* je 0x5f6 */
        case 0x05F3: c->ip=0x07ACu;break; /* jmp 0x7ac */
        case 0x05F6: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x05F9u;break; /* les di, ptr [bp - 0x28] */
        case 0x05F9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0008u))));c->ip=0x05FDu;break; /* mov al, byte ptr es:[di + 8] */
        case 0x05FD: wr8(b,c->ss,(uint16_t)(c->bp+0xFFD7u),(uint8_t)((uint8_t)c->ax));c->ip=0x0600u;break; /* mov byte ptr [bp - 0x29], al */
        case 0x0600: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x0602u;break; /* mov al, 1 */
        case 0x0602: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFD7u)),0u,8u,1u);c->ip=0x0605u;break; /* cmp al, byte ptr [bp - 0x29] */
        case 0x0605: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x060Au;}else c->ip=0x0607u;break; /* jbe 0x60a */
        case 0x0607: c->ip=0x07A9u;break; /* jmp 0x7a9 */
        case 0x060A: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint8_t)((uint8_t)c->ax));c->ip=0x060Du;break; /* mov byte ptr [bp - 0x16], al */
        case 0x060D: c->ip=0x0612u;break; /* jmp 0x612 */
        case 0x060F: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEAu)),8u,0u)));c->ip=0x0612u;break; /* inc byte ptr [bp - 0x16] */
        case 0x0612: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0615u;break; /* les di, ptr [bp - 0x28] */
        case 0x0615: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0618u;break; /* mov ax, word ptr es:[di] */
        case 0x0618: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0619u;break; /* dec ax */
        case 0x0619: wr16(b,c->ss,(uint16_t)(c->bp+0xFFD5u),(uint16_t)(c->ax));c->ip=0x061Cu;break; /* mov word ptr [bp - 0x2b], ax */
        case 0x061C: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x061Eu;break; /* xor ax, ax */
        case 0x061E: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD5u)),0u,16u,1u);c->ip=0x0621u;break; /* cmp ax, word ptr [bp - 0x2b] */
        case 0x0621: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0626u;}else c->ip=0x0623u;break; /* jbe 0x626 */
        case 0x0623: c->ip=0x079Eu;break; /* jmp 0x79e */
        case 0x0626: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint16_t)(c->ax));c->ip=0x0629u;break; /* mov word ptr [bp - 0x1a], ax */
        case 0x0629: c->ip=0x062Eu;break; /* jmp 0x62e */
        case 0x062B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE6u)),16u,0u)));c->ip=0x062Eu;break; /* inc word ptr [bp - 0x1a] */
        case 0x062E: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0631u;break; /* les di, ptr [bp - 0x28] */
        case 0x0631: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0635u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x0635: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0636u;break; /* dec ax */
        case 0x0636: wr16(b,c->ss,(uint16_t)(c->bp+0xFFD3u),(uint16_t)(c->ax));c->ip=0x0639u;break; /* mov word ptr [bp - 0x2d], ax */
        case 0x0639: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x063Bu;break; /* xor ax, ax */
        case 0x063B: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD3u)),0u,16u,1u);c->ip=0x063Eu;break; /* cmp ax, word ptr [bp - 0x2d] */
        case 0x063E: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0643u;}else c->ip=0x0640u;break; /* jbe 0x643 */
        case 0x0640: c->ip=0x0793u;break; /* jmp 0x793 */
        case 0x0643: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(c->ax));c->ip=0x0646u;break; /* mov word ptr [bp - 0x18], ax */
        case 0x0646: c->ip=0x064Bu;break; /* jmp 0x64b */
        case 0x0648: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)),16u,0u)));c->ip=0x064Bu;break; /* inc word ptr [bp - 0x18] */
        case 0x064B: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x000Eu)));c->ip=0x064Eu;break; /* mov ax, word ptr [bp + 0xe] */
        case 0x064E: {uint16_t o=(uint16_t)(c->bp+0x0010u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0651u;break; /* les di, ptr [bp + 0x10] */
        case 0x0651: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0653u;break; /* add di, ax */
        case 0x0653: push(b,c,c->es);c->ip=0x0654u;break; /* push es */
        case 0x0654: push(b,c,c->di);c->ip=0x0655u;break; /* push di */
        case 0x0655: c->di=(uint16_t)(c->bp+0xFFEBu);c->ip=0x0658u;break; /* lea di, [bp - 0x15] */
        case 0x0658: push(b,c,c->ss);c->ip=0x0659u;break; /* push ss */
        case 0x0659: push(b,c,c->di);c->ip=0x065Au;break; /* push di */
        case 0x065A: c->ax=(uint16_t)(0x0004u);c->ip=0x065Du;break; /* mov ax, 4 */
        case 0x065D: push(b,c,c->ax);c->ip=0x065Eu;break; /* push ax */
        case 0x065E: push(b,c,c->cs);push(b,c,0x0663u);c->cs=rd16(b,c->cs,0x0661u);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0663u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x0663: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0666u;break; /* les di, ptr [bp - 0x28] */
        case 0x0666: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x066Au;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x066A: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x066Eu;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x066E: if((c->flags&0x40u)){c->ip=0x0692u;}else c->ip=0x0670u;break; /* je 0x692 */
        case 0x0670: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Au))));c->ip=0x0673u;break; /* mov al, byte ptr [bp + 0xa] */
        case 0x0673: push(b,c,c->ax);c->ip=0x0674u;break; /* push ax */
        case 0x0674: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEDu)));c->ip=0x0677u;break; /* push word ptr [bp - 0x13] */
        case 0x0677: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)));c->ip=0x067Au;break; /* push word ptr [bp - 0x15] */
        case 0x067A: push(b,c,c->cs);c->ip=0x067Bu;break; /* push cs */
        case 0x067B: push(b,c,0x67Eu);c->ip=0;if(!call_bitmask(b,c))return STATUS(CALLEE);if(c->cs!=caller||c->ip!=0x67Eu)return STATUS(TRANSFER);break; /* call 0 */
        case 0x067E: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x0680u;break; /* mov dl, al */
        case 0x0680: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE2u)));c->ip=0x0683u;break; /* mov ax, word ptr [bp - 0x1e] */
        case 0x0683: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0686u;break; /* les di, ptr [bp - 0x28] */
        case 0x0686: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x068Au;break; /* les di, ptr es:[di + 0x13] */
        case 0x068A: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x068Cu;break; /* add di, ax */
        case 0x068C: wr8(b,c->es,(uint16_t)(c->di),(uint8_t)((uint8_t)c->dx));c->ip=0x068Fu;break; /* mov byte ptr es:[di], dl */
        case 0x068F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE2u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE2u)),16u,0u)));c->ip=0x0692u;break; /* inc word ptr [bp - 0x1e] */
        case 0x0692: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDEu),(uint8_t)(0x80u));c->ip=0x0696u;break; /* mov byte ptr [bp - 0x22], 0x80 */
        case 0x0696: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE0u),(uint8_t)(0x00u));c->ip=0x069Au;break; /* mov byte ptr [bp - 0x20], 0 */
        case 0x069A: c->ip=0x069Fu;break; /* jmp 0x69f */
        case 0x069C: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE0u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),8u,0u)));c->ip=0x069Fu;break; /* inc byte ptr [bp - 0x20] */
        case 0x069F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x06A2u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x06A2: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(shift(c,(uint8_t)c->ax,(uint8_t)(0x01u),8u,1u)));c->ip=0x06A4u;break; /* shr al, 1 */
        case 0x06A4: if(!(c->flags&1u)){c->ip=0x06B9u;}else c->ip=0x06A6u;break; /* jae 0x6b9 */
        case 0x06A6: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x06A9u;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x06A9: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x06ABu;break; /* xor ah, ah */
        case 0x06AB: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x06ADu;break; /* shr ax, 1 */
        case 0x06AD: c->di=(uint16_t)(c->ax);c->ip=0x06AFu;break; /* mov di, ax */
        case 0x06AF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFEBu))));c->ip=0x06B2u;break; /* mov al, byte ptr [bp + di - 0x15] */
        case 0x06B2: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0x0Fu),8u)));c->ip=0x06B4u;break; /* and al, 0xf */
        case 0x06B4: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDCu),(uint8_t)((uint8_t)c->ax));c->ip=0x06B7u;break; /* mov byte ptr [bp - 0x24], al */
        case 0x06B7: c->ip=0x06CFu;break; /* jmp 0x6cf */
        case 0x06B9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u))));c->ip=0x06BCu;break; /* mov al, byte ptr [bp - 0x20] */
        case 0x06BC: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x06BEu;break; /* xor ah, ah */
        case 0x06BE: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x06C0u;break; /* shr ax, 1 */
        case 0x06C0: c->di=(uint16_t)(c->ax);c->ip=0x06C2u;break; /* mov di, ax */
        case 0x06C2: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFEBu))));c->ip=0x06C5u;break; /* mov al, byte ptr [bp + di - 0x15] */
        case 0x06C5: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x06C7u;break; /* xor ah, ah */
        case 0x06C7: c->cx=(uint16_t)(0x0004u);c->ip=0x06CAu;break; /* mov cx, 4 */
        case 0x06CA: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->ip=0x06CCu;break; /* shr ax, cl */
        case 0x06CC: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDCu),(uint8_t)((uint8_t)c->ax));c->ip=0x06CFu;break; /* mov byte ptr [bp - 0x24], al */
        case 0x06CF: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDDu),(uint8_t)(0x00u));c->ip=0x06D3u;break; /* mov byte ptr [bp - 0x23], 0 */
        case 0x06D3: c->ip=0x06D8u;break; /* jmp 0x6d8 */
        case 0x06D5: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDDu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDDu)),8u,0u)));c->ip=0x06D8u;break; /* inc byte ptr [bp - 0x23] */
        case 0x06D8: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFDDu))));c->ip=0x06DBu;break; /* mov al, byte ptr [bp - 0x23] */
        case 0x06DB: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x06DDu;break; /* xor ah, ah */
        case 0x06DD: c->di=(uint16_t)(c->ax);c->ip=0x06DFu;break; /* mov di, ax */
        case 0x06DF: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x25F6u))));c->ip=0x06E3u;break; /* mov al, byte ptr [di + 0x25f6] */
        case 0x06E3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&rd8(b,c->ss,(uint16_t)(c->bp+0xFFDCu))),8u)));c->ip=0x06E6u;break; /* and al, byte ptr [bp - 0x24] */
        case 0x06E6: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->ax),8u)));c->ip=0x06E8u;break; /* or al, al */
        case 0x06E8: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0711u;}else c->ip=0x06EAu;break; /* jbe 0x711 */
        case 0x06EA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFDDu))));c->ip=0x06EDu;break; /* mov al, byte ptr [bp - 0x23] */
        case 0x06ED: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x06EFu;break; /* xor ah, ah */
        case 0x06EF: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)),0u,16u,0u));c->ip=0x06F2u;break; /* add ax, word ptr [bp - 0x1c] */
        case 0x06F2: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x06F5u;break; /* les di, ptr [bp - 0x28] */
        case 0x06F5: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x06F7u;break; /* add di, ax */
        case 0x06F7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x06FBu;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x06FB: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|rd8(b,c->ss,(uint16_t)(c->bp+0xFFDEu))),8u)));c->ip=0x06FEu;break; /* or al, byte ptr [bp - 0x22] */
        case 0x06FE: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x0700u;break; /* mov dl, al */
        case 0x0700: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFDDu))));c->ip=0x0703u;break; /* mov al, byte ptr [bp - 0x23] */
        case 0x0703: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0705u;break; /* xor ah, ah */
        case 0x0705: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)),0u,16u,0u));c->ip=0x0708u;break; /* add ax, word ptr [bp - 0x1c] */
        case 0x0708: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x070Bu;break; /* les di, ptr [bp - 0x28] */
        case 0x070B: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x070Du;break; /* add di, ax */
        case 0x070D: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x0711u;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x0711: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDDu)),0x03u,0u,8u,1u);c->ip=0x0715u;break; /* cmp byte ptr [bp - 0x23], 3 */
        case 0x0715: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x0715u;return STATUS(LIMIT);}++loops;c->ip=0x06D5u;}else c->ip=0x0717u;break; /* jne 0x6d5 */
        case 0x0717: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFDEu))));c->ip=0x071Au;break; /* mov al, byte ptr [bp - 0x22] */
        case 0x071A: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x071Cu;break; /* xor ah, ah */
        case 0x071C: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x071Eu;break; /* shr ax, 1 */
        case 0x071E: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDEu),(uint8_t)((uint8_t)c->ax));c->ip=0x0721u;break; /* mov byte ptr [bp - 0x22], al */
        case 0x0721: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE0u)),0x07u,0u,8u,1u);c->ip=0x0725u;break; /* cmp byte ptr [bp - 0x20], 7 */
        case 0x0725: if((c->flags&0x40u)){c->ip=0x072Au;}else c->ip=0x0727u;break; /* je 0x72a */
        case 0x0727: if(loops==max_loopbacks){c->ip=0x0727u;return STATUS(LIMIT);}++loops;c->ip=0x069Cu;break; /* jmp 0x69c */
        case 0x072A: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x072Du;break; /* les di, ptr [bp - 0x28] */
        case 0x072D: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x0731u;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x0731: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x0735u;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x0735: if((c->flags&0x40u)){c->ip=0x0780u;}else c->ip=0x0737u;break; /* je 0x780 */
        case 0x0737: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDDu),(uint8_t)(0x00u));c->ip=0x073Bu;break; /* mov byte ptr [bp - 0x23], 0 */
        case 0x073B: c->ip=0x0740u;break; /* jmp 0x740 */
        case 0x073D: wr8(b,c->ss,(uint16_t)(c->bp+0xFFDDu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDDu)),8u,0u)));c->ip=0x0740u;break; /* inc byte ptr [bp - 0x23] */
        case 0x0740: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE2u)));c->ip=0x0743u;break; /* mov ax, word ptr [bp - 0x1e] */
        case 0x0743: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0744u;break; /* dec ax */
        case 0x0744: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0747u;break; /* les di, ptr [bp - 0x28] */
        case 0x0747: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x074Bu;break; /* les di, ptr es:[di + 0x13] */
        case 0x074B: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x074Du;break; /* add di, ax */
        case 0x074D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di))));c->ip=0x0750u;break; /* mov al, byte ptr es:[di] */
        case 0x0750: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)((uint8_t)~(uint8_t)c->ax));c->ip=0x752u;break; /* not al */
        case 0x0752: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x0754u;break; /* mov dl, al */
        case 0x0754: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFDDu))));c->ip=0x0757u;break; /* mov al, byte ptr [bp - 0x23] */
        case 0x0757: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0759u;break; /* xor ah, ah */
        case 0x0759: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)),0u,16u,0u));c->ip=0x075Cu;break; /* add ax, word ptr [bp - 0x1c] */
        case 0x075C: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x075Fu;break; /* les di, ptr [bp - 0x28] */
        case 0x075F: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0761u;break; /* add di, ax */
        case 0x0761: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x0765u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x0765: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&(uint8_t)c->dx),8u)));c->ip=0x0767u;break; /* and al, dl */
        case 0x0767: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x0769u;break; /* mov dl, al */
        case 0x0769: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFDDu))));c->ip=0x076Cu;break; /* mov al, byte ptr [bp - 0x23] */
        case 0x076C: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x076Eu;break; /* xor ah, ah */
        case 0x076E: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)),0u,16u,0u));c->ip=0x0771u;break; /* add ax, word ptr [bp - 0x1c] */
        case 0x0771: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0774u;break; /* les di, ptr [bp - 0x28] */
        case 0x0774: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0776u;break; /* add di, ax */
        case 0x0776: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x077Au;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x077A: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFDDu)),0x03u,0u,8u,1u);c->ip=0x077Eu;break; /* cmp byte ptr [bp - 0x23], 3 */
        case 0x077E: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x077Eu;return STATUS(LIMIT);}++loops;c->ip=0x073Du;}else c->ip=0x0780u;break; /* jne 0x73d */
        case 0x0780: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE4u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)),0x0004u,0u,16u,0u)));c->ip=0x0784u;break; /* add word ptr [bp - 0x1c], 4 */
        case 0x0784: wr16(b,c->ss,(uint16_t)(c->bp+0x000Eu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Eu)),0x0004u,0u,16u,0u)));c->ip=0x0788u;break; /* add word ptr [bp + 0xe], 4 */
        case 0x0788: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x078Bu;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x078B: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD3u)),0u,16u,1u);c->ip=0x078Eu;break; /* cmp ax, word ptr [bp - 0x2d] */
        case 0x078E: if((c->flags&0x40u)){c->ip=0x0793u;}else c->ip=0x0790u;break; /* je 0x793 */
        case 0x0790: if(loops==max_loopbacks){c->ip=0x0790u;return STATUS(LIMIT);}++loops;c->ip=0x0648u;break; /* jmp 0x648 */
        case 0x0793: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE6u)));c->ip=0x0796u;break; /* mov ax, word ptr [bp - 0x1a] */
        case 0x0796: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD5u)),0u,16u,1u);c->ip=0x0799u;break; /* cmp ax, word ptr [bp - 0x2b] */
        case 0x0799: if((c->flags&0x40u)){c->ip=0x079Eu;}else c->ip=0x079Bu;break; /* je 0x79e */
        case 0x079B: if(loops==max_loopbacks){c->ip=0x079Bu;return STATUS(LIMIT);}++loops;c->ip=0x062Bu;break; /* jmp 0x62b */
        case 0x079E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEAu))));c->ip=0x07A1u;break; /* mov al, byte ptr [bp - 0x16] */
        case 0x07A1: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFD7u)),0u,8u,1u);c->ip=0x07A4u;break; /* cmp al, byte ptr [bp - 0x29] */
        case 0x07A4: if((c->flags&0x40u)){c->ip=0x07A9u;}else c->ip=0x07A6u;break; /* je 0x7a9 */
        case 0x07A6: if(loops==max_loopbacks){c->ip=0x07A6u;return STATUS(LIMIT);}++loops;c->ip=0x060Fu;break; /* jmp 0x60f */
        case 0x07A9: c->ip=0x08CEu;break; /* jmp 0x8ce */
        case 0x07AC: (void)arith(c,(uint8_t)c->ax,0x02u,0u,8u,1u);c->ip=0x07AEu;break; /* cmp al, 2 */
        case 0x07AE: if((c->flags&0x40u)){c->ip=0x07B3u;}else c->ip=0x07B0u;break; /* je 0x7b3 */
        case 0x07B0: c->ip=0x08CEu;break; /* jmp 0x8ce */
        case 0x07B3: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x07B6u;break; /* les di, ptr [bp - 0x28] */
        case 0x07B6: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0008u))));c->ip=0x07BAu;break; /* mov al, byte ptr es:[di + 8] */
        case 0x07BA: wr8(b,c->ss,(uint16_t)(c->bp+0xFFD7u),(uint8_t)((uint8_t)c->ax));c->ip=0x07BDu;break; /* mov byte ptr [bp - 0x29], al */
        case 0x07BD: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x07BFu;break; /* mov al, 1 */
        case 0x07BF: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFD7u)),0u,8u,1u);c->ip=0x07C2u;break; /* cmp al, byte ptr [bp - 0x29] */
        case 0x07C2: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x07C7u;}else c->ip=0x07C4u;break; /* jbe 0x7c7 */
        case 0x07C4: c->ip=0x08CEu;break; /* jmp 0x8ce */
        case 0x07C7: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint8_t)((uint8_t)c->ax));c->ip=0x07CAu;break; /* mov byte ptr [bp - 0x16], al */
        case 0x07CA: c->ip=0x07CFu;break; /* jmp 0x7cf */
        case 0x07CC: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEAu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEAu)),8u,0u)));c->ip=0x07CFu;break; /* inc byte ptr [bp - 0x16] */
        case 0x07CF: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x000Eu)));c->ip=0x07D2u;break; /* mov ax, word ptr [bp + 0xe] */
        case 0x07D2: {uint16_t o=(uint16_t)(c->bp+0x0010u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x07D5u;break; /* les di, ptr [bp + 0x10] */
        case 0x07D5: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x07D7u;break; /* add di, ax */
        case 0x07D7: push(b,c,c->es);c->ip=0x07D8u;break; /* push es */
        case 0x07D8: push(b,c,c->di);c->ip=0x07D9u;break; /* push di */
        case 0x07D9: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x07DCu;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x07DC: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x07DFu;break; /* les di, ptr [bp - 0x28] */
        case 0x07DF: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x07E1u;break; /* add di, ax */
        case 0x07E1: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x07E5u;break; /* add di, 0x17 */
        case 0x07E5: push(b,c,c->es);c->ip=0x07E6u;break; /* push es */
        case 0x07E6: push(b,c,c->di);c->ip=0x07E7u;break; /* push di */
        case 0x07E7: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x07EAu;break; /* les di, ptr [bp - 0x28] */
        case 0x07EA: push(b,c,rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x07EEu;break; /* push word ptr es:[di + 0x11] */
        case 0x07EE: push(b,c,c->cs);push(b,c,0x07F3u);c->cs=rd16(b,c->cs,0x07F1u);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x07F3u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x07F3: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x07F6u;break; /* les di, ptr [bp - 0x28] */
        case 0x07F6: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x07FAu;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x07FA: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x07FEu;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x07FE: if(!(c->flags&0x40u)){c->ip=0x0803u;}else c->ip=0x0800u;break; /* jne 0x803 */
        case 0x0800: c->ip=0x08AFu;break; /* jmp 0x8af */
        case 0x0803: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x0806u;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x0806: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0809u;break; /* les di, ptr [bp - 0x28] */
        case 0x0809: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->es,(uint16_t)(c->di+0x0011u)),0u,16u,0u));c->ip=0x080Du;break; /* add ax, word ptr es:[di + 0x11] */
        case 0x080D: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x080Eu;break; /* dec ax */
        case 0x080E: wr16(b,c->ss,(uint16_t)(c->bp+0xFFD5u),(uint16_t)(c->ax));c->ip=0x0811u;break; /* mov word ptr [bp - 0x2b], ax */
        case 0x0811: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)));c->ip=0x0814u;break; /* mov ax, word ptr [bp - 0x1c] */
        case 0x0814: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD5u)),0u,16u,1u);c->ip=0x0817u;break; /* cmp ax, word ptr [bp - 0x2b] */
        case 0x0817: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x081Cu;}else c->ip=0x0819u;break; /* jbe 0x81c */
        case 0x0819: c->ip=0x08AFu;break; /* jmp 0x8af */
        case 0x081C: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(c->ax));c->ip=0x081Fu;break; /* mov word ptr [bp - 0x18], ax */
        case 0x081F: c->ip=0x0824u;break; /* jmp 0x824 */
        case 0x0821: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE8u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)),16u,0u)));c->ip=0x0824u;break; /* inc word ptr [bp - 0x18] */
        case 0x0824: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Au))));c->ip=0x0827u;break; /* mov al, byte ptr [bp + 0xa] */
        case 0x0827: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0829u;break; /* xor ah, ah */
        case 0x0829: c->dx=(uint16_t)(c->ax);c->ip=0x082Bu;break; /* mov dx, ax */
        case 0x082B: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x082Eu;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x082E: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0831u;break; /* les di, ptr [bp - 0x28] */
        case 0x0831: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0833u;break; /* add di, ax */
        case 0x0833: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x0837u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x0837: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0839u;break; /* xor ah, ah */
        case 0x0839: c->cx=(uint16_t)(0x0004u);c->ip=0x083Cu;break; /* mov cx, 4 */
        case 0x083C: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->ip=0x083Eu;break; /* shr ax, cl */
        case 0x083E: (void)arith(c,c->ax,c->dx,0u,16u,1u);c->ip=0x0840u;break; /* cmp ax, dx */
        case 0x0840: if(!(c->flags&0x40u)){c->ip=0x0852u;}else c->ip=0x0842u;break; /* jne 0x852 */
        case 0x0842: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x0845u;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x0845: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0848u;break; /* les di, ptr [bp - 0x28] */
        case 0x0848: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x084Cu;break; /* les di, ptr es:[di + 0x13] */
        case 0x084C: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x084Eu;break; /* add di, ax */
        case 0x084E: wr8(b,c->es,(uint16_t)(c->di),(uint8_t)(0xF0u));c->ip=0x0852u;break; /* mov byte ptr es:[di], 0xf0 */
        case 0x0852: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x0855u;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x0855: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0858u;break; /* les di, ptr [bp - 0x28] */
        case 0x0858: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x085Au;break; /* add di, ax */
        case 0x085A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x085Eu;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x085E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0x0Fu),8u)));c->ip=0x0860u;break; /* and al, 0xf */
        case 0x0860: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0x000Au)),0u,8u,1u);c->ip=0x0863u;break; /* cmp al, byte ptr [bp + 0xa] */
        case 0x0863: if(!(c->flags&0x40u)){c->ip=0x0875u;}else c->ip=0x0865u;break; /* jne 0x875 */
        case 0x0865: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x0868u;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x0868: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x086Bu;break; /* les di, ptr [bp - 0x28] */
        case 0x086B: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x086Fu;break; /* les di, ptr es:[di + 0x13] */
        case 0x086F: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0871u;break; /* add di, ax */
        case 0x0871: wr8(b,c->es,(uint16_t)(c->di),(uint8_t)(arith(c,rd8(b,c->es,(uint16_t)(c->di)),0x0Fu,0u,8u,0u)));c->ip=0x0875u;break; /* add byte ptr es:[di], 0xf */
        case 0x0875: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x0878u;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x0878: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x087Bu;break; /* les di, ptr [bp - 0x28] */
        case 0x087B: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x087Fu;break; /* les di, ptr es:[di + 0x13] */
        case 0x087F: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0881u;break; /* add di, ax */
        case 0x0881: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di))));c->ip=0x0884u;break; /* mov al, byte ptr es:[di] */
        case 0x0884: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)((uint8_t)~(uint8_t)c->ax));c->ip=0x886u;break; /* not al */
        case 0x0886: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x0888u;break; /* mov dl, al */
        case 0x0888: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x088Bu;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x088B: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x088Eu;break; /* les di, ptr [bp - 0x28] */
        case 0x088E: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0890u;break; /* add di, ax */
        case 0x0890: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x0894u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x0894: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&(uint8_t)c->dx),8u)));c->ip=0x0896u;break; /* and al, dl */
        case 0x0896: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x0898u;break; /* mov dl, al */
        case 0x0898: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x089Bu;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x089B: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x089Eu;break; /* les di, ptr [bp - 0x28] */
        case 0x089E: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x08A0u;break; /* add di, ax */
        case 0x08A0: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x08A4u;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x08A4: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFE8u)));c->ip=0x08A7u;break; /* mov ax, word ptr [bp - 0x18] */
        case 0x08A7: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFD5u)),0u,16u,1u);c->ip=0x08AAu;break; /* cmp ax, word ptr [bp - 0x2b] */
        case 0x08AA: if((c->flags&0x40u)){c->ip=0x08AFu;}else c->ip=0x08ACu;break; /* je 0x8af */
        case 0x08AC: if(loops==max_loopbacks){c->ip=0x08ACu;return STATUS(LIMIT);}++loops;c->ip=0x0821u;break; /* jmp 0x821 */
        case 0x08AF: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x08B2u;break; /* les di, ptr [bp - 0x28] */
        case 0x08B2: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x08B6u;break; /* mov ax, word ptr es:[di + 0x11] */
        case 0x08B6: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE4u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE4u)),c->ax,0u,16u,0u)));c->ip=0x08B9u;break; /* add word ptr [bp - 0x1c], ax */
        case 0x08B9: {uint16_t o=(uint16_t)(c->bp+0xFFD8u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x08BCu;break; /* les di, ptr [bp - 0x28] */
        case 0x08BC: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0011u)));c->ip=0x08C0u;break; /* mov ax, word ptr es:[di + 0x11] */
        case 0x08C0: wr16(b,c->ss,(uint16_t)(c->bp+0x000Eu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Eu)),c->ax,0u,16u,0u)));c->ip=0x08C3u;break; /* add word ptr [bp + 0xe], ax */
        case 0x08C3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEAu))));c->ip=0x08C6u;break; /* mov al, byte ptr [bp - 0x16] */
        case 0x08C6: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFD7u)),0u,8u,1u);c->ip=0x08C9u;break; /* cmp al, byte ptr [bp - 0x29] */
        case 0x08C9: if((c->flags&0x40u)){c->ip=0x08CEu;}else c->ip=0x08CBu;break; /* je 0x8ce */
        case 0x08CB: if(loops==max_loopbacks){c->ip=0x08CBu;return STATUS(LIMIT);}++loops;c->ip=0x07CCu;break; /* jmp 0x7cc */
        case 0x08CE: c->sp=(uint16_t)(c->bp);c->ip=0x08D0u;break; /* mov sp, bp */
        case 0x08D0: c->bp=(uint16_t)(pop(b,c));c->ip=0x08D1u;break; /* pop bp */
        case 0x08D1: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+14u);return STATUS(OK);break; /* retf 0xe */
        default: return STATUS(TRANSFER);
        }
    }
}
