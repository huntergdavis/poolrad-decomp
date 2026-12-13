/* Generated U1C [1435,1629), one case per instruction. See docs/re/OVL_001C_1435_CPU.md. */
#include "poolrad/recovered/overlay_u1c_party_stats_1435_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U1C_1435_##s
typedef pr_u1c_1435_status pr_status_t;
typedef pr_u1c_1435_cpu pr_cpu_t;
typedef struct {
    const pr_u1c_1435_env *env;
    pr_u1c_1435_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_u25_0000_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_u25_slot_value_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_res_2199_cpu), "CPU14 layout");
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

/* RES_00BA:2199 (sidecar lookup) is a direct far call into the loaded resident segment. Its loop budget is the
 * store environment's max_loopbacks (LIMIT -> CALLEE). */
static int call_sidecar_2199(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_res_2199_cpu in; int s; enter(b, c, r);
    memcpy(&in, c, sizeof in);
    s = (int)pr_res_00ba_2199_cpu(b, RAM_SIZE, &in, (unsigned)r->env->store.max_loopbacks);
    memcpy(c, &in, sizeof in);
    return s != PR_RES_2199_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
/* The nested 13D7 (PUSH BP / PUSH CS already executed, return IP pushed) is the composed generated entry. Its four
 * 0C77 calls count as this body's calls; a stop inside it reports its stopping site and status. */
static int call_frame_13d7(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u1c_13d7_env env; pr_u1c_13d7_diagnostic d; int s;
    env.system_cs = r->env->system_cs; env.max_operands = r->env->max_operands;
    env.max_string_iterations = r->env->max_string_iterations; env.store = r->env->store;
    s = (int)pr_u1c_store_frame_13d7_cpu(b, RAM_SIZE, c, &env, &d);
    r->d->calls += d.calls; r->d->store = d.store;
    if (s == PR_U1C_13D7_OK) return 0;
    r->d->site_cs = d.site_cs; r->d->site = d.site; r->d->status = d.status;
    if (s == PR_U1C_13D7_TRANSFER) return STATUS(TRANSFER);
    if (s == PR_U1C_13D7_EXIT) return STATUS(EXIT);
    if (s == PR_U1C_13D7_RUNERROR) return STATUS(RUNERROR);
    return STATUS(CALLEE);
}

pr_u1c_1435_status pr_u1c_party_stats_1435_cpu(uint8_t *b, size_t ram_size, pr_u1c_1435_cpu *c,
                                             const pr_u1c_1435_env *env, pr_u1c_1435_diagnostic *d)
{
    pr_u1c_1435_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    size_t loops = 0, max_loopbacks;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x1435u ||
        c->sp < PR_U1C_1435_SP_MIN || c->sp > 0xFFFCu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1;
    caller = c->cs;
    max_loopbacks = env->store.max_loopbacks;
    for (;;) {
        switch (c->ip) {
        case 0x1435: push(b,c,c->bp);c->ip=0x1436u;break; /* push bp */
        case 0x1436: c->bp=(uint16_t)(c->sp);c->ip=0x1438u;break; /* mov bp, sp */
        case 0x1438: c->sp=(uint16_t)(arith(c,c->sp,0x001Au,0u,16u,1u));c->ip=0x143Bu;break; /* sub sp, 0x1a */
        case 0x143B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x06u));c->ip=0x143Du;break; /* mov al, 6 */
        case 0x143D: push(b,c,c->ax);c->ip=0x143Eu;break; /* push ax */
        case 0x143E: push(b,c,c->cs);push(b,c,0x1443u);c->cs=rd16(b,c->cs,0x1441u);c->ip=0x002Au;{int s=call_loader_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1443u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x2a */
        case 0x1443: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D96u)));c->ip=0x1446u;break; /* mov ax, word ptr [0x5d96] */
        case 0x1446: c->dx=(uint16_t)(rd16(b,c->ds,(uint16_t)(0x5D98u)));c->ip=0x144Au;break; /* mov dx, word ptr [0x5d98] */
        case 0x144A: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint16_t)(c->ax));c->ip=0x144Du;break; /* mov word ptr [bp - 9], ax */
        case 0x144D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint16_t)(c->dx));c->ip=0x1450u;break; /* mov word ptr [bp - 7], dx */
        case 0x1450: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint8_t)(0x00u));c->ip=0x1454u;break; /* mov byte ptr [bp - 0xa], 0 */
        case 0x1454: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x7006u)),0x01u,0u,8u,1u);c->ip=0x1459u;break; /* cmp byte ptr [0x7006], 1 */
        case 0x1459: if(!(c->flags&0x40u)){c->ip=0x146Du;}else c->ip=0x145Bu;break; /* jne 0x146d */
        case 0x145B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7086u))));c->ip=0x145Eu;break; /* mov al, byte ptr [0x7086] */
        case 0x145E: push(b,c,c->ax);c->ip=0x145Fu;break; /* push ax */
        case 0x145F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7046u))));c->ip=0x1462u;break; /* mov al, byte ptr [0x7046] */
        case 0x1462: push(b,c,c->ax);c->ip=0x1463u;break; /* push ax */
        case 0x1463: push(b,c,c->cs);push(b,c,0x1468u);c->cs=rd16(b,c->cs,0x1466u);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1468u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x1468: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x146Bu;break; /* mov word ptr [bp - 2], ax */
        case 0x146B: c->ip=0x1478u;break; /* jmp 0x1478 */
        case 0x146D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x146Fu;break; /* mov al, 1 */
        case 0x146F: push(b,c,c->ax);c->ip=0x1470u;break; /* push ax */
        case 0x1470: push(b,c,c->cs);push(b,c,0x1475u);c->cs=rd16(b,c->cs,0x1473u);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1475u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x1475: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x1478u;break; /* mov word ptr [bp - 2], ax */
        case 0x1478: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x02u));c->ip=0x147Au;break; /* mov al, 2 */
        case 0x147A: push(b,c,c->ax);c->ip=0x147Bu;break; /* push ax */
        case 0x147B: push(b,c,c->cs);push(b,c,0x1480u);c->cs=rd16(b,c->cs,0x147Eu);c->ip=0x0025u;{int s=call_slot_0136(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1480u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x25 */
        case 0x1480: wr8(b,c->ss,(uint16_t)(c->bp+0xFFFBu),(uint8_t)((uint8_t)c->ax));c->ip=0x1483u;break; /* mov byte ptr [bp - 5], al */
        case 0x1483: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7088u))));c->ip=0x1486u;break; /* mov al, byte ptr [0x7088] */
        case 0x1486: push(b,c,c->ax);c->ip=0x1487u;break; /* push ax */
        case 0x1487: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7048u))));c->ip=0x148Au;break; /* mov al, byte ptr [0x7048] */
        case 0x148A: push(b,c,c->ax);c->ip=0x148Bu;break; /* push ax */
        case 0x148B: push(b,c,c->cs);push(b,c,0x1490u);c->cs=rd16(b,c->cs,0x148Eu);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1490u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x1490: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEDu),(uint16_t)(c->ax));c->ip=0x1493u;break; /* mov word ptr [bp - 0x13], ax */
        case 0x1493: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7089u))));c->ip=0x1496u;break; /* mov al, byte ptr [0x7089] */
        case 0x1496: push(b,c,c->ax);c->ip=0x1497u;break; /* push ax */
        case 0x1497: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x7049u))));c->ip=0x149Au;break; /* mov al, byte ptr [0x7049] */
        case 0x149A: push(b,c,c->ax);c->ip=0x149Bu;break; /* push ax */
        case 0x149B: push(b,c,c->cs);push(b,c,0x14A0u);c->cs=rd16(b,c->cs,0x149Eu);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x14A0u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x14A0: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEBu),(uint16_t)(c->ax));c->ip=0x14A3u;break; /* mov word ptr [bp - 0x15], ax */
        case 0x14A3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x708Au))));c->ip=0x14A6u;break; /* mov al, byte ptr [0x708a] */
        case 0x14A6: push(b,c,c->ax);c->ip=0x14A7u;break; /* push ax */
        case 0x14A7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x704Au))));c->ip=0x14AAu;break; /* mov al, byte ptr [0x704a] */
        case 0x14AA: push(b,c,c->ax);c->ip=0x14ABu;break; /* push ax */
        case 0x14AB: push(b,c,c->cs);push(b,c,0x14B0u);c->cs=rd16(b,c->cs,0x14AEu);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x14B0u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x14B0: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE9u),(uint16_t)(c->ax));c->ip=0x14B3u;break; /* mov word ptr [bp - 0x17], ax */
        case 0x14B3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x708Bu))));c->ip=0x14B6u;break; /* mov al, byte ptr [0x708b] */
        case 0x14B6: push(b,c,c->ax);c->ip=0x14B7u;break; /* push ax */
        case 0x14B7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x704Bu))));c->ip=0x14BAu;break; /* mov al, byte ptr [0x704b] */
        case 0x14BA: push(b,c,c->ax);c->ip=0x14BBu;break; /* push ax */
        case 0x14BB: push(b,c,c->cs);push(b,c,0x14C0u);c->cs=rd16(b,c->cs,0x14BEu);c->ip=0x004Du;{int s=call_word_06af(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x14C0u)return STATUS(TRANSFER);break; /* lcall 0x2b, 0x4d */
        case 0x14C0: wr16(b,c->ss,(uint16_t)(c->bp+0xFFE7u),(uint16_t)(c->ax));c->ip=0x14C3u;break; /* mov word ptr [bp - 0x19], ax */
        case 0x14C3: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x14C5u;break; /* xor ax, ax */
        case 0x14C5: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x14C8u;break; /* mov word ptr [bp - 4], ax */
        case 0x14C8: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint8_t)(0x00u));c->ip=0x14CCu;break; /* mov byte ptr [bp - 0x1a], 0 */
        case 0x14CC: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEFu),(uint8_t)(0xFFu));c->ip=0x14D0u;break; /* mov byte ptr [bp - 0x11], 0xff */
        case 0x14D0: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint8_t)(0x00u));c->ip=0x14D4u;break; /* mov byte ptr [bp - 0x10], 0 */
        case 0x14D4: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x14D7u;break; /* mov ax, word ptr [bp - 2] */
        case 0x14D7: (void)arith(c,c->ax,0x0000u,0u,16u,1u);c->ip=0x14DAu;break; /* cmp ax, 0 */
        case 0x14DA: if(!(c->flags&0x40u)){c->ip=0x1538u;}else c->ip=0x14DCu;break; /* jne 0x1538 */
        case 0x14DC: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF7u)));c->ip=0x14DFu;break; /* mov ax, word ptr [bp - 9] */
        case 0x14DF: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0xFFF9u))),16u));c->ip=0x14E2u;break; /* or ax, word ptr [bp - 7] */
        case 0x14E2: if((c->flags&0x40u)){c->ip=0x1516u;}else c->ip=0x14E4u;break; /* je 0x1516 */
        case 0x14E4: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF6u)),0x00u,0u,8u,1u);c->ip=0x14E8u;break; /* cmp byte ptr [bp - 0xa], 0 */
        case 0x14E8: if(!(c->flags&0x40u)){c->ip=0x1516u;}else c->ip=0x14EAu;break; /* jne 0x1516 */
        case 0x14EA: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF9u)));c->ip=0x14EDu;break; /* push word ptr [bp - 7] */
        case 0x14ED: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF7u)));c->ip=0x14F0u;break; /* push word ptr [bp - 9] */
        case 0x14F0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFFBu))));c->ip=0x14F3u;break; /* mov al, byte ptr [bp - 5] */
        case 0x14F3: push(b,c,c->ax);c->ip=0x14F4u;break; /* push ax */
        case 0x14F4: c->di=(uint16_t)(c->bp+0xFFF2u);c->ip=0x14F7u;break; /* lea di, [bp - 0xe] */
        case 0x14F7: push(b,c,c->ss);c->ip=0x14F8u;break; /* push ss */
        case 0x14F8: push(b,c,c->di);c->ip=0x14F9u;break; /* push di */
        case 0x14F9: push(b,c,c->cs);push(b,c,0x14FEu);c->cs=rd16(b,c->cs,0x14FCu);c->ip=0x2199u;{int s=call_sidecar_2199(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x14FEu)return STATUS(TRANSFER);break; /* lcall 0xba, 0x2199 */
        case 0x14FE: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint8_t)((uint8_t)c->ax));c->ip=0x1501u;break; /* mov byte ptr [bp - 0xa], al */
        case 0x1501: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1504u;break; /* les di, ptr [bp - 9] */
        case 0x1504: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0104u)));c->ip=0x1509u;break; /* mov ax, word ptr es:[di + 0x104] */
        case 0x1509: c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0106u)));c->ip=0x150Eu;break; /* mov dx, word ptr es:[di + 0x106] */
        case 0x150E: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint16_t)(c->ax));c->ip=0x1511u;break; /* mov word ptr [bp - 9], ax */
        case 0x1511: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint16_t)(c->dx));c->ip=0x1514u;break; /* mov word ptr [bp - 7], dx */
        case 0x1514: if(loops==max_loopbacks){c->ip=0x1514u;dg->d->site_cs=0u;dg->d->site=0u;return STATUS(LIMIT);}++loops;c->ip=0x14DCu;break; /* jmp 0x14dc */
        case 0x1516: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint8_t)(0x01u));c->ip=0x151Au;break; /* mov byte ptr [bp - 0x1a], 1 */
        case 0x151A: c->ip=0x151Fu;break; /* jmp 0x151f */
        case 0x151C: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE6u)),8u,0u)));c->ip=0x151Fu;break; /* inc byte ptr [bp - 0x1a] */
        case 0x151F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE6u))));c->ip=0x1522u;break; /* mov al, byte ptr [bp - 0x1a] */
        case 0x1522: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1524u;break; /* xor ah, ah */
        case 0x1524: c->di=(uint16_t)(c->ax);c->ip=0x1526u;break; /* mov di, ax */
        case 0x1526: wr8(b,c->ss,(uint16_t)(c->bp+c->di+0xFFEEu),(uint8_t)(0x00u));c->ip=0x152Au;break; /* mov byte ptr [bp + di - 0x12], 0 */
        case 0x152A: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE6u)),0x03u,0u,8u,1u);c->ip=0x152Eu;break; /* cmp byte ptr [bp - 0x1a], 3 */
        case 0x152E: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x152Eu;dg->d->site_cs=0u;dg->d->site=0u;return STATUS(LIMIT);}++loops;c->ip=0x151Cu;}else c->ip=0x1530u;break; /* jne 0x151c */
        case 0x1530: push(b,c,c->bp);c->ip=0x1531u;break; /* push bp */
        case 0x1531: push(b,c,c->cs);c->ip=0x1532u;break; /* push cs */
        case 0x1532: push(b,c,0x1535u);c->ip=0x13D7u;{int s=call_frame_13d7(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1535u)return STATUS(TRANSFER);break; /* call 0x13d7 */
        case 0x1535: c->ip=0x1625u;break; /* jmp 0x1625 */
        case 0x1538: (void)arith(c,c->ax,0x6BA7u,0u,16u,1u);c->ip=0x153Bu;break; /* cmp ax, 0x6ba7 */
        case 0x153B: if(!(c->flags&0x40u)){c->ip=0x15ADu;}else c->ip=0x153Du;break; /* jne 0x15ad */
        case 0x153D: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF7u)));c->ip=0x1540u;break; /* mov ax, word ptr [bp - 9] */
        case 0x1540: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0xFFF9u))),16u));c->ip=0x1543u;break; /* or ax, word ptr [bp - 7] */
        case 0x1543: if((c->flags&0x40u)){c->ip=0x1595u;}else c->ip=0x1545u;break; /* je 0x1595 */
        case 0x1545: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE6u)),8u,0u)));c->ip=0x1548u;break; /* inc byte ptr [bp - 0x1a] */
        case 0x1548: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x154Bu;break; /* les di, ptr [bp - 9] */
        case 0x154B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0079u))));c->ip=0x154Fu;break; /* mov al, byte ptr es:[di + 0x79] */
        case 0x154F: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu)),0u,8u,1u);c->ip=0x1552u;break; /* cmp al, byte ptr [bp - 0x11] */
        case 0x1552: if(!(c->flags&1u)){c->ip=0x155Eu;}else c->ip=0x1554u;break; /* jae 0x155e */
        case 0x1554: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1557u;break; /* les di, ptr [bp - 9] */
        case 0x1557: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0079u))));c->ip=0x155Bu;break; /* mov al, byte ptr es:[di + 0x79] */
        case 0x155B: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEFu),(uint8_t)((uint8_t)c->ax));c->ip=0x155Eu;break; /* mov byte ptr [bp - 0x11], al */
        case 0x155E: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1561u;break; /* les di, ptr [bp - 9] */
        case 0x1561: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0079u))));c->ip=0x1565u;break; /* mov al, byte ptr es:[di + 0x79] */
        case 0x1565: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),0u,8u,1u);c->ip=0x1568u;break; /* cmp al, byte ptr [bp - 0x10] */
        case 0x1568: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x1574u;}else c->ip=0x156Au;break; /* jbe 0x1574 */
        case 0x156A: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x156Du;break; /* les di, ptr [bp - 9] */
        case 0x156D: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0079u))));c->ip=0x1571u;break; /* mov al, byte ptr es:[di + 0x79] */
        case 0x1571: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint8_t)((uint8_t)c->ax));c->ip=0x1574u;break; /* mov byte ptr [bp - 0x10], al */
        case 0x1574: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1577u;break; /* les di, ptr [bp - 9] */
        case 0x1577: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x0079u))));c->ip=0x157Bu;break; /* mov al, byte ptr es:[di + 0x79] */
        case 0x157B: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x157Du;break; /* xor ah, ah */
        case 0x157D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x1580u;break; /* add word ptr [bp - 4], ax */
        case 0x1580: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x1583u;break; /* les di, ptr [bp - 9] */
        case 0x1583: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0104u)));c->ip=0x1588u;break; /* mov ax, word ptr es:[di + 0x104] */
        case 0x1588: c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0106u)));c->ip=0x158Du;break; /* mov dx, word ptr es:[di + 0x106] */
        case 0x158D: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint16_t)(c->ax));c->ip=0x1590u;break; /* mov word ptr [bp - 9], ax */
        case 0x1590: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint16_t)(c->dx));c->ip=0x1593u;break; /* mov word ptr [bp - 7], dx */
        case 0x1593: if(loops==max_loopbacks){c->ip=0x1593u;dg->d->site_cs=0u;dg->d->site=0u;return STATUS(LIMIT);}++loops;c->ip=0x153Du;break; /* jmp 0x153d */
        case 0x1595: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE6u))));c->ip=0x1598u;break; /* mov al, byte ptr [bp - 0x1a] */
        case 0x1598: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x159Au;break; /* xor ah, ah */
        case 0x159A: c->cx=(uint16_t)(c->ax);c->ip=0x159Cu;break; /* mov cx, ax */
        case 0x159C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x159Fu;break; /* mov ax, word ptr [bp - 4] */
        case 0x159F: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x15A1u;break; /* xor dx, dx */
        case 0x15A1: if(div16(c,c->cx)){c->ip=0x15A1u;return STATUS(DIVIDE);}c->ip=0x15A3u;break; /* div cx */
        case 0x15A3: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF1u),(uint8_t)((uint8_t)c->ax));c->ip=0x15A6u;break; /* mov byte ptr [bp - 0xf], al */
        case 0x15A6: push(b,c,c->bp);c->ip=0x15A7u;break; /* push bp */
        case 0x15A7: push(b,c,c->cs);c->ip=0x15A8u;break; /* push cs */
        case 0x15A8: push(b,c,0x15ABu);c->ip=0x13D7u;{int s=call_frame_13d7(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x15ABu)return STATUS(TRANSFER);break; /* call 0x13d7 */
        case 0x15AB: c->ip=0x1625u;break; /* jmp 0x1625 */
        case 0x15AD: (void)arith(c,c->ax,0x6C1Bu,0u,16u,1u);c->ip=0x15B0u;break; /* cmp ax, 0x6c1b */
        case 0x15B0: if(!(c->flags&0x40u)){c->ip=0x1625u;}else c->ip=0x15B2u;break; /* jne 0x1625 */
        case 0x15B2: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF7u)));c->ip=0x15B5u;break; /* mov ax, word ptr [bp - 9] */
        case 0x15B5: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ss,(uint16_t)(c->bp+0xFFF9u))),16u));c->ip=0x15B8u;break; /* or ax, word ptr [bp - 7] */
        case 0x15B8: if((c->flags&0x40u)){c->ip=0x160Fu;}else c->ip=0x15BAu;break; /* je 0x160f */
        case 0x15BA: wr8(b,c->ss,(uint16_t)(c->bp+0xFFE6u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFE6u)),8u,0u)));c->ip=0x15BDu;break; /* inc byte ptr [bp - 0x1a] */
        case 0x15BD: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x15C0u;break; /* les di, ptr [bp - 9] */
        case 0x15C0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x011Cu))));c->ip=0x15C5u;break; /* mov al, byte ptr es:[di + 0x11c] */
        case 0x15C5: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFEFu)),0u,8u,1u);c->ip=0x15C8u;break; /* cmp al, byte ptr [bp - 0x11] */
        case 0x15C8: if(!(c->flags&1u)){c->ip=0x15D5u;}else c->ip=0x15CAu;break; /* jae 0x15d5 */
        case 0x15CA: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x15CDu;break; /* les di, ptr [bp - 9] */
        case 0x15CD: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x011Cu))));c->ip=0x15D2u;break; /* mov al, byte ptr es:[di + 0x11c] */
        case 0x15D2: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEFu),(uint8_t)((uint8_t)c->ax));c->ip=0x15D5u;break; /* mov byte ptr [bp - 0x11], al */
        case 0x15D5: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x15D8u;break; /* les di, ptr [bp - 9] */
        case 0x15D8: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x011Cu))));c->ip=0x15DDu;break; /* mov al, byte ptr es:[di + 0x11c] */
        case 0x15DD: (void)arith(c,(uint8_t)c->ax,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),0u,8u,1u);c->ip=0x15E0u;break; /* cmp al, byte ptr [bp - 0x10] */
        case 0x15E0: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x15EDu;}else c->ip=0x15E2u;break; /* jbe 0x15ed */
        case 0x15E2: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x15E5u;break; /* les di, ptr [bp - 9] */
        case 0x15E5: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x011Cu))));c->ip=0x15EAu;break; /* mov al, byte ptr es:[di + 0x11c] */
        case 0x15EA: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint8_t)((uint8_t)c->ax));c->ip=0x15EDu;break; /* mov byte ptr [bp - 0x10], al */
        case 0x15ED: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x15F0u;break; /* les di, ptr [bp - 9] */
        case 0x15F0: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0x011Cu))));c->ip=0x15F5u;break; /* mov al, byte ptr es:[di + 0x11c] */
        case 0x15F5: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x15F7u;break; /* xor ah, ah */
        case 0x15F7: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)),c->ax,0u,16u,0u)));c->ip=0x15FAu;break; /* add word ptr [bp - 4], ax */
        case 0x15FA: {uint16_t o=(uint16_t)(c->bp+0xFFF7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x15FDu;break; /* les di, ptr [bp - 9] */
        case 0x15FD: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0104u)));c->ip=0x1602u;break; /* mov ax, word ptr es:[di + 0x104] */
        case 0x1602: c->dx=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di+0x0106u)));c->ip=0x1607u;break; /* mov dx, word ptr es:[di + 0x106] */
        case 0x1607: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF7u),(uint16_t)(c->ax));c->ip=0x160Au;break; /* mov word ptr [bp - 9], ax */
        case 0x160A: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF9u),(uint16_t)(c->dx));c->ip=0x160Du;break; /* mov word ptr [bp - 7], dx */
        case 0x160D: if(loops==max_loopbacks){c->ip=0x160Du;dg->d->site_cs=0u;dg->d->site=0u;return STATUS(LIMIT);}++loops;c->ip=0x15B2u;break; /* jmp 0x15b2 */
        case 0x160F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFE6u))));c->ip=0x1612u;break; /* mov al, byte ptr [bp - 0x1a] */
        case 0x1612: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1614u;break; /* xor ah, ah */
        case 0x1614: c->cx=(uint16_t)(c->ax);c->ip=0x1616u;break; /* mov cx, ax */
        case 0x1616: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x1619u;break; /* mov ax, word ptr [bp - 4] */
        case 0x1619: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x161Bu;break; /* xor dx, dx */
        case 0x161B: if(div16(c,c->cx)){c->ip=0x161Bu;return STATUS(DIVIDE);}c->ip=0x161Du;break; /* div cx */
        case 0x161D: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF1u),(uint8_t)((uint8_t)c->ax));c->ip=0x1620u;break; /* mov byte ptr [bp - 0xf], al */
        case 0x1620: push(b,c,c->bp);c->ip=0x1621u;break; /* push bp */
        case 0x1621: push(b,c,c->cs);c->ip=0x1622u;break; /* push cs */
        case 0x1622: push(b,c,0x1625u);c->ip=0x13D7u;{int s=call_frame_13d7(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1625u)return STATUS(TRANSFER);break; /* call 0x13d7 */
        case 0x1625: c->sp=(uint16_t)(c->bp);c->ip=0x1627u;break; /* mov sp, bp */
        case 0x1627: c->bp=(uint16_t)(pop(b,c));c->ip=0x1628u;break; /* pop bp */
        case 0x1628: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+0u);dg->d->site_cs=0u;dg->d->site=0u;return STATUS(OK);break; /* retf  */
        default: return STATUS(TRANSFER);
        }
    }
}
