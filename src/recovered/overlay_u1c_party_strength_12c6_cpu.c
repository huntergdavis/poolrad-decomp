/* Generated U1C [12C6,13D7), one case per instruction. See docs/re/OVL_001C_12C6_CPU.md. */
#include "poolrad/recovered/overlay_u1c_party_strength_12c6_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_12C6_##s
typedef pr_u1c_12c6_status pr_status_t;
typedef pr_u1c_12c6_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_12c6_env *env;
    pr_u1c_12c6_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu), "CPU14 layout");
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

pr_u1c_12c6_status pr_u1c_party_strength_12c6_cpu(uint8_t *b, size_t ram_size, pr_u1c_12c6_cpu *c,
                                             const pr_u1c_12c6_env *env, pr_u1c_12c6_diagnostic *d)
{
    pr_u1c_12c6_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    size_t loops = 0, max_loopbacks;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x12C6u ||
        c->sp < PR_U1C_12C6_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    max_loopbacks = env->store.max_loopbacks;
    for (;;) {
        switch (c->ip) {
        case 0x12C6: push(b,c,c->bp);c->ip=0x12C7u;break; /* push bp */
        case 0x12C7: c->bp=(uint16_t)(c->sp);c->ip=0x12C9u;break; /* mov bp, sp */
        case 0x12C9: c->sp=(uint16_t)(arith(c,c->sp,0x000Cu,0u,16u,1u));c->ip=0x12CCu;break; /* sub sp, 0xc */
        case 0x12CC: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x12CEu;break; /* mov al, 1 */
        case 0x12CE: push(b,c,c->ax);c->ip=0x12CFu;break; /* push ax */
        case 0x12CF: push(b,c,c->cs);push(b,c,0x12D4u);c->cs=rd16(b,c->cs,0x12D2u);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x12D4u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x12D4: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint8_t)(0x00u));c->ip=0x12D8u;break; /* mov byte ptr [bp - 6], 0 */
        case 0x12D8: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D96u)));c->ip=0x12DBu;break; /* mov ax, word ptr [0x5d96] */
        case 0x12DB: c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D98u)));c->ip=0x12DFu;break; /* mov dx, word ptr [0x5d98] */
        case 0x12DF: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(c->ax));c->ip=0x12E2u;break; /* mov word ptr [bp - 0xc], ax */
        case 0x12E2: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(c->dx));c->ip=0x12E5u;break; /* mov word ptr [bp - 0xa], dx */
        case 0x12E5: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF4u)));c->ip=0x12E8u;break; /* mov ax, word ptr [bp - 0xc] */
        case 0x12E8: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0xFFF6u))),16u));c->ip=0x12EBu;break; /* or ax, word ptr [bp - 0xa] */
        case 0x12EB: if(!(c->flags&0x40u)){c->ip=0x12F0u;}else c->ip=0x12EDu;break; /* jne 0x12f0 */
        case 0x12ED: c->ip=0x13B5u;break; /* jmp 0x13b5 */
        case 0x12F0: {uint16_t o=(uint16_t)(c->bp+0xFFF4u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x12F3u;break; /* les di, ptr [bp - 0xc] */
        case 0x12F3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x011Bu))));c->ip=0x12F8u;break; /* mov al, byte ptr es:[di + 0x11b] */
        case 0x12F8: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFFu),(uint8_t)((uint8_t)c->ax));c->ip=0x12FBu;break; /* mov byte ptr [bp - 1], al */
        case 0x12FB: {uint16_t o=(uint16_t)(c->bp+0xFFF4u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x12FEu;break; /* les di, ptr [bp - 0xc] */
        case 0x12FE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0111u))));c->ip=0x1303u;break; /* mov al, byte ptr es:[di + 0x111] */
        case 0x1303: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint8_t)((uint8_t)c->ax));c->ip=0x1306u;break; /* mov byte ptr [bp - 5], al */
        case 0x1306: {uint16_t o=(uint16_t)(c->bp+0xFFF4u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1309u;break; /* les di, ptr [bp - 0xc] */
        case 0x1309: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0110u))));c->ip=0x130Eu;break; /* mov al, byte ptr es:[di + 0x110] */
        case 0x130E: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)((uint8_t)c->ax));c->ip=0x1311u;break; /* mov byte ptr [bp - 2], al */
        case 0x1311: {uint16_t o=(uint16_t)(c->bp+0xFFF4u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1314u;break; /* les di, ptr [bp - 0xc] */
        case 0x1314: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x009Bu))));c->ip=0x1319u;break; /* mov al, byte ptr es:[di + 0x9b] */
        case 0x1319: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFDu),(uint8_t)((uint8_t)c->ax));c->ip=0x131Cu;break; /* mov byte ptr [bp - 3], al */
        case 0x131C: {uint16_t o=(uint16_t)(c->bp+0xFFF4u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x131Fu;break; /* les di, ptr [bp - 0xc] */
        case 0x131F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0096u))));c->ip=0x1324u;break; /* mov al, byte ptr es:[di + 0x96] */
        case 0x1324: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint8_t)((uint8_t)c->ax));c->ip=0x1327u;break; /* mov byte ptr [bp - 4], al */
        case 0x1327: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu)),0x3Cu,0u,8u,1u);c->ip=0x132Bu;break; /* cmp byte ptr [bp - 5], 0x3c */
        case 0x132B: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x133Au;}else c->ip=0x132Du;break; /* jbe 0x133a */
        case 0x132D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu))));c->ip=0x1330u;break; /* mov al, byte ptr [bp - 5] */
        case 0x1330: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1332u;break; /* xor ah, ah */
        case 0x1332: c->ax=(uint16_t)(arith(c,c->ax,0x003Cu,0u,16u,1u));c->ip=0x1335u;break; /* sub ax, 0x3c */
        case 0x1335: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint8_t)((uint8_t)c->ax));c->ip=0x1338u;break; /* mov byte ptr [bp - 5], al */
        case 0x1338: c->ip=0x133Eu;break; /* jmp 0x133e */
        case 0x133A: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint8_t)(0x00u));c->ip=0x133Eu;break; /* mov byte ptr [bp - 5], 0 */
        case 0x133E: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0x27u,0u,8u,1u);c->ip=0x1342u;break; /* cmp byte ptr [bp - 2], 0x27 */
        case 0x1342: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x1351u;}else c->ip=0x1344u;break; /* jbe 0x1351 */
        case 0x1344: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x1347u;break; /* mov al, byte ptr [bp - 2] */
        case 0x1347: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1349u;break; /* xor ah, ah */
        case 0x1349: c->ax=(uint16_t)(arith(c,c->ax,0x0027u,0u,16u,1u));c->ip=0x134Cu;break; /* sub ax, 0x27 */
        case 0x134C: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)((uint8_t)c->ax));c->ip=0x134Fu;break; /* mov byte ptr [bp - 2], al */
        case 0x134F: c->ip=0x1355u;break; /* jmp 0x1355 */
        case 0x1351: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint8_t)(0x00u));c->ip=0x1355u;break; /* mov byte ptr [bp - 2], 0 */
        case 0x1355: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFDu))));c->ip=0x1358u;break; /* mov al, byte ptr [bp - 3] */
        case 0x1358: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x135Au;break; /* xor ah, ah */
        case 0x135A: c->cx=(uint16_t)((c->cx&0xFF00u)|(uint8_t)(0x03u));c->ip=0x135Cu;break; /* mov cl, 3 */
        case 0x135C: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)((uint8_t)c->cx),16u,0u));c->ip=0x135Eu;break; /* shl ax, cl */
        case 0x135E: c->bx=(uint16_t)(c->ax);c->ip=0x1360u;break; /* mov bx, ax */
        case 0x1360: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFEu))));c->ip=0x1363u;break; /* mov al, byte ptr [bp - 2] */
        case 0x1363: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1365u;break; /* xor ah, ah */
        case 0x1365: c->si=(uint16_t)(c->ax);c->ip=0x1367u;break; /* mov si, ax */
        case 0x1367: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1369u;break; /* shl ax, 1 */
        case 0x1369: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x136Bu;break; /* shl ax, 1 */
        case 0x136B: c->ax=(uint16_t)(arith(c,c->ax,c->si,0u,16u,0u));c->ip=0x136Du;break; /* add ax, si */
        case 0x136D: c->cx=(uint16_t)(c->ax);c->ip=0x136Fu;break; /* mov cx, ax */
        case 0x136F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu))));c->ip=0x1372u;break; /* mov al, byte ptr [bp - 5] */
        case 0x1372: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1374u;break; /* xor ah, ah */
        case 0x1374: c->si=(uint16_t)(c->ax);c->ip=0x1376u;break; /* mov si, ax */
        case 0x1376: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1378u;break; /* shl ax, 1 */
        case 0x1378: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x137Au;break; /* shl ax, 1 */
        case 0x137A: c->ax=(uint16_t)(arith(c,c->ax,c->si,0u,16u,0u));c->ip=0x137Cu;break; /* add ax, si */
        case 0x137C: c->dx=(uint16_t)(c->ax);c->ip=0x137Eu;break; /* mov dx, ax */
        case 0x137E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFFu))));c->ip=0x1381u;break; /* mov al, byte ptr [bp - 1] */
        case 0x1381: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1383u;break; /* xor ah, ah */
        case 0x1383: c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));c->ip=0x1385u;break; /* add ax, dx */
        case 0x1385: c->ax=(uint16_t)(arith(c,c->ax,c->cx,0u,16u,0u));c->ip=0x1387u;break; /* add ax, cx */
        case 0x1387: c->ax=(uint16_t)(arith(c,c->ax,c->bx,0u,16u,0u));c->ip=0x1389u;break; /* add ax, bx */
        case 0x1389: c->dx=(uint16_t)(c->ax);c->ip=0x138Bu;break; /* mov dx, ax */
        case 0x138B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFCu))));c->ip=0x138Eu;break; /* mov al, byte ptr [bp - 4] */
        case 0x138E: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1390u;break; /* xor ah, ah */
        case 0x1390: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1392u;break; /* shl ax, 1 */
        case 0x1392: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x1394u;break; /* shl ax, 1 */
        case 0x1394: c->ax=(uint16_t)(arith(c,c->ax,c->dx,0u,16u,0u));c->ip=0x1396u;break; /* add ax, dx */
        case 0x1396: c->dx=(c->ax&0x8000u)?0xFFFFu:0u;c->ip=0x1397u;break; /* cdq  */
        case 0x1397: c->cx=(uint16_t)(0x000Au);c->ip=0x139Au;break; /* mov cx, 0xa */
        case 0x139A: if(div16(c,c->cx)){c->ip=0x139Au;return STATUS(DIVIDE);}c->ip=0x139Cu;break; /* div cx */
        case 0x139C: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFAu),(uint8_t)(arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFFAu)),(uint8_t)c->ax,0u,8u,0u)));c->ip=0x139Fu;break; /* add byte ptr [bp - 6], al */
        case 0x139F: {uint16_t o=(uint16_t)(c->bp+0xFFF4u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x13A2u;break; /* les di, ptr [bp - 0xc] */
        case 0x13A2: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0104u)));c->ip=0x13A7u;break; /* mov ax, word ptr es:[di + 0x104] */
        case 0x13A7: c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0106u)));c->ip=0x13ACu;break; /* mov dx, word ptr es:[di + 0x106] */
        case 0x13AC: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF4u),(uint16_t)(c->ax));c->ip=0x13AFu;break; /* mov word ptr [bp - 0xc], ax */
        case 0x13AF: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(c->dx));c->ip=0x13B2u;break; /* mov word ptr [bp - 0xa], dx */
        case 0x13B2: if(loops==max_loopbacks){c->ip=0x13B2u;dg->d->site_cs=0u;dg->d->site=0u;return STATUS(LIMIT);}++loops;c->ip=0x12E5u;break; /* jmp 0x12e5 */
        case 0x13B5: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7086u))));c->ip=0x13B8u;break; /* mov al, byte ptr [0x7086] */
        case 0x13B8: push(b,c,c->ax);c->ip=0x13B9u;break; /* push ax */
        case 0x13B9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7046u))));c->ip=0x13BCu;break; /* mov al, byte ptr [0x7046] */
        case 0x13BC: push(b,c,c->ax);c->ip=0x13BDu;break; /* push ax */
        case 0x13BD: push(b,c,c->cs);push(b,c,0x13C2u);c->cs=rd16(b,c->cs,0x13C0u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x13C2u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x13C2: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x13C5u;break; /* mov word ptr [bp - 8], ax */
        case 0x13C5: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x13C8u;break; /* push word ptr [bp - 8] */
        case 0x13C8: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFAu))));c->ip=0x13CBu;break; /* mov al, byte ptr [bp - 6] */
        case 0x13CB: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x13CDu;break; /* xor ah, ah */
        case 0x13CD: push(b,c,c->ax);c->ip=0x13CEu;break; /* push ax */
        case 0x13CE: push(b,c,c->cs);push(b,c,0x13D3u);c->cs=rd16(b,c->cs,0x13D1u);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x13D3u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x13D3: c->sp=(uint16_t)(c->bp);c->ip=0x13D5u;break; /* mov sp, bp */
        case 0x13D5: c->bp=(uint16_t)(pop(b,c));c->ip=0x13D6u;break; /* pop bp */
        case 0x13D6: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
