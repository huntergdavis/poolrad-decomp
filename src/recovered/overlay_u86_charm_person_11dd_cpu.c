/* GAME.OVR U86 [11DD,1299); docs/re/U86_CHARM_PERSON_11DD_CPU.md. */
#include "poolrad/recovered/overlay_u86_charm_person_11dd_cpu.h"

#include <string.h>

#include "poolrad/recovered/resident_00ba_class_value_26c2_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_11dd_cpu *cpu, uint16_t left, uint16_t right,
                               uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if (left < right) flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & sign) != 0u) flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static void push_word(uint8_t *ram, pr_u86_11dd_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_11dd_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far(uint8_t *ram, pr_u86_11dd_cpu *cpu, uint16_t site, uint16_t ip)
{
    const size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != ip)
        return 0;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(ram, cpu, cpu->cs);
    push_word(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = ip;
    return 1;
}

static int test_al(pr_u86_11dd_cpu *cpu)
{
    const uint8_t al = (uint8_t)cpu->ax;

    /* OR AL,AL uses the same SZP as subtracting zero and clears CF/OF.
     * The pinned stored logic flag convention clears AF. */
    subtract_flags(cpu, al, 0u, 0xFFu, 0x80u);
    return al != 0u;
}


static void push_byte_argument(uint8_t *ram, pr_u86_11dd_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static pr_u86_11dd_status call_host(
    uint8_t *ram, size_t size, pr_u86_11dd_cpu *cpu,
    uint16_t site, uint16_t target, pr_u86_11dd_boundary boundary,
    pr_u86_11dd_host host, void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far(ram, cpu, site, target))
        return PR_U86_11DD_CODE;
    if (!host || host(context, boundary, ram, size, cpu))
        return PR_U86_11DD_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_11DD_RETURNED : PR_U86_11DD_TRANSFER;
}



static size_t local(const pr_u86_11dd_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static size_t global(const pr_u86_11dd_cpu *cpu, uint16_t offset)
{
    return physical(cpu->ds, offset);
}

static void store_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static size_t target_field(const uint8_t *ram, pr_u86_11dd_cpu *cpu, uint16_t field)
{
    const size_t pointer = local(cpu, 8u);

    cpu->di = word_at(ram, pointer);
    cpu->es = word_at(ram, (pointer + 2u) & MASK);
    return physical(cpu->es, (uint16_t)(cpu->di + field));
}

static void push_target(uint8_t *ram, pr_u86_11dd_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, local(cpu, 6u)));
    push_word(ram, cpu, word_at(ram, local(cpu, 8u)));
}

static void set_result_flags(pr_u86_11dd_cpu *cpu, uint16_t value,
                             uint16_t sign, uint16_t arithmetic)
{
    uint8_t parity = (uint8_t)value;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u)
        arithmetic |= 0x0004u;
    if (value == 0u)
        arithmetic |= 0x0040u;
    if ((value & sign) != 0u)
        arithmetic |= 0x0080u;
    cpu->flags = (uint16_t)((cpu->flags & ~0x08D5u) | arithmetic);
}


static pr_u86_11dd_status load_message(
    uint8_t *ram, size_t size, pr_u86_11dd_cpu *cpu,
    uint16_t distance, uint16_t literal, uint16_t site)
{
    const uint16_t caller = cpu->cs;

    cpu->di = (uint16_t)(cpu->bp - distance);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = literal;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far(ram, cpu, site, 0x0B0Bu))
        return PR_U86_11DD_CODE;
    if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_11DD_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_11DD_RETURNED : PR_U86_11DD_TRANSFER;
}

static pr_u86_11dd_status show_rejection(
    uint8_t *ram, size_t size, pr_u86_11dd_cpu *cpu, pr_u86_11dd_host host, void *context)
{
    pr_u86_11dd_status status;

    push_target(ram, cpu);
    status = load_message(ram, size, cpu, 22u, 0x11C4u, 0x1215u);
    if (status != PR_U86_11DD_RETURNED)
        return status;
    push_byte_argument(ram, cpu, 10u);
    push_byte_argument(ram, cpu, 1u);
    return call_host(ram, size, cpu, 0x1220u, 0x16ECu, PR_U86_11DD_DISPLAY, host, context);
}

