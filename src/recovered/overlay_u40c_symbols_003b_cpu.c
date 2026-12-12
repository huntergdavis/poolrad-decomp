/* GAME.OVR unit 40Ch +003B symbol-set loader, raw CPU, with 0464:0111 and 0464:248E re-proved in scope
 * (docs/re/OVL_040C_003B_CPU.md). Generated; one case per original instruction; operands reread in source order. */
/* aperture: ram-only-bus */
#include "poolrad/recovered/overlay_u40c_symbols_003b_cpu.h"
#include "poolrad/recovered/memory_bus.h"
#include "poolrad/recovered/resident_0899_idle_0104_cpu.h"
#include "poolrad/recovered/resident_0899_quit_0000_cpu.h"
#include "poolrad/recovered/system_freemem_0254_cpu.h"
#include "poolrad/recovered/system_getmem_023f_cpu.h"
#include "poolrad/recovered/system_runtime_leaves_cpu.h"
#include "poolrad/recovered/system_str_1366_cpu.h"
#include "poolrad/recovered/system_string_leaves_cpu.h"
#include "poolrad/recovered/system_string_move_leaves_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"
#include <string.h>
#define RAM_SIZE (1u << 20)
#define MASK (RAM_SIZE - 1u)
#define STATUS(s) PR_U40C_003B_##s
typedef pr_u40c_003b_status pr_status_t;
typedef pr_u40c_003b_cpu pr_cpu_t;
typedef struct {
    const pr_u40c_003b_env *env;
    pr_u40c_003b_diagnostic *d;
} pr_run;
_Static_assert(sizeof(pr_cpu_t) == sizeof(pr_system_leaf_cpu) && sizeof(pr_cpu_t) == sizeof(pr_r0464_video_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_system_text_cpu) && sizeof(pr_cpu_t) == sizeof(pr_r0899_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_r0899_idle_cpu) && sizeof(pr_cpu_t) == sizeof(pr_r0802_0716c_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_r0464_2595_cpu) && sizeof(pr_cpu_t) == sizeof(pr_r0464_postprocess_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_system_getmem_cpu) && sizeof(pr_cpu_t) == sizeof(pr_system_freemem_cpu) &&
               sizeof(pr_cpu_t) == sizeof(pr_system_0b25_cpu), "CPU14 layout");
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
LEAF(call_strstore_0b25, pr_system_0b25_cpu, pr_system_strstore_0b25(b, RAM_SIZE, &in))
LEAF(call_move_1685, pr_system_leaf_cpu, pr_system_move_1685(b, RAM_SIZE, &in))
LEAF(call_move_0a3f, pr_system_leaf_cpu, pr_system_move_0a3f(b, RAM_SIZE, &in))
LEAF(call_fillchar_16a8, pr_system_leaf_cpu, pr_system_fillchar_16a8(b, RAM_SIZE, &in))
LEAF(call_idle_0104, pr_r0899_idle_cpu, pr_r0899_idle_0104_cpu(b, RAM_SIZE, &in))
static int call_getmem_023f(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_system_getmem_cpu in; int s; enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_system_getmem_023f(b, RAM_SIZE, &in, r->env->heap_steps); memcpy(c, &in, sizeof in);
    if (s == PR_SYSTEM_GETMEM_RETURNED) return 0;
    return stop(r, s, s == PR_SYSTEM_GETMEM_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}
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
static int call_release_2595(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_r0464_2595_cpu in; int s; uint16_t sys = rd16(b, c->cs, 0x25F3u); enter(b, c, r); memcpy(&in, c, sizeof in);
    s = (int)pr_r0464_bitmap_release_2595_cpu(b, RAM_SIZE, &in, sys, r->env->heap_steps, &r->d->release);
    memcpy(c, &in, sizeof in);
    if (s == PR_R0464_2595_RETURNED) return 0;
    return stop(r, s, r->d->release.freemem_status == PR_SYSTEM_FREEMEM_RUNERROR ? STATUS(RUNERROR) : STATUS(CALLEE));
}
/* The credited 02A5 takes a bus and rejects an attached EGA: give it this body's RAM and nothing else. */
static int call_post_02a5(uint8_t *b, pr_cpu_t *c, pr_run *r)
{
    pr_r0464_postprocess_cpu in; int s; pr_bus ram_only; enter(b, c, r);
    memset(&ram_only, 0, sizeof ram_only); ram_only.ram = b;
    memcpy(&in, c, sizeof in);
    s = (int)pr_r0464_postprocess_02a5_cpu(&ram_only, RAM_SIZE, &in, r->env->max_loopbacks, &r->d->post);
    memcpy(c, &in, sizeof in);
    return s != PR_R0464_POSTPROCESS_CPU_OK ? stop(r, s, STATUS(CALLEE)) : 0;
}

static pr_status_t run_248e(uint8_t *b, pr_cpu_t *c, pr_run *dg)
{
    uint16_t caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x248E: push(b,c,c->bp);c->ip=0x248Fu;break; /* push bp */
        case 0x248F: c->bp=(uint16_t)(c->sp);c->ip=0x2491u;break; /* mov bp, sp */
        case 0x2491: c->sp=(uint16_t)(arith(c,c->sp,0x0004u,0u,16u,1u));c->ip=0x2494u;break; /* sub sp, 4 */
        case 0x2494: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0010u)));c->ip=0x2497u;break; /* mov ax, word ptr [bp + 0x10] */
        case 0x2497: mul16(c,rd16(b,c->ss,(uint16_t)(c->bp+0x000Eu)));c->ip=0x249Au;break; /* mul word ptr [bp + 0xe] */
        case 0x249A: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x249Cu;break; /* shl ax, 1 */
        case 0x249C: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x249Fu;break; /* mov word ptr [bp - 2], ax */
        case 0x249F: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x4A1Eu)),0x00u,0u,8u,1u);c->ip=0x24A4u;break; /* cmp byte ptr [0x4a1e], 0 */
        case 0x24A4: if((c->flags&0x40u)){c->ip=0x24AEu;}else c->ip=0x24A6u;break; /* je 0x24ae */
        case 0x24A6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x24A9u;break; /* mov ax, word ptr [bp - 2] */
        case 0x24A9: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,0u));c->ip=0x24ABu;break; /* shl ax, 1 */
        case 0x24AB: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFEu),(uint16_t)(c->ax));c->ip=0x24AEu;break; /* mov word ptr [bp - 2], ax */
        case 0x24AE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Cu))));c->ip=0x24B1u;break; /* mov al, byte ptr [bp + 0xc] */
        case 0x24B1: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x24B3u;break; /* xor ah, ah */
        case 0x24B3: mul16(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x24B6u;break; /* mul word ptr [bp - 2] */
        case 0x24B6: wr16(b,c->ss,(uint16_t)(c->bp+0xFFFCu),(uint16_t)(c->ax));c->ip=0x24B9u;break; /* mov word ptr [bp - 4], ax */
        case 0x24B9: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x24BCu;break; /* mov ax, word ptr [bp - 4] */
        case 0x24BC: c->ax=(uint16_t)(arith(c,c->ax,0x0017u,0u,16u,0u));c->ip=0x24BFu;break; /* add ax, 0x17 */
        case 0x24BF: push(b,c,c->ax);c->ip=0x24C0u;break; /* push ax */
        case 0x24C0: push(b,c,c->cs);push(b,c,0x24C5u);c->cs=rd16(b,c->cs,0x24C3u);c->ip=0x023Fu;{int s=call_getmem_023f(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x24C5u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x23f */
        case 0x24C5: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x24C8u;break; /* les di, ptr [bp + 6] */
        case 0x24C8: wr16(b,c->es,(uint16_t)(c->di),(uint16_t)(c->ax));c->ip=0x24CBu;break; /* mov word ptr es:[di], ax */
        case 0x24CB: wr16(b,c->es,(uint16_t)(c->di+0x0002u),(uint16_t)(c->dx));c->ip=0x24CFu;break; /* mov word ptr es:[di + 2], dx */
        case 0x24CF: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x24D2u;break; /* les di, ptr [bp + 6] */
        case 0x24D2: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x24D5u;break; /* les di, ptr es:[di] */
        case 0x24D5: push(b,c,c->es);c->ip=0x24D6u;break; /* push es */
        case 0x24D6: push(b,c,c->di);c->ip=0x24D7u;break; /* push di */
        case 0x24D7: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x24DAu;break; /* mov ax, word ptr [bp - 4] */
        case 0x24DA: c->ax=(uint16_t)(arith(c,c->ax,0x0017u,0u,16u,0u));c->ip=0x24DDu;break; /* add ax, 0x17 */
        case 0x24DD: push(b,c,c->ax);c->ip=0x24DEu;break; /* push ax */
        case 0x24DE: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x00u));c->ip=0x24E0u;break; /* mov al, 0 */
        case 0x24E0: push(b,c,c->ax);c->ip=0x24E1u;break; /* push ax */
        case 0x24E1: push(b,c,c->cs);push(b,c,0x24E6u);c->cs=rd16(b,c->cs,0x24E4u);c->ip=0x16A8u;{int s=call_fillchar_16a8(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x24E6u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x16a8 */
        case 0x24E6: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x0010u)));c->ip=0x24E9u;break; /* mov ax, word ptr [bp + 0x10] */
        case 0x24E9: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x24ECu;break; /* les di, ptr [bp + 6] */
        case 0x24EC: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x24EFu;break; /* les di, ptr es:[di] */
        case 0x24EF: wr16(b,c->es,(uint16_t)(c->di),(uint16_t)(c->ax));c->ip=0x24F2u;break; /* mov word ptr es:[di], ax */
        case 0x24F2: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0x000Eu)));c->ip=0x24F5u;break; /* mov ax, word ptr [bp + 0xe] */
        case 0x24F5: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x24F8u;break; /* les di, ptr [bp + 6] */
        case 0x24F8: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x24FBu;break; /* les di, ptr es:[di] */
        case 0x24FB: wr16(b,c->es,(uint16_t)(c->di+0x0002u),(uint16_t)(c->ax));c->ip=0x24FFu;break; /* mov word ptr es:[di + 2], ax */
        case 0x24FF: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFEu)));c->ip=0x2502u;break; /* mov ax, word ptr [bp - 2] */
        case 0x2502: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2505u;break; /* les di, ptr [bp + 6] */
        case 0x2505: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2508u;break; /* les di, ptr es:[di] */
        case 0x2508: wr16(b,c->es,(uint16_t)(c->di+0x0011u),(uint16_t)(c->ax));c->ip=0x250Cu;break; /* mov word ptr es:[di + 0x11], ax */
        case 0x250C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Cu))));c->ip=0x250Fu;break; /* mov al, byte ptr [bp + 0xc] */
        case 0x250F: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2512u;break; /* les di, ptr [bp + 6] */
        case 0x2512: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2515u;break; /* les di, ptr es:[di] */
        case 0x2515: wr8(b,c->es,(uint16_t)(c->di+0x0008u),(uint8_t)((uint8_t)c->ax));c->ip=0x2519u;break; /* mov byte ptr es:[di + 8], al */
        case 0x2519: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Au))));c->ip=0x251Cu;break; /* mov al, byte ptr [bp + 0xa] */
        case 0x251C: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax&0x01u),8u)));c->ip=0x251Eu;break; /* and al, 1 */
        case 0x251E: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(logic(c,(uint16_t)((uint8_t)c->ax|(uint8_t)c->ax),8u)));c->ip=0x2520u;break; /* or al, al */
        case 0x2520: if(((c->flags&1u)||(c->flags&0x40u))){c->ip=0x258Fu;}else c->ip=0x2522u;break; /* jbe 0x258f */
        case 0x2522: (void)arith(c,rd8(b,c->ds,(uint16_t)(0x4A1Eu)),0x01u,0u,8u,1u);c->ip=0x2527u;break; /* cmp byte ptr [0x4a1e], 1 */
        case 0x2527: if(!(c->flags&0x40u)){c->ip=0x2562u;}else c->ip=0x2529u;break; /* jne 0x2562 */
        case 0x2529: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x252Cu;break; /* mov ax, word ptr [bp - 4] */
        case 0x252C: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x252Eu;break; /* shr ax, 1 */
        case 0x252E: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x2530u;break; /* shr ax, 1 */
        case 0x2530: push(b,c,c->ax);c->ip=0x2531u;break; /* push ax */
        case 0x2531: push(b,c,c->cs);push(b,c,0x2536u);c->cs=rd16(b,c->cs,0x2534u);c->ip=0x023Fu;{int s=call_getmem_023f(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2536u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x23f */
        case 0x2536: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2539u;break; /* les di, ptr [bp + 6] */
        case 0x2539: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x253Cu;break; /* les di, ptr es:[di] */
        case 0x253C: wr16(b,c->es,(uint16_t)(c->di+0x0013u),(uint16_t)(c->ax));c->ip=0x2540u;break; /* mov word ptr es:[di + 0x13], ax */
        case 0x2540: wr16(b,c->es,(uint16_t)(c->di+0x0015u),(uint16_t)(c->dx));c->ip=0x2544u;break; /* mov word ptr es:[di + 0x15], dx */
        case 0x2544: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2547u;break; /* les di, ptr [bp + 6] */
        case 0x2547: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x254Au;break; /* les di, ptr es:[di] */
        case 0x254A: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x254Eu;break; /* les di, ptr es:[di + 0x13] */
        case 0x254E: push(b,c,c->es);c->ip=0x254Fu;break; /* push es */
        case 0x254F: push(b,c,c->di);c->ip=0x2550u;break; /* push di */
        case 0x2550: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x2553u;break; /* mov ax, word ptr [bp - 4] */
        case 0x2553: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x2555u;break; /* shr ax, 1 */
        case 0x2555: c->ax=(uint16_t)(shift(c,c->ax,(uint8_t)(0x01u),16u,1u));c->ip=0x2557u;break; /* shr ax, 1 */
        case 0x2557: push(b,c,c->ax);c->ip=0x2558u;break; /* push ax */
        case 0x2558: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x00u));c->ip=0x255Au;break; /* mov al, 0 */
        case 0x255A: push(b,c,c->ax);c->ip=0x255Bu;break; /* push ax */
        case 0x255B: push(b,c,c->cs);push(b,c,0x2560u);c->cs=rd16(b,c->cs,0x255Eu);c->ip=0x16A8u;{int s=call_fillchar_16a8(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x2560u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x16a8 */
        case 0x2560: c->ip=0x258Fu;break; /* jmp 0x258f */
        case 0x2562: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x2565u;break; /* push word ptr [bp - 4] */
        case 0x2565: push(b,c,c->cs);push(b,c,0x256Au);c->cs=rd16(b,c->cs,0x2568u);c->ip=0x023Fu;{int s=call_getmem_023f(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x256Au)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x23f */
        case 0x256A: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x256Du;break; /* les di, ptr [bp + 6] */
        case 0x256D: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2570u;break; /* les di, ptr es:[di] */
        case 0x2570: wr16(b,c->es,(uint16_t)(c->di+0x0013u),(uint16_t)(c->ax));c->ip=0x2574u;break; /* mov word ptr es:[di + 0x13], ax */
        case 0x2574: wr16(b,c->es,(uint16_t)(c->di+0x0015u),(uint16_t)(c->dx));c->ip=0x2578u;break; /* mov word ptr es:[di + 0x15], dx */
        case 0x2578: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x257Bu;break; /* les di, ptr [bp + 6] */
        case 0x257B: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x257Eu;break; /* les di, ptr es:[di] */
        case 0x257E: {uint16_t o=(uint16_t)(c->di+0x0013u);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x2582u;break; /* les di, ptr es:[di + 0x13] */
        case 0x2582: push(b,c,c->es);c->ip=0x2583u;break; /* push es */
        case 0x2583: push(b,c,c->di);c->ip=0x2584u;break; /* push di */
        case 0x2584: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFFFCu)));c->ip=0x2587u;break; /* push word ptr [bp - 4] */
        case 0x2587: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x00u));c->ip=0x2589u;break; /* mov al, 0 */
        case 0x2589: push(b,c,c->ax);c->ip=0x258Au;break; /* push ax */
        case 0x258A: push(b,c,c->cs);push(b,c,0x258Fu);c->cs=rd16(b,c->cs,0x258Du);c->ip=0x16A8u;{int s=call_fillchar_16a8(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x258Fu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x16a8 */
        case 0x258F: c->sp=(uint16_t)(c->bp);c->ip=0x2591u;break; /* mov sp, bp */
        case 0x2591: c->bp=(uint16_t)(pop(b,c));c->ip=0x2592u;break; /* pop bp */
        case 0x2592: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+12u);return STATUS(OK);break; /* retf 0xc */
        default: return STATUS(TRANSFER);
        }
    }
}
static int call_ctor_248e(uint8_t *b, pr_cpu_t *c, pr_run *r) { r->d->calls += 1u; return (int)run_248e(b, c, r); }

