/* SUPERSEDED for OVL_0086_13D8 by src/game/spells/add_2d4_to_target_byte_then_cap_at_19h.c; kept for its own tests and audits. */ /* GAME.OVR U86 [13D8,1438); docs/re/U86_FRIENDS_13D8_CPU.md. */
#include "poolrad/recovered/overlay_u86_friends_13d8_cpu.h"

#include <string.h>

#include "poolrad/recovered/overlay_u9e_entry8_fullstate_compose_0de3.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void set_result_flags(pr_u86_13d8_cpu *cpu, uint16_t value,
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

static void push_word(uint8_t *ram, pr_u86_13d8_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_13d8_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far_call(uint8_t *ram, pr_u86_13d8_cpu *cpu, uint16_t site,
                          uint16_t target)
{
    const size_t at = physical(cpu->cs, site);
    uint16_t segment;

    cpu->ip = site;
    if (ram[at] != 0x9Au || word_at(ram, (at + 1u) & MASK) != target)
        return 0;
    segment = word_at(ram, (at + 3u) & MASK);
    push_word(ram, cpu, cpu->cs);
    push_word(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = segment;
    cpu->ip = target;
    return 1;
}

static pr_u86_13d8_status roll_bonus(uint8_t *ram, size_t ram_size,
                                      pr_u86_13d8_cpu *cpu, unsigned max_random_calls)
{
    const uint16_t caller = cpu->cs;
    pr_u9e_entry8_compose_cpu roll_cpu;
    pr_u9e_entry8_compose_status result;
    size_t stub;

    if (!enter_far_call(ram, cpu, 0x13EFu, 0x0048u))
        return PR_U86_13D8_CODE;
    stub = physical(cpu->cs, cpu->ip);
    if (ram[stub] != 0xEAu || word_at(ram, (stub + 1u) & MASK) != 0x0DE3u)
        return PR_U86_13D8_DISPATCH_STOP;
    cpu->cs = word_at(ram, (stub + 3u) & MASK);
    cpu->ip = 0x0DE3u;

    _Static_assert(sizeof(roll_cpu) == sizeof(*cpu), "CPU layout (U9E dice)");
    memcpy(&roll_cpu, cpu, sizeof roll_cpu);
    result = pr_u9e_entry8_fullstate_compose_0de3(ram, ram_size, &roll_cpu,
                                                  max_random_calls);
    memcpy(cpu, &roll_cpu, sizeof roll_cpu);
    if (result == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U86_13D8_ROLL_LIMIT;
    if (result == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
        result == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return PR_U86_13D8_TRANSFER;
    if (result != PR_U9E_ENTRY8_COMPOSE_RETURNED)
        return PR_U86_13D8_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x13F4u ? PR_U86_13D8_RETURNED : PR_U86_13D8_TRANSFER;
}


static size_t charisma_address(const uint8_t *ram, pr_u86_13d8_cpu *cpu)
{
    const size_t target = physical(cpu->ds, 0x6C95u);

    cpu->di = word_at(ram, target);
    cpu->es = word_at(ram, (target + 2u) & MASK);
    return physical(cpu->es, (uint16_t)(cpu->di + 0x15u));
}

static void push_byte_argument(uint8_t *ram, pr_u86_13d8_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

pr_u86_13d8_status pr_u86_friends_13d8_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_13d8_cpu *cpu, unsigned max_random_calls,
    pr_u86_13d8_host host, void *context)
{
    pr_u86_13d8_status status;
    uint16_t caller, before, after, arithmetic, ret_ip;
    uint8_t left, right, result;
    size_t address;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x13D8u || cpu->sp < 0x0034u || cpu->sp > 0xFFFCu)
        return PR_U86_13D8_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    before = cpu->sp;
    after = (uint16_t)(before - 14u);
    arithmetic = (uint16_t)(((before ^ 14u ^ after) & 0x10u) |
                 (((before ^ after) & (before ^ 14u) & 0x8000u) >> 4u));
    set_result_flags(cpu, after, 0x8000u, arithmetic);
    cpu->sp = after;

    address = charisma_address(ram, cpu);
    ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = ram[address];
    push_byte_argument(ram, cpu, 2u);
    push_byte_argument(ram, cpu, 4u);
    status = roll_bonus(ram, ram_size, cpu, max_random_calls);
    if (status != PR_U86_13D8_RETURNED)
        return status;

    address = charisma_address(ram, cpu);
    left = ram[address];
    right = (uint8_t)cpu->ax;
    after = (uint16_t)(left + right);
    ram[address] = (uint8_t)after;

    /* CMP overwrites every status flag written by ADD. */
    left = ram[charisma_address(ram, cpu)];
    result = (uint8_t)(left - 25u);
    arithmetic = (uint16_t)(((left ^ 25u ^ result) & 0x10u) |
                 (((left ^ 25u) & (left ^ result) & 0x80u) << 4u) |
                 (left < 25u ? 1u : 0u));
    set_result_flags(cpu, result, 0x80u, arithmetic);
    if (left > 25u)
        ram[charisma_address(ram, cpu)] = 25u;

    push_byte_argument(ram, cpu, ram[physical(cpu->ds, 0x681Bu)]);
    push_byte_argument(ram, cpu, ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))]);
    push_byte_argument(ram, cpu, 1u);
    push_byte_argument(ram, cpu, 0u);
    push_byte_argument(ram, cpu, 0u);

    caller = cpu->cs;
    cpu->di = (uint16_t)(cpu->bp - 13u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x13CCu;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far_call(ram, cpu, 0x142Bu, 0x0B0Bu))
        return PR_U86_13D8_CODE;
    if (pr_system_strload_0b0b(ram, ram_size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_13D8_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x1430u)
        return PR_U86_13D8_TRANSFER;

    push_word(ram, cpu, caller);
    cpu->ip = 0x1431u;
    address = physical(caller, cpu->ip);
    if (ram[address] != 0xE8u || word_at(ram, (address + 1u) & MASK) != 0xF48Fu)
        return PR_U86_13D8_CODE;
    push_word(ram, cpu, 0x1434u);
    cpu->ip = 0x08C3u;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_13D8_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x1434u)
        return PR_U86_13D8_TRANSFER;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_13D8_FRAME;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ret_ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ret_ip;
    return PR_U86_13D8_RETURNED;
}
