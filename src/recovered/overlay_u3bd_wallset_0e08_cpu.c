/* GAME.OVR unit 3BDh +0E08 LoadWallSet, raw CPU (docs/re/OVL_03BD_0E08_CPU.md). Generated; one case per original
 * instruction; operands reread in source order. */
#include "poolrad/recovered/overlay_u3bd_wallset_0e08_cpu.h"
#include "poolrad/recovered/resident_0899_quit_0000_cpu.h"
#include "poolrad/recovered/system_freemem_0254_cpu.h"
#include "poolrad/recovered/system_runtime_leaves_cpu.h"
#include "poolrad/recovered/system_str_1366_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U3BD_0E08_##s
typedef pr_u3bd_0e08_status pr_status_t;
typedef pr_u3bd_0e08_cpu pr_cpu_t;
typedef struct {
    const pr_u40c_003b_env *env;
    pr_u3bd_0e08_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_system_leaf_cpu) && sizeof(pr_cpu_t) == sizeof(pr_r0464_video_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_system_text_cpu) && sizeof(pr_cpu_t) == sizeof(pr_r0899_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_r0802_0716c_cpu) && sizeof(pr_cpu_t) == sizeof(pr_system_freemem_cpu),
               "CPU14 layout");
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


/* DIV r/m16: DX:AX / src into AX (quotient) and DX (remainder); a zero divisor or a quotient above FFFFh is the #DE
 * fault, reported instead of delivered. Flags are architecturally undefined and kept (never observed here). */
static int div16(pr_cpu_t *c, uint16_t src)
{
    uint32_t n = ((uint32_t)c->dx << 16) | c->ax;
    if (src == 0u || n / src > 0xFFFFu) return 1;
    c->ax = (uint16_t)(n / src); c->dx = (uint16_t)(n % src); return 0;
}
/* Every shim is entered with the call frame pushed and CS:IP at the callee. A non-success status keeps the CPU as the
 * callee left it and records the continuation (the return address on the stack at entry). */
static void enter(const uint8_t *b, const pr_cpu_t *c, pr_run *r)
{
    r->d->site = rd16(b, c->ss, c->sp); r->d->site_cs = rd16(b, c->ss, (uint16_t)(c->sp + 2u)); r->d->calls += 1u;
}
static int stop(pr_run *r, int status, int result) { r->d->status = status; return result; }
#define LEAF(name, T, call)                                                                                  \
    static int name(uint8_t *b, pr_cpu_t *c, pr_run *r)                                                     \
    {                                                                                                        \
        T in; int s; enter(b, c, r); memcpy(&in, c, sizeof in); s = (int)(call); memcpy(c, &in, sizeof in);   \
        return s != 0 ? stop(r, s, STATUS(CALLEE)) : 0;                                                      \
    }
