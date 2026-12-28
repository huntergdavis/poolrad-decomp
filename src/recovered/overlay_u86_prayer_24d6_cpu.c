/* SUPERSEDED for OVL_0086_24D6 by src/game/spells/prayer_spell_wrapper.c; kept for its own tests and audits. */ /* GAME.OVR U86 [24D6,251E); docs/re/U86_PRAYER_24D6_CPU.md. */
#include "poolrad/recovered/overlay_u86_prayer_24d6_cpu.h"

#include <string.h>

#include "poolrad/recovered/resident_00ba_class_value_26c2_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)
typedef pr_system_leaf_cpu pr_cpu_t;

static size_t physical(uint16_t seg, uint16_t off) { return (((size_t)seg << 4u) + off) & MASK; }
static uint16_t word_at(uint8_t *b, size_t at) { return (uint16_t)(b[at] | ((uint16_t)b[(at + 1u) & MASK] << 8u)); }
static uint16_t rd16(uint8_t *b, uint16_t seg, uint16_t off) { return word_at(b, physical(seg, off)); }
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

static void load_al(pr_cpu_t *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
}

static int enter_far(uint8_t *ram, pr_cpu_t *cpu, uint16_t site, uint16_t target)
{
    const size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != target)
        return 0;
    segment = word_at(ram, (at + 3u) & MASK);
    push(ram, cpu, cpu->cs);
    push(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = target;
    return 1;
}

pr_u86_24d6_status pr_u86_prayer_24d6_cpu(
    uint8_t *ram, size_t size, pr_cpu_t *cpu, pr_u86_24d6_host host, void *context)
{
    pr_res_26c2_cpu value_cpu;
    pr_res_26c2_status value_status;
    uint16_t caller, ip, cs;
    uint8_t member_byte;
    size_t at;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x24D6u ||
        cpu->sp < 0x0024u || cpu->sp > 0xFFFCu)
        return PR_U86_24D6_ARGUMENT;

    caller = cpu->cs;
    push(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = arith(cpu, cpu->sp, 12u, 0u, 16u, 1u);
    load_al(cpu, ram[physical(cpu->ds, 0x681Bu)]);
    push(ram, cpu, cpu->ax);
    load_al(cpu, ram[physical(cpu->ds, 0x681Bu)]);
    push(ram, cpu, cpu->ax);
    if (!enter_far(ram, cpu, 0x24E4u, 0x26C2u))
        return PR_U86_24D6_CODE;
    _Static_assert(sizeof(value_cpu) == sizeof(*cpu), "CPU layout (class value)");
    memcpy(&value_cpu, cpu, sizeof value_cpu);
    value_status = pr_res_00ba_26c2_cpu(ram, size, &value_cpu);
    memcpy(cpu, &value_cpu, sizeof value_cpu);
    if (value_status != PR_RES_26C2_OK)
        return PR_U86_24D6_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x24E9u)
        return PR_U86_24D6_TRANSFER;

    cpu->ax = logic(cpu, (uint8_t)cpu->ax, 8u);
    cpu->dx = cpu->ax;
    at = physical(cpu->ds, 0x5D92u);
    cpu->di = word_at(ram, at);
    cpu->es = word_at(ram, (at + 2u) & MASK);
    member_byte = ram[physical(cpu->es, (uint16_t)(cpu->di + 0x010Eu))];
    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 4u);
    /* ADD replaces every arithmetic flag from SHL before observation. */
    cpu->ax = arith(cpu, (uint16_t)((member_byte < 128u ? (int)member_byte
                       : (int)member_byte - 256) * 16), cpu->dx, 0u, 16u, 0u);
    push(ram, cpu, cpu->ax);
    load_al(cpu, 0u);
    push(ram, cpu, cpu->ax);
    push(ram, cpu, cpu->ax);
    push(ram, cpu, cpu->ax);

    cpu->di = (uint16_t)(cpu->bp - 0x0Bu);
    push(ram, cpu, cpu->ss);
    push(ram, cpu, cpu->di);
    cpu->di = 0x24CBu;
    push(ram, cpu, cpu->cs);
    push(ram, cpu, cpu->di);
    if (!enter_far(ram, cpu, 0x2511u, 0x0B0Bu))
        return PR_U86_24D6_CODE;
    if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_24D6_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x2516u)
        return PR_U86_24D6_TRANSFER;

    push(ram, cpu, cpu->cs);
    cpu->ip = 0x2517u;
    at = physical(cpu->cs, cpu->ip);
    if (ram[at] != 0xE8u || word_at(ram, (at + 1u) & MASK) != 0xE3A9u)
        return PR_U86_24D6_CODE;
    push(ram, cpu, 0x251Au);
    cpu->ip = 0x08C3u;
    if (!host || host(context, ram, size, cpu))
        return PR_U86_24D6_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x251Au)
        return PR_U86_24D6_TRANSFER;

    cpu->sp = cpu->bp;
    cpu->bp = pop(ram, cpu);
    ip = pop(ram, cpu);
    cs = pop(ram, cpu);
    cpu->ip = ip;
    cpu->cs = cs;
    return PR_U86_24D6_RETURNED;
}