static pr_status_t run_0111(uint8_t *b, pr_cpu_t *c, pr_run *dg)
{
    uint16_t caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x0111: push(b,c,c->bp);c->ip=0x0112u;break; /* push bp */
        case 0x0112: c->bp=(uint16_t)(c->sp);c->ip=0x0114u;break; /* mov bp, sp */
        case 0x0114: c->sp=(uint16_t)(arith(c,c->sp,0x0120u,0u,16u,1u));c->ip=0x0118u;break; /* sub sp, 0x120 */
        case 0x0118: {uint16_t o=(uint16_t)(c->bp+0x0010u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x011Bu;break; /* les di, ptr [bp + 0x10] */
        case 0x011B: push(b,c,c->es);c->ip=0x011Cu;break; /* push es */
        case 0x011C: push(b,c,c->di);c->ip=0x011Du;break; /* push di */
        case 0x011D: c->di=(uint16_t)(c->bp+0xFF00u);c->ip=0x0121u;break; /* lea di, [bp - 0x100] */
        case 0x0121: push(b,c,c->ss);c->ip=0x0122u;break; /* push ss */
        case 0x0122: push(b,c,c->di);c->ip=0x0123u;break; /* push di */
        case 0x0123: c->ax=(uint16_t)(0x00FFu);c->ip=0x0126u;break; /* mov ax, 0xff */
        case 0x0126: push(b,c,c->ax);c->ip=0x0127u;break; /* push ax */
        case 0x0127: push(b,c,c->cs);push(b,c,0x012Cu);c->cs=rd16(b,c->cs,0x012Au);c->ip=0x0B25u;{int s=call_strstore_0b25(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x012Cu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb25 */
        case 0x012C: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x012Fu;break; /* les di, ptr [bp + 6] */
        case 0x012F: c->ax=(uint16_t)(rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0132u;break; /* mov ax, word ptr es:[di] */
        case 0x0132: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->es,(uint16_t)(c->di+0x0002u))),16u));c->ip=0x0136u;break; /* or ax, word ptr es:[di + 2] */
        case 0x0136: if((c->flags&0x40u)){c->ip=0x0141u;}else c->ip=0x0138u;break; /* je 0x141 */
        case 0x0138: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x013Bu;break; /* les di, ptr [bp + 6] */
        case 0x013B: push(b,c,c->es);c->ip=0x013Cu;break; /* push es */
        case 0x013C: push(b,c,c->di);c->ip=0x013Du;break; /* push di */
        case 0x013D: push(b,c,c->cs);c->ip=0x013Eu;break; /* push cs */
        case 0x013E: push(b,c,0x0141u);c->ip=0x2595u;{int s=call_release_2595(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0141u)return STATUS(TRANSFER);break; /* call 0x2595 */
        case 0x0141: c->di=(uint16_t)(c->bp+0xFF00u);c->ip=0x0145u;break; /* lea di, [bp - 0x100] */
        case 0x0145: push(b,c,c->ss);c->ip=0x0146u;break; /* push ss */
        case 0x0146: push(b,c,c->di);c->ip=0x0147u;break; /* push di */
        case 0x0147: c->di=(uint16_t)(c->bp+0xFEE1u);c->ip=0x014Bu;break; /* lea di, [bp - 0x11f] */
        case 0x014B: push(b,c,c->ss);c->ip=0x014Cu;break; /* push ss */
        case 0x014C: push(b,c,c->di);c->ip=0x014Du;break; /* push di */
        case 0x014D: c->di=(uint16_t)(0x010Cu);c->ip=0x0150u;break; /* mov di, 0x10c */
        case 0x0150: push(b,c,c->cs);c->ip=0x0151u;break; /* push cs */
        case 0x0151: push(b,c,c->di);c->ip=0x0152u;break; /* push di */
        case 0x0152: push(b,c,c->cs);push(b,c,0x0157u);c->cs=rd16(b,c->cs,0x0155u);c->ip=0x0B0Bu;{int s=call_strload_0b0b(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0157u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb0b */
        case 0x0157: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Eu))));c->ip=0x015Au;break; /* mov al, byte ptr [bp + 0xe] */
        case 0x015A: push(b,c,c->ax);c->ip=0x015Bu;break; /* push ax */
        case 0x015B: c->di=(uint16_t)(c->bp+0xFEEDu);c->ip=0x015Fu;break; /* lea di, [bp - 0x113] */
        case 0x015F: push(b,c,c->ss);c->ip=0x0160u;break; /* push ss */
        case 0x0160: push(b,c,c->di);c->ip=0x0161u;break; /* push di */
        case 0x0161: c->di=(uint16_t)(c->bp+0xFEE7u);c->ip=0x0165u;break; /* lea di, [bp - 0x119] */
        case 0x0165: push(b,c,c->ss);c->ip=0x0166u;break; /* push ss */
        case 0x0166: push(b,c,c->di);c->ip=0x0167u;break; /* push di */
        case 0x0167: push(b,c,c->cs);push(b,c,0x016Cu);c->cs=rd16(b,c->cs,0x016Au);c->ip=0x0716u;{int s=call_load_0716(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x016Cu)return STATUS(TRANSFER);break; /* lcall 0x802, 0x716 */
        case 0x016C: (void)arith(c,rd16(b,c->ss,(uint16_t)(c->bp+0xFEEDu)),0x0000u,0u,16u,1u);c->ip=0x0171u;break; /* cmp word ptr [bp - 0x113], 0 */
        case 0x0171: if(!(c->flags&0x40u)){c->ip=0x0176u;}else c->ip=0x0173u;break; /* jne 0x176 */
        case 0x0173: c->ip=0x029Fu;break; /* jmp 0x29f */
        case 0x0176: {uint16_t o=(uint16_t)(c->bp+0xFEE7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x017Au;break; /* les di, ptr [bp - 0x119] */
        case 0x017A: push(b,c,c->es);c->ip=0x017Bu;break; /* push es */
        case 0x017B: push(b,c,c->di);c->ip=0x017Cu;break; /* push di */
        case 0x017C: c->di=(uint16_t)(c->bp+0xFEFEu);c->ip=0x0180u;break; /* lea di, [bp - 0x102] */
        case 0x0180: push(b,c,c->ss);c->ip=0x0181u;break; /* push ss */
        case 0x0181: push(b,c,c->di);c->ip=0x0182u;break; /* push di */
        case 0x0182: c->ax=(uint16_t)(0x0002u);c->ip=0x0185u;break; /* mov ax, 2 */
        case 0x0185: push(b,c,c->ax);c->ip=0x0186u;break; /* push ax */
        case 0x0186: push(b,c,c->cs);push(b,c,0x018Bu);c->cs=rd16(b,c->cs,0x0189u);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x018Bu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x018B: {uint16_t o=(uint16_t)(c->bp+0xFEE7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x018Fu;break; /* les di, ptr [bp - 0x119] */
        case 0x018F: c->di=(uint16_t)(arith(c,c->di,0x0002u,0u,16u,0u));c->ip=0x0193u;break; /* add di, 2 */
        case 0x0193: push(b,c,c->es);c->ip=0x0194u;break; /* push es */
        case 0x0194: push(b,c,c->di);c->ip=0x0195u;break; /* push di */
        case 0x0195: c->di=(uint16_t)(c->bp+0xFEFCu);c->ip=0x0199u;break; /* lea di, [bp - 0x104] */
        case 0x0199: push(b,c,c->ss);c->ip=0x019Au;break; /* push ss */
        case 0x019A: push(b,c,c->di);c->ip=0x019Bu;break; /* push di */
        case 0x019B: c->ax=(uint16_t)(0x0002u);c->ip=0x019Eu;break; /* mov ax, 2 */
        case 0x019E: push(b,c,c->ax);c->ip=0x019Fu;break; /* push ax */
        case 0x019F: push(b,c,c->cs);push(b,c,0x01A4u);c->cs=rd16(b,c->cs,0x01A2u);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x01A4u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x01A4: {uint16_t o=(uint16_t)(c->bp+0xFEE7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x01A8u;break; /* les di, ptr [bp - 0x119] */
        case 0x01A8: c->di=(uint16_t)(arith(c,c->di,0x0004u,0u,16u,0u));c->ip=0x01ACu;break; /* add di, 4 */
        case 0x01AC: push(b,c,c->es);c->ip=0x01ADu;break; /* push es */
        case 0x01AD: push(b,c,c->di);c->ip=0x01AEu;break; /* push di */
        case 0x01AE: c->di=(uint16_t)(c->bp+0xFEFAu);c->ip=0x01B2u;break; /* lea di, [bp - 0x106] */
        case 0x01B2: push(b,c,c->ss);c->ip=0x01B3u;break; /* push ss */
        case 0x01B3: push(b,c,c->di);c->ip=0x01B4u;break; /* push di */
        case 0x01B4: c->ax=(uint16_t)(0x0002u);c->ip=0x01B7u;break; /* mov ax, 2 */
        case 0x01B7: push(b,c,c->ax);c->ip=0x01B8u;break; /* push ax */
        case 0x01B8: push(b,c,c->cs);push(b,c,0x01BDu);c->cs=rd16(b,c->cs,0x01BBu);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x01BDu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x01BD: {uint16_t o=(uint16_t)(c->bp+0xFEE7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x01C1u;break; /* les di, ptr [bp - 0x119] */
        case 0x01C1: c->di=(uint16_t)(arith(c,c->di,0x0006u,0u,16u,0u));c->ip=0x01C5u;break; /* add di, 6 */
        case 0x01C5: push(b,c,c->es);c->ip=0x01C6u;break; /* push es */
        case 0x01C6: push(b,c,c->di);c->ip=0x01C7u;break; /* push di */
        case 0x01C7: c->di=(uint16_t)(c->bp+0xFEF8u);c->ip=0x01CBu;break; /* lea di, [bp - 0x108] */
        case 0x01CB: push(b,c,c->ss);c->ip=0x01CCu;break; /* push ss */
        case 0x01CC: push(b,c,c->di);c->ip=0x01CDu;break; /* push di */
        case 0x01CD: c->ax=(uint16_t)(0x0002u);c->ip=0x01D0u;break; /* mov ax, 2 */
        case 0x01D0: push(b,c,c->ax);c->ip=0x01D1u;break; /* push ax */
        case 0x01D1: push(b,c,c->cs);push(b,c,0x01D6u);c->cs=rd16(b,c->cs,0x01D4u);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x01D6u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x01D6: {uint16_t o=(uint16_t)(c->bp+0xFEE7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x01DAu;break; /* les di, ptr [bp - 0x119] */
        case 0x01DA: c->di=(uint16_t)(arith(c,c->di,0x0008u,0u,16u,0u));c->ip=0x01DEu;break; /* add di, 8 */
        case 0x01DE: push(b,c,c->es);c->ip=0x01DFu;break; /* push es */
        case 0x01DF: push(b,c,c->di);c->ip=0x01E0u;break; /* push di */
        case 0x01E0: c->di=(uint16_t)(c->bp+0xFEF7u);c->ip=0x01E4u;break; /* lea di, [bp - 0x109] */
        case 0x01E4: push(b,c,c->ss);c->ip=0x01E5u;break; /* push ss */
        case 0x01E5: push(b,c,c->di);c->ip=0x01E6u;break; /* push di */
        case 0x01E6: c->ax=(uint16_t)(0x0001u);c->ip=0x01E9u;break; /* mov ax, 1 */
        case 0x01E9: push(b,c,c->ax);c->ip=0x01EAu;break; /* push ax */
        case 0x01EA: push(b,c,c->cs);push(b,c,0x01EFu);c->cs=rd16(b,c->cs,0x01EDu);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x01EFu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x01EF: {uint16_t o=(uint16_t)(c->bp+0xFEE7u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x01F3u;break; /* les di, ptr [bp - 0x119] */
        case 0x01F3: c->di=(uint16_t)(arith(c,c->di,0x0009u,0u,16u,0u));c->ip=0x01F7u;break; /* add di, 9 */
        case 0x01F7: push(b,c,c->es);c->ip=0x01F8u;break; /* push es */
        case 0x01F8: push(b,c,c->di);c->ip=0x01F9u;break; /* push di */
        case 0x01F9: c->di=(uint16_t)(c->bp+0xFEEFu);c->ip=0x01FDu;break; /* lea di, [bp - 0x111] */
        case 0x01FD: push(b,c,c->ss);c->ip=0x01FEu;break; /* push ss */
        case 0x01FE: push(b,c,c->di);c->ip=0x01FFu;break; /* push di */
        case 0x01FF: c->ax=(uint16_t)(0x0008u);c->ip=0x0202u;break; /* mov ax, 8 */
        case 0x0202: push(b,c,c->ax);c->ip=0x0203u;break; /* push ax */
        case 0x0203: push(b,c,c->cs);push(b,c,0x0208u);c->cs=rd16(b,c->cs,0x0206u);c->ip=0x1685u;{int s=call_move_1685(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0208u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1685 */
        case 0x0208: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFEFEu)));c->ip=0x020Cu;break; /* push word ptr [bp - 0x102] */
        case 0x020C: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFEFCu)));c->ip=0x0210u;break; /* push word ptr [bp - 0x104] */
        case 0x0210: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0xFEF7u))));c->ip=0x0214u;break; /* mov al, byte ptr [bp - 0x109] */
        case 0x0214: push(b,c,c->ax);c->ip=0x0215u;break; /* push ax */
        case 0x0215: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Cu))));c->ip=0x0218u;break; /* mov al, byte ptr [bp + 0xc] */
        case 0x0218: push(b,c,c->ax);c->ip=0x0219u;break; /* push ax */
        case 0x0219: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x021Cu;break; /* les di, ptr [bp + 6] */
        case 0x021C: push(b,c,c->es);c->ip=0x021Du;break; /* push es */
        case 0x021D: push(b,c,c->di);c->ip=0x021Eu;break; /* push di */
        case 0x021E: push(b,c,c->cs);c->ip=0x021Fu;break; /* push cs */
        case 0x021F: push(b,c,0x0222u);c->ip=0x248Eu;{int s=call_ctor_248e(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0222u)return STATUS(TRANSFER);break; /* call 0x248e */
        case 0x0222: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0225u;break; /* les di, ptr [bp + 6] */
        case 0x0225: {uint16_t o=(uint16_t)(c->di);size_t at=physical(c->es,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0228u;break; /* les di, ptr es:[di] */
        case 0x0228: wr16(b,c->ss,(uint16_t)(c->bp+0xFEE2u),(uint16_t)(c->di));c->ip=0x022Cu;break; /* mov word ptr [bp - 0x11e], di */
        case 0x022C: wr16(b,c->ss,(uint16_t)(c->bp+0xFEE4u),(uint16_t)(c->es));c->ip=0x0230u;break; /* mov word ptr [bp - 0x11c], es */
        case 0x0230: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFEFAu)));c->ip=0x0234u;break; /* mov ax, word ptr [bp - 0x106] */
        case 0x0234: {uint16_t o=(uint16_t)(c->bp+0xFEE2u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0238u;break; /* les di, ptr [bp - 0x11e] */
        case 0x0238: wr16(b,c->es,(uint16_t)(c->di+0x0004u),(uint16_t)(c->ax));c->ip=0x023Cu;break; /* mov word ptr es:[di + 4], ax */
        case 0x023C: c->ax=(uint16_t)(rd16(b,c->ss,(uint16_t)(c->bp+0xFEF8u)));c->ip=0x0240u;break; /* mov ax, word ptr [bp - 0x108] */
        case 0x0240: {uint16_t o=(uint16_t)(c->bp+0xFEE2u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0244u;break; /* les di, ptr [bp - 0x11e] */
        case 0x0244: wr16(b,c->es,(uint16_t)(c->di+0x0006u),(uint16_t)(c->ax));c->ip=0x0248u;break; /* mov word ptr es:[di + 6], ax */
        case 0x0248: c->di=(uint16_t)(c->bp+0xFEEFu);c->ip=0x024Cu;break; /* lea di, [bp - 0x111] */
        case 0x024C: push(b,c,c->ss);c->ip=0x024Du;break; /* push ss */
        case 0x024D: push(b,c,c->di);c->ip=0x024Eu;break; /* push di */
        case 0x024E: {uint16_t o=(uint16_t)(c->bp+0xFEE2u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x0252u;break; /* les di, ptr [bp - 0x11e] */
        case 0x0252: c->di=(uint16_t)(arith(c,c->di,0x0009u,0u,16u,0u));c->ip=0x0256u;break; /* add di, 9 */
        case 0x0256: push(b,c,c->es);c->ip=0x0257u;break; /* push es */
        case 0x0257: push(b,c,c->di);c->ip=0x0258u;break; /* push di */
        case 0x0258: c->ax=(uint16_t)(0x0008u);c->ip=0x025Bu;break; /* mov ax, 8 */
        case 0x025B: push(b,c,c->ax);c->ip=0x025Cu;break; /* push ax */
        case 0x025C: push(b,c,c->cs);push(b,c,0x0261u);c->cs=rd16(b,c->cs,0x025Fu);c->ip=0x0A3Fu;{int s=call_move_0a3f(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0261u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xa3f */
        case 0x0261: wr16(b,c->ss,(uint16_t)(c->bp+0xFEEBu),(uint16_t)(0x0011u));c->ip=0x0267u;break; /* mov word ptr [bp - 0x115], 0x11 */
        case 0x0267: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFEE9u)));c->ip=0x026Bu;break; /* push word ptr [bp - 0x117] */
        case 0x026B: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFEE7u)));c->ip=0x026Fu;break; /* push word ptr [bp - 0x119] */
        case 0x026F: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFEEBu)));c->ip=0x0273u;break; /* push word ptr [bp - 0x115] */
        case 0x0273: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Cu))));c->ip=0x0276u;break; /* mov al, byte ptr [bp + 0xc] */
        case 0x0276: push(b,c,c->ax);c->ip=0x0277u;break; /* push ax */
        case 0x0277: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x000Au))));c->ip=0x027Au;break; /* mov al, byte ptr [bp + 0xa] */
        case 0x027A: push(b,c,c->ax);c->ip=0x027Bu;break; /* push ax */
        case 0x027B: {uint16_t o=(uint16_t)(c->bp+0x0006u);size_t at=physical(c->ss,o);c->di=word_at(b,at);c->es=word_at(b,(at+2u)&MASK);}c->ip=0x027Eu;break; /* les di, ptr [bp + 6] */
        case 0x027E: push(b,c,rd16(b,c->es,(uint16_t)(c->di+0x0002u)));c->ip=0x0282u;break; /* push word ptr es:[di + 2] */
        case 0x0282: push(b,c,rd16(b,c->es,(uint16_t)(c->di)));c->ip=0x0285u;break; /* push word ptr es:[di] */
        case 0x0285: push(b,c,c->cs);c->ip=0x0286u;break; /* push cs */
        case 0x0286: push(b,c,0x0289u);c->ip=0x02A5u;{int s=call_post_02a5(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0289u)return STATUS(TRANSFER);break; /* call 0x2a5 */
        case 0x0289: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFEE9u)));c->ip=0x028Du;break; /* push word ptr [bp - 0x117] */
        case 0x028D: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFEE7u)));c->ip=0x0291u;break; /* push word ptr [bp - 0x119] */
        case 0x0291: push(b,c,rd16(b,c->ss,(uint16_t)(c->bp+0xFEEDu)));c->ip=0x0295u;break; /* push word ptr [bp - 0x113] */
        case 0x0295: push(b,c,c->cs);push(b,c,0x029Au);c->cs=rd16(b,c->cs,0x0298u);c->ip=0x0254u;{int s=call_freemem_0254(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x029Au)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x254 */
        case 0x029A: push(b,c,c->cs);push(b,c,0x029Fu);c->cs=rd16(b,c->cs,0x029Du);c->ip=0x0104u;{int s=call_idle_0104(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x029Fu)return STATUS(TRANSFER);break; /* lcall 0x899, 0x104 */
        case 0x029F: c->sp=(uint16_t)(c->bp);c->ip=0x02A1u;break; /* mov sp, bp */
        case 0x02A1: c->bp=(uint16_t)(pop(b,c));c->ip=0x02A2u;break; /* pop bp */
        case 0x02A2: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+14u);return STATUS(OK);break; /* retf 0xe */
        default: return STATUS(TRANSFER);
        }
    }
}
static int call_load_0111(uint8_t *b, pr_cpu_t *c, pr_run *r) { r->d->calls += 1u; return (int)run_0111(b, c, r); }