LEAF(call_set_in_0dc0, pr_system_leaf_cpu, pr_system_set_in_0dc0(b, RAM_SIZE, &in))
LEAF(call_str_1366, pr_system_leaf_cpu, pr_system_str_1366(b, RAM_SIZE, &in))
LEAF(call_strload_0b0b, pr_system_leaf_cpu, pr_system_strload_0b0b(b, RAM_SIZE, &in))
LEAF(call_strcat_0b98, pr_system_leaf_cpu, pr_system_strcat_0b98(b, RAM_SIZE, &in))
LEAF(call_move_1685, pr_system_leaf_cpu, pr_system_move_1685(b, RAM_SIZE, &in))
static int call_freemem_0254(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_system_freemem_cpu in; int s; enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_system_freemem_0254(b, RAM_SIZE, &in, r->env->heap_steps); memcpy(c, &in, sizeof in);
    if (s == PR_SYSTEM_FREEMEM_RETURNED) return 0;
    return stop(r, s, s == PR_SYSTEM_FREEMEM_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}
static int call_mode_00ff(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_r0464_video_cpu in; int s, intr = -1; enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_r0464_restore_mode_00ff_cpu(b, RAM_SIZE, &in, &r->env->video, &intr);
    memcpy(c, &in, sizeof in); r->d->service = intr;
    return s != PR_R0464_VIDEO_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_write_0919(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_system_text_cpu in; int s, svc = -1; enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_system_write_str_0919(b, RAM_SIZE, &in, &r->env->text, &svc);
    memcpy(c, &in, sizeof in); r->d->service = svc;
    return s != PR_SYSTEM_TEXT_RETURNED ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_writeln_084a(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_system_text_cpu in; int s, svc = -1; enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_system_writeln_084a(b, RAM_SIZE, &in, &r->env->text, &svc);
    memcpy(c, &in, sizeof in); r->d->service = svc;
    return s != PR_SYSTEM_TEXT_RETURNED ? stop(r, s, STATUS(CALLEE)) : 0;
}
static int call_readkey_0059(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_r0899_cpu in; int s; enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_r0899_readkey_0059_cpu(b, RAM_SIZE, &in, &r->env->key, &r->d->key); memcpy(c, &in, sizeof in);
    if (s == PR_R0899_KEY_RETURN) return 0;
    return stop(r, s, s == PR_R0899_KEY_EXIT || s == PR_R0899_KEY_BREAK ? STATUS(EXIT) : STATUS(CALLEE));
}
/* QUIT reaches Halt and never returns: the only success is EXIT, which is never a return of this body. */
static int call_quit_0000(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_r0899_cpu in; int s; enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_r0899_quit_0000_cpu(b, RAM_SIZE, &in, &r->env->key.quit, &r->d->quit); memcpy(c, &in, sizeof in);
    return stop(r, s, s == PR_R0899_QUIT_EXIT ? STATUS(EXIT) : STATUS(CALLEE));
}
static int call_load_0716(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_r0802_0716c_cpu in; int s; enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_r0802_0716_composed(b, RAM_SIZE, &in, &r->env->load, &r->d->load); memcpy(c, &in, sizeof in);
    if (s == PR_R0802_0716C_RETURNED) return 0;
    return stop(r, s, s == PR_R0802_0716C_EXIT || s == PR_R0802_0716C_BREAK ? STATUS(EXIT) :
                      s == PR_R0802_0716C_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}
/* The credited 2595 checks that its three FreeMem bindings target one SYSTEM segment; pass the live one. */

/* U40C:003B through the loaded overlay stub: the 0428:0025 stub must be EA 3B 00 seg (far JMP); the JMP pushes nothing,
 * so 003B's RETF 4 returns straight to this body's continuation. */
static int call_symbols_003b(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_u40c_003b_cpu in; int s; uint16_t stub = c->cs;
    enter(b, c, r);
    if (rd8(b, stub, 0x0025u) != 0xEAu || rd16(b, stub, 0x0026u) != 0x003Bu) return stop(r, -1, STATUS(CALLEE));
    c->cs = rd16(b, stub, 0x0028u); c->ip = 0x003Bu;
    memcpy(&in, c, sizeof in);
    s = (int)pr_u40c_symbols_003b_cpu(b, RAM_SIZE, &in, r->env, &r->d->symbols);
    memcpy(c, &in, sizeof in);
    if (s == PR_U40C_003B_OK) return 0;
    return stop(r, s, s == PR_U40C_003B_EXIT ? STATUS(EXIT) : s == PR_U40C_003B_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}

static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

pr_u3bd_0e08_status pr_u3bd_wallset_0e08_cpu(uint8_t *b, size_t ram_size, pr_u3bd_0e08_cpu *c,
                                             const pr_u3bd_0e08_env *env, pr_u3bd_0e08_diagnostic *d)
{
    pr_u3bd_0e08_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    size_t loops = 0u, max_loopbacks;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0E08u ||
        c->sp < PR_U3BD_0E08_SP_MIN || c->sp > 0xFFF8u ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = &env->common; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1; run.d->service = -1;
    max_loopbacks = env->max_loopbacks;
    caller = c->cs;
    for (;;) {
        run.d->loopbacks = loops;
        switch (c->ip) {
        case 0x0E08: push(b,c,c->bp);c->ip=0x0E09u;break; /* push bp */
        case 0x0E09: c->bp=(uint16_t)(c->sp);c->ip=0x0E0Bu;break; /* mov bp, sp */
        case 0x0E0B: c->sp=(uint16_t)(arith(c,c->sp,0x0118u,0u,16u,1u));c->ip=0x0E0Fu;break; /* sub sp, 0x118 */
        case 0x0E0F: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x01u,0u,8u,1u);c->ip=0x0E13u;break; /* cmp byte ptr [bp + 6], 1 */
        case 0x0E13: if((c->flags&1u)){c->ip=0x0E1Bu;}else c->ip=0x0E15u;break; /* jb 0xe1b */
        case 0x0E15: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0x0006u)),0x03u,0u,8u,1u);c->ip=0x0E19u;break; /* cmp byte ptr [bp + 6], 3 */
        case 0x0E19: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0E1Eu;}else c->ip=0x0E1Bu;break; /* jbe 0xe1e */
        case 0x0E1B: c->ip=0x1097u;break; /* jmp 0x1097 */
        case 0x0E1E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x5376u))));c->ip=0x0E21u;break; /* mov al, byte ptr [0x5376] */
        case 0x0E21: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0E23u;break; /* xor ah, ah */
        case 0x0E23: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0E25u;break; /* xor dx, dx */
        case 0x0E25: push(b,c,c->dx);c->ip=0x0E26u;break; /* push dx */
        case 0x0E26: push(b,c,c->ax);c->ip=0x0E27u;break; /* push ax */
        case 0x0E27: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0E29u;break; /* xor ax, ax */
        case 0x0E29: push(b,c,c->ax);c->ip=0x0E2Au;break; /* push ax */
        case 0x0E2A: c->di=(uint16_t)(c->bp+0xFFEEu);c->ip=0x0E2Du;break; /* lea di, [bp - 0x12] */
        case 0x0E2D: push(b,c,c->ss);c->ip=0x0E2Eu;break; /* push ss */
        case 0x0E2E: push(b,c,c->di);c->ip=0x0E2Fu;break; /* push di */
        case 0x0E2F: c->ax=(uint16_t)(0x0001u);c->ip=0x0E32u;break; /* mov ax, 1 */
        case 0x0E32: push(b,c,c->ax);c->ip=0x0E33u;break; /* push ax */
        case 0x0E33: push(b,c,c->cs);push(b,c,0x0E38u);c->cs=rd16(b,c->cs,0x0E36u);c->ip=0x1366u;{int s=call_str_1366(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E38u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1366 */
        case 0x0E38: c->di=(uint16_t)(c->bp+0xFEEDu);c->ip=0x0E3Cu;break; /* lea di, [bp - 0x113] */
        case 0x0E3C: push(b,c,c->ss);c->ip=0x0E3Du;break; /* push ss */
        case 0x0E3D: push(b,c,c->di);c->ip=0x0E3Eu;break; /* push di */
        case 0x0E3E: c->di=(uint16_t)(0x0DB4u);c->ip=0x0E41u;break; /* mov di, 0xdb4 */
        case 0x0E41: push(b,c,c->cs);c->ip=0x0E42u;break; /* push cs */
        case 0x0E42: push(b,c,c->di);c->ip=0x0E43u;break; /* push di */
        case 0x0E43: push(b,c,c->cs);push(b,c,0x0E48u);c->cs=rd16(b,c->cs,0x0E46u);c->ip=0x0B0Bu;{int s=call_strload_0b0b(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E48u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb0b */
        case 0x0E48: c->di=(uint16_t)(c->bp+0xFFEEu);c->ip=0x0E4Bu;break; /* lea di, [bp - 0x12] */
        case 0x0E4B: push(b,c,c->ss);c->ip=0x0E4Cu;break; /* push ss */
        case 0x0E4C: push(b,c,c->di);c->ip=0x0E4Du;break; /* push di */
        case 0x0E4D: push(b,c,c->cs);push(b,c,0x0E52u);c->cs=rd16(b,c->cs,0x0E50u);c->ip=0x0B98u;{int s=call_strcat_0b98(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E52u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb98 */
        case 0x0E52: c->di=(uint16_t)(c->bp+0xFEE8u);c->ip=0x0E56u;break; /* lea di, [bp - 0x118] */
        case 0x0E56: push(b,c,c->ss);c->ip=0x0E57u;break; /* push ss */
        case 0x0E57: push(b,c,c->di);c->ip=0x0E58u;break; /* push di */
        case 0x0E58: c->di=(uint16_t)(0x0DBCu);c->ip=0x0E5Bu;break; /* mov di, 0xdbc */
        case 0x0E5B: push(b,c,c->cs);c->ip=0x0E5Cu;break; /* push cs */
        case 0x0E5C: push(b,c,c->di);c->ip=0x0E5Du;break; /* push di */
        case 0x0E5D: push(b,c,c->cs);push(b,c,0x0E62u);c->cs=rd16(b,c->cs,0x0E60u);c->ip=0x0B0Bu;{int s=call_strload_0b0b(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E62u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb0b */
        case 0x0E62: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x0E65u;break; /* mov al, byte ptr [bp + 8] */
        case 0x0E65: push(b,c,c->ax);c->ip=0x0E66u;break; /* push ax */
        case 0x0E66: c->di=(uint16_t)(c->bp+0xFFFEu);c->ip=0x0E69u;break; /* lea di, [bp - 2] */
        case 0x0E69: push(b,c,c->ss);c->ip=0x0E6Au;break; /* push ss */
        case 0x0E6A: push(b,c,c->di);c->ip=0x0E6Bu;break; /* push di */
        case 0x0E6B: c->di=(uint16_t)(c->bp+0xFFFAu);c->ip=0x0E6Eu;break; /* lea di, [bp - 6] */
        case 0x0E6E: push(b,c,c->ss);c->ip=0x0E6Fu;break; /* push ss */
        case 0x0E6F: push(b,c,c->di);c->ip=0x0E70u;break; /* push di */
        case 0x0E70: push(b,c,c->cs);push(b,c,0x0E75u);c->cs=rd16(b,c->cs,0x0E73u);c->ip=0x0716u;{int s=call_load_0716(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E75u)return STATUS(TRANSFER);break; /* lcall 0x802, 0x716 */
        case 0x0E75: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0x0000u,0u,16u,1u);c->ip=0x0E79u;break; /* cmp word ptr [bp - 2], 0 */
        case 0x0E79: if((c->flags&0x40u)){c->ip=0x0E93u;}else c->ip=0x0E7Bu;break; /* je 0xe93 */
        case 0x0E7B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0E7Eu;break; /* mov al, byte ptr [bp + 6] */
        case 0x0E7E: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0E80u;break; /* xor ah, ah */
        case 0x0E80: c->bx=(uint16_t)(c->ax);c->ip=0x0E82u;break; /* mov bx, ax */
        case 0x0E82: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x0E85u;break; /* mov ax, word ptr [bp - 2] */
        case 0x0E85: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0E87u;break; /* xor dx, dx */
        case 0x0E87: c->cx=(uint16_t)(0x030Cu);c->ip=0x0E8Au;break; /* mov cx, 0x30c */
        case 0x0E8A: if(div16(c,c->cx)){c->ip=0x0E8Au;return STATUS(DIVIDE);}c->ip=0x0E8Cu;break; /* div cx */
        case 0x0E8C: c->ax=(uint16_t)(arith(c,c->ax,c->bx,0u,16u,0u));c->ip=0x0E8Eu;break; /* add ax, bx */
        case 0x0E8E: (void)arith(c,c->ax,0x0004u,0u,16u,1u);c->ip=0x0E91u;break; /* cmp ax, 4 */
        case 0x0E91: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0EC1u;}else c->ip=0x0E93u;break; /* jbe 0xec1 */
        case 0x0E93: push(b,c,c->cs);push(b,c,0x0E98u);c->cs=rd16(b,c->cs,0x0E96u);c->ip=0x00FFu;{int s=call_mode_00ff(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0E98u)return STATUS(TRANSFER);break; /* lcall 0x464, 0xff */
        case 0x0E98: c->di=(uint16_t)(0x8608u);c->ip=0x0E9Bu;break; /* mov di, 0x8608 */
        case 0x0E9B: push(b,c,c->ds);c->ip=0x0E9Cu;break; /* push ds */
        case 0x0E9C: push(b,c,c->di);c->ip=0x0E9Du;break; /* push di */
        case 0x0E9D: c->di=(uint16_t)(0x0DC1u);c->ip=0x0EA0u;break; /* mov di, 0xdc1 */
        case 0x0EA0: push(b,c,c->cs);c->ip=0x0EA1u;break; /* push cs */
        case 0x0EA1: push(b,c,c->di);c->ip=0x0EA2u;break; /* push di */
        case 0x0EA2: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0EA4u;break; /* xor ax, ax */
        case 0x0EA4: push(b,c,c->ax);c->ip=0x0EA5u;break; /* push ax */
        case 0x0EA5: push(b,c,c->cs);push(b,c,0x0EAAu);c->cs=rd16(b,c->cs,0x0EA8u);c->ip=0x0919u;{int s=call_write_0919(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0EAAu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x919 */
        case 0x0EAA: push(b,c,c->cs);push(b,c,0x0EAFu);c->cs=rd16(b,c->cs,0x0EADu);c->ip=0x084Au;{int s=call_writeln_084a(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0EAFu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x84a */
        case 0x0EAF: push(b,c,c->cs);push(b,c,0x0EB4u);c->cs=rd16(b,c->cs,0x0EB2u);c->ip=0x0059u;{int s=call_readkey_0059(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0EB4u)return STATUS(TRANSFER);break; /* lcall 0x899, 0x59 */
        case 0x0EB4: wr8(b,c->ss,(uint16_t)(c->bp+0xFFEDu),(uint8_t)((uint8_t)c->ax));c->ip=0x0EB7u;break; /* mov byte ptr [bp - 0x13], al */
        case 0x0EB7: push(b,c,c->cs);push(b,c,0x0EBCu);c->cs=rd16(b,c->cs,0x0EBAu);c->ip=0x00FFu;{int s=call_mode_00ff(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0EBCu)return STATUS(TRANSFER);break; /* lcall 0x464, 0xff */
        case 0x0EBC: push(b,c,c->cs);push(b,c,0x0EC1u);c->cs=rd16(b,c->cs,0x0EBFu);c->ip=0x0000u;{int s=call_quit_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0EC1u)return STATUS(TRANSFER);break; /* lcall 0x899, 0 */
        case 0x0EC1: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0EC4u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0EC4: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0EC6u;break; /* xor ah, ah */
        case 0x0EC6: c->di=(uint16_t)(c->ax);c->ip=0x0EC8u;break; /* mov di, ax */
        case 0x0EC8: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0ECAu;break; /* shl di, 1 */
        case 0x0ECA: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(c->di+0x2722u)));c->ip=0x0ECEu;break; /* mov ax, word ptr [di + 0x2722] */
        case 0x0ECE: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ds,(uint16_t)(0x2724u)),0u,16u,1u));c->ip=0x0ED2u;break; /* sub ax, word ptr [0x2724] */
        case 0x0ED2: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF6u),(uint16_t)(c->ax));c->ip=0x0ED5u;break; /* mov word ptr [bp - 0xa], ax */
        case 0x0ED5: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0ED7u;break; /* xor ax, ax */
        case 0x0ED7: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(c->ax));c->ip=0x0EDAu;break; /* mov word ptr [bp - 8], ax */
        case 0x0EDA: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint16_t)(0x0001u));c->ip=0x0EDFu;break; /* mov word ptr [bp - 0xd], 1 */
        case 0x0EDF: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x0EE2u;break; /* mov ax, word ptr [bp - 8] */
        case 0x0EE2: {uint16_t o=(uint16_t)(c->bp+0xFFFAu);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0EE5u;break; /* les di, ptr [bp - 6] */
        case 0x0EE5: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0EE7u;break; /* add di, ax */
        case 0x0EE7: push(b,c,c->es);c->ip=0x0EE8u;break; /* push es */
        case 0x0EE8: push(b,c,c->di);c->ip=0x0EE9u;break; /* push di */
        case 0x0EE9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0EECu;break; /* mov al, byte ptr [bp + 6] */
        case 0x0EEC: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0EEEu;break; /* xor ah, ah */
        case 0x0EEE: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0u,16u,0u));c->ip=0x0EF1u;break; /* add ax, word ptr [bp - 0xd] */
        case 0x0EF1: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0EF2u;break; /* dec ax */
        case 0x0EF2: c->dx=(uint16_t)(0x030Cu);c->ip=0x0EF5u;break; /* mov dx, 0x30c */
        case 0x0EF5: mul16(c,c->dx);c->ip=0x0EF7u;break; /* mul dx */
        case 0x0EF7: {uint16_t o=(uint16_t)(0x6A58u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0EFBu;break; /* les di, ptr [0x6a58] */
        case 0x0EFB: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0EFDu;break; /* add di, ax */
        case 0x0EFD: c->di=(uint16_t)(arith(c,c->di,0xFCF4u,0u,16u,0u));c->ip=0x0F01u;break; /* add di, 0xfcf4 */
        case 0x0F01: push(b,c,c->es);c->ip=0x0F02u;break; /* push es */
        case 0x0F02: push(b,c,c->di);c->ip=0x0F03u;break; /* push di */
        case 0x0F03: c->ax=(uint16_t)(0x030Cu);c->ip=0x0F06u;break; /* mov ax, 0x30c */
        case 0x0F06: push(b,c,c->ax);c->ip=0x0F07u;break; /* push ax */
        case 0x0F07: push(b,c,c->cs);push(b,c,0x0F0Cu);c->cs=rd16(b,c->cs,0x0F0Au);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0F0Cu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x0F0C: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint16_t)(arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)),0x030Cu,0u,16u,0u)));c->ip=0x0F11u;break; /* add word ptr [bp - 8], 0x30c */
        case 0x0F11: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),16u,0u)));c->ip=0x0F14u;break; /* inc word ptr [bp - 0xd] */
        case 0x0F14: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF8u)));c->ip=0x0F17u;break; /* mov ax, word ptr [bp - 8] */
        case 0x0F17: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)),0u,16u,1u);c->ip=0x0F1Au;break; /* cmp ax, word ptr [bp - 2] */
        case 0x0F1A: if((c->flags&1u)){if(loops==max_loopbacks){c->ip=0x0F1Au;return STATUS(LIMIT);}++loops;c->ip=0x0EDFu;}else c->ip=0x0F1Cu;break; /* jb 0xedf */
        case 0x0F1C: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x0F1Fu;break; /* push word ptr [bp - 4] */
        case 0x0F1F: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFAu)));c->ip=0x0F22u;break; /* push word ptr [bp - 6] */
        case 0x0F22: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x0F25u;break; /* push word ptr [bp - 2] */
        case 0x0F25: push(b,c,c->cs);push(b,c,0x0F2Au);c->cs=rd16(b,c->cs,0x0F28u);c->ip=0x0254u;{int s=call_freemem_0254(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0F2Au)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x254 */
        case 0x0F2A: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)));c->ip=0x0F2Du;break; /* mov ax, word ptr [bp - 0xd] */
        case 0x0F2D: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0F2Eu;break; /* dec ax */
        case 0x0F2E: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF0u),(uint8_t)((uint8_t)c->ax));c->ip=0x0F31u;break; /* mov byte ptr [bp - 0x10], al */
        case 0x0F31: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF0u))));c->ip=0x0F34u;break; /* mov al, byte ptr [bp - 0x10] */
        case 0x0F34: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0F36u;break; /* xor ah, ah */
        case 0x0F36: wr16(b,c->ss,(uint16_t)(c->bp+0xFFEBu),(uint16_t)(c->ax));c->ip=0x0F39u;break; /* mov word ptr [bp - 0x15], ax */
        case 0x0F39: c->ax=(uint16_t)(0x0001u);c->ip=0x0F3Cu;break; /* mov ax, 1 */
        case 0x0F3C: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x0F3Fu;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x0F3F: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x0F44u;}else c->ip=0x0F41u;break; /* jbe 0xf44 */
        case 0x0F41: c->ip=0x1061u;break; /* jmp 0x1061 */
        case 0x0F44: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint16_t)(c->ax));c->ip=0x0F47u;break; /* mov word ptr [bp - 0xd], ax */
        case 0x0F47: c->ip=0x0F4Cu;break; /* jmp 0xf4c */
        case 0x0F49: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF3u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),16u,0u)));c->ip=0x0F4Cu;break; /* inc word ptr [bp - 0xd] */
        case 0x0F4C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0F4Fu;break; /* mov al, byte ptr [bp + 6] */
        case 0x0F4F: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0F51u;break; /* xor ah, ah */
        case 0x0F51: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0u,16u,0u));c->ip=0x0F54u;break; /* add ax, word ptr [bp - 0xd] */
        case 0x0F54: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0F55u;break; /* dec ax */
        case 0x0F55: push(b,c,c->ax);c->ip=0x0F56u;break; /* push ax */
        case 0x0F56: c->di=(uint16_t)(0x0DE8u);c->ip=0x0F59u;break; /* mov di, 0xde8 */
        case 0x0F59: push(b,c,c->cs);c->ip=0x0F5Au;break; /* push cs */
        case 0x0F5A: push(b,c,c->di);c->ip=0x0F5Bu;break; /* push di */
        case 0x0F5B: push(b,c,c->cs);push(b,c,0x0F60u);c->cs=rd16(b,c->cs,0x0F5Eu);c->ip=0x0DC0u;{int s=call_set_in_0dc0(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0F60u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xdc0 */
        case 0x0F60: if(!(c->flags&0x40u)){c->ip=0x0F65u;}else c->ip=0x0F62u;break; /* jne 0xf65 */
        case 0x0F62: c->ip=0x1056u;break; /* jmp 0x1056 */
        case 0x0F65: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0F68u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0F68: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0F6Au;break; /* xor ah, ah */
        case 0x0F6A: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0u,16u,0u));c->ip=0x0F6Du;break; /* add ax, word ptr [bp - 0xd] */
        case 0x0F6D: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0F6Eu;break; /* dec ax */
        case 0x0F6E: c->di=(uint16_t)(c->ax);c->ip=0x0F70u;break; /* mov di, ax */
        case 0x0F70: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0F72u;break; /* shl di, 1 */
        case 0x0F72: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0F74u;break; /* shl di, 1 */
        case 0x0F74: wr16(b,c->ds,(uint16_t)(c->di+0x6AAEu),(uint16_t)(0xFFFFu));c->ip=0x0F7Au;break; /* mov word ptr [di + 0x6aae], 0xffff */
        case 0x0F7A: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0F7Du;break; /* mov al, byte ptr [bp + 6] */
        case 0x0F7D: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0F7Fu;break; /* xor ah, ah */
        case 0x0F7F: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0u,16u,0u));c->ip=0x0F82u;break; /* add ax, word ptr [bp - 0xd] */
        case 0x0F82: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0F83u;break; /* dec ax */
        case 0x0F83: c->di=(uint16_t)(c->ax);c->ip=0x0F85u;break; /* mov di, ax */
        case 0x0F85: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0F87u;break; /* shl di, 1 */
        case 0x0F87: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x0F89u;break; /* shl di, 1 */
        case 0x0F89: wr16(b,c->ds,(uint16_t)(c->di+0x6AB0u),(uint16_t)(0xFFFFu));c->ip=0x0F8Fu;break; /* mov word ptr [di + 0x6ab0], 0xffff */
        case 0x0F8F: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF5u),(uint8_t)(0x01u));c->ip=0x0F93u;break; /* mov byte ptr [bp - 0xb], 1 */
        case 0x0F93: c->ip=0x0F98u;break; /* jmp 0xf98 */
        case 0x0F95: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF5u),(uint8_t)(incdec(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF5u)),8u,0u)));c->ip=0x0F98u;break; /* inc byte ptr [bp - 0xb] */
        case 0x0F98: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0F9Au;break; /* xor ax, ax */
        case 0x0F9A: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF1u),(uint16_t)(c->ax));c->ip=0x0F9Du;break; /* mov word ptr [bp - 0xf], ax */
        case 0x0F9D: c->ip=0x0FA2u;break; /* jmp 0xfa2 */
        case 0x0F9F: wr16(b,c->ss,(uint16_t)(c->bp+0xFFF1u),(uint16_t)(incdec(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF1u)),16u,0u)));c->ip=0x0FA2u;break; /* inc word ptr [bp - 0xf] */
        case 0x0FA2: c->bx=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF1u)));c->ip=0x0FA5u;break; /* mov bx, word ptr [bp - 0xf] */
        case 0x0FA5: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF5u))));c->ip=0x0FA8u;break; /* mov al, byte ptr [bp - 0xb] */
        case 0x0FA8: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0FAAu;break; /* xor ah, ah */
        case 0x0FAA: c->dx=(uint16_t)(0x009Cu);c->ip=0x0FADu;break; /* mov dx, 0x9c */
        case 0x0FAD: mul16(c,c->dx);c->ip=0x0FAFu;break; /* mul dx */
        case 0x0FAF: c->cx=(uint16_t)(c->ax);c->ip=0x0FB1u;break; /* mov cx, ax */
        case 0x0FB1: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0FB4u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0FB4: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0FB6u;break; /* xor ah, ah */
        case 0x0FB6: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0u,16u,0u));c->ip=0x0FB9u;break; /* add ax, word ptr [bp - 0xd] */
        case 0x0FB9: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0FBAu;break; /* dec ax */
        case 0x0FBA: c->dx=(uint16_t)(0x030Cu);c->ip=0x0FBDu;break; /* mov dx, 0x30c */
        case 0x0FBD: mul16(c,c->dx);c->ip=0x0FBFu;break; /* mul dx */
        case 0x0FBF: {uint16_t o=(uint16_t)(0x6A58u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0FC3u;break; /* les di, ptr [0x6a58] */
        case 0x0FC3: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0FC5u;break; /* add di, ax */
        case 0x0FC5: c->di=(uint16_t)(arith(c,c->di,c->cx,0u,16u,0u));c->ip=0x0FC7u;break; /* add di, cx */
        case 0x0FC7: c->di=(uint16_t)(arith(c,c->di,c->bx,0u,16u,0u));c->ip=0x0FC9u;break; /* add di, bx */
        case 0x0FC9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->es,(uint16_t)(c->di+0xFC58u))));c->ip=0x0FCEu;break; /* mov al, byte ptr es:[di - 0x3a8] */
        case 0x0FCE: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0FD0u;break; /* xor ah, ah */
        case 0x0FD0: (void)arith(c,c->ax,rd16(b,c->ds,(uint16_t)(0x272Cu)),0u,16u,1u);c->ip=0x0FD4u;break; /* cmp ax, word ptr [0x272c] */
        case 0x0FD4: if((c->flags&1u)){c->ip=0x1007u;}else c->ip=0x0FD6u;break; /* jb 0x1007 */
        case 0x0FD6: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF6u))));c->ip=0x0FD9u;break; /* mov al, byte ptr [bp - 0xa] */
        case 0x0FD9: push(b,c,c->ax);c->ip=0x0FDAu;break; /* push ax */
        case 0x0FDA: c->bx=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF1u)));c->ip=0x0FDDu;break; /* mov bx, word ptr [bp - 0xf] */
        case 0x0FDD: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFFF5u))));c->ip=0x0FE0u;break; /* mov al, byte ptr [bp - 0xb] */
        case 0x0FE0: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0FE2u;break; /* xor ah, ah */
        case 0x0FE2: c->dx=(uint16_t)(0x009Cu);c->ip=0x0FE5u;break; /* mov dx, 0x9c */
        case 0x0FE5: mul16(c,c->dx);c->ip=0x0FE7u;break; /* mul dx */
        case 0x0FE7: c->cx=(uint16_t)(c->ax);c->ip=0x0FE9u;break; /* mov cx, ax */
        case 0x0FE9: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0FECu;break; /* mov al, byte ptr [bp + 6] */
        case 0x0FEC: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0FEEu;break; /* xor ah, ah */
        case 0x0FEE: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0u,16u,0u));c->ip=0x0FF1u;break; /* add ax, word ptr [bp - 0xd] */
        case 0x0FF1: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x0FF2u;break; /* dec ax */
        case 0x0FF2: c->dx=(uint16_t)(0x030Cu);c->ip=0x0FF5u;break; /* mov dx, 0x30c */
        case 0x0FF5: mul16(c,c->dx);c->ip=0x0FF7u;break; /* mul dx */
        case 0x0FF7: {uint16_t o=(uint16_t)(0x6A58u);size_t at=physical(c->ds,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0FFBu;break; /* les di, ptr [0x6a58] */
        case 0x0FFB: c->di=(uint16_t)(arith(c,c->di,c->ax,0u,16u,0u));c->ip=0x0FFDu;break; /* add di, ax */
        case 0x0FFD: c->di=(uint16_t)(arith(c,c->di,c->cx,0u,16u,0u));c->ip=0x0FFFu;break; /* add di, cx */
        case 0x0FFF: c->di=(uint16_t)(arith(c,c->di,c->bx,0u,16u,0u));c->ip=0x1001u;break; /* add di, bx */
        case 0x1001: c->ax=(uint16_t)(pop(b,c));c->ip=0x1002u;break; /* pop ax */
        case 0x1002: wr8(b,c->es,(uint16_t)(c->di+0xFC58u),(uint8_t)(arith(c,rd8(b,c->es,(uint16_t)(c->di+0xFC58u)),(uint8_t)c->ax,0u,8u,0u)));c->ip=0x1007u;break; /* add byte ptr es:[di - 0x3a8], al */
        case 0x1007: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF1u)),0x009Bu,0u,16u,1u);c->ip=0x100Cu;break; /* cmp word ptr [bp - 0xf], 0x9b */
        case 0x100C: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x100Cu;return STATUS(LIMIT);}++loops;c->ip=0x0F9Fu;}else c->ip=0x100Eu;break; /* jne 0xf9f */
        case 0x100E: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF5u)),0x05u,0u,8u,1u);c->ip=0x1012u;break; /* cmp byte ptr [bp - 0xb], 5 */
        case 0x1012: if(!(c->flags&0x40u)){if(loops==max_loopbacks){c->ip=0x1012u;return STATUS(LIMIT);}++loops;c->ip=0x0F95u;}else c->ip=0x1014u;break; /* jne 0xf95 */
        case 0x1014: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0xFFF0u)),0x01u,0u,8u,1u);c->ip=0x1018u;break; /* cmp byte ptr [bp - 0x10], 1 */
        case 0x1018: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x1043u;}else c->ip=0x101Au;break; /* jbe 0x1043 */
        case 0x101A: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0x0008u)),0x00u,0u,8u,1u);c->ip=0x101Eu;break; /* cmp byte ptr [bp + 8], 0 */
        case 0x101E: if(!(c->flags&0x40u)){c->ip=0x1024u;}else c->ip=0x1020u;break; /* jne 0x1024 */
        case 0x1020: wr8(b,c->ss,(uint16_t)(c->bp+0x0008u),(uint8_t)(0x0Au));c->ip=0x1024u;break; /* mov byte ptr [bp + 8], 0xa */
        case 0x1024: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x1027u;break; /* mov al, byte ptr [bp + 8] */
        case 0x1027: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1029u;break; /* xor ah, ah */
        case 0x1029: c->dx=(uint16_t)(0x000Au);c->ip=0x102Cu;break; /* mov dx, 0xa */
        case 0x102C: mul16(c,c->dx);c->ip=0x102Eu;break; /* mul dx */
        case 0x102E: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0u,16u,0u));c->ip=0x1031u;break; /* add ax, word ptr [bp - 0xd] */
        case 0x1031: push(b,c,c->ax);c->ip=0x1032u;break; /* push ax */
        case 0x1032: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x1035u;break; /* mov al, byte ptr [bp + 6] */
        case 0x1035: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1037u;break; /* xor ah, ah */
        case 0x1037: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0u,16u,0u));c->ip=0x103Au;break; /* add ax, word ptr [bp - 0xd] */
        case 0x103A: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x103Bu;break; /* dec ax */
        case 0x103B: push(b,c,c->ax);c->ip=0x103Cu;break; /* push ax */
        case 0x103C: push(b,c,c->cs);push(b,c,0x1041u);c->cs=rd16(b,c->cs,0x103Fu);c->ip=0x0025u;{int s=call_symbols_003b(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1041u)return STATUS(TRANSFER);break; /* lcall 0x428, 0x25 */
        case 0x1041: c->ip=0x1056u;break; /* jmp 0x1056 */
        case 0x1043: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x1046u;break; /* mov al, byte ptr [bp + 8] */
        case 0x1046: push(b,c,c->ax);c->ip=0x1047u;break; /* push ax */
        case 0x1047: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x104Au;break; /* mov al, byte ptr [bp + 6] */
        case 0x104A: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x104Cu;break; /* xor ah, ah */
        case 0x104C: c->ax=(uint16_t)(arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)),0u,16u,0u));c->ip=0x104Fu;break; /* add ax, word ptr [bp - 0xd] */
        case 0x104F: c->ax=(uint16_t)(incdec(c,c->ax,16u,1u));c->ip=0x1050u;break; /* dec ax */
        case 0x1050: push(b,c,c->ax);c->ip=0x1051u;break; /* push ax */
        case 0x1051: push(b,c,c->cs);push(b,c,0x1056u);c->cs=rd16(b,c->cs,0x1054u);c->ip=0x0025u;{int s=call_symbols_003b(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x1056u)return STATUS(TRANSFER);break; /* lcall 0x428, 0x25 */
        case 0x1056: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFF3u)));c->ip=0x1059u;break; /* mov ax, word ptr [bp - 0xd] */
        case 0x1059: (void)arith(c,c->ax,rd16(b,c->ss,(uint16_t)(c->bp+0xFFEBu)),0u,16u,1u);c->ip=0x105Cu;break; /* cmp ax, word ptr [bp - 0x15] */
        case 0x105C: if((c->flags&0x40u)){c->ip=0x1061u;}else c->ip=0x105Eu;break; /* je 0x1061 */
        case 0x105E: if(loops==max_loopbacks){c->ip=0x105Eu;return STATUS(LIMIT);}++loops;c->ip=0x0F49u;break; /* jmp 0xf49 */
        case 0x1061: (void)arith(c,rd8(b,c->ss,(uint16_t)(c->bp+0x0008u)),0x0Au,0u,8u,1u);c->ip=0x1065u;break; /* cmp byte ptr [bp + 8], 0xa */
        case 0x1065: if(!(c->flags&0x40u)){c->ip=0x106Bu;}else c->ip=0x1067u;break; /* jne 0x106b */
        case 0x1067: wr8(b,c->ss,(uint16_t)(c->bp+0x0008u),(uint8_t)(0x00u));c->ip=0x106Bu;break; /* mov byte ptr [bp + 8], 0 */
        case 0x106B: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x106Eu;break; /* mov al, byte ptr [bp + 8] */
        case 0x106E: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1070u;break; /* xor ah, ah */
        case 0x1070: c->dx=(uint16_t)(c->ax);c->ip=0x1072u;break; /* mov dx, ax */
        case 0x1072: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x1075u;break; /* mov al, byte ptr [bp + 6] */
        case 0x1075: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1077u;break; /* xor ah, ah */
        case 0x1077: c->di=(uint16_t)(c->ax);c->ip=0x1079u;break; /* mov di, ax */
        case 0x1079: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x107Bu;break; /* shl di, 1 */
        case 0x107B: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x107Du;break; /* shl di, 1 */
        case 0x107D: wr16(b,c->ds,(uint16_t)(c->di+0x6AAEu),(uint16_t)(c->dx));c->ip=0x1081u;break; /* mov word ptr [di + 0x6aae], dx */
        case 0x1081: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x1084u;break; /* mov al, byte ptr [bp + 6] */
        case 0x1084: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x1086u;break; /* xor ah, ah */
        case 0x1086: c->dx=(uint16_t)(c->ax);c->ip=0x1088u;break; /* mov dx, ax */
        case 0x1088: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x108Bu;break; /* mov al, byte ptr [bp + 6] */
        case 0x108B: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x108Du;break; /* xor ah, ah */
        case 0x108D: c->di=(uint16_t)(c->ax);c->ip=0x108Fu;break; /* mov di, ax */
        case 0x108F: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x1091u;break; /* shl di, 1 */
        case 0x1091: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x1093u;break; /* shl di, 1 */
        case 0x1093: wr16(b,c->ds,(uint16_t)(c->di+0x6AB0u),(uint16_t)(c->dx));c->ip=0x1097u;break; /* mov word ptr [di + 0x6ab0], dx */
        case 0x1097: c->sp=(uint16_t)(c->bp);c->ip=0x1099u;break; /* mov sp, bp */
        case 0x1099: c->bp=(uint16_t)(pop(b,c));c->ip=0x109Au;break; /* pop bp */
        case 0x109A: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+4u);return STATUS(OK);break; /* retf 4 */
        default: return STATUS(TRANSFER);
        }
    }
}
