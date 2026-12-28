/* SUPERSEDED for OVL_0086_1439 by src/game/spells/cast_magic_missile.c; kept for its own tests and audits. */ /* GAME.OVR U86 [1439,148D); docs/re/U86_MAGIC_MISSILE_1439_CPU.md. */
#include "poolrad/recovered/overlay_u86_magic_missile_1439_cpu.h"

#include <string.h>

#include "poolrad/recovered/overlay_u9e_entry9_roll_latch_0e2e.h"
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

static void set_result_flags(pr_u86_1439_cpu *cpu, uint16_t value,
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

static void push_word(uint8_t *ram, pr_u86_1439_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_1439_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far_call(uint8_t *ram, pr_u86_1439_cpu *cpu, uint16_t site,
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

static pr_u86_1439_status roll_magnitude(uint8_t *ram, size_t ram_size,
                                      pr_u86_1439_cpu *cpu, unsigned max_random_calls)
{
    const uint16_t caller = cpu->cs;
    pr_roll_chain_cpu roll_cpu;
    pr_roll_chain_status result;
    pr_roll_chain_diagnostic diagnostic;
    size_t stub;

    if (!enter_far_call(ram, cpu, 0x1460u, 0x004Du))
        return PR_U86_1439_CODE;
    stub = physical(cpu->cs, cpu->ip);
    if (ram[stub] != 0xEAu || word_at(ram, (stub + 1u) & MASK) != 0x0E2Eu)
        return PR_U86_1439_DISPATCH_STOP;
    cpu->cs = word_at(ram, (stub + 3u) & MASK);
    cpu->ip = 0x0E2Eu;

    _Static_assert(sizeof(roll_cpu) == sizeof(*cpu), "CPU layout (U9E dice)");
    memcpy(&roll_cpu, cpu, sizeof roll_cpu);
    result = pr_u9e_roll_latch_0e2e_cpu(ram, ram_size, &roll_cpu,
                                          max_random_calls, &diagnostic);
    memcpy(cpu, &roll_cpu, sizeof roll_cpu);
    if (result == PR_ROLL_CHAIN_CALLEE && diagnostic.dice_status == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U86_1439_ROLL_LIMIT;
    if (result == PR_ROLL_CHAIN_TRANSFER ||
        (result == PR_ROLL_CHAIN_CALLEE &&
         (diagnostic.dice_status == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
          diagnostic.dice_status == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)))
        return PR_U86_1439_TRANSFER;
    if (result != PR_ROLL_CHAIN_RETURNED)
        return PR_U86_1439_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x1465u ? PR_U86_1439_RETURNED : PR_U86_1439_TRANSFER;
}

static pr_u86_1439_status load_message(uint8_t *ram, size_t ram_size,
                                       pr_u86_1439_cpu *cpu)
{
    const uint16_t caller = cpu->cs;

    cpu->di = (uint16_t)(cpu->bp - 2u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x1438u;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);

    if (!enter_far_call(ram, cpu, 0x1480u, 0x0B0Bu))
        return PR_U86_1439_CODE;
    if (pr_system_strload_0b0b(ram, ram_size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_1439_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x1485u ? PR_U86_1439_RETURNED : PR_U86_1439_TRANSFER;
}

static pr_u86_1439_status class_value(uint8_t *ram, size_t ram_size,
                                      pr_u86_1439_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    pr_res_26c2_cpu inner;
    pr_res_26c2_status result;

    if (!enter_far_call(ram, cpu, 0x1443u, 0x26C2u))
        return PR_U86_1439_CODE;

    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (class value)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_res_00ba_26c2_cpu(ram, ram_size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    if (result != PR_RES_26C2_OK)
        return PR_U86_1439_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x1448u ? PR_U86_1439_RETURNED : PR_U86_1439_TRANSFER;
}

static void push_al(uint8_t *ram, pr_u86_1439_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

pr_u86_1439_status pr_u86_magic_missile_1439_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_1439_cpu *cpu, unsigned max_random_calls,
    pr_u86_1439_host host, void *context)
{
    pr_u86_1439_status status;
    uint16_t frame_flags, caller, half, ret_ip, ret_cs;
    size_t site;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x1439u || cpu->sp < 0x0034u || cpu->sp > 0xFFFCu)
        return PR_U86_1439_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->bp - 2u);
    frame_flags = (cpu->bp & 0xFu) < 2u ? 0x0010u : 0u;
    if ((cpu->bp & 0x8000u) != 0u && (cpu->sp & 0x8000u) == 0u)
        frame_flags |= 0x0800u;
    set_result_flags(cpu, cpu->sp, 0x8000u, frame_flags);

    push_al(ram, cpu, ram[physical(cpu->ds, 0x681Bu)]);
    status = class_value(ram, ram_size, cpu);
    if (status != PR_U86_1439_RETURNED)
        return status;

    ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = (uint8_t)cpu->ax;
    push_al(ram, cpu, ram[physical(cpu->ds, 0x681Bu)]);
    push_al(ram, cpu, 0u);
    push_al(ram, cpu, 0u);

    half = ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))];
    cpu->ax = (uint16_t)(half >> 1u);
    set_result_flags(cpu, cpu->ax, 0x8000u, half & 1u);
    push_word(ram, cpu, cpu->ax);
    push_al(ram, cpu, 4u);
    status = roll_magnitude(ram, ram_size, cpu, max_random_calls);
    if (status != PR_U86_1439_RETURNED)
        return status;

    cpu->dx = (uint8_t)cpu->ax;
    half = (uint16_t)(ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] >> 1u);
    cpu->ax = (uint16_t)(half + cpu->dx);
    set_result_flags(cpu, cpu->ax, 0x8000u,
                     (half & 0xFu) + (cpu->dx & 0xFu) > 15u ? 0x0010u : 0u);
    push_word(ram, cpu, cpu->ax);
    push_al(ram, cpu, 8u);
    status = load_message(ram, ram_size, cpu);
    if (status != PR_U86_1439_RETURNED)
        return status;

    caller = cpu->cs;
    push_word(ram, cpu, caller);
    cpu->ip = 0x1486u;
    site = physical(caller, cpu->ip);
    if (ram[site] != 0xE8u || word_at(ram, (site + 1u) & MASK) != 0xF43Au)
        return PR_U86_1439_CODE;
    push_word(ram, cpu, 0x1489u);
    cpu->ip = 0x08C3u;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_1439_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x1489u)
        return PR_U86_1439_TRANSFER;

    cpu->sp = cpu->bp;
    cpu->ip = 0x148Bu;
    if (cpu->sp > 0xFFFAu)
        return PR_U86_1439_FRAME;
    cpu->bp = pop_word(ram, cpu);
    ret_ip = pop_word(ram, cpu);
    ret_cs = pop_word(ram, cpu);
    cpu->ip = ret_ip;
    cpu->cs = ret_cs;
    return PR_U86_1439_RETURNED;
}
