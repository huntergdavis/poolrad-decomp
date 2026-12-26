/* Helpers for routines written as readable C on 16-bit registers and flat RAM. */
#ifndef POOLRAD_DOS16_H
#define POOLRAD_DOS16_H

#include "poolrad/recovered/dos16_handlers.h"
#include <stdbool.h>

/* AF after a shift is undefined on the 8086. The project's rule is 1, as DOSBox-X
 * leaves it. The checker builds with 0, as Unicorn leaves it. */
#ifndef DOS16_SHIFT_AF
#define DOS16_SHIFT_AF 1
#endif

typedef pr_dos16_cpu cpu;
typedef struct {
    uint8_t *ram;
    pr_dos16_call call;
    void *context;
    pr_dos16_status status;
} machine;

/* memory: seg:off, with off wrapping at 16 bits; words are little-endian */
static inline size_t dos16_at(uint16_t seg, uint16_t off)
{
    return (((size_t)seg << 4) + off) & (PR_DOS16_RAM_SIZE - 1u);
}
static inline uint8_t rd8(machine *m, uint16_t seg, uint16_t off) { return m->ram[dos16_at(seg, off)]; }
static inline void wr8(machine *m, uint16_t seg, uint16_t off, uint8_t v) { m->ram[dos16_at(seg, off)] = v; }
static inline uint16_t rd16(machine *m, uint16_t seg, uint16_t off)
{
    return (uint16_t)(rd8(m, seg, off) | rd8(m, seg, (uint16_t)(off + 1u)) << 8);
}
static inline void wr16(machine *m, uint16_t seg, uint16_t off, uint16_t v)
{
    wr8(m, seg, off, (uint8_t)v);
    wr8(m, seg, (uint16_t)(off + 1u), (uint8_t)(v >> 8));
}
/* LES: sets ES from seg:off+2 and returns the word at seg:off */
static inline uint16_t les(machine *m, cpu *c, uint16_t seg, uint16_t off)
{
    uint16_t value = rd16(m, seg, off);
    c->es = rd16(m, seg, (uint16_t)(off + 2u));
    return value;
}

/* stack */
static inline void push16(machine *m, cpu *c, uint16_t v)
{
    c->sp = (uint16_t)(c->sp - 2u);
    wr16(m, c->ss, c->sp, v);
}
static inline uint16_t pop16(machine *m, cpu *c)
{
    uint16_t value = rd16(m, c->ss, c->sp);
    c->sp = (uint16_t)(c->sp + 2u);
    return value;
}

/* byte registers */
static inline uint8_t get_al(const cpu *c) { return (uint8_t)c->ax; }
static inline uint8_t get_ah(const cpu *c) { return (uint8_t)(c->ax >> 8); }
static inline uint8_t get_cl(const cpu *c) { return (uint8_t)c->cx; }
static inline uint8_t get_dl(const cpu *c) { return (uint8_t)c->dx; }
static inline uint8_t get_bl(const cpu *c) { return (uint8_t)c->bx; }
static inline void set_al(cpu *c, uint8_t v) { c->ax = (uint16_t)((c->ax & 0xFF00u) | v); }
static inline void set_ah(cpu *c, uint8_t v) { c->ax = (uint16_t)((c->ax & 0x00FFu) | v << 8); }
static inline void set_cl(cpu *c, uint8_t v) { c->cx = (uint16_t)((c->cx & 0xFF00u) | v); }
static inline void set_dl(cpu *c, uint8_t v) { c->dx = (uint16_t)((c->dx & 0xFF00u) | v); }
static inline void set_bl(cpu *c, uint8_t v) { c->bx = (uint16_t)((c->bx & 0xFF00u) | v); }
/* CBW: AX = AL sign-extended; FLAGS kept */
static inline void cbw(cpu *c) { c->ax = (uint16_t)((c->ax & 0xFFu) | ((c->ax & 0x80u) ? 0xFF00u : 0u)); }
/* CWD: DX = 0 or FFFFh from the sign of AX; FLAGS kept */
static inline void cwd(cpu *c) { c->dx = (c->ax & 0x8000u) ? 0xFFFFu : 0u; }

