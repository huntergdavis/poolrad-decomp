/* GAME.OVR U86 [1B11,1F35), translated with emit_raw_cpu_c.py.
 * See docs/re/U86_STINKING_CLOUD_1B11_CPU.md for scope and evidence. */
#include "poolrad/recovered/overlay_u86_stinking_cloud_1b11_cpu.h"

#define RAM_SIZE ((size_t)1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U86_1B11_##s
typedef pr_u86_1b11_status pr_status_t;
typedef pr_system_leaf_cpu pr_cpu_t;
static size_t physical(uint16_t seg, uint16_t off) { return (((size_t)seg << 4u) + off) & MASK; }
static uint16_t word_at(uint8_t *b, size_t at) { return (uint16_t)(b[at] | ((uint16_t)b[(at + 1u) & MASK] << 8u)); }
static uint8_t rd8(uint8_t *b, uint16_t seg, uint16_t off) { return b[physical(seg, off)]; }
static uint16_t rd16(uint8_t *b, uint16_t seg, uint16_t off) { return word_at(b, physical(seg, off)); }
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
static uint16_t incdec(pr_cpu_t *c, uint16_t v, unsigned bits, unsigned dec)
{
    uint16_t cf = c->flags & 1u; v = arith(c, v, 1u, 0u, bits, dec);
    c->flags = (uint16_t)((c->flags & ~1u) | cf); return v;
}
static uint16_t shift(pr_cpu_t *c, uint16_t v, uint8_t n, unsigned bits, unsigned right)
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

static pr_status_t far_call(uint8_t *b, pr_cpu_t *c, uint16_t site,
                            uint16_t target, pr_u86_1b11_host host, void *context)
{
    const size_t at = physical(c->cs, site);
    uint16_t segment;

    if (b[at] != 0x9Au || word_at(b, (at + 1u) & MASK) != target)
        return STATUS(CODE);
    segment = word_at(b, (at + 3u) & MASK);
    push(b, c, c->cs);
    push(b, c, (uint16_t)(site + 5u));
    c->cs = segment;
    c->ip = target;
    if (site == 0x1EC9u)
        return pr_system_strload_0b0b(b, RAM_SIZE, c) == PR_SYSTEM_LEAF_RETURNED
            ? STATUS(OK) : STATUS(HOST_STOP);
    return !host || host(context, site, b, RAM_SIZE, c) ? STATUS(HOST_STOP) : STATUS(OK);
}

