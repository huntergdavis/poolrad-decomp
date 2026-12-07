/* 0464:15C7 tile bitmap and auxiliary mask mirror. */
#include "poolrad/recovered/resident_464_reverse_1484.h"
#include "poolrad/recovered/resident_0464_mirror_15c7_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include <string.h>
#define MASK (PR_BUS_RAM_SIZE - 1u)
#define STATUS(s) PR_R0464_MIRROR_CPU_##s
typedef pr_r0464_mirror_cpu_status pr_status_t;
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
static void push(pr_bus *b, pr_r0464_mirror_cpu *c, uint16_t v) { c->sp = (uint16_t)(c->sp - 2u); wr16(b, c->ss, c->sp, v); }
static uint16_t pop(pr_bus *b, pr_r0464_mirror_cpu *c) { uint16_t v = rd16(b, c->ss, c->sp); c->sp = (uint16_t)(c->sp + 2u); return v; }
static void szp(pr_r0464_mirror_cpu *c, uint16_t r, unsigned bits)
{
    uint8_t p = (uint8_t)r;
    p ^= (uint8_t)(p >> 4u); p ^= (uint8_t)(p >> 2u); p ^= (uint8_t)(p >> 1u);
    if ((p & 1u) == 0u) c->flags |= 0x04u;
    if ((r & (bits == 8u ? 0xFFu : 0xFFFFu)) == 0u) c->flags |= 0x40u;
    if (r & (bits == 8u ? 0x80u : 0x8000u)) c->flags |= 0x80u;
}
static uint16_t arith(pr_r0464_mirror_cpu *c, uint16_t l, uint16_t r, unsigned carry, unsigned bits, unsigned sub)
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
static uint16_t logic(pr_r0464_mirror_cpu *c, uint16_t v, unsigned bits)
{
    v = (uint16_t)(v & (bits == 8u ? 0xFFu : 0xFFFFu)); c->flags &= (uint16_t)~0x08D5u; szp(c, v, bits); return v;
}
static uint16_t incdec(pr_r0464_mirror_cpu *c, uint16_t v, unsigned bits, unsigned dec)
{
    uint16_t cf = c->flags & 1u; v = arith(c, v, 1u, 0u, bits, dec);
    c->flags = (uint16_t)((c->flags & ~1u) | cf); return v;
}
/* SHL/SHR, count masked to 5 bits; a zero count changes nothing. CF is the last bit out; OF is
 * MSB(v<<(n-1)) ^ MSB(result) for SHL and MSB(v>>(n-1)) ^ MSB(result) for SHR (architectural for n=1,
 * the pinned oracle rule otherwise). */
static uint16_t shift(pr_r0464_mirror_cpu *c, uint16_t v, uint8_t n, unsigned bits, unsigned right)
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
static int call_move(pr_bus *b, pr_r0464_mirror_cpu *c, pr_r0464_mirror_cpu_diagnostic *diag)
{
    pr_system_leaf_cpu inner; int status;
    _Static_assert(sizeof inner == sizeof *c, "CPU layout");
    memcpy(&inner, c, sizeof inner);
    status = (int)pr_system_move_1685(b->ram, PR_BUS_RAM_SIZE, &inner);
    memcpy(c, &inner, sizeof inner);
    diag->move_calls += 1; diag->move_status = status;
    return status != 0 ? STATUS(CALLEE) : 0;
}

static int call_reverse(pr_bus *bus, pr_r0464_mirror_cpu *cpu)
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
    if (!pr_r464_reverse_1484_frame(&state)) return 0;
    cpu->ax = state.cpu.ax;
    cpu->cx = state.cpu.cx;
    cpu->cs = state.cpu.cs;
    cpu->ip = state.cpu.ip;
    cpu->sp = state.cpu.sp;
    cpu->flags = state.cpu.flags;
    return 1;
}