/* arithmetic: each returns the result and sets CF, PF, AF, ZF, SF and OF like the instruction */
static inline void dos16_flags(cpu *c, uint32_t result, uint32_t sign, bool cf, bool af, bool of)
{
    uint8_t p = (uint8_t)result;
    p ^= (uint8_t)(p >> 4);
    p ^= (uint8_t)(p >> 2);
    p ^= (uint8_t)(p >> 1);
    c->flags = (uint16_t)((c->flags & ~0x08D5u) | (cf ? 0x01u : 0u) | ((p & 1u) ? 0u : 0x04u) |
                          (af ? 0x10u : 0u) | (result ? 0u : 0x40u) |
                          ((result & sign) ? 0x80u : 0u) | (of ? 0x800u : 0u));
}
static inline uint32_t dos16_add(cpu *c, uint32_t a, uint32_t b, uint32_t mask)
{
    uint32_t wide = a + b, r = wide & mask, sign = (mask + 1u) >> 1;
    dos16_flags(c, r, sign, wide > mask, ((a ^ b ^ r) & 0x10u) != 0u, (~(a ^ b) & (a ^ r) & sign) != 0u);
    return r;
}
static inline uint32_t dos16_sub(cpu *c, uint32_t a, uint32_t b, uint32_t mask)
{
    uint32_t r = (a - b) & mask, sign = (mask + 1u) >> 1;
    dos16_flags(c, r, sign, a < b, ((a ^ b ^ r) & 0x10u) != 0u, ((a ^ b) & (a ^ r) & sign) != 0u);
    return r;
}
static inline uint32_t dos16_logic(cpu *c, uint32_t r, uint32_t mask)
{
    dos16_flags(c, r, (mask + 1u) >> 1, false, false, false);
    return r;
}
static inline uint16_t add16(cpu *c, uint16_t a, uint16_t b) { return (uint16_t)dos16_add(c, a, b, 0xFFFFu); }
static inline uint8_t add8(cpu *c, uint8_t a, uint8_t b) { return (uint8_t)dos16_add(c, a, b, 0xFFu); }
static inline uint16_t adc16(cpu *c, uint16_t a, uint16_t b) /* a + b + CF */
{
    uint32_t wide = (uint32_t)a + b + (c->flags & 1u), r = wide & 0xFFFFu;
    dos16_flags(c, r, 0x8000u, wide > 0xFFFFu, ((a ^ b ^ r) & 0x10u) != 0u, (~(a ^ b) & (a ^ r) & 0x8000u) != 0u);
    return (uint16_t)r;
}
static inline uint8_t sub8(cpu *c, uint8_t a, uint8_t b) { return (uint8_t)dos16_sub(c, a, b, 0xFFu); }
static inline uint16_t sub16(cpu *c, uint16_t a, uint16_t b) { return (uint16_t)dos16_sub(c, a, b, 0xFFFFu); }
static inline uint16_t sbb16(cpu *c, uint16_t a, uint16_t b) /* a - b - CF */
{
    uint32_t take = (uint32_t)b + (c->flags & 1u), r = (a - take) & 0xFFFFu;
    dos16_flags(c, r, 0x8000u, a < take, ((a ^ b ^ r) & 0x10u) != 0u, ((a ^ b) & (a ^ r) & 0x8000u) != 0u);
    return (uint16_t)r;
}
static inline uint8_t and8(cpu *c, uint8_t a, uint8_t b) { return (uint8_t)dos16_logic(c, a & b, 0xFFu); }
static inline uint16_t and16(cpu *c, uint16_t a, uint16_t b) { return (uint16_t)dos16_logic(c, a & b, 0xFFFFu); }
static inline uint8_t or8(cpu *c, uint8_t a, uint8_t b) { return (uint8_t)dos16_logic(c, a | b, 0xFFu); }
static inline uint16_t or16(cpu *c, uint16_t a, uint16_t b) { return (uint16_t)dos16_logic(c, a | b, 0xFFFFu); }
static inline uint8_t xor8(cpu *c, uint8_t a, uint8_t b) { return (uint8_t)dos16_logic(c, a ^ b, 0xFFu); }
static inline uint16_t xor16(cpu *c, uint16_t a, uint16_t b) { return (uint16_t)dos16_logic(c, a ^ b, 0xFFFFu); }
/* CMP: only FLAGS change */
static inline void cmp8(cpu *c, uint8_t a, uint8_t b) { (void)dos16_sub(c, a, b, 0xFFu); }
static inline void cmp16(cpu *c, uint16_t a, uint16_t b) { (void)dos16_sub(c, a, b, 0xFFFFu); }
static inline uint8_t inc8(cpu *c, uint8_t a) /* CF kept */
{
    uint16_t cf = c->flags & 1u;
    uint8_t r = (uint8_t)dos16_add(c, a, 1u, 0xFFu);
    c->flags = (uint16_t)((c->flags & ~1u) | cf);
    return r;
}
static inline uint16_t inc16(cpu *c, uint16_t a) /* CF kept */
{
    uint16_t cf = c->flags & 1u, r = add16(c, a, 1u);
    c->flags = (uint16_t)((c->flags & ~1u) | cf);
    return r;
}
static inline uint8_t dec8(cpu *c, uint8_t a) /* CF kept */
{
    uint16_t cf = c->flags & 1u;
    uint8_t r = sub8(c, a, 1u);
    c->flags = (uint16_t)((c->flags & ~1u) | cf);
    return r;
}
static inline uint16_t dec16(cpu *c, uint16_t a) /* CF kept */
{
    uint16_t cf = c->flags & 1u, r = sub16(c, a, 1u);
    c->flags = (uint16_t)((c->flags & ~1u) | cf);
    return r;
}
static inline uint16_t dos16_shift(cpu *c, uint16_t a, unsigned n, bool left)
{
    uint32_t before, r;
    bool carry;
    n &= 31u;
    if (n == 0u)
        return a;
    if (left) {
        before = n > 16u ? 0u : ((uint32_t)a << (n - 1u)) & 0xFFFFu; /* before the last one-bit step */
        r = (before << 1) & 0xFFFFu;
        carry = (before & 0x8000u) != 0u;
    } else {
        before = n > 16u ? 0u : (uint32_t)a >> (n - 1u);
        r = before >> 1;
        carry = (before & 1u) != 0u;
    }
    dos16_flags(c, r, 0x8000u, carry, DOS16_SHIFT_AF, ((before ^ r) & 0x8000u) != 0u);
    return (uint16_t)r;
}
static inline uint16_t shl16(cpu *c, uint16_t a, unsigned n) { return dos16_shift(c, a, n, true); }
static inline uint16_t shr16(cpu *c, uint16_t a, unsigned n) { return dos16_shift(c, a, n, false); }
static inline uint8_t shr8(cpu *c, uint8_t a, unsigned n)
{
    uint32_t before, r;
    n &= 31u;
    if (n == 0u)
        return a;
    before = (uint32_t)a >> (n - 1u); /* before the last one-bit step */
    r = before >> 1;
    dos16_flags(c, r, 0x80u, (before & 1u) != 0u, DOS16_SHIFT_AF, ((before ^ r) & 0x80u) != 0u);
    return (uint8_t)r;
}
/* MUL word: DX:AX = AX * v. CF and OF say that DX is not 0. The 8086 leaves SF, ZF, AF
 * and PF undefined; here SF, ZF and PF follow AX and AF is 0, as in pr_vm_mul16. */