pr_u86_1b11_status pr_u86_stinking_cloud_1b11_cpu(
    uint8_t *b, size_t size, pr_cpu_t *c, unsigned max_loopbacks,
    pr_u86_1b11_host host, void *context)
{
    unsigned loops = 0;
    uint16_t caller;
    if (!b || size != RAM_SIZE || !c || c->ip != 0x1B11u ||
        c->sp < 0x0040u || c->sp > 0xFFFCu)
        return STATUS(ARGUMENT);
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x1B11: /* push bp */
            push(b,c,c->bp);
            c->ip=0x1B12u;
            break;
        case 0x1B12: /* mov bp, sp */
            c->bp=(uint16_t)(c->sp);
            c->ip=0x1B14u;
            break;
        case 0x1B14: /* sub sp, 0x2a */
            c->sp=(uint16_t)(arith(c,c->sp,0x002Au,0u,16u,1u));
            c->ip=0x1B17u;
            break;
        case 0x1B17: /* mov byte ptr [0x6820], 1 */
            wr8(b,c->ds,(uint16_t)(0x6820u),(uint8_t)(0x01u));
            c->ip=0x1B1Cu;
            break;
        case 0x1B1C: /* mov al, byte ptr [0x681b] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x681Bu))));
            c->ip=0x1B1Fu;
            break;
        case 0x1B1F: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1B20u;
            break;
        case 0x1B20: /* lcall 0xba, 0x26c2 */
            {
                pr_status_t status = far_call(b, c, 0x1B20u, 0x26C2u, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1B25u) return STATUS(TRANSFER);
            }
            break;
        case 0x1B25: /* mov byte ptr [bp - 0x10], al */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint8_t)((uint8_t)c->ax));
            c->ip=0x1B28u;
            break;
        case 0x1B28: /* mov byte ptr [bp - 0xe], 0 */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFF2u),(uint8_t)(0x00u));
            c->ip=0x1B2Cu;
            break;
        case 0x1B2C: /* mov ax, word ptr [0x6dbb] */
            c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x6DBBu)));
            c->ip=0x1B2Fu;
            break;
        case 0x1B2F: /* mov dx, word ptr [0x6dbd] */
            c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x6DBDu)));
            c->ip=0x1B33u;
            break;
        case 0x1B33: /* mov word ptr [bp - 8], ax */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));
            c->ip=0x1B36u;
            break;
        case 0x1B36: /* mov word ptr [bp - 6], dx */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->dx));
            c->ip=0x1B39u;
            break;
        case 0x1B39: /* mov ax, word ptr [0x6dbb] */
            c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x6DBBu)));
            c->ip=0x1B3Cu;
            break;
        case 0x1B3C: /* or ax, word ptr [0x6dbd] */
            c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ds,(uint16_t)(0x6DBDu))),16u));
            c->ip=0x1B40u;
            break;
        case 0x1B40: /* jne 0x1b61 */
            if(!(c->flags&0x40u)){
                c->ip=0x1B61u;
            }
            else c->ip=0x1B42u;
            break;
        case 0x1B42: /* mov ax, 0x13 */
            c->ax=(uint16_t)(0x0013u);
            c->ip=0x1B45u;
            break;
        case 0x1B45: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1B46u;
            break;
        case 0x1B46: /* lcall 0xaf8, 0x23f */
            {
                pr_status_t status = far_call(b, c, 0x1B46u, 0x023Fu, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1B4Bu) return STATUS(TRANSFER);
            }
            break;
        case 0x1B4B: /* mov word ptr [0x6dbb], ax */
            wr16(b,c->ds,(uint16_t)(0x6DBBu),(uint16_t)(c->ax));
            c->ip=0x1B4Eu;
            break;
        case 0x1B4E: /* mov word ptr [0x6dbd], dx */
            wr16(b,c->ds,(uint16_t)(0x6DBDu),(uint16_t)(c->dx));
            c->ip=0x1B52u;
            break;
        case 0x1B52: /* mov ax, word ptr [0x6dbb] */
            c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x6DBBu)));
            c->ip=0x1B55u;
            break;
        case 0x1B55: /* mov dx, word ptr [0x6dbd] */
            c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x6DBDu)));
            c->ip=0x1B59u;
            break;
        case 0x1B59: /* mov word ptr [bp - 8], ax */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));
            c->ip=0x1B5Cu;
            break;
        case 0x1B5C: /* mov word ptr [bp - 6], dx */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->dx));
            c->ip=0x1B5Fu;
            break;
        case 0x1B5F: /* jmp 0x1bbf */
            c->ip=0x1BBFu;
            break;
        case 0x1B61: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1B64u;
            break;
        case 0x1B64: /* mov ax, word ptr es:[di + 4] */
            c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0004u)));
            c->ip=0x1B68u;
            break;
        case 0x1B68: /* or ax, word ptr es:[di + 6] */
            c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0006u))),16u));
            c->ip=0x1B6Cu;
            break;
        case 0x1B6C: /* je 0x1b9a */
            if((c->flags&0x40u)){
                c->ip=0x1B9Au;
            }
            else c->ip=0x1B6Eu;
            break;
        case 0x1B6E: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1B71u;
            break;
        case 0x1B71: /* mov ax, word ptr es:[di] */
            c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));
            c->ip=0x1B74u;
            break;
        case 0x1B74: /* mov dx, word ptr es:[di + 2] */
            c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0002u)));
            c->ip=0x1B78u;
            break;
        case 0x1B78: /* cmp dx, word ptr [0x5d94] */
            (void)arith(c,c->dx,rd16(b,c->ds,(uint16_t)(0x5D94u)),0u,16u,1u);
            c->ip=0x1B7Cu;
            break;
        case 0x1B7C: /* jne 0x1b87 */
            if(!(c->flags&0x40u)){
                c->ip=0x1B87u;
            }
            else c->ip=0x1B7Eu;
            break;
        case 0x1B7E: /* cmp ax, word ptr [0x5d92] */
            (void)arith(c,c->ax,rd16(b,c->ds,(uint16_t)(0x5D92u)),0u,16u,1u);
            c->ip=0x1B82u;
            break;
        case 0x1B82: /* jne 0x1b87 */
            if(!(c->flags&0x40u)){
                c->ip=0x1B87u;
            }
            else c->ip=0x1B84u;
            break;
        case 0x1B84: /* inc byte ptr [bp - 0xe] */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFF2u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF2u)),8u,0u)));
            c->ip=0x1B87u;
            break;
        case 0x1B87: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1B8Au;
            break;
        case 0x1B8A: /* mov ax, word ptr es:[di + 4] */
            c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0004u)));
            c->ip=0x1B8Eu;
            break;
        case 0x1B8E: /* mov dx, word ptr es:[di + 6] */
            c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0006u)));
            c->ip=0x1B92u;
            break;
        case 0x1B92: /* mov word ptr [bp - 8], ax */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));
            c->ip=0x1B95u;
            break;
        case 0x1B95: /* mov word ptr [bp - 6], dx */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->dx));
            c->ip=0x1B98u;
            break;
        case 0x1B98: /* jmp 0x1b61 */
            if(loops==max_loopbacks){
                c->ip=0x1B98u;
                return STATUS(LIMIT);
            }
            ++loops;
            c->ip=0x1B61u;
            break;
        case 0x1B9A: /* mov ax, 0x13 */
            c->ax=(uint16_t)(0x0013u);
            c->ip=0x1B9Du;
            break;
        case 0x1B9D: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1B9Eu;
            break;
        case 0x1B9E: /* lcall 0xaf8, 0x23f */
            {
                pr_status_t status = far_call(b, c, 0x1B9Eu, 0x023Fu, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1BA3u) return STATUS(TRANSFER);
            }
            break;
        case 0x1BA3: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1BA6u;
            break;
        case 0x1BA6: /* mov word ptr es:[di + 4], ax */
            wr16(b,c->es,(uint16_t)(c->di+0x0004u),(uint16_t)(c->ax));
            c->ip=0x1BAAu;
            break;
        case 0x1BAA: /* mov word ptr es:[di + 6], dx */
            wr16(b,c->es,(uint16_t)(c->di+0x0006u),(uint16_t)(c->dx));
            c->ip=0x1BAEu;
            break;
        case 0x1BAE: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1BB1u;
            break;
        case 0x1BB1: /* mov ax, word ptr es:[di + 4] */
            c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0004u)));
            c->ip=0x1BB5u;
            break;
        case 0x1BB5: /* mov dx, word ptr es:[di + 6] */
            c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0006u)));
            c->ip=0x1BB9u;
            break;
        case 0x1BB9: /* mov word ptr [bp - 8], ax */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));
            c->ip=0x1BBCu;
            break;
        case 0x1BBC: /* mov word ptr [bp - 6], dx */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint16_t)(c->dx));
            c->ip=0x1BBFu;
            break;
        case 0x1BBF: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1BC2u;
            break;
        case 0x1BC2: /* push es */
            push(b,c,c->es);
            c->ip=0x1BC3u;
            break;
        case 0x1BC3: /* push di */
            push(b,c,c->di);
            c->ip=0x1BC4u;
            break;
        case 0x1BC4: /* mov ax, 0x13 */
            c->ax=(uint16_t)(0x0013u);
            c->ip=0x1BC7u;
            break;
        case 0x1BC7: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1BC8u;
            break;
        case 0x1BC8: /* mov al, 0 */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x00u));
            c->ip=0x1BCAu;
            break;
        case 0x1BCA: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1BCBu;
            break;
        case 0x1BCB: /* lcall 0xaf8, 0x16a8 */
            {
                pr_status_t status = far_call(b, c, 0x1BCBu, 0x16A8u, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1BD0u) return STATUS(TRANSFER);
            }
            break;
        case 0x1BD0: /* push word ptr [0x5d94] */
            push(b,c,rd16(b,c->ds,(uint16_t)(0x5D94u)));
            c->ip=0x1BD4u;
            break;
        case 0x1BD4: /* push word ptr [0x5d92] */
            push(b,c,rd16(b,c->ds,(uint16_t)(0x5D92u)));
            c->ip=0x1BD8u;
            break;
        case 0x1BD8: /* mov al, 0x28 */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x28u));
            c->ip=0x1BDAu;
            break;
        case 0x1BDA: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1BDBu;
            break;
        case 0x1BDB: /* mov al, byte ptr [bp - 0x10] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF0u))));
            c->ip=0x1BDEu;
            break;
        case 0x1BDE: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1BE0u;
            break;
        case 0x1BE0: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1BE1u;
            break;
        case 0x1BE1: /* mov al, byte ptr [bp - 0xe] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF2u))));
            c->ip=0x1BE4u;
            break;
        case 0x1BE4: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1BE6u;
            break;
        case 0x1BE6: /* mov cl, 4 */
            c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x04u));
            c->ip=0x1BE8u;
            break;
        case 0x1BE8: /* shl ax, cl */
            c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));
            c->ip=0x1BEAu;
            break;
        case 0x1BEA: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1BECu;
            break;
        case 0x1BEC: /* mov al, byte ptr [bp - 0x10] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF0u))));
            c->ip=0x1BEFu;
            break;
        case 0x1BEF: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1BF1u;
            break;
        case 0x1BF1: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1BF3u;
            break;
        case 0x1BF3: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1BF4u;
            break;
        case 0x1BF4: /* mov al, 1 */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));
            c->ip=0x1BF6u;
            break;
        case 0x1BF6: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1BF7u;
            break;
        case 0x1BF7: /* lcall 0xb0, 0x52 */
            {
                pr_status_t status = far_call(b, c, 0x1BF7u, 0x0052u, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1BFCu) return STATUS(TRANSFER);
            }
            break;
        case 0x1BFC: /* mov ax, word ptr [0x5d92] */
            c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D92u)));
            c->ip=0x1BFFu;
            break;
        case 0x1BFF: /* mov dx, word ptr [0x5d94] */
            c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D94u)));
            c->ip=0x1C03u;
            break;
        case 0x1C03: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1C06u;
            break;
        case 0x1C06: /* mov word ptr es:[di], ax */
            wr16(b,c->es,(uint16_t)(c->di),(uint16_t)(c->ax));
            c->ip=0x1C09u;
            break;
        case 0x1C09: /* mov word ptr es:[di + 2], dx */
            wr16(b,c->es,(uint16_t)(c->di+0x0002u),(uint16_t)(c->dx));
            c->ip=0x1C0Du;
            break;
        case 0x1C0D: /* mov al, byte ptr [bp - 0xe] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF2u))));
            c->ip=0x1C10u;
            break;
        case 0x1C10: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1C13u;
            break;
        case 0x1C13: /* mov byte ptr es:[di + 0x12], al */
            wr8(b,c->es,(uint16_t)(c->di+0x0012u),(uint8_t)((uint8_t)c->ax));
            c->ip=0x1C17u;
            break;
        case 0x1C17: /* mov al, byte ptr [0x6db9] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DB9u))));
            c->ip=0x1C1Au;
            break;
        case 0x1C1A: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1C1Du;
            break;
        case 0x1C1D: /* mov byte ptr es:[di + 0x10], al */
            wr8(b,c->es,(uint16_t)(c->di+0x0010u),(uint8_t)((uint8_t)c->ax));
            c->ip=0x1C21u;
            break;
        case 0x1C21: /* mov al, byte ptr [0x6dba] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DBAu))));
            c->ip=0x1C24u;
            break;
        case 0x1C24: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1C27u;
            break;
        case 0x1C27: /* mov byte ptr es:[di + 0x11], al */
            wr8(b,c->es,(uint16_t)(c->di+0x0011u),(uint8_t)((uint8_t)c->ax));
            c->ip=0x1C2Bu;
            break;
        case 0x1C2B: /* mov byte ptr [bp - 0x11], 1 */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFEFu),(uint8_t)(0x01u));
            c->ip=0x1C2Fu;
            break;
        case 0x1C2F: /* jmp 0x1c34 */
            c->ip=0x1C34u;
            break;
        case 0x1C31: /* inc byte ptr [bp - 0x11] */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFEFu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu)),8u,0u)));
            c->ip=0x1C34u;
            break;
        case 0x1C34: /* mov al, byte ptr [bp - 0x11] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu))));
            c->ip=0x1C37u;
            break;
        case 0x1C37: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1C39u;
            break;
        case 0x1C39: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1C3Bu;
            break;
        case 0x1C3B: /* mov al, byte ptr [di + 0x290d] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x290Du))));
            c->ip=0x1C3Fu;
            break;
        case 0x1C3F: /* mov byte ptr [bp - 0x12], al */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFEEu),(uint8_t)((uint8_t)c->ax));
            c->ip=0x1C42u;
            break;
        case 0x1C42: /* mov al, byte ptr [bp - 0x12] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEEu))));
            c->ip=0x1C45u;
            break;
        case 0x1C45: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1C47u;
            break;
        case 0x1C47: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1C49u;
            break;
        case 0x1C49: /* mov al, byte ptr [di + 0x2736] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x2736u))));
            c->ip=0x1C4Du;
            break;
        case 0x1C4D: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1C4Eu;
            break;
        case 0x1C4E: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1C50u;
            break;
        case 0x1C50: /* mov al, byte ptr [0x6db9] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DB9u))));
            c->ip=0x1C53u;
            break;
        case 0x1C53: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1C54u;
            break;
        case 0x1C54: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1C56u;
            break;
        case 0x1C56: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1C57u;
            break;
        case 0x1C57: /* mov al, byte ptr [bp - 0x12] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEEu))));
            c->ip=0x1C5Au;
            break;
        case 0x1C5A: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1C5Cu;
            break;
        case 0x1C5C: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1C5Eu;
            break;
        case 0x1C5E: /* mov al, byte ptr [di + 0x273f] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x273Fu))));
            c->ip=0x1C62u;
            break;
        case 0x1C62: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1C63u;
            break;
        case 0x1C63: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1C65u;
            break;
        case 0x1C65: /* mov al, byte ptr [0x6dba] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DBAu))));
            c->ip=0x1C68u;
            break;
        case 0x1C68: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1C69u;
            break;
        case 0x1C69: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1C6Bu;
            break;
        case 0x1C6B: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1C6Cu;
            break;
        case 0x1C6C: /* mov al, byte ptr [bp - 0x11] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu))));
            c->ip=0x1C6Fu;
            break;
        case 0x1C6F: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1C71u;
            break;
        case 0x1C71: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1C73u;
            break;
        case 0x1C73: /* lea di, [bp + di - 0xd] */
            c->di=(uint16_t)(c->bp+c->di+0xFFF3u);
            c->ip=0x1C76u;
            break;
        case 0x1C76: /* push ss */
            push(b,c,c->ss);
            c->ip=0x1C77u;
            break;
        case 0x1C77: /* push di */
            push(b,c,c->di);
            c->ip=0x1C78u;
            break;
        case 0x1C78: /* lea di, [bp - 0xf] */
            c->di=(uint16_t)(c->bp+0xFFF1u);
            c->ip=0x1C7Bu;
            break;
        case 0x1C7B: /* push ss */
            push(b,c,c->ss);
            c->ip=0x1C7Cu;
            break;
        case 0x1C7C: /* push di */
            push(b,c,c->di);
            c->ip=0x1C7Du;
            break;
        case 0x1C7D: /* lcall 0x3e0, 0x3e */
            {
                pr_status_t status = far_call(b, c, 0x1C7Du, 0x003Eu, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1C82u) return STATUS(TRANSFER);
            }
            break;
        case 0x1C82: /* cmp byte ptr [bp - 0xf], 0 */
            (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF1u)),0x00u,0u,8u,1u);
            c->ip=0x1C86u;
            break;
        case 0x1C86: /* jbe 0x1cab */
            if(((c->flags&1u)||(c->flags&0x40u))){
                c->ip=0x1CABu;
            }
            else c->ip=0x1C88u;
            break;
        case 0x1C88: /* mov al, byte ptr [bp - 0xf] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF1u))));
            c->ip=0x1C8Bu;
            break;
        case 0x1C8B: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1C8Du;
            break;
        case 0x1C8D: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1C8Fu;
            break;
        case 0x1C8F: /* shl di, 1 */
            c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));
            c->ip=0x1C91u;
            break;
        case 0x1C91: /* shl di, 1 */
            c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));
            c->ip=0x1C93u;
            break;
        case 0x1C93: /* cmp byte ptr [di + 0x2744], 0xff */
            (void)arith(c,rd8(b,c->ds,(uint16_t)(c->di+0x2744u)),0xFFu,0u,8u,1u);
            c->ip=0x1C98u;
            break;
        case 0x1C98: /* jae 0x1cab */
            if(!(c->flags&1u)){
                c->ip=0x1CABu;
            }
            else c->ip=0x1C9Au;
            break;
        case 0x1C9A: /* mov al, byte ptr [bp - 0x11] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu))));
            c->ip=0x1C9Du;
            break;
        case 0x1C9D: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1C9Fu;
            break;
        case 0x1C9F: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1CA2u;
            break;
        case 0x1CA2: /* add di, ax */
            c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));
            c->ip=0x1CA4u;
            break;
        case 0x1CA4: /* mov byte ptr es:[di + 0xb], 1 */
            wr8(b,c->es,(uint16_t)(c->di+0x000Bu),(uint8_t)(0x01u));
            c->ip=0x1CA9u;
            break;
        case 0x1CA9: /* jmp 0x1cba */
            c->ip=0x1CBAu;
            break;
        case 0x1CAB: /* mov al, byte ptr [bp - 0x11] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu))));
            c->ip=0x1CAEu;
            break;
        case 0x1CAE: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1CB0u;
            break;
        case 0x1CB0: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1CB3u;
            break;
        case 0x1CB3: /* add di, ax */
            c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));
            c->ip=0x1CB5u;
            break;
        case 0x1CB5: /* mov byte ptr es:[di + 0xb], 0 */
            wr8(b,c->es,(uint16_t)(c->di+0x000Bu),(uint8_t)(0x00u));
            c->ip=0x1CBAu;
            break;
        case 0x1CBA: /* cmp byte ptr [bp - 0xf], 0x1e */
            (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF1u)),0x1Eu,0u,8u,1u);
            c->ip=0x1CBEu;
            break;
        case 0x1CBE: /* je 0x1cc3 */
            if((c->flags&0x40u)){
                c->ip=0x1CC3u;
            }
            else c->ip=0x1CC0u;
            break;
        case 0x1CC0: /* jmp 0x1dc1 */
            c->ip=0x1DC1u;
            break;
        case 0x1CC3: /* mov ax, word ptr [0x6dbb] */
            c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x6DBBu)));
            c->ip=0x1CC6u;
            break;
        case 0x1CC6: /* mov dx, word ptr [0x6dbd] */
            c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x6DBDu)));
            c->ip=0x1CCAu;
            break;
        case 0x1CCA: /* mov word ptr [bp - 4], ax */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));
            c->ip=0x1CCDu;
            break;
        case 0x1CCD: /* mov word ptr [bp - 2], dx */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->dx));
            c->ip=0x1CD0u;
            break;
        case 0x1CD0: /* mov ax, word ptr [bp - 4] */
            c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));
            c->ip=0x1CD3u;
            break;
        case 0x1CD3: /* or ax, word ptr [bp - 2] */
            c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu))),16u));
            c->ip=0x1CD6u;
            break;
        case 0x1CD6: /* jne 0x1cdb */
            if(!(c->flags&0x40u)){
                c->ip=0x1CDBu;
            }
            else c->ip=0x1CD8u;
            break;
        case 0x1CD8: /* jmp 0x1dbe */
            c->ip=0x1DBEu;
            break;
        case 0x1CDB: /* mov ax, word ptr [bp - 4] */
            c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));
            c->ip=0x1CDEu;
            break;
        case 0x1CDE: /* mov dx, word ptr [bp - 2] */
            c->dx=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));
            c->ip=0x1CE1u;
            break;
        case 0x1CE1: /* cmp dx, word ptr [bp - 6] */
            (void)arith(c,c->dx,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)),0u,16u,1u);
            c->ip=0x1CE4u;
            break;
        case 0x1CE4: /* jne 0x1cee */
            if(!(c->flags&0x40u)){
                c->ip=0x1CEEu;
            }
            else c->ip=0x1CE6u;
            break;
        case 0x1CE6: /* cmp ax, word ptr [bp - 8] */
            (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)),0u,16u,1u);
            c->ip=0x1CE9u;
            break;
        case 0x1CE9: /* jne 0x1cee */
            if(!(c->flags&0x40u)){
                c->ip=0x1CEEu;
            }
            else c->ip=0x1CEBu;
            break;
        case 0x1CEB: /* jmp 0x1daa */
            c->ip=0x1DAAu;
            break;
        case 0x1CEE: /* mov byte ptr [bp - 0xd], 1 */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint8_t)(0x01u));
            c->ip=0x1CF2u;
            break;
        case 0x1CF2: /* jmp 0x1cf7 */
            c->ip=0x1CF7u;
            break;
        case 0x1CF4: /* inc byte ptr [bp - 0xd] */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),8u,0u)));
            c->ip=0x1CF7u;
            break;
        case 0x1CF7: /* mov al, byte ptr [bp - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));
            c->ip=0x1CFAu;
            break;
        case 0x1CFA: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1CFCu;
            break;
        case 0x1CFC: /* les di, ptr [bp - 4] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFFCu);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1CFFu;
            break;
        case 0x1CFF: /* add di, ax */
            c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));
            c->ip=0x1D01u;
            break;
        case 0x1D01: /* cmp byte ptr es:[di + 0xb], 0 */
            (void)arith(c,rd8(b,c->es,(uint16_t)(c->di+0x000Bu)),0x00u,0u,8u,1u);
            c->ip=0x1D06u;
            break;
        case 0x1D06: /* jne 0x1d0b */
            if(!(c->flags&0x40u)){
                c->ip=0x1D0Bu;
            }
            else c->ip=0x1D08u;
            break;
        case 0x1D08: /* jmp 0x1da1 */
            c->ip=0x1DA1u;
            break;
        case 0x1D0B: /* mov al, byte ptr [bp - 0x12] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEEu))));
            c->ip=0x1D0Eu;
            break;
        case 0x1D0E: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1D10u;
            break;
        case 0x1D10: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1D12u;
            break;
        case 0x1D12: /* mov al, byte ptr [di + 0x2736] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x2736u))));
            c->ip=0x1D16u;
            break;
        case 0x1D16: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1D17u;
            break;
        case 0x1D17: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1D19u;
            break;
        case 0x1D19: /* mov al, byte ptr [0x6db9] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DB9u))));
            c->ip=0x1D1Cu;
            break;
        case 0x1D1C: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1D1Du;
            break;
        case 0x1D1D: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1D1Fu;
            break;
        case 0x1D1F: /* mov cx, ax */
            c->cx=(uint16_t)(c->ax);
            c->ip=0x1D21u;
            break;
        case 0x1D21: /* mov al, byte ptr [bp - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));
            c->ip=0x1D24u;
            break;
        case 0x1D24: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1D26u;
            break;
        case 0x1D26: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1D28u;
            break;
        case 0x1D28: /* mov al, byte ptr [di + 0x290d] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x290Du))));
            c->ip=0x1D2Cu;
            break;
        case 0x1D2C: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1D2Eu;
            break;
        case 0x1D2E: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1D30u;
            break;
        case 0x1D30: /* mov al, byte ptr [di + 0x2736] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x2736u))));
            c->ip=0x1D34u;
            break;
        case 0x1D34: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1D35u;
            break;
        case 0x1D35: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1D37u;
            break;
        case 0x1D37: /* les di, ptr [bp - 4] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFFCu);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1D3Au;
            break;
        case 0x1D3A: /* mov al, byte ptr es:[di + 0x10] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0010u))));
            c->ip=0x1D3Eu;
            break;
        case 0x1D3E: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1D3Fu;
            break;
        case 0x1D3F: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1D41u;
            break;
        case 0x1D41: /* cmp ax, cx */
            (void)arith(c,c->ax,c->cx,0u,16u,1u);
            c->ip=0x1D43u;
            break;
        case 0x1D43: /* jne 0x1da1 */
            if(!(c->flags&0x40u)){
                c->ip=0x1DA1u;
            }
            else c->ip=0x1D45u;
            break;
        case 0x1D45: /* mov al, byte ptr [bp - 0x12] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEEu))));
            c->ip=0x1D48u;
            break;
        case 0x1D48: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1D4Au;
            break;
        case 0x1D4A: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1D4Cu;
            break;
        case 0x1D4C: /* mov al, byte ptr [di + 0x273f] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x273Fu))));
            c->ip=0x1D50u;
            break;
        case 0x1D50: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1D51u;
            break;
        case 0x1D51: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1D53u;
            break;
        case 0x1D53: /* mov al, byte ptr [0x6dba] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DBAu))));
            c->ip=0x1D56u;
            break;
        case 0x1D56: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1D57u;
            break;
        case 0x1D57: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1D59u;
            break;
        case 0x1D59: /* mov cx, ax */
            c->cx=(uint16_t)(c->ax);
            c->ip=0x1D5Bu;
            break;
        case 0x1D5B: /* mov al, byte ptr [bp - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));
            c->ip=0x1D5Eu;
            break;
        case 0x1D5E: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1D60u;
            break;
        case 0x1D60: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1D62u;
            break;
        case 0x1D62: /* mov al, byte ptr [di + 0x290d] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x290Du))));
            c->ip=0x1D66u;
            break;
        case 0x1D66: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1D68u;
            break;
        case 0x1D68: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1D6Au;
            break;
        case 0x1D6A: /* mov al, byte ptr [di + 0x273f] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x273Fu))));
            c->ip=0x1D6Eu;
            break;
        case 0x1D6E: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1D6Fu;
            break;
        case 0x1D6F: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1D71u;
            break;
        case 0x1D71: /* les di, ptr [bp - 4] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFFCu);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1D74u;
            break;
        case 0x1D74: /* mov al, byte ptr es:[di + 0x11] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0011u))));
            c->ip=0x1D78u;
            break;
        case 0x1D78: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1D79u;
            break;
        case 0x1D79: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1D7Bu;
            break;
        case 0x1D7B: /* cmp ax, cx */
            (void)arith(c,c->ax,c->cx,0u,16u,1u);
            c->ip=0x1D7Du;
            break;
        case 0x1D7D: /* jne 0x1da1 */
            if(!(c->flags&0x40u)){
                c->ip=0x1DA1u;
            }
            else c->ip=0x1D7Fu;
            break;
        case 0x1D7F: /* mov al, byte ptr [bp - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));
            c->ip=0x1D82u;
            break;
        case 0x1D82: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1D84u;
            break;
        case 0x1D84: /* les di, ptr [bp - 4] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFFCu);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1D87u;
            break;
        case 0x1D87: /* add di, ax */
            c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));
            c->ip=0x1D89u;
            break;
        case 0x1D89: /* cmp byte ptr es:[di + 7], 0x1e */
            (void)arith(c,rd8(b,c->es,(uint16_t)(c->di+0x0007u)),0x1Eu,0u,8u,1u);
            c->ip=0x1D8Eu;
            break;
        case 0x1D8E: /* je 0x1da1 */
            if((c->flags&0x40u)){
                c->ip=0x1DA1u;
            }
            else c->ip=0x1D90u;
            break;
        case 0x1D90: /* mov al, byte ptr [bp - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));
            c->ip=0x1D93u;
            break;
        case 0x1D93: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1D95u;
            break;
        case 0x1D95: /* les di, ptr [bp - 4] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFFCu);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1D98u;
            break;
        case 0x1D98: /* add di, ax */
            c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));
            c->ip=0x1D9Au;
            break;
        case 0x1D9A: /* mov al, byte ptr es:[di + 7] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0007u))));
            c->ip=0x1D9Eu;
            break;
        case 0x1D9E: /* mov byte ptr [bp - 0xf], al */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFF1u),(uint8_t)((uint8_t)c->ax));
            c->ip=0x1DA1u;
            break;
        case 0x1DA1: /* cmp byte ptr [bp - 0xd], 4 */
            (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0x04u,0u,8u,1u);
            c->ip=0x1DA5u;
            break;
        case 0x1DA5: /* je 0x1daa */
            if((c->flags&0x40u)){
                c->ip=0x1DAAu;
            }
            else c->ip=0x1DA7u;
            break;
        case 0x1DA7: /* jmp 0x1cf4 */
            if(loops==max_loopbacks){
                c->ip=0x1DA7u;
                return STATUS(LIMIT);
            }
            ++loops;
            c->ip=0x1CF4u;
            break;
        case 0x1DAA: /* les di, ptr [bp - 4] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFFCu);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1DADu;
            break;
        case 0x1DAD: /* mov ax, word ptr es:[di + 4] */
            c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0004u)));
            c->ip=0x1DB1u;
            break;
        case 0x1DB1: /* mov dx, word ptr es:[di + 6] */
            c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0006u)));
            c->ip=0x1DB5u;
            break;
        case 0x1DB5: /* mov word ptr [bp - 4], ax */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));
            c->ip=0x1DB8u;
            break;
        case 0x1DB8: /* mov word ptr [bp - 2], dx */
            wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->dx));
            c->ip=0x1DBBu;
            break;
        case 0x1DBB: /* jmp 0x1cd0 */
            if(loops==max_loopbacks){
                c->ip=0x1DBBu;
                return STATUS(LIMIT);
            }
            ++loops;
            c->ip=0x1CD0u;
            break;
        case 0x1DBE: /* jmp 0x1e50 */
            c->ip=0x1E50u;
            break;
        case 0x1DC1: /* cmp byte ptr [bp - 0xf], 0x1f */
            (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF1u)),0x1Fu,0u,8u,1u);
            c->ip=0x1DC5u;
            break;
        case 0x1DC5: /* je 0x1dca */
            if((c->flags&0x40u)){
                c->ip=0x1DCAu;
            }
            else c->ip=0x1DC7u;
            break;
        case 0x1DC7: /* jmp 0x1e50 */
            c->ip=0x1E50u;
            break;
        case 0x1DCA: /* mov al, byte ptr [0x6715] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6715u))));
            c->ip=0x1DCDu;
            break;
        case 0x1DCD: /* mov byte ptr [bp - 0x13], al */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFEDu),(uint8_t)((uint8_t)c->ax));
            c->ip=0x1DD0u;
            break;
        case 0x1DD0: /* mov al, 1 */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));
            c->ip=0x1DD2u;
            break;
        case 0x1DD2: /* cmp al, byte ptr [bp - 0x13] */
            (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEDu)),0u,8u,1u);
            c->ip=0x1DD5u;
            break;
        case 0x1DD5: /* ja 0x1e50 */
            if(!((c->flags&1u)||(c->flags&0x40u))){
                c->ip=0x1E50u;
            }
            else c->ip=0x1DD7u;
            break;
        case 0x1DD7: /* mov byte ptr [bp - 0xd], al */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint8_t)((uint8_t)c->ax));
            c->ip=0x1DDAu;
            break;
        case 0x1DDA: /* jmp 0x1ddf */
            c->ip=0x1DDFu;
            break;
        case 0x1DDC: /* inc byte ptr [bp - 0xd] */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),8u,0u)));
            c->ip=0x1DDFu;
            break;
        case 0x1DDF: /* mov al, byte ptr [bp - 0x12] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEEu))));
            c->ip=0x1DE2u;
            break;
        case 0x1DE2: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1DE4u;
            break;
        case 0x1DE4: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1DE6u;
            break;
        case 0x1DE6: /* mov al, byte ptr [di + 0x2736] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x2736u))));
            c->ip=0x1DEAu;
            break;
        case 0x1DEA: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1DEBu;
            break;
        case 0x1DEB: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1DEDu;
            break;
        case 0x1DED: /* mov al, byte ptr [0x6db9] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DB9u))));
            c->ip=0x1DF0u;
            break;
        case 0x1DF0: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1DF1u;
            break;
        case 0x1DF1: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1DF3u;
            break;
        case 0x1DF3: /* mov cx, ax */
            c->cx=(uint16_t)(c->ax);
            c->ip=0x1DF5u;
            break;
        case 0x1DF5: /* mov al, byte ptr [bp - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));
            c->ip=0x1DF8u;
            break;
        case 0x1DF8: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1DFAu;
            break;
        case 0x1DFA: /* mov dx, 7 */
            c->dx=(uint16_t)(0x0007u);
            c->ip=0x1DFDu;
            break;
        case 0x1DFD: /* mul dx */
            mul16(c,c->dx);
            c->ip=0x1DFFu;
            break;
        case 0x1DFF: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1E01u;
            break;
        case 0x1E01: /* mov al, byte ptr [di + 0x66da] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x66DAu))));
            c->ip=0x1E05u;
            break;
        case 0x1E05: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1E06u;
            break;
        case 0x1E06: /* cmp ax, cx */
            (void)arith(c,c->ax,c->cx,0u,16u,1u);
            c->ip=0x1E08u;
            break;
        case 0x1E08: /* jne 0x1e48 */
            if(!(c->flags&0x40u)){
                c->ip=0x1E48u;
            }
            else c->ip=0x1E0Au;
            break;
        case 0x1E0A: /* mov al, byte ptr [bp - 0x12] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEEu))));
            c->ip=0x1E0Du;
            break;
        case 0x1E0D: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1E0Fu;
            break;
        case 0x1E0F: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1E11u;
            break;
        case 0x1E11: /* mov al, byte ptr [di + 0x273f] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x273Fu))));
            c->ip=0x1E15u;
            break;
        case 0x1E15: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1E16u;
            break;
        case 0x1E16: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1E18u;
            break;
        case 0x1E18: /* mov al, byte ptr [0x6dba] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DBAu))));
            c->ip=0x1E1Bu;
            break;
        case 0x1E1B: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1E1Cu;
            break;
        case 0x1E1C: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1E1Eu;
            break;
        case 0x1E1E: /* mov cx, ax */
            c->cx=(uint16_t)(c->ax);
            c->ip=0x1E20u;
            break;
        case 0x1E20: /* mov al, byte ptr [bp - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));
            c->ip=0x1E23u;
            break;
        case 0x1E23: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1E25u;
            break;
        case 0x1E25: /* mov dx, 7 */
            c->dx=(uint16_t)(0x0007u);
            c->ip=0x1E28u;
            break;
        case 0x1E28: /* mul dx */
            mul16(c,c->dx);
            c->ip=0x1E2Au;
            break;
        case 0x1E2A: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1E2Cu;
            break;
        case 0x1E2C: /* mov al, byte ptr [di + 0x66db] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x66DBu))));
            c->ip=0x1E30u;
            break;
        case 0x1E30: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1E31u;
            break;
        case 0x1E31: /* cmp ax, cx */
            (void)arith(c,c->ax,c->cx,0u,16u,1u);
            c->ip=0x1E33u;
            break;
        case 0x1E33: /* jne 0x1e48 */
            if(!(c->flags&0x40u)){
                c->ip=0x1E48u;
            }
            else c->ip=0x1E35u;
            break;
        case 0x1E35: /* mov al, byte ptr [bp - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));
            c->ip=0x1E38u;
            break;
        case 0x1E38: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1E3Au;
            break;
        case 0x1E3A: /* mov dx, 7 */
            c->dx=(uint16_t)(0x0007u);
            c->ip=0x1E3Du;
            break;
        case 0x1E3D: /* mul dx */
            mul16(c,c->dx);
            c->ip=0x1E3Fu;
            break;
        case 0x1E3F: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1E41u;
            break;
        case 0x1E41: /* mov al, byte ptr [di + 0x66dc] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x66DCu))));
            c->ip=0x1E45u;
            break;
        case 0x1E45: /* mov byte ptr [bp - 0xf], al */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFF1u),(uint8_t)((uint8_t)c->ax));
            c->ip=0x1E48u;
            break;
        case 0x1E48: /* mov al, byte ptr [bp - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF3u))));
            c->ip=0x1E4Bu;
            break;
        case 0x1E4B: /* cmp al, byte ptr [bp - 0x13] */
            (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEDu)),0u,8u,1u);
            c->ip=0x1E4Eu;
            break;
        case 0x1E4E: /* jne 0x1ddc */
            if(!(c->flags&0x40u)){
                if(loops==max_loopbacks){
                    c->ip=0x1E4Eu;
                    return STATUS(LIMIT);
                }
                ++loops;
                c->ip=0x1DDCu;
            }
            else c->ip=0x1E50u;
            break;
        case 0x1E50: /* mov dl, byte ptr [bp - 0xf] */
            c->dx=(uint16_t)((c->dx&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF1u))));
            c->ip=0x1E53u;
            break;
        case 0x1E53: /* mov al, byte ptr [bp - 0x11] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu))));
            c->ip=0x1E56u;
            break;
        case 0x1E56: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1E58u;
            break;
        case 0x1E58: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1E5Bu;
            break;
        case 0x1E5B: /* add di, ax */
            c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));
            c->ip=0x1E5Du;
            break;
        case 0x1E5D: /* mov byte ptr es:[di + 7], dl */
            wr8(b,c->es,(uint16_t)(c->di+0x0007u),(uint8_t)((uint8_t)c->dx));
            c->ip=0x1E61u;
            break;
        case 0x1E61: /* mov al, byte ptr [bp - 0x11] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu))));
            c->ip=0x1E64u;
            break;
        case 0x1E64: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1E66u;
            break;
        case 0x1E66: /* les di, ptr [bp - 8] */
            {
                uint16_t o=(uint16_t)(c->bp+0xFFF8u);
                size_t at=physical(c->ss,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1E69u;
            break;
        case 0x1E69: /* add di, ax */
            c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));
            c->ip=0x1E6Bu;
            break;
        case 0x1E6B: /* cmp byte ptr es:[di + 0xb], 0 */
            (void)arith(c,rd8(b,c->es,(uint16_t)(c->di+0x000Bu)),0x00u,0u,8u,1u);
            c->ip=0x1E70u;
            break;
        case 0x1E70: /* je 0x1eae */
            if((c->flags&0x40u)){
                c->ip=0x1EAEu;
            }
            else c->ip=0x1E72u;
            break;
        case 0x1E72: /* mov al, byte ptr [bp - 0x12] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEEu))));
            c->ip=0x1E75u;
            break;
        case 0x1E75: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1E77u;
            break;
        case 0x1E77: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1E79u;
            break;
        case 0x1E79: /* mov al, byte ptr [di + 0x2736] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x2736u))));
            c->ip=0x1E7Du;
            break;
        case 0x1E7D: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1E7Eu;
            break;
        case 0x1E7E: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1E80u;
            break;
        case 0x1E80: /* mov al, byte ptr [0x6db9] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DB9u))));
            c->ip=0x1E83u;
            break;
        case 0x1E83: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1E84u;
            break;
        case 0x1E84: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1E86u;
            break;
        case 0x1E86: /* mov cx, ax */
            c->cx=(uint16_t)(c->ax);
            c->ip=0x1E88u;
            break;
        case 0x1E88: /* mov al, byte ptr [bp - 0x12] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEEu))));
            c->ip=0x1E8Bu;
            break;
        case 0x1E8B: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1E8Du;
            break;
        case 0x1E8D: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1E8Fu;
            break;
        case 0x1E8F: /* mov al, byte ptr [di + 0x273f] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(c->di+0x273Fu))));
            c->ip=0x1E93u;
            break;
        case 0x1E93: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1E94u;
            break;
        case 0x1E94: /* mov dx, ax */
            c->dx=(uint16_t)(c->ax);
            c->ip=0x1E96u;
            break;
        case 0x1E96: /* mov al, byte ptr [0x6dba] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DBAu))));
            c->ip=0x1E99u;
            break;
        case 0x1E99: /* cwde  */
            c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));
            c->ip=0x1E9Au;
            break;
        case 0x1E9A: /* add ax, dx */
            c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));
            c->ip=0x1E9Cu;
            break;
        case 0x1E9C: /* mov dx, 0x32 */
            c->dx=(uint16_t)(0x0032u);
            c->ip=0x1E9Fu;
            break;
        case 0x1E9F: /* mul dx */
            mul16(c,c->dx);
            c->ip=0x1EA1u;
            break;
        case 0x1EA1: /* les di, ptr [0x6716] */
            {
                uint16_t o=(uint16_t)(0x6716u);
                size_t at=physical(c->ds,o);
                c->di=word_at(b,at);
                c->es=word_at(b,(at+2u)&MASK);
            }
            c->ip=0x1EA5u;
            break;
        case 0x1EA5: /* add di, ax */
            c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));
            c->ip=0x1EA7u;
            break;
        case 0x1EA7: /* add di, cx */
            c->di=(uint16_t)(arith(c,c->di,c->cx,0u,16u,0u));
            c->ip=0x1EA9u;
            break;
        case 0x1EA9: /* mov byte ptr es:[di + 7], 0x1e */
            wr8(b,c->es,(uint16_t)(c->di+0x0007u),(uint8_t)(0x1Eu));
            c->ip=0x1EAEu;
            break;
        case 0x1EAE: /* cmp byte ptr [bp - 0x11], 4 */
            (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu)),0x04u,0u,8u,1u);
            c->ip=0x1EB2u;
            break;
        case 0x1EB2: /* je 0x1eb7 */
            if((c->flags&0x40u)){
                c->ip=0x1EB7u;
            }
            else c->ip=0x1EB4u;
            break;
        case 0x1EB4: /* jmp 0x1c31 */
            if(loops==max_loopbacks){
                c->ip=0x1EB4u;
                return STATUS(LIMIT);
            }
            ++loops;
            c->ip=0x1C31u;
            break;
        case 0x1EB7: /* push word ptr [0x5d94] */
            push(b,c,rd16(b,c->ds,(uint16_t)(0x5D94u)));
            c->ip=0x1EBBu;
            break;
        case 0x1EBB: /* push word ptr [0x5d92] */
            push(b,c,rd16(b,c->ds,(uint16_t)(0x5D92u)));
            c->ip=0x1EBFu;
            break;
        case 0x1EBF: /* lea di, [bp - 0x2a] */
            c->di=(uint16_t)(c->bp+0xFFD6u);
            c->ip=0x1EC2u;
            break;
        case 0x1EC2: /* push ss */
            push(b,c,c->ss);
            c->ip=0x1EC3u;
            break;
        case 0x1EC3: /* push di */
            push(b,c,c->di);
            c->ip=0x1EC4u;
            break;
        case 0x1EC4: /* mov di, 0x1af9 */
            c->di=(uint16_t)(0x1AF9u);
            c->ip=0x1EC7u;
            break;
        case 0x1EC7: /* push cs */
            push(b,c,c->cs);
            c->ip=0x1EC8u;
            break;
        case 0x1EC8: /* push di */
            push(b,c,c->di);
            c->ip=0x1EC9u;
            break;
        case 0x1EC9: /* lcall 0xaf8, 0xb0b */
            {
                pr_status_t status = far_call(b, c, 0x1EC9u, 0x0B0Bu, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1ECEu) return STATUS(TRANSFER);
            }
            break;
        case 0x1ECE: /* mov al, 0xa */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x0Au));
            c->ip=0x1ED0u;
            break;
        case 0x1ED0: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1ED1u;
            break;
        case 0x1ED1: /* mov al, 0 */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x00u));
            c->ip=0x1ED3u;
            break;
        case 0x1ED3: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1ED4u;
            break;
        case 0x1ED4: /* lcall 0xba, 0x16ec */
            {
                pr_status_t status = far_call(b, c, 0x1ED4u, 0x16ECu, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1ED9u) return STATUS(TRANSFER);
            }
            break;
        case 0x1ED9: /* mov al, byte ptr [0x6db9] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DB9u))));
            c->ip=0x1EDCu;
            break;
        case 0x1EDC: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1EDDu;
            break;
        case 0x1EDD: /* mov al, byte ptr [0x6dba] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x6DBAu))));
            c->ip=0x1EE0u;
            break;
        case 0x1EE0: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1EE1u;
            break;
        case 0x1EE1: /* mov al, 0xff */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0xFFu));
            c->ip=0x1EE3u;
            break;
        case 0x1EE3: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1EE4u;
            break;
        case 0x1EE4: /* mov al, 8 */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x08u));
            c->ip=0x1EE6u;
            break;
        case 0x1EE6: /* push ax */
            push(b,c,c->ax);
            c->ip=0x1EE7u;
            break;
        case 0x1EE7: /* lcall 0x3e0, 0x52 */
            {
                pr_status_t status = far_call(b, c, 0x1EE7u, 0x0052u, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1EECu) return STATUS(TRANSFER);
            }
            break;
        case 0x1EEC: /* lcall 0x709, 0xdbe */
            {
                pr_status_t status = far_call(b, c, 0x1EECu, 0x0DBEu, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1EF1u) return STATUS(TRANSFER);
            }
            break;
        case 0x1EF1: /* lcall 0xba, 0x17e3 */
            {
                pr_status_t status = far_call(b, c, 0x1EF1u, 0x17E3u, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1EF6u) return STATUS(TRANSFER);
            }
            break;
        case 0x1EF6: /* mov byte ptr [bp - 0x11], 1 */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFEFu),(uint8_t)(0x01u));
            c->ip=0x1EFAu;
            break;
        case 0x1EFA: /* jmp 0x1eff */
            c->ip=0x1EFFu;
            break;
        case 0x1EFC: /* inc byte ptr [bp - 0x11] */
            wr8(b,c->ss,(uint16_t)(c->bp+0xFFEFu),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu)),8u,0u)));
            c->ip=0x1EFFu;
            break;
        case 0x1EFF: /* mov al, byte ptr [bp - 0x11] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu))));
            c->ip=0x1F02u;
            break;
        case 0x1F02: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1F04u;
            break;
        case 0x1F04: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1F06u;
            break;
        case 0x1F06: /* cmp byte ptr [bp + di - 0xd], 0 */
            (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFF3u)),0x00u,0u,8u,1u);
            c->ip=0x1F0Au;
            break;
        case 0x1F0A: /* jbe 0x1f2b */
            if(((c->flags&1u)||(c->flags&0x40u))){
                c->ip=0x1F2Bu;
            }
            else c->ip=0x1F0Cu;
            break;
        case 0x1F0C: /* mov al, byte ptr [bp - 0x11] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu))));
            c->ip=0x1F0Fu;
            break;
        case 0x1F0F: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1F11u;
            break;
        case 0x1F11: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1F13u;
            break;
        case 0x1F13: /* mov al, byte ptr [bp + di - 0xd] */
            c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFF3u))));
            c->ip=0x1F16u;
            break;
        case 0x1F16: /* xor ah, ah */
            c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));
            c->ip=0x1F18u;
            break;
        case 0x1F18: /* mov di, ax */
            c->di=(uint16_t)(c->ax);
            c->ip=0x1F1Au;
            break;
        case 0x1F1A: /* shl di, 1 */
            c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));
            c->ip=0x1F1Cu;
            break;
        case 0x1F1C: /* shl di, 1 */
            c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));
            c->ip=0x1F1Eu;
            break;
        case 0x1F1E: /* push word ptr [di + 0x65bb] */
            push(b,c,rd16(b,c->ds,(uint16_t)(c->di+0x65BBu)));
            c->ip=0x1F22u;
            break;
        case 0x1F22: /* push word ptr [di + 0x65b9] */
            push(b,c,rd16(b,c->ds,(uint16_t)(c->di+0x65B9u)));
            c->ip=0x1F26u;
            break;
        case 0x1F26: /* lcall 0xb0, 0x34 */
            {
                pr_status_t status = far_call(b, c, 0x1F26u, 0x0034u, host, context);
                if (status != STATUS(OK)) return status;
                if (c->cs != caller || c->ip != 0x1F2Bu) return STATUS(TRANSFER);
            }
            break;
        case 0x1F2B: /* cmp byte ptr [bp - 0x11], 4 */
            (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu)),0x04u,0u,8u,1u);
            c->ip=0x1F2Fu;
            break;
        case 0x1F2F: /* jne 0x1efc */
            if(!(c->flags&0x40u)){
                if(loops==max_loopbacks){
                    c->ip=0x1F2Fu;
                    return STATUS(LIMIT);
                }
                ++loops;
                c->ip=0x1EFCu;
            }
            else c->ip=0x1F31u;
            break;
        case 0x1F31: /* mov sp, bp */
            c->sp=(uint16_t)(c->bp);
            c->ip=0x1F33u;
            break;
        case 0x1F33: /* pop bp */
            c->bp=(uint16_t)(pop(b,c));
            c->ip=0x1F34u;
            break;
        case 0x1F34: /* retf  */
            c->ip=pop(b,c);
            c->cs=pop(b,c);
            c->sp=(uint16_t)(c->sp+0u);
            return STATUS(OK);
            break;
        default: return STATUS(CODE);
        }
    }
}