pr_r0464_mirror_cpu_status pr_r0464_mirror_15c7_cpu(pr_bus *b, size_t ram_size, pr_r0464_mirror_cpu *c,
                                                 size_t max_loopbacks, pr_r0464_mirror_cpu_diagnostic *d)
{
    pr_r0464_mirror_cpu_diagnostic fallback = {0, -1};
    uint16_t caller; size_t loops = 0;
    if (b == NULL || b->ram == NULL || c == NULL || ram_size != PR_BUS_RAM_SIZE || b->ega != NULL || c->ip != 0x15C7u)
        return STATUS(ARGUMENT);
    pr_r0464_mirror_cpu_diagnostic *dg = d != NULL ? d : &fallback;
    *dg = fallback;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        /* Private bitmap and mask transforms share this instruction dispatcher. */
        case 0x1509: push(b,c,c->bp);c->ip=0x150Au;break; /* push bp */
        case 0x150A: c->bp=(uint16_t)(c->sp);c->ip=0x150Cu;break; /* mov bp, sp */
        case 0x150C: c->sp=(uint16_t)(arith(c,c->sp,0x0004u,0u,16u,1u));c->ip=0x150Fu;break; /* sub sp, 4 */
        case 0x150F: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x1512u;break; /* mov ax, word ptr [bp + 6] */
        case 0x1512: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&rd16(b,c->ds,(uint16_t)(0x25F3u))),16u));c->ip=0x1516u;break; /* and ax, word ptr [0x25f3] */
        case 0x1516: c->cx=(uint16_t)(0x000Eu);c->ip=0x1519u;break; /* mov cx, 0xe */
        case 0x1519: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x151Bu;break; /* shl ax, cl */
        case 0x151B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x151Eu;break; /* mov word ptr [bp - 4], ax */
        case 0x151E: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x1521u;break; /* mov ax, word ptr [bp + 6] */
        case 0x1521: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&rd16(b,c->ds,(uint16_t)(0x25F1u))),16u));c->ip=0x1525u;break; /* and ax, word ptr [0x25f1] */
        case 0x1525: c->cx=(uint16_t)(0x000Au);c->ip=0x1528u;break; /* mov cx, 0xa */
        case 0x1528: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x152Au;break; /* shl ax, cl */
        case 0x152A: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x152Du;break; /* add word ptr [bp - 4], ax */
        case 0x152D: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x1530u;break; /* mov ax, word ptr [bp + 6] */
        case 0x1530: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&rd16(b,c->ds,(uint16_t)(0x25EFu))),16u));c->ip=0x1534u;break; /* and ax, word ptr [0x25ef] */
        case 0x1534: c->cx=(uint16_t)(0x0006u);c->ip=0x1537u;break; /* mov cx, 6 */
        case 0x1537: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x1539u;break; /* shl ax, cl */
        case 0x1539: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x153Cu;break; /* add word ptr [bp - 4], ax */
        case 0x153C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x153Fu;break; /* mov ax, word ptr [bp + 6] */
        case 0x153F: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&rd16(b,c->ds,(uint16_t)(0x25EDu))),16u));c->ip=0x1543u;break; /* and ax, word ptr [0x25ed] */
        case 0x1543: c->cx=(uint16_t)(0x0002u);c->ip=0x1546u;break; /* mov cx, 2 */
        case 0x1546: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x1548u;break; /* shl ax, cl */
        case 0x1548: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x154Bu;break; /* add word ptr [bp - 4], ax */
        case 0x154B: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x154Eu;break; /* mov ax, word ptr [bp + 6] */
        case 0x154E: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&rd16(b,c->ds,(uint16_t)(0x25EBu))),16u));c->ip=0x1552u;break; /* and ax, word ptr [0x25eb] */
        case 0x1552: c->cx=(uint16_t)(0x0002u);c->ip=0x1555u;break; /* mov cx, 2 */
        case 0x1555: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->ip=0x1557u;break; /* shr ax, cl */
        case 0x1557: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x155Au;break; /* add word ptr [bp - 4], ax */
        case 0x155A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x155Du;break; /* mov ax, word ptr [bp + 6] */
        case 0x155D: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&rd16(b,c->ds,(uint16_t)(0x25E9u))),16u));c->ip=0x1561u;break; /* and ax, word ptr [0x25e9] */
        case 0x1561: c->cx=(uint16_t)(0x0006u);c->ip=0x1564u;break; /* mov cx, 6 */
        case 0x1564: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->ip=0x1566u;break; /* shr ax, cl */
        case 0x1566: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x1569u;break; /* add word ptr [bp - 4], ax */
        case 0x1569: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x156Cu;break; /* mov ax, word ptr [bp + 6] */
        case 0x156C: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&rd16(b,c->ds,(uint16_t)(0x25E7u))),16u));c->ip=0x1570u;break; /* and ax, word ptr [0x25e7] */
        case 0x1570: c->cx=(uint16_t)(0x000Au);c->ip=0x1573u;break; /* mov cx, 0xa */
        case 0x1573: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->ip=0x1575u;break; /* shr ax, cl */
        case 0x1575: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x1578u;break; /* add word ptr [bp - 4], ax */
        case 0x1578: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x157Bu;break; /* mov ax, word ptr [bp + 6] */
        case 0x157B: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax&rd16(b,c->ds,(uint16_t)(0x25E5u))),16u));c->ip=0x157Fu;break; /* and ax, word ptr [0x25e5] */
        case 0x157F: c->cx=(uint16_t)(0x000Eu);c->ip=0x1582u;break; /* mov cx, 0xe */
        case 0x1582: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->ip=0x1584u;break; /* shr ax, cl */
        case 0x1584: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x1587u;break; /* add word ptr [bp - 4], ax */
        case 0x1587: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x158Au;break; /* mov ax, word ptr [bp - 4] */
        case 0x158A: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x158Du;break; /* mov word ptr [bp - 2], ax */
        case 0x158D: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x1590u;break; /* mov ax, word ptr [bp - 2] */
        case 0x1590: c->sp=(uint16_t)(c->bp);c->ip=0x1592u;break; /* mov sp, bp */
        case 0x1592: c->bp=(uint16_t)(pop(b,c));c->ip=0x1593u;break; /* pop bp */
        case 0x1593: c->ip=pop(b,c); c->cs=pop(b,c); c->sp=(uint16_t)(c->sp+2u); if(c->cs!=caller) return STATUS(TRANSFER);break; /* retf 2 */
        case 0x1596: push(b,c,c->bp);c->ip=0x1597u;break; /* push bp */
        case 0x1597: c->bp=(uint16_t)(c->sp);c->ip=0x1599u;break; /* mov bp, sp */
        case 0x1599: c->sp=(uint16_t)(arith(c,c->sp,0x0002u,0u,16u,1u));c->ip=0x159Cu;break; /* sub sp, 2 */
        case 0x159C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x159Fu;break; /* mov al, byte ptr [bp + 6] */
        case 0x159F: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x15A1u;break; /* xor ah, ah */
        case 0x15A1: c->cx=(uint16_t)(0x0004u);c->ip=0x15A4u;break; /* mov cx, 4 */
        case 0x15A4: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x15A6u;break; /* shl ax, cl */
        case 0x15A6: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)((uint8_t)c->ax));c->ip=0x15A9u;break; /* mov byte ptr [bp - 2], al */
        case 0x15A9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x15ACu;break; /* mov al, byte ptr [bp + 6] */
        case 0x15AC: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0xF0u),8u)));c->ip=0x15AEu;break; /* and al, 0xf0 */
        case 0x15AE: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x15B0u;break; /* xor ah, ah */
        case 0x15B0: c->cx=(uint16_t)(0x0004u);c->ip=0x15B3u;break; /* mov cx, 4 */
        case 0x15B3: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,1u));c->ip=0x15B5u;break; /* shr ax, cl */
        case 0x15B5: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)(arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),(uint8_t)c->ax,0u,8u,0u)));c->ip=0x15B8u;break; /* add byte ptr [bp - 2], al */
        case 0x15B8: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x15BBu;break; /* mov al, byte ptr [bp - 2] */
        case 0x15BB: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x15BEu;break; /* mov byte ptr [bp - 1], al */
        case 0x15BE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x15C1u;break; /* mov al, byte ptr [bp - 1] */
        case 0x15C1: c->sp=(uint16_t)(c->bp);c->ip=0x15C3u;break; /* mov sp, bp */
        case 0x15C3: c->bp=(uint16_t)(pop(b,c));c->ip=0x15C4u;break; /* pop bp */
        case 0x15C4: c->ip=pop(b,c); c->cs=pop(b,c); c->sp=(uint16_t)(c->sp+2u); if(c->cs!=caller) return STATUS(TRANSFER);break; /* retf 2 */
        /* Public mirror entry. */
        case 0x15C7: push(b,c,c->bp);c->ip=0x15C8u;break; /* push bp */
        case 0x15C8: c->bp=(uint16_t)(c->sp);c->ip=0x15CAu;break; /* mov bp, sp */
        case 0x15CA: c->sp=(uint16_t)(arith(c,c->sp,0x0018u,0u,16u,1u));c->ip=0x15CDu;break; /* sub sp, 0x18 */
        case 0x15CD: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x000Au)));c->ip=0x15D0u;break; /* mov ax, word ptr [bp + 0xa] */
        case 0x15D0: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0x000Cu))),16u));c->ip=0x15D3u;break; /* or ax, word ptr [bp + 0xc] */
        case 0x15D3: if((c->flags&0x40u)){c->ip=0x15DDu;}else c->ip=0x15D5u;break; /* je 0x15dd */
        case 0x15D5: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x15D8u;break; /* mov ax, word ptr [bp + 6] */
        case 0x15D8: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0x0008u))),16u));c->ip=0x15DBu;break; /* or ax, word ptr [bp + 8] */
        case 0x15DB: if(!(c->flags&0x40u)){c->ip=0x15E0u;}else c->ip=0x15DDu;break; /* jne 0x15e0 */
        case 0x15DD: c->ip=0x194Bu;break; /* jmp 0x194b */
        case 0x15E0: {uint16_t o=(uint16_t)(c->bp+0x000Au);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x15E3u;break; /* les di, ptr [bp + 0xa] */
        case 0x15E3: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEDu),(uint16_t)(c->di));c->ip=0x15E6u;break; /* mov word ptr [bp - 0x13], di */
        case 0x15E6: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEFu),(uint16_t)(c->es));c->ip=0x15E9u;break; /* mov word ptr [bp - 0x11], es */
        case 0x15E9: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x15ECu;break; /* les di, ptr [bp - 0x13] */
        case 0x15EC: c->di=(uint16_t)(arith(c,c->di,0x0009u,0u,16u,0u));c->ip=0x15F0u;break; /* add di, 9 */
        case 0x15F0: push(b,c,c->es);c->ip=0x15F1u;break; /* push es */
        case 0x15F1: push(b,c,c->di);c->ip=0x15F2u;break; /* push di */
        case 0x15F2: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x15F5u;break; /* les di, ptr [bp + 6] */
        case 0x15F5: c->di=(uint16_t)(arith(c,c->di,0x0009u,0u,16u,0u));c->ip=0x15F9u;break; /* add di, 9 */
        case 0x15F9: push(b,c,c->es);c->ip=0x15FAu;break; /* push es */
        case 0x15FA: push(b,c,c->di);c->ip=0x15FBu;break; /* push di */
        case 0x15FB: c->ax=(uint16_t)(0x0008u);c->ip=0x15FEu;break; /* mov ax, 8 */
        case 0x15FE: push(b,c,c->ax);c->ip=0x15FFu;break; /* push ax */
        case 0x15FF: push(b,c,c->cs);push(b,c,0x1604u);c->cs=rd16(b,c->cs,0x1602u);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1604u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x1604: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x4A1Eu))));c->ip=0x1607u;break; /* mov al, byte ptr [0x4a1e] */
        case 0x1607: (void)arith(c,(uint8_t)c->ax,0x00u,0u,8u,1u);c->ip=0x1609u;break; /* cmp al, 0 */
        case 0x1609: if((c->flags&0x40u)){c->ip=0x160Eu;}else c->ip=0x160Bu;break; /* je 0x160e */
        case 0x160B: c->ip=0x1726u;break; /* jmp 0x1726 */
        case 0x160E: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1611u;break; /* les di, ptr [bp - 0x13] */
        case 0x1611: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x1615u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x1615: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1617u;break; /* shl ax, 1 */
        case 0x1617: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x161Au;break; /* mov word ptr [bp - 8], ax */
        case 0x161A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x161Du;break; /* mov ax, word ptr [bp - 8] */
        case 0x161D: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x161Eu;break; /* dec ax */
        case 0x161E: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x161Fu;break; /* dec ax */
        case 0x161F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x1622u;break; /* mov word ptr [bp - 4], ax */
        case 0x1622: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x1624u;break; /* xor ax, ax */
        case 0x1624: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x1627u;break; /* mov word ptr [bp - 2], ax */
        case 0x1627: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x162Au;break; /* les di, ptr [bp - 0x13] */
        case 0x162A: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x162Du;break; /* mov ax, word ptr es:[di] */
        case 0x162D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEBu),(uint16_t)(c->ax));c->ip=0x1630u;break; /* mov word ptr [bp - 0x15], ax */
        case 0x1630: c->ax=(uint16_t)(0x0001u);c->ip=0x1633u;break; /* mov ax, 1 */
        case 0x1633: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x1636u;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x1636: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x163Bu;}else c->ip=0x1638u;break; /* jbe 0x163b */
        case 0x1638: c->ip=0x1723u;break; /* jmp 0x1723 */
        case 0x163B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(c->ax));c->ip=0x163Eu;break; /* mov word ptr [bp - 0xc], ax */
        case 0x163E: c->ip=0x1643u;break; /* jmp 0x1643 */
        case 0x1640: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)),16u,0u)));c->ip=0x1643u;break; /* inc word ptr [bp - 0xc] */
        case 0x1643: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x1646u;break; /* mov ax, word ptr [bp - 2] */
        case 0x1646: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x1649u;break; /* mov word ptr [bp - 6], ax */
        case 0x1649: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x164Cu;break; /* les di, ptr [bp - 0x13] */
        case 0x164C: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x1650u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x1650: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x1651u;break; /* dec ax */
        case 0x1651: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE9u),(uint16_t)(c->ax));c->ip=0x1654u;break; /* mov word ptr [bp - 0x17], ax */
        case 0x1654: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x1656u;break; /* xor ax, ax */
        case 0x1656: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE9u)),0u,16u,1u);c->ip=0x1659u;break; /* cmp ax, word ptr [bp - 0x17] */
        case 0x1659: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x165Eu;}else c->ip=0x165Bu;break; /* jbe 0x165e */
        case 0x165B: c->ip=0x1712u;break; /* jmp 0x1712 */
        case 0x165E: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(c->ax));c->ip=0x1661u;break; /* mov word ptr [bp - 0xa], ax */
        case 0x1661: c->ip=0x1666u;break; /* jmp 0x1666 */
        case 0x1663: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)),16u,0u)));c->ip=0x1666u;break; /* inc word ptr [bp - 0xa] */
        case 0x1666: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1669u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1669: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,1u));c->ip=0x166Cu;break; /* sub ax, word ptr [bp - 2] */
        case 0x166C: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)),0u,16u,0u));c->ip=0x166Fu;break; /* add ax, word ptr [bp - 6] */
        case 0x166F: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1672u;break; /* les di, ptr [bp - 0x13] */
        case 0x1672: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1674u;break; /* add di, ax */
        case 0x1674: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x1678u;break; /* add di, 0x17 */
        case 0x1678: push(b,c,c->es);c->ip=0x1679u;break; /* push es */
        case 0x1679: push(b,c,c->di);c->ip=0x167Au;break; /* push di */
        case 0x167A: c->di=(uint16_t)(c->bp+0xFFF1u);c->ip=0x167Du;break; /* lea di, [bp - 0xf] */
        case 0x167D: push(b,c,c->ss);c->ip=0x167Eu;break; /* push ss */
        case 0x167E: push(b,c,c->di);c->ip=0x167Fu;break; /* push di */
        case 0x167F: c->ax=(uint16_t)(0x0002u);c->ip=0x1682u;break; /* mov ax, 2 */
        case 0x1682: push(b,c,c->ax);c->ip=0x1683u;break; /* push ax */
        case 0x1683: push(b,c,c->cs);push(b,c,0x1688u);c->cs=rd16(b,c->cs,0x1686u);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1688u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x1688: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF1u)));c->ip=0x168Bu;break; /* push word ptr [bp - 0xf] */
        case 0x168B: push(b,c,c->cs);c->ip=0x168Cu;break; /* push cs */
        case 0x168C: push(b,c,0x168Fu); c->ip=0x1509u;break; /* call 0x1509 */
        case 0x168F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF1u),(uint16_t)(c->ax));c->ip=0x1692u;break; /* mov word ptr [bp - 0xf], ax */
        case 0x1692: c->di=(uint16_t)(c->bp+0xFFF1u);c->ip=0x1695u;break; /* lea di, [bp - 0xf] */
        case 0x1695: push(b,c,c->ss);c->ip=0x1696u;break; /* push ss */
        case 0x1696: push(b,c,c->di);c->ip=0x1697u;break; /* push di */
        case 0x1697: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x169Au;break; /* mov ax, word ptr [bp - 2] */
        case 0x169A: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x169Du;break; /* les di, ptr [bp + 6] */
        case 0x169D: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x169Fu;break; /* add di, ax */
        case 0x169F: c->di=(uint16_t)(arith(c,c->di,0x0017u,0u,16u,0u));c->ip=0x16A3u;break; /* add di, 0x17 */
        case 0x16A3: push(b,c,c->es);c->ip=0x16A4u;break; /* push es */
        case 0x16A4: push(b,c,c->di);c->ip=0x16A5u;break; /* push di */
        case 0x16A5: c->ax=(uint16_t)(0x0002u);c->ip=0x16A8u;break; /* mov ax, 2 */
        case 0x16A8: push(b,c,c->ax);c->ip=0x16A9u;break; /* push ax */
        case 0x16A9: push(b,c,c->cs);push(b,c,0x16AEu);c->cs=rd16(b,c->cs,0x16ACu);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x16AEu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x16AE: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x16B1u;break; /* les di, ptr [bp - 0x13] */
        case 0x16B1: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x16B5u;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x16B5: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x16B9u;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x16B9: if((c->flags&0x40u)){c->ip=0x1703u;}else c->ip=0x16BBu;break; /* je 0x1703 */
        case 0x16BB: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x16BEu;break; /* mov ax, word ptr [bp - 4] */
        case 0x16BE: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,1u));c->ip=0x16C1u;break; /* sub ax, word ptr [bp - 2] */
        case 0x16C1: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)),0u,16u,0u));c->ip=0x16C4u;break; /* add ax, word ptr [bp - 6] */
        case 0x16C4: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x16C7u;break; /* les di, ptr [bp - 0x13] */
        case 0x16C7: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x16CBu;break; /* les di, ptr es:[di + 0x13] */
        case 0x16CB: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x16CDu;break; /* add di, ax */
        case 0x16CD: push(b,c,c->es);c->ip=0x16CEu;break; /* push es */
        case 0x16CE: push(b,c,c->di);c->ip=0x16CFu;break; /* push di */
        case 0x16CF: c->di=(uint16_t)(c->bp+0xFFF1u);c->ip=0x16D2u;break; /* lea di, [bp - 0xf] */
        case 0x16D2: push(b,c,c->ss);c->ip=0x16D3u;break; /* push ss */
        case 0x16D3: push(b,c,c->di);c->ip=0x16D4u;break; /* push di */
        case 0x16D4: c->ax=(uint16_t)(0x0002u);c->ip=0x16D7u;break; /* mov ax, 2 */
        case 0x16D7: push(b,c,c->ax);c->ip=0x16D8u;break; /* push ax */
        case 0x16D8: push(b,c,c->cs);push(b,c,0x16DDu);c->cs=rd16(b,c->cs,0x16DBu);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x16DDu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x16DD: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF1u)));c->ip=0x16E0u;break; /* push word ptr [bp - 0xf] */
        case 0x16E0: push(b,c,c->cs);c->ip=0x16E1u;break; /* push cs */
        case 0x16E1: push(b,c,0x16E4u); c->ip=0x1509u;break; /* call 0x1509 */
        case 0x16E4: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF1u),(uint16_t)(c->ax));c->ip=0x16E7u;break; /* mov word ptr [bp - 0xf], ax */
        case 0x16E7: c->di=(uint16_t)(c->bp+0xFFF1u);c->ip=0x16EAu;break; /* lea di, [bp - 0xf] */
        case 0x16EA: push(b,c,c->ss);c->ip=0x16EBu;break; /* push ss */
        case 0x16EB: push(b,c,c->di);c->ip=0x16ECu;break; /* push di */
        case 0x16EC: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x16EFu;break; /* mov ax, word ptr [bp - 2] */
        case 0x16EF: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x16F2u;break; /* les di, ptr [bp + 6] */
        case 0x16F2: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x16F6u;break; /* les di, ptr es:[di + 0x13] */
        case 0x16F6: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x16F8u;break; /* add di, ax */
        case 0x16F8: push(b,c,c->es);c->ip=0x16F9u;break; /* push es */
        case 0x16F9: push(b,c,c->di);c->ip=0x16FAu;break; /* push di */
        case 0x16FA: c->ax=(uint16_t)(0x0002u);c->ip=0x16FDu;break; /* mov ax, 2 */
        case 0x16FD: push(b,c,c->ax);c->ip=0x16FEu;break; /* push ax */
        case 0x16FE: push(b,c,c->cs);push(b,c,0x1703u);c->cs=rd16(b,c->cs,0x1701u);c->ip=0x1685u;{int s=call_move(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1703u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x1703: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0x0002u,0u,16u,0u)));c->ip=0x1707u;break; /* add word ptr [bp - 2], 2 */
        case 0x1707: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)));c->ip=0x170Au;break; /* mov ax, word ptr [bp - 0xa] */
        case 0x170A: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE9u)),0u,16u,1u);c->ip=0x170Du;break; /* cmp ax, word ptr [bp - 0x17] */
        case 0x170D: if((c->flags&0x40u)){c->ip=0x1712u;}else c->ip=0x170Fu;break; /* je 0x1712 */
        case 0x170F: if(loops==max_loopbacks){c->ip=0x170Fu;return STATUS(LIMIT);}++loops;c->ip=0x1663u;break; /* jmp 0x1663 */
        case 0x1712: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x1715u;break; /* mov ax, word ptr [bp - 8] */
        case 0x1715: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x1718u;break; /* add word ptr [bp - 4], ax */
        case 0x1718: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)));c->ip=0x171Bu;break; /* mov ax, word ptr [bp - 0xc] */
        case 0x171B: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x171Eu;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x171E: if((c->flags&0x40u)){c->ip=0x1723u;}else c->ip=0x1720u;break; /* je 0x1723 */
        case 0x1720: if(loops==max_loopbacks){c->ip=0x1720u;return STATUS(LIMIT);}++loops;c->ip=0x1640u;break; /* jmp 0x1640 */
        case 0x1723: c->ip=0x194Bu;break; /* jmp 0x194b */
        case 0x1726: (void)arith(c,(uint8_t)c->ax,0x01u,0u,8u,1u);c->ip=0x1728u;break; /* cmp al, 1 */
        case 0x1728: if((c->flags&0x40u)){c->ip=0x172Du;}else c->ip=0x172Au;break; /* je 0x172d */
        case 0x172A: c->ip=0x1879u;break; /* jmp 0x1879 */
        case 0x172D: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1730u;break; /* les di, ptr [bp - 0x13] */
        case 0x1730: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x1734u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x1734: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1736u;break; /* shl ax, 1 */
        case 0x1736: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1738u;break; /* shl ax, 1 */
        case 0x1738: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x173Bu;break; /* mov word ptr [bp - 8], ax */
        case 0x173B: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x173Eu;break; /* mov ax, word ptr [bp - 8] */
        case 0x173E: c->ax=(uint16_t)(arith(c,c->ax,0x0004u,0u,16u,1u));c->ip=0x1741u;break; /* sub ax, 4 */
        case 0x1741: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x1744u;break; /* mov word ptr [bp - 4], ax */
        case 0x1744: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x1746u;break; /* xor ax, ax */
        case 0x1746: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x1749u;break; /* mov word ptr [bp - 2], ax */
        case 0x1749: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x174Cu;break; /* les di, ptr [bp - 0x13] */
        case 0x174C: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x174Fu;break; /* mov ax, word ptr es:[di] */
        case 0x174F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEBu),(uint16_t)(c->ax));c->ip=0x1752u;break; /* mov word ptr [bp - 0x15], ax */
        case 0x1752: c->ax=(uint16_t)(0x0001u);c->ip=0x1755u;break; /* mov ax, 1 */
        case 0x1755: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x1758u;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x1758: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x175Du;}else c->ip=0x175Au;break; /* jbe 0x175d */
        case 0x175A: c->ip=0x17E1u;break; /* jmp 0x17e1 */
        case 0x175D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(c->ax));c->ip=0x1760u;break; /* mov word ptr [bp - 0xc], ax */
        case 0x1760: c->ip=0x1765u;break; /* jmp 0x1765 */
        case 0x1762: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)),16u,0u)));c->ip=0x1765u;break; /* inc word ptr [bp - 0xc] */
        case 0x1765: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x1768u;break; /* mov ax, word ptr [bp - 2] */
        case 0x1768: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x176Bu;break; /* mov word ptr [bp - 6], ax */
        case 0x176B: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x176Eu;break; /* les di, ptr [bp - 0x13] */
        case 0x176E: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x1772u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x1772: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE9u),(uint16_t)(c->ax));c->ip=0x1775u;break; /* mov word ptr [bp - 0x17], ax */
        case 0x1775: c->ax=(uint16_t)(0x0001u);c->ip=0x1778u;break; /* mov ax, 1 */
        case 0x1778: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE9u)),0u,16u,1u);c->ip=0x177Bu;break; /* cmp ax, word ptr [bp - 0x17] */
        case 0x177B: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x17D3u;}else c->ip=0x177Du;break; /* ja 0x17d3 */
        case 0x177D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(c->ax));c->ip=0x1780u;break; /* mov word ptr [bp - 0xa], ax */
        case 0x1780: c->ip=0x1785u;break; /* jmp 0x1785 */
        case 0x1782: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)),16u,0u)));c->ip=0x1785u;break; /* inc word ptr [bp - 0xa] */
        case 0x1785: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint8_t)(0x00u));c->ip=0x1789u;break; /* mov byte ptr [bp - 0xd], 0 */
        case 0x1789: c->ip=0x178Eu;break; /* jmp 0x178e */
        case 0x178B: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),8u,0u)));c->ip=0x178Eu;break; /* inc byte ptr [bp - 0xd] */
        case 0x178E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));c->ip=0x1791u;break; /* mov al, byte ptr [bp - 0xd] */
        case 0x1791: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1793u;break; /* xor ah, ah */
        case 0x1793: c->dx=(uint16_t)(c->ax);c->ip=0x1795u;break; /* mov dx, ax */
        case 0x1795: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1798u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1798: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,1u));c->ip=0x179Bu;break; /* sub ax, word ptr [bp - 2] */
        case 0x179B: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)),0u,16u,0u));c->ip=0x179Eu;break; /* add ax, word ptr [bp - 6] */
        case 0x179E: c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));c->ip=0x17A0u;break; /* add ax, dx */
        case 0x17A0: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x17A3u;break; /* les di, ptr [bp - 0x13] */
        case 0x17A3: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x17A5u;break; /* add di, ax */
        case 0x17A5: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x17A9u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x17A9: push(b,c,c->ax);c->ip=0x17AAu;break; /* push ax */
        case 0x17AA: push(b,c,c->cs);c->ip=0x17ABu;break; /* push cs */
        case 0x17AB: push(b,c,0x17AEu); c->ip=0x1484u; if (!call_reverse(b,c)) return STATUS(CALLEE); if (c->cs!=caller || c->ip!=0x17AEu) return STATUS(TRANSFER);break; /* call 0x1484 */
        case 0x17AE: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x17B0u;break; /* mov dl, al */
        case 0x17B0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));c->ip=0x17B3u;break; /* mov al, byte ptr [bp - 0xd] */
        case 0x17B3: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x17B5u;break; /* xor ah, ah */
        case 0x17B5: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,0u));c->ip=0x17B8u;break; /* add ax, word ptr [bp - 2] */
        case 0x17B8: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x17BBu;break; /* les di, ptr [bp + 6] */
        case 0x17BB: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x17BDu;break; /* add di, ax */
        case 0x17BD: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x17C1u;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x17C1: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0x03u,0u,8u,1u);c->ip=0x17C5u;break; /* cmp byte ptr [bp - 0xd], 3 */
        case 0x17C5: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x17C5u;return STATUS(LIMIT);}++loops;c->ip=0x178Bu;}else c->ip=0x17C7u;break; /* jne 0x178b */
        case 0x17C7: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0x0004u,0u,16u,0u)));c->ip=0x17CBu;break; /* add word ptr [bp - 2], 4 */
        case 0x17CB: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)));c->ip=0x17CEu;break; /* mov ax, word ptr [bp - 0xa] */
        case 0x17CE: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE9u)),0u,16u,1u);c->ip=0x17D1u;break; /* cmp ax, word ptr [bp - 0x17] */
        case 0x17D1: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x17D1u;return STATUS(LIMIT);}++loops;c->ip=0x1782u;}else c->ip=0x17D3u;break; /* jne 0x1782 */
        case 0x17D3: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x17D6u;break; /* mov ax, word ptr [bp - 8] */
        case 0x17D6: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x17D9u;break; /* add word ptr [bp - 4], ax */
        case 0x17D9: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)));c->ip=0x17DCu;break; /* mov ax, word ptr [bp - 0xc] */
        case 0x17DC: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x17DFu;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x17DF: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x17DFu;return STATUS(LIMIT);}++loops;c->ip=0x1762u;}else c->ip=0x17E1u;break; /* jne 0x1762 */
        case 0x17E1: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x17E4u;break; /* les di, ptr [bp - 0x13] */
        case 0x17E4: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x17E8u;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x17E8: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x17ECu;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x17EC: if(!(c->flags&0x40u)){c->ip=0x17F1u;}else c->ip=0x17EEu;break; /* jne 0x17f1 */
        case 0x17EE: c->ip=0x1876u;break; /* jmp 0x1876 */
        case 0x17F1: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x17F3u;break; /* xor ax, ax */
        case 0x17F3: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x17F6u;break; /* mov word ptr [bp - 4], ax */
        case 0x17F6: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x17F9u;break; /* les di, ptr [bp - 0x13] */
        case 0x17F9: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x17FCu;break; /* mov ax, word ptr es:[di] */
        case 0x17FC: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEBu),(uint16_t)(c->ax));c->ip=0x17FFu;break; /* mov word ptr [bp - 0x15], ax */
        case 0x17FF: c->ax=(uint16_t)(0x0001u);c->ip=0x1802u;break; /* mov ax, 1 */
        case 0x1802: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x1805u;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x1805: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x1876u;}else c->ip=0x1807u;break; /* ja 0x1876 */
        case 0x1807: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(c->ax));c->ip=0x180Au;break; /* mov word ptr [bp - 0xc], ax */
        case 0x180A: c->ip=0x180Fu;break; /* jmp 0x180f */
        case 0x180C: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)),16u,0u)));c->ip=0x180Fu;break; /* inc word ptr [bp - 0xc] */
        case 0x180F: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1812u;break; /* les di, ptr [bp - 0x13] */
        case 0x1812: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x1816u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x1816: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x1817u;break; /* dec ax */
        case 0x1817: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE9u),(uint16_t)(c->ax));c->ip=0x181Au;break; /* mov word ptr [bp - 0x17], ax */
        case 0x181A: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x181Cu;break; /* xor ax, ax */
        case 0x181C: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE9u)),0u,16u,1u);c->ip=0x181Fu;break; /* cmp ax, word ptr [bp - 0x17] */
        case 0x181F: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x1864u;}else c->ip=0x1821u;break; /* ja 0x1864 */
        case 0x1821: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(c->ax));c->ip=0x1824u;break; /* mov word ptr [bp - 0xa], ax */
        case 0x1824: c->ip=0x1829u;break; /* jmp 0x1829 */
        case 0x1826: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)),16u,0u)));c->ip=0x1829u;break; /* inc word ptr [bp - 0xa] */
        case 0x1829: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x182Cu;break; /* mov ax, word ptr [bp - 4] */
        case 0x182C: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)),0u,16u,0u));c->ip=0x182Fu;break; /* add ax, word ptr [bp - 0xa] */
        case 0x182F: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1832u;break; /* les di, ptr [bp - 0x13] */
        case 0x1832: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1836u;break; /* les di, ptr es:[di + 0x13] */
        case 0x1836: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1838u;break; /* add di, ax */
        case 0x1838: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di))));c->ip=0x183Bu;break; /* mov al, byte ptr es:[di] */
        case 0x183B: push(b,c,c->ax);c->ip=0x183Cu;break; /* push ax */
        case 0x183C: push(b,c,c->cs);c->ip=0x183Du;break; /* push cs */
        case 0x183D: push(b,c,0x1840u); c->ip=0x1484u; if (!call_reverse(b,c)) return STATUS(CALLEE); if (c->cs!=caller || c->ip!=0x1840u) return STATUS(TRANSFER);break; /* call 0x1484 */
        case 0x1840: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x1842u;break; /* mov dl, al */
        case 0x1842: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1845u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1845: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1848u;break; /* les di, ptr [bp - 0x13] */
        case 0x1848: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->es,(uint16_t)(c->di+0x0002u)),0u,16u,0u));c->ip=0x184Cu;break; /* add ax, word ptr es:[di + 2] */
        case 0x184C: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)),0u,16u,1u));c->ip=0x184Fu;break; /* sub ax, word ptr [bp - 0xa] */
        case 0x184F: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x1850u;break; /* dec ax */
        case 0x1850: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1853u;break; /* les di, ptr [bp + 6] */
        case 0x1853: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1857u;break; /* les di, ptr es:[di + 0x13] */
        case 0x1857: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1859u;break; /* add di, ax */
        case 0x1859: wr8(b,c->es,(uint16_t)(c->di),(uint8_t)((uint8_t)c->dx));c->ip=0x185Cu;break; /* mov byte ptr es:[di], dl */
        case 0x185C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)));c->ip=0x185Fu;break; /* mov ax, word ptr [bp - 0xa] */
        case 0x185F: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE9u)),0u,16u,1u);c->ip=0x1862u;break; /* cmp ax, word ptr [bp - 0x17] */
        case 0x1862: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x1862u;return STATUS(LIMIT);}++loops;c->ip=0x1826u;}else c->ip=0x1864u;break; /* jne 0x1826 */
        case 0x1864: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1867u;break; /* les di, ptr [bp - 0x13] */
        case 0x1867: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x186Bu;break; /* mov ax, word ptr es:[di + 2] */
        case 0x186B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x186Eu;break; /* add word ptr [bp - 4], ax */
        case 0x186E: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)));c->ip=0x1871u;break; /* mov ax, word ptr [bp - 0xc] */
        case 0x1871: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x1874u;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x1874: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x1874u;return STATUS(LIMIT);}++loops;c->ip=0x180Cu;}else c->ip=0x1876u;break; /* jne 0x180c */
        case 0x1876: c->ip=0x194Bu;break; /* jmp 0x194b */
        case 0x1879: (void)arith(c,(uint8_t)c->ax,0x02u,0u,8u,1u);c->ip=0x187Bu;break; /* cmp al, 2 */
        case 0x187B: if((c->flags&0x40u)){c->ip=0x1880u;}else c->ip=0x187Du;break; /* je 0x1880 */
        case 0x187D: c->ip=0x194Bu;break; /* jmp 0x194b */
        case 0x1880: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1883u;break; /* les di, ptr [bp - 0x13] */
        case 0x1883: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x1887u;break; /* mov ax, word ptr es:[di + 2] */
        case 0x1887: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1889u;break; /* shl ax, 1 */
        case 0x1889: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x188Bu;break; /* shl ax, 1 */
        case 0x188B: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x188Eu;break; /* mov word ptr [bp - 8], ax */
        case 0x188E: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x1891u;break; /* mov ax, word ptr [bp - 8] */
        case 0x1891: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x1892u;break; /* dec ax */
        case 0x1892: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x1895u;break; /* mov word ptr [bp - 4], ax */
        case 0x1895: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x1897u;break; /* xor ax, ax */
        case 0x1897: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x189Au;break; /* mov word ptr [bp - 2], ax */
        case 0x189A: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x189Du;break; /* les di, ptr [bp - 0x13] */
        case 0x189D: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x18A0u;break; /* mov ax, word ptr es:[di] */
        case 0x18A0: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEBu),(uint16_t)(c->ax));c->ip=0x18A3u;break; /* mov word ptr [bp - 0x15], ax */
        case 0x18A3: c->ax=(uint16_t)(0x0001u);c->ip=0x18A6u;break; /* mov ax, 1 */
        case 0x18A6: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x18A9u;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x18A9: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x18AEu;}else c->ip=0x18ABu;break; /* jbe 0x18ae */
        case 0x18AB: c->ip=0x194Bu;break; /* jmp 0x194b */
        case 0x18AE: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(c->ax));c->ip=0x18B1u;break; /* mov word ptr [bp - 0xc], ax */
        case 0x18B1: c->ip=0x18B6u;break; /* jmp 0x18b6 */
        case 0x18B3: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)),16u,0u)));c->ip=0x18B6u;break; /* inc word ptr [bp - 0xc] */
        case 0x18B6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x18B9u;break; /* mov ax, word ptr [bp - 2] */
        case 0x18B9: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->ax));c->ip=0x18BCu;break; /* mov word ptr [bp - 6], ax */
        case 0x18BC: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x18BFu;break; /* mov ax, word ptr [bp - 8] */
        case 0x18BF: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE9u),(uint16_t)(c->ax));c->ip=0x18C2u;break; /* mov word ptr [bp - 0x17], ax */
        case 0x18C2: c->ax=(uint16_t)(0x0001u);c->ip=0x18C5u;break; /* mov ax, 1 */
        case 0x18C5: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE9u)),0u,16u,1u);c->ip=0x18C8u;break; /* cmp ax, word ptr [bp - 0x17] */
        case 0x18C8: if(!((c->flags&1u)||(c->flags&0x40u))){c->ip=0x193Au;}else c->ip=0x18CAu;break; /* ja 0x193a */
        case 0x18CA: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(c->ax));c->ip=0x18CDu;break; /* mov word ptr [bp - 0xa], ax */
        case 0x18CD: c->ip=0x18D2u;break; /* jmp 0x18d2 */
        case 0x18CF: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)),16u,0u)));c->ip=0x18D2u;break; /* inc word ptr [bp - 0xa] */
        case 0x18D2: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x18D5u;break; /* mov ax, word ptr [bp - 4] */
        case 0x18D5: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,1u));c->ip=0x18D8u;break; /* sub ax, word ptr [bp - 2] */
        case 0x18D8: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)),0u,16u,0u));c->ip=0x18DBu;break; /* add ax, word ptr [bp - 6] */
        case 0x18DB: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x18DEu;break; /* les di, ptr [bp - 0x13] */
        case 0x18DE: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x18E0u;break; /* add di, ax */
        case 0x18E0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0017u))));c->ip=0x18E4u;break; /* mov al, byte ptr es:[di + 0x17] */
        case 0x18E4: push(b,c,c->ax);c->ip=0x18E5u;break; /* push ax */
        case 0x18E5: push(b,c,c->cs);c->ip=0x18E6u;break; /* push cs */
        case 0x18E6: push(b,c,0x18E9u); c->ip=0x1596u;break; /* call 0x1596 */
        case 0x18E9: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x18EBu;break; /* mov dl, al */
        case 0x18EB: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x18EEu;break; /* mov ax, word ptr [bp - 2] */
        case 0x18EE: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x18F1u;break; /* les di, ptr [bp + 6] */
        case 0x18F1: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x18F3u;break; /* add di, ax */
        case 0x18F3: wr8(b,c->es,(uint16_t)(c->di+0x0017u),(uint8_t)((uint8_t)c->dx));c->ip=0x18F7u;break; /* mov byte ptr es:[di + 0x17], dl */
        case 0x18F7: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x18FAu;break; /* les di, ptr [bp - 0x13] */
        case 0x18FA: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0013u)));c->ip=0x18FEu;break; /* mov ax, word ptr es:[di + 0x13] */
        case 0x18FE: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0015u))),16u));c->ip=0x1902u;break; /* or ax, word ptr es:[di + 0x15] */
        case 0x1902: if((c->flags&0x40u)){c->ip=0x192Fu;}else c->ip=0x1904u;break; /* je 0x192f */
        case 0x1904: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1907u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1907: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,1u));c->ip=0x190Au;break; /* sub ax, word ptr [bp - 2] */
        case 0x190A: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)),0u,16u,0u));c->ip=0x190Du;break; /* add ax, word ptr [bp - 6] */
        case 0x190D: {uint16_t o=(uint16_t)(c->bp+0xFFEDu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1910u;break; /* les di, ptr [bp - 0x13] */
        case 0x1910: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1914u;break; /* les di, ptr es:[di + 0x13] */
        case 0x1914: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x1916u;break; /* add di, ax */
        case 0x1916: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di))));c->ip=0x1919u;break; /* mov al, byte ptr es:[di] */
        case 0x1919: push(b,c,c->ax);c->ip=0x191Au;break; /* push ax */
        case 0x191A: push(b,c,c->cs);c->ip=0x191Bu;break; /* push cs */
        case 0x191B: push(b,c,0x191Eu); c->ip=0x1596u;break; /* call 0x1596 */
        case 0x191E: c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)((uint8_t)c->ax));c->ip=0x1920u;break; /* mov dl, al */
        case 0x1920: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x1923u;break; /* mov ax, word ptr [bp - 2] */
        case 0x1923: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1926u;break; /* les di, ptr [bp + 6] */
        case 0x1926: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x192Au;break; /* les di, ptr es:[di + 0x13] */
        case 0x192A: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x192Cu;break; /* add di, ax */
        case 0x192C: wr8(b,c->es,(uint16_t)(c->di),(uint8_t)((uint8_t)c->dx));c->ip=0x192Fu;break; /* mov byte ptr es:[di], dl */
        case 0x192F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),16u,0u)));c->ip=0x1932u;break; /* inc word ptr [bp - 2] */
        case 0x1932: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u)));c->ip=0x1935u;break; /* mov ax, word ptr [bp - 0xa] */
        case 0x1935: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFE9u)),0u,16u,1u);c->ip=0x1938u;break; /* cmp ax, word ptr [bp - 0x17] */
        case 0x1938: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x1938u;return STATUS(LIMIT);}++loops;c->ip=0x18CFu;}else c->ip=0x193Au;break; /* jne 0x18cf */
        case 0x193A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x193Du;break; /* mov ax, word ptr [bp - 8] */
        case 0x193D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x1940u;break; /* add word ptr [bp - 4], ax */
        case 0x1940: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)));c->ip=0x1943u;break; /* mov ax, word ptr [bp - 0xc] */
        case 0x1943: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x1946u;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x1946: if((c->flags&0x40u)){c->ip=0x194Bu;}else c->ip=0x1948u;break; /* je 0x194b */
        case 0x1948: if(loops==max_loopbacks){c->ip=0x1948u;return STATUS(LIMIT);}++loops;c->ip=0x18B3u;break; /* jmp 0x18b3 */
        case 0x194B: c->sp=(uint16_t)(c->bp);c->ip=0x194Du;break; /* mov sp, bp */
        case 0x194D: c->bp=(uint16_t)(pop(b,c));c->ip=0x194Eu;break; /* pop bp */
        case 0x194E: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+8u);return STATUS(OK);break; /* retf 8 */
        default: return STATUS(TRANSFER);
        }
    }
}