static inline void mul16(cpu *c, uint16_t v)
{
    uint32_t r = (uint32_t)c->ax * v;
    c->ax = (uint16_t)r;
    c->dx = (uint16_t)(r >> 16);
    dos16_flags(c, c->ax, 0x8000u, c->dx != 0u, false, c->dx != 0u);
}
/* DIV word: AX = DX:AX / v, DX = the rest. The 8086 leaves FLAGS undefined; here they are
 * kept. The divide error (v is 0, or DX is not below v) is not modelled: nothing changes. */
static inline void div16(cpu *c, uint16_t v)
{
    uint32_t a = (uint32_t)c->dx << 16 | c->ax;
    if (c->dx >= v)
        return;
    c->ax = (uint16_t)(a / v);
    c->dx = (uint16_t)(a % v);
}
/* IDIV word: signed DX:AX / v, rounded towards 0; DX = the rest, with the sign of DX:AX.
 * The 8086 leaves FLAGS undefined; here they are kept. The divide error (v is 0, or the
 * quotient does not fit in a signed word) is not modelled: nothing changes. The 8086 also
 * raises it for the quotient -8000h, which later processors and this function accept. */
static inline void idiv16(cpu *c, uint16_t v)
{
    const int64_t a = (int32_t)((uint32_t)c->dx << 16 | c->ax), d = (int16_t)v;
    if (d == 0 || a / d < -0x8000 || a / d > 0x7FFF)
        return;
    c->ax = (uint16_t)(a / d);
    c->dx = (uint16_t)(a % d);
}
static inline bool flag_z(const cpu *c) { return (c->flags & 0x40u) != 0u; }
static inline bool flag_c(const cpu *c) { return (c->flags & 1u) != 0u; }
static inline bool flag_s(const cpu *c) { return (c->flags & 0x80u) != 0u; }
static inline bool flag_o(const cpu *c) { return (c->flags & 0x800u) != 0u; }

