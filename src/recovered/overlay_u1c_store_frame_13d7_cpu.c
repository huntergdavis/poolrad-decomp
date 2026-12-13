/* Generated U1C [13D7,1435), one case per instruction. See docs/re/OVL_001C_13D7_CPU.md. */
#include "poolrad/recovered/overlay_u1c_store_frame_13d7_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_13D7_##s
typedef pr_u1c_13d7_status pr_status_t;
typedef pr_u1c_13d7_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_13d7_env *env;
    pr_u1c_13d7_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu), "CPU14 layout");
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
/* The loaded overlay stub at CS:IP must be EA <entry> <segment>; follow it (the far JMP pushes nothing). */
static int stub(const uint8_t *b, pr_cpu_t *c, uint16_t entry)
{
    uint16_t s = c->cs, at = c->ip;
    if (!plain_segment(s) || rd8(b, s, at) != 0xEAu || rd16(b, s, (uint16_t)(at + 1u)) != entry) return 0;
    c->cs = rd16(b, s, (uint16_t)(at + 3u)); c->ip = entry; return 1;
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

pr_u1c_13d7_status pr_u1c_store_frame_13d7_cpu(uint8_t *b, size_t ram_size, pr_u1c_13d7_cpu *c,
                                             const pr_u1c_13d7_env *env, pr_u1c_13d7_diagnostic *d)
{
    pr_u1c_13d7_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    /* No backward jump in this body: no loop budget. */
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x13D7u ||
        c->sp < PR_U1C_13D7_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x13D7: push(b,c,c->bp);c->ip=0x13D8u;break; /* push bp */
        case 0x13D8: c->bp=(uint16_t)(c->sp);c->ip=0x13DAu;break; /* mov bp, sp */
        case 0x13DA: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x13DDu;break; /* mov di, word ptr [bp + 6] */
        case 0x13DD: push(b,c,rd16(b,c->ss,(uint16_t)(c->di+0xFFEDu)));c->ip=0x13E1u;break; /* push word ptr ss:[di - 0x13] */
        case 0x13E1: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x13E4u;break; /* mov di, word ptr [bp + 6] */
        case 0x13E4: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->di+0xFFEFu))));c->ip=0x13E8u;break; /* mov al, byte ptr ss:[di - 0x11] */
        case 0x13E8: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x13EAu;break; /* xor ah, ah */
        case 0x13EA: push(b,c,c->ax);c->ip=0x13EBu;break; /* push ax */
        case 0x13EB: push(b,c,c->cs);push(b,c,0x13F0u);c->cs=rd16(b,c->cs,0x13EEu);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x13F0u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x13F0: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x13F3u;break; /* mov di, word ptr [bp + 6] */
        case 0x13F3: push(b,c,rd16(b,c->ss,(uint16_t)(c->di+0xFFEBu)));c->ip=0x13F7u;break; /* push word ptr ss:[di - 0x15] */
        case 0x13F7: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x13FAu;break; /* mov di, word ptr [bp + 6] */
        case 0x13FA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->di+0xFFF0u))));c->ip=0x13FEu;break; /* mov al, byte ptr ss:[di - 0x10] */
        case 0x13FE: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1400u;break; /* xor ah, ah */
        case 0x1400: push(b,c,c->ax);c->ip=0x1401u;break; /* push ax */
        case 0x1401: push(b,c,c->cs);push(b,c,0x1406u);c->cs=rd16(b,c->cs,0x1404u);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1406u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x1406: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x1409u;break; /* mov di, word ptr [bp + 6] */
        case 0x1409: push(b,c,rd16(b,c->ss,(uint16_t)(c->di+0xFFE9u)));c->ip=0x140Du;break; /* push word ptr ss:[di - 0x17] */
        case 0x140D: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x1410u;break; /* mov di, word ptr [bp + 6] */
        case 0x1410: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->di+0xFFF1u))));c->ip=0x1414u;break; /* mov al, byte ptr ss:[di - 0xf] */
        case 0x1414: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1416u;break; /* xor ah, ah */
        case 0x1416: push(b,c,c->ax);c->ip=0x1417u;break; /* push ax */
        case 0x1417: push(b,c,c->cs);push(b,c,0x141Cu);c->cs=rd16(b,c->cs,0x141Au);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x141Cu)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x141C: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x141Fu;break; /* mov di, word ptr [bp + 6] */
        case 0x141F: push(b,c,rd16(b,c->ss,(uint16_t)(c->di+0xFFE7u)));c->ip=0x1423u;break; /* push word ptr ss:[di - 0x19] */
        case 0x1423: c->di=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0006u)));c->ip=0x1426u;break; /* mov di, word ptr [bp + 6] */
        case 0x1426: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->di+0xFFF6u))));c->ip=0x142Au;break; /* mov al, byte ptr ss:[di - 0xa] */
        case 0x142A: c->ax=(uint16_t)((c->ax&0x80u)?(c->ax|0xFF00u):(c->ax&0x00FFu));c->ip=0x142Bu;break; /* cwde  */
        case 0x142B: push(b,c,c->ax);c->ip=0x142Cu;break; /* push ax */
        case 0x142C: push(b,c,c->cs);push(b,c,0x1431u);c->cs=rd16(b,c->cs,0x142Fu);c->ip=0x0052u;{int s=call_store_0c77(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1431u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x52 */
        case 0x1431: c->bp=(uint16_t)(pop(b,c));c->ip=0x1432u;break; /* pop bp */
        case 0x1432: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+2u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf 2 */
        default: return STATUS(TRANSFER);
        }
    }
}
