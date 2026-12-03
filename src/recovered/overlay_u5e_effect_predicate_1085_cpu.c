/* GAME.OVR U5E [1085,1130); docs/re/U5E_EFFECT_PREDICATE_1085_CPU.md. */
#include "poolrad/recovered/overlay_u5e_effect_predicate_1085_cpu.h"
#include "poolrad/recovered/overlay_u9e_sidecar_groups_02fa_cpu.h"

#define MASK (PR_U9E_0160_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void put_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static size_t local(const pr_u9e_0160_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static size_t field(const pr_u9e_0160_cpu *cpu, unsigned offset)
{
    return physical(cpu->es, (uint16_t)(cpu->di + offset));
}

static void load_far(const uint8_t *ram, pr_u9e_0160_cpu *cpu, size_t at)
{
    cpu->di = word_at(ram, at);
    cpu->es = word_at(ram, (at + 2u) & MASK);
}

static void load_actor_child(const uint8_t *ram, pr_u9e_0160_cpu *cpu)
{
    load_far(ram, cpu, local(cpu, 10));
    load_far(ram, cpu, field(cpu, 0x108u));
}

static void set_al(pr_u9e_0160_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
}

static uint16_t subtract_flags(pr_u9e_0160_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u9e_0160_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    put_word(ram, physical(cpu->ss, cpu->sp), value);
}

static int enter_group(uint8_t *ram, pr_u9e_0160_cpu *cpu, uint16_t site,
                       unsigned group, int member)
{
    size_t at;
    uint16_t segment;

    set_al(cpu, (uint8_t)group);
    push_word(ram, cpu, cpu->ax);
    push_word(ram, cpu, word_at(ram, local(cpu, member + 2)));
    push_word(ram, cpu, word_at(ram, local(cpu, member)));

    cpu->ip = site;
    at = physical(cpu->cs, site);
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != 0x002Fu)
        return 0;
    segment = word_at(ram, (at + 3u) & MASK);
    at = physical(segment, 0x002Fu);
    if (ram[at] != 0xEAu || word_at(ram, (at + 1u) & MASK) != 0x02FAu)
        return 0;
    segment = word_at(ram, (at + 3u) & MASK);

    push_word(ram, cpu, cpu->cs);
    push_word(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = 0x02FAu;
    return 1;
}

static pr_u9e_0160_status run_group(uint8_t *ram, size_t size, pr_u9e_0160_cpu *cpu,
                                   const pr_u9e_0160_layout *layout,
                                   const pr_u9e_0160_limits *limits,
                                   pr_u9e_0160_diagnostic *diagnostic,
                                   uint16_t site, unsigned group, int member)
{
    const uint16_t caller = cpu->cs;
    pr_u9e_0160_status status;

    if (!enter_group(ram, cpu, site, group, member))
        return PR_U9E_0160_CODE;
    status = pr_u9e_sidecar_groups_02fa_cpu(ram, size, cpu, layout, limits, diagnostic);
    if (status != PR_U9E_0160_OK)
        return status;
    if (cpu->cs != caller || cpu->ip != (uint16_t)(site + 5u))
        return PR_U9E_0160_TRANSFER;
    return PR_U9E_0160_OK;
}

pr_u9e_0160_status pr_u5e_effect_predicate_1085_cpu(
    uint8_t *ram, size_t size, pr_u9e_0160_cpu *cpu,
    const pr_u9e_0160_layout *layout, const pr_u9e_0160_limits *limits,
    pr_u9e_0160_diagnostic *diagnostic)
{
    pr_u9e_0160_status status;
    size_t at;

    if (diagnostic)
        *diagnostic = (pr_u9e_0160_diagnostic){.callee = -1};
    if (!ram || size != PR_U9E_0160_RAM_SIZE || !cpu || cpu->ip != 0x1085u ||
        !layout || !limits)
        return PR_U9E_0160_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 6u, 0xFFFFu, 0x8000u);
    ram[local(cpu, -1)] = 0u;
    cpu->ax = word_at(ram, local(cpu, 6)) | word_at(ram, local(cpu, 8));
    (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);

    if (cpu->ax != 0u) {
        cpu->ax = word_at(ram, local(cpu, 10));
        cpu->dx = word_at(ram, local(cpu, 12));
        if (subtract_flags(cpu, cpu->dx, word_at(ram, local(cpu, 8)),
                           0xFFFFu, 0x8000u) == 0u &&
            subtract_flags(cpu, cpu->ax, word_at(ram, local(cpu, 6)),
                           0xFFFFu, 0x8000u) == 0u) {
            ram[local(cpu, -1)] = 1u;
        } else {
            ram[physical(cpu->ds, 0x681Eu)] = 0u;
            status = run_group(ram, size, cpu, layout, limits, diagnostic, 0x10BEu, 1u, 6);
            if (status != PR_U9E_0160_OK)
                return status;

            const uint8_t first_result = ram[physical(cpu->ds, 0x681Eu)];
            (void)subtract_flags(cpu, first_result, 0u, 0xFFu, 0x80u);
            if (first_result == 0u) {
                load_actor_child(ram, cpu);
                cpu->ax = word_at(ram, field(cpu, 10u));
                cpu->dx = word_at(ram, field(cpu, 12u));
                put_word(ram, local(cpu, -5), cpu->ax);
                put_word(ram, local(cpu, -3), cpu->dx);
                cpu->ax = word_at(ram, local(cpu, 6));
                cpu->dx = word_at(ram, local(cpu, 8));
                load_actor_child(ram, cpu);
                put_word(ram, field(cpu, 10u), cpu->ax);
                put_word(ram, field(cpu, 12u), cpu->dx);

                status = run_group(ram, size, cpu, layout, limits, diagnostic, 0x10FFu, 0u, 10);
                if (status != PR_U9E_0160_OK)
                    return status;

                cpu->ax = word_at(ram, local(cpu, -5));
                cpu->dx = word_at(ram, local(cpu, -3));
                load_actor_child(ram, cpu);
                put_word(ram, field(cpu, 10u), cpu->ax);
                put_word(ram, field(cpu, 12u), cpu->dx);
            }

            const uint8_t result = ram[physical(cpu->ds, 0x681Eu)];
            (void)subtract_flags(cpu, result, 0u, 0xFFu, 0x80u);
            set_al(cpu, 0u);
            if (result == 0u) {
                /* CMP against zero cleared CF and AL=0 cannot carry on INC. */
                ++cpu->ax;
                (void)subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
            }
            ram[local(cpu, -1)] = (uint8_t)cpu->ax;
        }
    }

    set_al(cpu, ram[local(cpu, -1)]);
    cpu->sp = cpu->bp;
    cpu->bp = word_at(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    at = physical(cpu->ss, cpu->sp);
    cpu->ip = word_at(ram, at);
    cpu->cs = word_at(ram, (at + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 12u);
    return PR_U9E_0160_OK;
}