/* RETF n */
static inline void retf(machine *m, cpu *c, uint16_t n)
{
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->sp = (uint16_t)(c->sp + n);
}

/* Outside calls. ret_ip is the offset after the call instruction. False means that
 * the callee did not come back, or came back without the caller's BP: the routine must
 * return at once and change nothing. The C relies on BP: it computes frame addresses once. */
static inline bool dos16_enter(machine *m, cpu *c, uint16_t seg, uint16_t off, uint16_t ret_ip, uint16_t new_cs)
{
    uint16_t caller_cs = c->cs, caller_bp = c->bp;
    push16(m, c, caller_cs);
    push16(m, c, ret_ip);
    c->cs = new_cs;
    c->ip = off;
    if (!m->call(m->context, seg, off, m->ram, c))
        m->status = PR_DOS16_CALL_ABORT;
    else if (c->cs != caller_cs || c->ip != ret_ip || c->bp != caller_bp)
        m->status = PR_DOS16_TRANSFER;
    return m->status == PR_DOS16_OK;
}
/* CALL FAR seg:off. The loaded segment word is the last word of the instruction. */
#define DOS16_CALL_FAR(seg, off)                                                              \
    static bool call_##seg##_##off(machine *m, cpu *c, uint16_t ret_ip)                       \
    {                                                                                         \
        return dos16_enter(m, c, 0x##seg, 0x##off, ret_ip, rd16(m, c->cs, (uint16_t)(ret_ip - 2u))); \
    }
/* PUSH CS and a near call: a far call inside the unit. */
#define DOS16_CALL_NEAR(off)                                                                  \
    static bool call_near_##off(machine *m, cpu *c, uint16_t ret_ip)                          \
    {                                                                                         \
        return dos16_enter(m, c, 0u, 0x##off, ret_ip, c->cs);                                 \
    }
/* A relocated segment word that is not part of a far call: read from the loaded code. */
static inline uint16_t dos16_seg(machine *m, cpu *c, uint16_t site) { return rd16(m, c->cs, site); }
/* LCALL [seg:at]: the far pointer is read at run time; the callback sees its segment and offset. */
static inline bool dos16_call_pointer(machine *m, cpu *c, uint16_t seg, uint16_t at, uint16_t ret_ip)
{
    uint16_t off = rd16(m, seg, at), target = rd16(m, seg, (uint16_t)(at + 2u));
    return dos16_enter(m, c, target, off, ret_ip, target);
}
/* CALL without PUSH CS: the callee ends in RET, so only the return offset is pushed. */
static inline bool dos16_enter_near(machine *m, cpu *c, uint16_t off, uint16_t ret_ip)
{
    uint16_t caller_cs = c->cs, caller_bp = c->bp;
    push16(m, c, ret_ip);
    c->ip = off;
    if (!m->call(m->context, 0u, off, m->ram, c))
        m->status = PR_DOS16_CALL_ABORT;
    else if (c->cs != caller_cs || c->ip != ret_ip || c->bp != caller_bp)
        m->status = PR_DOS16_TRANSFER;
    return m->status == PR_DOS16_OK;
}
#define DOS16_CALL_NEAR_RET(off)                                                              \
    static bool call_near_##off(machine *m, cpu *c, uint16_t ret_ip)                          \
    {                                                                                         \
        return dos16_enter_near(m, c, 0x##off, ret_ip);                                       \
    }
/* A far call that never comes back (the Turbo Pascal Halt). The routine returns right after it. */
static inline void dos16_call_noreturn(machine *m, cpu *c, uint16_t seg, uint16_t off, uint16_t ret_ip)
{
    uint16_t target = rd16(m, c->cs, (uint16_t)(ret_ip - 2u));
    push16(m, c, c->cs);
    push16(m, c, ret_ip);
    c->cs = target;
    c->ip = off;
    if (!m->call(m->context, seg, off, m->ram, c))
        m->status = PR_DOS16_CALL_ABORT;
}
/* IN, OUT and INT. site is the instruction's offset, next the one after it. The callee
 * sees CS:IP at the instruction and leaves IP at next, as the callee of a call leaves it
 * at the return address; it keeps CS and BP. */
static inline bool dos16_event(machine *m, cpu *c, uint16_t kind, uint16_t number, uint16_t site, uint16_t next)
{
    uint16_t caller_cs = c->cs, caller_bp = c->bp;
    c->ip = site;
    if (!m->call(m->context, kind, number, m->ram, c))
        m->status = PR_DOS16_CALL_ABORT;
    else if (c->cs != caller_cs || c->ip != next || c->bp != caller_bp)
        m->status = PR_DOS16_TRANSFER;
    return m->status == PR_DOS16_OK;
}
/* OUT port, AL */
static inline bool dos16_out8(machine *m, cpu *c, uint16_t port, uint16_t site, uint16_t next)
{
    return dos16_event(m, c, PR_DOS16_EVENT_OUT, port, site, next);
}
/* IN AL, port: the callee sets AL */
static inline bool dos16_in8(machine *m, cpu *c, uint16_t port, uint16_t site, uint16_t next)
{
    return dos16_event(m, c, PR_DOS16_EVENT_IN, port, site, next);
}
/* INT number. False when the routine must return: the callee refused, or the call ended the
 * program (INT 20h, INT 21h with AH=00h or 4Ch), after which nothing runs. */
static inline bool dos16_int(machine *m, cpu *c, uint16_t number, uint16_t site, uint16_t next)
{
    bool ends = number == 0x20u || (number == 0x21u && (get_ah(c) == 0x00u || get_ah(c) == 0x4Cu));
    if (!ends)
        return dos16_event(m, c, PR_DOS16_EVENT_INT, number, site, next);
    if (dos16_event(m, c, PR_DOS16_EVENT_INT, number, site, next))
        c->ip = site;                   /* nothing runs behind it: CS:IP stays at the instruction */
    return false;
}
/* JMP FAR [seg:at], the routine's last act: CS:IP is the target and the routine returns at once. */
static inline void dos16_jmp_far(machine *m, cpu *c, uint16_t seg, uint16_t at, uint16_t site)
{
    uint16_t off = rd16(m, seg, at), target = rd16(m, seg, (uint16_t)(at + 2u));
    c->ip = off;
    c->cs = target;
    if (!m->call(m->context, PR_DOS16_EVENT_JUMP, site, m->ram, c))
        m->status = PR_DOS16_CALL_ABORT;
}
/* RET n */
static inline void retn(machine *m, cpu *c, uint16_t n)
{
    c->ip = pop16(m, c);
    c->sp = (uint16_t)(c->sp + n);
}
static inline void iret(machine *m, cpu *c)
{
    c->ip = pop16(m, c);
    c->cs = pop16(m, c);
    c->flags = pop16(m, c);
}
/* The public function around a routine. */
#define DOS16_HANDLER(name, entry, routine)                                                   \
    pr_dos16_status name(uint8_t *ram, size_t ram_size, pr_dos16_cpu *state,                  \
                         pr_dos16_call call, void *context)                                   \
    {                                                                                         \
        machine m = {ram, call, context, PR_DOS16_OK};                                        \
        if (!ram || !state || !call || ram_size != PR_DOS16_RAM_SIZE || state->ip != (entry)) \
            return PR_DOS16_ARGUMENT;                                                         \
        routine(&m, state);                                                                   \
        return m.status;                                                                      \
    }

#endif
