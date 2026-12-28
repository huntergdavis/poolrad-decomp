/* SUPERSEDED for OVL_0086_1190 by src/game/spells/dispatch_spell_worker_with_26c2_result_and_empty_notice.c; kept for its own tests and audits. */ /* GAME.OVR U86 [1190,11C4); docs/re/U86_BURNING_HANDS_1190_CPU.md. */
#include "poolrad/recovered/overlay_u86_burning_hands_1190_cpu.h"

#include "poolrad/recovered/resident_00ba_class_value_26c2_cpu.h"

#include <string.h>

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_1190_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_1190_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_1190_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static pr_u86_1190_status class_value(uint8_t *ram, size_t ram_size,
                                             pr_u86_1190_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x11A4u);
    pr_res_26c2_cpu inner;
    pr_res_26c2_status status;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | ram[physical(cpu->ds, 0x681Bu)]);
    push_word(ram, cpu, cpu->ax);

    cpu->ip = 0x11A4u;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != 0x26C2u)
        return PR_U86_1190_CODE;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, 0x11A9u);
    cpu->cs = word_at(ram, (at + 3u) & MASK);
    cpu->ip = 0x26C2u;

    _Static_assert(sizeof(inner) == sizeof(*cpu), "raw CPU state size");
    memcpy(&inner, cpu, sizeof(inner));
    status = pr_res_00ba_26c2_cpu(ram, ram_size, &inner);
    memcpy(cpu, &inner, sizeof(inner));
    if (status == PR_RES_26C2_ARGUMENT)
        return PR_U86_1190_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x11A9u)
        return PR_U86_1190_TRANSFER;
    return PR_U86_1190_RETURNED;
}

static pr_u86_1190_status load_message(uint8_t *ram, size_t ram_size,
                                       pr_u86_1190_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x11B7u);
    uint16_t segment;

    cpu->di = (uint16_t)(cpu->bp - 1u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x118Fu;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);

    cpu->ip = 0x11B7u;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != 0x0B0Bu)
        return PR_U86_1190_CODE;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(ram, cpu, caller);
    push_word(ram, cpu, 0x11BCu);
    cpu->cs = segment;
    cpu->ip = 0x0B0Bu;
    if (pr_system_strload_0b0b(ram, ram_size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_1190_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x11BCu ? PR_U86_1190_RETURNED : PR_U86_1190_TRANSFER;
}

pr_u86_1190_status pr_u86_burning_hands_1190_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_1190_cpu *cpu,
    pr_u86_1190_host host, void *context)
{
    pr_u86_1190_status status;
    uint16_t caller, ret_ip, ret_cs;
    size_t site;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x1190u || cpu->sp < 0x0020u || cpu->sp > 0xFFFCu)
        return PR_U86_1190_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 2u, 0xFFFFu, 0x8000u);

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | ram[physical(cpu->ds, 0x681Bu)]);
    push_word(ram, cpu, cpu->ax);
    cpu->ax &= 0xFF00u;
    push_word(ram, cpu, cpu->ax);
    push_word(ram, cpu, cpu->ax);
    status = class_value(ram, ram_size, cpu);
    if (status != PR_U86_1190_RETURNED)
        return status;
    push_word(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 9u);
    push_word(ram, cpu, cpu->ax);
    status = load_message(ram, ram_size, cpu);
    if (status != PR_U86_1190_RETURNED)
        return status;

    caller = cpu->cs;
    push_word(ram, cpu, caller);
    cpu->ip = 0x11BDu;
    site = physical(caller, cpu->ip);
    if (ram[site] != 0xE8u || word_at(ram, (site + 1u) & MASK) != 0xF703u)
        return PR_U86_1190_CODE;
    push_word(ram, cpu, 0x11C0u);
    cpu->ip = 0x08c3u;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_1190_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x11C0u)
        return PR_U86_1190_TRANSFER;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ret_ip = pop_word(ram, cpu);
    ret_cs = pop_word(ram, cpu);
    cpu->ip = ret_ip;
    cpu->cs = ret_cs;
    return PR_U86_1190_RETURNED;
}