static int plain_segment(uint16_t s) { return s <= 0x9000u || s >= 0xB000u; }

pr_u40c_003b_status pr_u40c_symbols_003b_cpu(uint8_t *b, size_t ram_size, pr_u40c_003b_cpu *c,
                                             const pr_u40c_003b_env *env, pr_u40c_003b_diagnostic *d)
{
    pr_u40c_003b_diagnostic fallback;
    pr_run run, *dg = &run;
    uint16_t caller;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x003Bu ||
        c->sp < PR_U40C_003B_SP_MIN || c->sp > 0xFFF8u ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1; run.d->service = -1; run.d->release.freemem_status = -1;
    run.d->post.move_status = -1;
    caller = c->cs;
    for (;;) {
        switch (c->ip) {
        case 0x003B: push(b,c,c->bp);c->ip=0x003Cu;break; /* push bp */
        case 0x003C: c->bp=(uint16_t)(c->sp);c->ip=0x003Eu;break; /* mov bp, sp */
        case 0x003E: c->sp=(uint16_t)(arith(c,c->sp,0x0108u,0u,16u,1u));c->ip=0x0042u;break; /* sub sp, 0x108 */
        case 0x0042: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x0045u;break; /* mov al, byte ptr [bp + 6] */
        case 0x0045: push(b,c,c->ax);c->ip=0x0046u;break; /* push ax */
        case 0x0046: c->di=(uint16_t)(0x0000u);c->ip=0x0049u;break; /* mov di, 0 */
        case 0x0049: push(b,c,c->cs);c->ip=0x004Au;break; /* push cs */
        case 0x004A: push(b,c,c->di);c->ip=0x004Bu;break; /* push di */
        case 0x004B: push(b,c,c->cs);push(b,c,0x0050u);c->cs=rd16(b,c->cs,0x004Eu);c->ip=0x0DC0u;{int s=call_set_in_0dc0(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0050u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xdc0 */
        case 0x0050: if(!(c->flags&0x40u)){c->ip=0x0055u;}else c->ip=0x0052u;break; /* jne 0x55 */
        case 0x0052: c->ip=0x0134u;break; /* jmp 0x134 */
        case 0x0055: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ds,(uint16_t)(0x5376u))));c->ip=0x0058u;break; /* mov al, byte ptr [0x5376] */
        case 0x0058: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x005Au;break; /* xor ah, ah */
        case 0x005A: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x005Cu;break; /* xor dx, dx */
        case 0x005C: push(b,c,c->dx);c->ip=0x005Du;break; /* push dx */
        case 0x005D: push(b,c,c->ax);c->ip=0x005Eu;break; /* push ax */
        case 0x005E: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0060u;break; /* xor ax, ax */
        case 0x0060: push(b,c,c->ax);c->ip=0x0061u;break; /* push ax */
        case 0x0061: c->di=(uint16_t)(c->bp+0xFFFEu);c->ip=0x0064u;break; /* lea di, [bp - 2] */
        case 0x0064: push(b,c,c->ss);c->ip=0x0065u;break; /* push ss */
        case 0x0065: push(b,c,c->di);c->ip=0x0066u;break; /* push di */
        case 0x0066: c->ax=(uint16_t)(0x0001u);c->ip=0x0069u;break; /* mov ax, 1 */
        case 0x0069: push(b,c,c->ax);c->ip=0x006Au;break; /* push ax */
        case 0x006A: push(b,c,c->cs);push(b,c,0x006Fu);c->cs=rd16(b,c->cs,0x006Du);c->ip=0x1366u;{int s=call_str_1366(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x006Fu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1366 */
        case 0x006F: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x0072u;break; /* mov al, byte ptr [bp + 8] */
        case 0x0072: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x0074u;break; /* xor ah, ah */
        case 0x0074: c->dx=(uint16_t)(logic(c,(uint16_t)(c->dx^c->dx),16u));c->ip=0x0076u;break; /* xor dx, dx */
        case 0x0076: push(b,c,c->dx);c->ip=0x0077u;break; /* push dx */
        case 0x0077: push(b,c,c->ax);c->ip=0x0078u;break; /* push ax */
        case 0x0078: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x007Au;break; /* xor ax, ax */
        case 0x007A: push(b,c,c->ax);c->ip=0x007Bu;break; /* push ax */
        case 0x007B: c->di=(uint16_t)(c->bp+0xFFFAu);c->ip=0x007Eu;break; /* lea di, [bp - 6] */
        case 0x007E: push(b,c,c->ss);c->ip=0x007Fu;break; /* push ss */
        case 0x007F: push(b,c,c->di);c->ip=0x0080u;break; /* push di */
        case 0x0080: c->ax=(uint16_t)(0x0003u);c->ip=0x0083u;break; /* mov ax, 3 */
        case 0x0083: push(b,c,c->ax);c->ip=0x0084u;break; /* push ax */
        case 0x0084: push(b,c,c->cs);push(b,c,0x0089u);c->cs=rd16(b,c->cs,0x0087u);c->ip=0x1366u;{int s=call_str_1366(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0089u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x1366 */
        case 0x0089: c->di=(uint16_t)(c->bp+0xFEF8u);c->ip=0x008Du;break; /* lea di, [bp - 0x108] */
        case 0x008D: push(b,c,c->ss);c->ip=0x008Eu;break; /* push ss */
        case 0x008E: push(b,c,c->di);c->ip=0x008Fu;break; /* push di */
        case 0x008F: c->di=(uint16_t)(0x0020u);c->ip=0x0092u;break; /* mov di, 0x20 */
        case 0x0092: push(b,c,c->cs);c->ip=0x0093u;break; /* push cs */
        case 0x0093: push(b,c,c->di);c->ip=0x0094u;break; /* push di */
        case 0x0094: push(b,c,c->cs);push(b,c,0x0099u);c->cs=rd16(b,c->cs,0x0097u);c->ip=0x0B0Bu;{int s=call_strload_0b0b(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0099u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb0b */
        case 0x0099: c->di=(uint16_t)(c->bp+0xFFFEu);c->ip=0x009Cu;break; /* lea di, [bp - 2] */
        case 0x009C: push(b,c,c->ss);c->ip=0x009Du;break; /* push ss */
        case 0x009D: push(b,c,c->di);c->ip=0x009Eu;break; /* push di */
        case 0x009E: push(b,c,c->cs);push(b,c,0x00A3u);c->cs=rd16(b,c->cs,0x00A1u);c->ip=0x0B98u;{int s=call_strcat_0b98(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x00A3u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb98 */
        case 0x00A3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0008u))));c->ip=0x00A6u;break; /* mov al, byte ptr [bp + 8] */
        case 0x00A6: push(b,c,c->ax);c->ip=0x00A7u;break; /* push ax */
        case 0x00A7: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x01u));c->ip=0x00A9u;break; /* mov al, 1 */
        case 0x00A9: push(b,c,c->ax);c->ip=0x00AAu;break; /* push ax */
        case 0x00AA: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(0x0Du));c->ip=0x00ACu;break; /* mov al, 0xd */
        case 0x00AC: push(b,c,c->ax);c->ip=0x00ADu;break; /* push ax */
        case 0x00AD: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x00B0u;break; /* mov al, byte ptr [bp + 6] */
        case 0x00B0: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x00B2u;break; /* xor ah, ah */
        case 0x00B2: c->di=(uint16_t)(c->ax);c->ip=0x00B4u;break; /* mov di, ax */
        case 0x00B4: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x00B6u;break; /* shl di, 1 */
        case 0x00B6: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x00B8u;break; /* shl di, 1 */
        case 0x00B8: c->di=(uint16_t)(arith(c,c->di,0x5E3Au,0u,16u,0u));c->ip=0x00BCu;break; /* add di, 0x5e3a */
        case 0x00BC: push(b,c,c->ds);c->ip=0x00BDu;break; /* push ds */
        case 0x00BD: push(b,c,c->di);c->ip=0x00BEu;break; /* push di */
        case 0x00BE: push(b,c,c->cs);push(b,c,0x00C3u);c->cs=rd16(b,c->cs,0x00C1u);c->ip=0x0111u;{int s=call_load_0111(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x00C3u)return STATUS(TRANSFER);break; /* lcall 0x464, 0x111 */
        case 0x00C3: c->ax=(uint16_t)((c->ax&0xFF00u)|(uint8_t)(rd8(b,c->ss,(uint16_t)(c->bp+0x0006u))));c->ip=0x00C6u;break; /* mov al, byte ptr [bp + 6] */
        case 0x00C6: c->ax=(uint16_t)((c->ax&0x00FFu)|((uint16_t)(uint8_t)(logic(c,(uint16_t)((uint8_t)(c->ax>>8u)^(uint8_t)(c->ax>>8u)),8u))<<8u));c->ip=0x00C8u;break; /* xor ah, ah */
        case 0x00C8: c->di=(uint16_t)(c->ax);c->ip=0x00CAu;break; /* mov di, ax */
        case 0x00CA: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x00CCu;break; /* shl di, 1 */
        case 0x00CC: c->di=(uint16_t)(shift(c,c->di,(uint8_t)(0x01u),16u,0u));c->ip=0x00CEu;break; /* shl di, 1 */
        case 0x00CE: c->ax=(uint16_t)(rd16(b,c->ds,(uint16_t)(c->di+0x5E3Au)));c->ip=0x00D2u;break; /* mov ax, word ptr [di + 0x5e3a] */
        case 0x00D2: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax|rd16(b,c->ds,(uint16_t)(c->di+0x5E3Cu))),16u));c->ip=0x00D6u;break; /* or ax, word ptr [di + 0x5e3c] */
        case 0x00D6: if(!(c->flags&0x40u)){c->ip=0x012Fu;}else c->ip=0x00D8u;break; /* jne 0x12f */
        case 0x00D8: push(b,c,c->cs);push(b,c,0x00DDu);c->cs=rd16(b,c->cs,0x00DBu);c->ip=0x00FFu;{int s=call_mode_00ff(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x00DDu)return STATUS(TRANSFER);break; /* lcall 0x464, 0xff */
        case 0x00DD: c->di=(uint16_t)(0x8608u);c->ip=0x00E0u;break; /* mov di, 0x8608 */
        case 0x00E0: push(b,c,c->ds);c->ip=0x00E1u;break; /* push ds */
        case 0x00E1: push(b,c,c->di);c->ip=0x00E2u;break; /* push di */
        case 0x00E2: c->di=(uint16_t)(c->bp+0xFEF8u);c->ip=0x00E6u;break; /* lea di, [bp - 0x108] */
        case 0x00E6: push(b,c,c->ss);c->ip=0x00E7u;break; /* push ss */
        case 0x00E7: push(b,c,c->di);c->ip=0x00E8u;break; /* push di */
        case 0x00E8: c->di=(uint16_t)(0x0025u);c->ip=0x00EBu;break; /* mov di, 0x25 */
        case 0x00EB: push(b,c,c->cs);c->ip=0x00ECu;break; /* push cs */
        case 0x00EC: push(b,c,c->di);c->ip=0x00EDu;break; /* push di */
        case 0x00ED: push(b,c,c->cs);push(b,c,0x00F2u);c->cs=rd16(b,c->cs,0x00F0u);c->ip=0x0B0Bu;{int s=call_strload_0b0b(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x00F2u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb0b */
        case 0x00F2: c->di=(uint16_t)(c->bp+0xFFFEu);c->ip=0x00F5u;break; /* lea di, [bp - 2] */
        case 0x00F5: push(b,c,c->ss);c->ip=0x00F6u;break; /* push ss */
        case 0x00F6: push(b,c,c->di);c->ip=0x00F7u;break; /* push di */
        case 0x00F7: push(b,c,c->cs);push(b,c,0x00FCu);c->cs=rd16(b,c->cs,0x00FAu);c->ip=0x0B98u;{int s=call_strcat_0b98(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x00FCu)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb98 */
        case 0x00FC: c->di=(uint16_t)(0x0039u);c->ip=0x00FFu;break; /* mov di, 0x39 */
        case 0x00FF: push(b,c,c->cs);c->ip=0x0100u;break; /* push cs */
        case 0x0100: push(b,c,c->di);c->ip=0x0101u;break; /* push di */
        case 0x0101: push(b,c,c->cs);push(b,c,0x0106u);c->cs=rd16(b,c->cs,0x0104u);c->ip=0x0B98u;{int s=call_strcat_0b98(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0106u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb98 */
        case 0x0106: c->di=(uint16_t)(c->bp+0xFFFAu);c->ip=0x0109u;break; /* lea di, [bp - 6] */
        case 0x0109: push(b,c,c->ss);c->ip=0x010Au;break; /* push ss */
        case 0x010A: push(b,c,c->di);c->ip=0x010Bu;break; /* push di */
        case 0x010B: push(b,c,c->cs);push(b,c,0x0110u);c->cs=rd16(b,c->cs,0x010Eu);c->ip=0x0B98u;{int s=call_strcat_0b98(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0110u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0xb98 */
        case 0x0110: c->ax=(uint16_t)(logic(c,(uint16_t)(c->ax^c->ax),16u));c->ip=0x0112u;break; /* xor ax, ax */
        case 0x0112: push(b,c,c->ax);c->ip=0x0113u;break; /* push ax */
        case 0x0113: push(b,c,c->cs);push(b,c,0x0118u);c->cs=rd16(b,c->cs,0x0116u);c->ip=0x0919u;{int s=call_write_0919(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0118u)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x919 */
        case 0x0118: push(b,c,c->cs);push(b,c,0x011Du);c->cs=rd16(b,c->cs,0x011Bu);c->ip=0x084Au;{int s=call_writeln_084a(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x011Du)return STATUS(TRANSFER);break; /* lcall 0xaf8, 0x84a */
        case 0x011D: push(b,c,c->cs);push(b,c,0x0122u);c->cs=rd16(b,c->cs,0x0120u);c->ip=0x0059u;{int s=call_readkey_0059(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0122u)return STATUS(TRANSFER);break; /* lcall 0x899, 0x59 */
        case 0x0122: wr8(b,c->ss,(uint16_t)(c->bp+0xFFF8u),(uint8_t)((uint8_t)c->ax));c->ip=0x0125u;break; /* mov byte ptr [bp - 8], al */
        case 0x0125: push(b,c,c->cs);push(b,c,0x012Au);c->cs=rd16(b,c->cs,0x0128u);c->ip=0x00FFu;{int s=call_mode_00ff(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x012Au)return STATUS(TRANSFER);break; /* lcall 0x464, 0xff */
        case 0x012A: push(b,c,c->cs);push(b,c,0x012Fu);c->cs=rd16(b,c->cs,0x012Du);c->ip=0x0000u;{int s=call_quit_0000(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x012Fu)return STATUS(TRANSFER);break; /* lcall 0x899, 0 */
        case 0x012F: push(b,c,c->cs);push(b,c,0x0134u);c->cs=rd16(b,c->cs,0x0132u);c->ip=0x0104u;{int s=call_idle_0104(b,c,dg);if(s)return (pr_status_t)s;}if(c->cs!=caller||c->ip!=0x0134u)return STATUS(TRANSFER);break; /* lcall 0x899, 0x104 */
        case 0x0134: c->sp=(uint16_t)(c->bp);c->ip=0x0136u;break; /* mov sp, bp */
        case 0x0136: c->bp=(uint16_t)(pop(b,c));c->ip=0x0137u;break; /* pop bp */
        case 0x0137: c->ip=pop(b,c);c->cs=pop(b,c);c->sp=(uint16_t)(c->sp+4u);return STATUS(OK);break; /* retf 4 */
        default: return STATUS(TRANSFER);
        }
    }
}

pr_u40c_003b_status pr_r0464_ctor_248e_cpu(uint8_t *b, size_t ram_size, pr_u40c_003b_cpu *c, unsigned heap_steps,
                                           pr_u40c_003b_diagnostic *d)
{
    pr_u40c_003b_env env;
    pr_u40c_003b_diagnostic fallback;
    pr_run run;
    if (b == NULL || c == NULL || ram_size != RAM_SIZE || c->ip != 0x248Eu ||
        c->sp < PR_R0464_248E_SP_MIN || c->sp > 0xFFF0u ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    memset(&env, 0, sizeof env); env.heap_steps = heap_steps;
    run.env = &env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1; run.d->service = -1; run.d->release.freemem_status = -1;
    run.d->post.move_status = -1;
    return run_248e(b, c, &run);
}

pr_u40c_003b_status pr_r0464_load_0111_cpu(uint8_t *b, size_t ram_size, pr_u40c_003b_cpu *c,
                                           const pr_u40c_003b_env *env, pr_u40c_003b_diagnostic *d)
{
    pr_u40c_003b_diagnostic fallback;
    pr_run run;
    if (b == NULL || c == NULL || env == NULL || ram_size != RAM_SIZE || c->ip != 0x0111u ||
        c->sp < PR_R0464_0111_SP_MIN || c->sp > 0xFFEEu ||
        !plain_segment(c->cs) || !plain_segment(c->ds) || !plain_segment(c->ss))
        return STATUS(ARGUMENT);
    run.env = env; run.d = d != NULL ? d : &fallback;
    memset(run.d, 0, sizeof *run.d);
    run.d->status = -1; run.d->service = -1; run.d->release.freemem_status = -1;
    run.d->post.move_status = -1;
    return run_0111(b, c, &run);
}