static pr_u86_11dd_status class_value(uint8_t *ram, size_t size, pr_u86_11dd_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    pr_res_26c2_cpu inner;
    pr_res_26c2_status status;

    push_byte_argument(ram, cpu, ram[global(cpu, 0x681Bu)]);
    push_byte_argument(ram, cpu, ram[global(cpu, 0x681Bu)]);
    if (!enter_far(ram, cpu, 0x122Fu, 0x26C2u))
        return PR_U86_11DD_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (class value)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_res_00ba_26c2_cpu(ram, size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    if (status != PR_RES_26C2_OK)
        return PR_U86_11DD_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x1234u
        ? PR_U86_11DD_RETURNED : PR_U86_11DD_TRANSFER;
}

static void push_magnitude(uint8_t *ram, pr_u86_11dd_cpu *cpu)
{
    const size_t caster = global(cpu, 0x5D92u);
    uint8_t level;
    uint16_t shifted, sum, arithmetic;
    uint32_t wide;

    cpu->dx = (uint8_t)cpu->ax;
    cpu->di = word_at(ram, caster);
    cpu->es = word_at(ram, (caster + 2u) & MASK);
    level = ram[physical(cpu->es, (uint16_t)(cpu->di + 0x10Eu))];
    shifted = (uint16_t)(((int)level - (level >= 128u ? 256 : 0)) * 128);
    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 7u);
    wide = (uint32_t)shifted + cpu->dx;
    sum = (uint16_t)wide;
    arithmetic = (uint16_t)((wide >> 16u) | ((shifted ^ cpu->dx ^ sum) & 0x10u) |
                            ((~(shifted ^ cpu->dx) & (shifted ^ sum) & 0x8000u) >> 4u));
    set_result_flags(cpu, sum, 0x8000u, arithmetic);
    cpu->ax = sum;
    push_word(ram, cpu, sum);
}

static pr_u86_11dd_status charm_target(
    uint8_t *ram, size_t size, pr_u86_11dd_cpu *cpu, pr_u86_11dd_host host, void *context)
{
    const uint16_t caller = cpu->cs;
    pr_u86_11dd_status status;
    size_t site;

    status = class_value(ram, size, cpu);
    if (status != PR_U86_11DD_RETURNED)
        return status;
    if (cpu->sp < 20u || cpu->bp < 19u)
        return PR_U86_11DD_FRAME;
    push_magnitude(ram, cpu);
    push_byte_argument(ram, cpu, 1u);
    push_byte_argument(ram, cpu, 0u);
    push_byte_argument(ram, cpu, 0u);
    status = load_message(ram, size, cpu, 19u, 0x11D2u, 0x125Cu);
    if (status != PR_U86_11DD_RETURNED)
        return status;

    push_word(ram, cpu, caller);
    cpu->ip = 0x1262u;
    site = physical(caller, cpu->ip);
    if (ram[site] != 0xE8u || word_at(ram, (site + 1u) & MASK) != 0xF65Eu)
        return PR_U86_11DD_CODE;
    push_word(ram, cpu, 0x1265u);
    cpu->ip = 0x08C3u;
    if (!host || host(context, PR_U86_11DD_WORKER, ram, size, cpu))
        return PR_U86_11DD_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x1265u)
        return PR_U86_11DD_TRANSFER;

    if (cpu->sp < 14u || cpu->bp < 8u)
        return PR_U86_11DD_FRAME;
    push_target(ram, cpu);
    push_byte_argument(ram, cpu, 0x0Bu);
    cpu->di = (uint16_t)(cpu->bp - 4u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    status = call_host(ram, size, cpu, 0x1273u, 0x2199u, PR_U86_11DD_LOOKUP, host, context);
    if (status != PR_U86_11DD_RETURNED || !test_al(cpu))
        return status;

    cpu->ip = 0x127Cu;
    if (cpu->sp < 16u || cpu->bp < 4u)
        return PR_U86_11DD_FRAME;
    push_byte_argument(ram, cpu, 0x0Bu);
    push_word(ram, cpu, word_at(ram, global(cpu, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, global(cpu, 0x6C95u)));
    push_word(ram, cpu, word_at(ram, local(cpu, 2u)));
    push_word(ram, cpu, word_at(ram, local(cpu, 4u)));
    push_byte_argument(ram, cpu, 0u);
    return call_host(ram, size, cpu, 0x1290u, 0x0025u, PR_U86_11DD_DISPATCH, host, context);
}

pr_u86_11dd_status pr_u86_charm_person_11dd_cpu(
    uint8_t *ram, size_t size, pr_u86_11dd_cpu *cpu, pr_u86_11dd_host host, void *context)
{
    pr_u86_11dd_status status;
    uint16_t ip;
    uint8_t field;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x11DDu ||
        cpu->sp < 0x0030u || cpu->sp > 0xFFFCu)
        return PR_U86_11DD_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 22u);
    cpu->ax = word_at(ram, global(cpu, 0x6C95u));
    cpu->dx = word_at(ram, global(cpu, 0x6C97u));
    store_word(ram, local(cpu, 8u), cpu->ax);
    store_word(ram, local(cpu, 6u), cpu->dx);
    field = ram[target_field(ram, cpu, 0x9Fu)];
    subtract_flags(cpu, field, 1u, 0xFFu, 0x80u);
    if (field <= 1u) {
        field = ram[target_field(ram, cpu, 0x6Cu)];
        subtract_flags(cpu, field, 1u, 0xFFu, 0x80u);
    }
    status = field > 1u ? show_rejection(ram, size, cpu, host, context)
                         : charm_target(ram, size, cpu, host, context);
    if (status != PR_U86_11DD_RETURNED)
        return status;

    cpu->ip = 0x1295u;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_11DD_FRAME;
    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    return PR_U86_11DD_RETURNED;
}
