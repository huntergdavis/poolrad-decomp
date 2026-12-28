/* SUPERSEDED for OVL_0086_1040 by src/game/spells/dispatch_curse_notice_with_active_record_predicate.c; kept for its own tests and audits. */ /* GAME.OVR U86 [1040,106B); docs/re/U86_CURSE_1040_CPU.md. */
#include "poolrad/recovered/overlay_u86_curse_1040_cpu.h"

#include "poolrad/recovered/resident_00ba_zero_test_23b7_cpu.h"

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

static uint16_t subtract_flags(pr_u86_1040_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_1040_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_1040_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static pr_u86_1040_status test_active_member(uint8_t *ram, size_t ram_size,
                                             pr_u86_1040_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x104Eu);
    pr_res_23b7_cpu inner;
    pr_res_23b7_status status;

    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x5D94u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x5D92u)));

    cpu->ip = 0x104Eu;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != 0x23B7u)
        return PR_U86_1040_CODE;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, 0x1053u);
    cpu->cs = word_at(ram, (at + 3u) & MASK);
    cpu->ip = 0x23B7u;

    _Static_assert(sizeof(inner) == sizeof(*cpu), "raw CPU state size");
    memcpy(&inner, cpu, sizeof(inner));
    status = pr_res_00ba_zero_test_23b7_cpu(ram, ram_size, &inner);
    memcpy(cpu, &inner, sizeof(inner));
    if (status == PR_RES_23B7_ARGUMENT)
        return PR_U86_1040_CALLEE_STOP;
    if (status == PR_RES_23B7_TRANSFER || cpu->cs != caller || cpu->ip != 0x1053u)
        return PR_U86_1040_TRANSFER;
    return PR_U86_1040_RETURNED;
}

static pr_u86_1040_status load_message(uint8_t *ram, size_t ram_size,
                                       pr_u86_1040_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x105Eu);
    uint16_t segment;

    cpu->di = (uint16_t)(cpu->bp - 0x0Au);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x1036u;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);

    cpu->ip = 0x105Eu;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != 0x0B0Bu)
        return PR_U86_1040_CODE;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(ram, cpu, caller);
    push_word(ram, cpu, 0x1063u);
    cpu->cs = segment;
    cpu->ip = 0x0B0Bu;
    if (pr_system_strload_0b0b(ram, ram_size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_1040_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x1063u ? PR_U86_1040_RETURNED : PR_U86_1040_TRANSFER;
}

pr_u86_1040_status pr_u86_curse_1040_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_1040_cpu *cpu,
    pr_u86_1040_host host, void *context)
{
    pr_u86_1040_status status;
    uint16_t caller, ret_ip, ret_cs;
    size_t site;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x1040u || cpu->sp < 0x0020u || cpu->sp > 0xFFFCu)
        return PR_U86_1040_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x0Au, 0xFFFFu, 0x8000u);

    status = test_active_member(ram, ram_size, cpu);
    if (status != PR_U86_1040_RETURNED)
        return status;
    push_word(ram, cpu, cpu->ax);
    status = load_message(ram, ram_size, cpu);
    if (status != PR_U86_1040_RETURNED)
        return status;

    caller = cpu->cs;
    push_word(ram, cpu, caller);
    cpu->ip = 0x1064u;
    site = physical(caller, cpu->ip);
    if (ram[site] != 0xE8u || word_at(ram, (site + 1u) & MASK) != 0xFEE8u)
        return PR_U86_1040_CODE;
    push_word(ram, cpu, 0x1067u);
    cpu->ip = 0x0F4Fu;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_1040_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x1067u)
        return PR_U86_1040_TRANSFER;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ret_ip = pop_word(ram, cpu);
    ret_cs = pop_word(ram, cpu);
    cpu->ip = ret_ip;
    cpu->cs = ret_cs;
    return PR_U86_1040_RETURNED;
}
