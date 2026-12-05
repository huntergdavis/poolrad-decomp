/* GAME.OVR U86 [12A5,135D); docs/re/U86_ENLARGE_12A5_CPU.md. */
#include "poolrad/recovered/overlay_u86_enlarge_12a5_cpu.h"

#include <string.h>

#include "poolrad/recovered/overlay_u86_roll_value_07d6.h"
#include "poolrad/recovered/overlay_u9e_entry8_fullstate_compose_0de3.h"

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

static void set_result_flags(pr_u86_12a5_cpu *cpu, uint16_t value,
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

static void push_word(uint8_t *ram, pr_u86_12a5_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_12a5_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far_call(uint8_t *ram, pr_u86_12a5_cpu *cpu, uint16_t site,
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

static void push_target(uint8_t *ram, pr_u86_12a5_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C95u)));
}

static pr_u86_12a5_status call_host(uint8_t *ram, size_t ram_size,
                                     pr_u86_12a5_cpu *cpu, uint16_t site,
                                     uint16_t target, pr_u86_12a5_host host,
                                     void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far_call(ram, cpu, site, target))
        return PR_U86_12A5_CODE;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_12A5_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_12A5_RETURNED : PR_U86_12A5_TRANSFER;
}

static void push_al(uint8_t *ram, pr_u86_12a5_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static pr_u86_12a5_status display_message(
    uint8_t *ram, size_t size, pr_u86_12a5_cpu *cpu, pr_u86_12a5_host host, void *context)
{
    const uint16_t caller = cpu->cs;

    cpu->ip = 0x1317u;
    if (cpu->sp < 16u || cpu->bp < 13u)
        return PR_U86_12A5_FRAME;
    push_target(ram, cpu);
    cpu->di = (uint16_t)(cpu->bp - 13u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x1299u;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far_call(ram, cpu, 0x1329u, 0x0B0Bu))
        return PR_U86_12A5_CODE;
    if (pr_system_strload_0b0b(ram, size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_12A5_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x132Eu)
        return PR_U86_12A5_TRANSFER;
    push_al(ram, cpu, 10u);
    push_al(ram, cpu, 1u);
    return call_host(ram, size, cpu, 0x1334u, 0x16ECu, host, context);
}

static pr_u86_12a5_status classify_target_growth(
    uint8_t *ram, size_t size, pr_u86_12a5_cpu *cpu)
{
    static const uint8_t growth[] = {0u, 1u, 51u, 76u, 91u, 100u};
    const uint16_t caller = cpu->cs;
    pr_res_26c2_cpu inner;
    pr_res_26c2_status status;
    uint8_t value, comparison, result;
    uint16_t arithmetic;

    ram[physical(cpu->ds, 0x4844u)] = 18u;
    push_al(ram, cpu, ram[physical(cpu->ds, 0x681Bu)]);
    if (!enter_far_call(ram, cpu, 0x12B4u, 0x26C2u))
        return PR_U86_12A5_CODE;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (class value)");
    memcpy(&inner, cpu, sizeof inner);
    status = pr_res_00ba_26c2_cpu(ram, size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    if (status != PR_RES_26C2_OK)
        return PR_U86_12A5_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x12B9u)
        return PR_U86_12A5_TRANSFER;

    value = (uint8_t)cpu->ax;
    comparison = 6u;
    if (value >= 1u && value <= sizeof(growth)) {
        ram[physical(cpu->ds, 0x4845u)] = growth[value - 1u];
        comparison = value;
    }
    result = (uint8_t)(value - comparison);
    arithmetic = (uint16_t)((value < comparison ? 1u : 0u) |
                 ((value ^ comparison ^ result) & 0x10u) |
                 (((value ^ comparison) & (value ^ result) & 0x80u) << 4u));
    set_result_flags(cpu, result, 0x80u, arithmetic);
    return PR_U86_12A5_RETURNED;
}

static pr_u86_12a5_status roll_value(uint8_t *ram, size_t ram_size,
                                     pr_u86_12a5_cpu *cpu, unsigned max_random_calls)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x1349u);
    pr_u86_07d6_cpu roll_cpu;
    pr_u86_07d6_status status;
    int nested;

    push_word(ram, cpu, caller);
    cpu->ip = 0x1349u;
    if (ram[at] != 0xE8u || word_at(ram, (at + 1u) & MASK) != 0xF48Au)
        return PR_U86_12A5_CODE;

    push_word(ram, cpu, 0x134Cu);
    cpu->ip = 0x07D6u;
    _Static_assert(sizeof(roll_cpu) == sizeof(*cpu), "CPU layout (U86 roll value)");
    memcpy(&roll_cpu, cpu, sizeof roll_cpu);
    status = pr_u86_roll_value_07d6(ram, ram_size, &roll_cpu, max_random_calls, &nested);
    memcpy(cpu, &roll_cpu, sizeof roll_cpu);
    if (status == PR_U86_07D6_CALLEE && nested == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U86_12A5_ROLL_LIMIT;
    if (status == PR_U86_07D6_TRANSFER ||
        (status == PR_U86_07D6_CALLEE &&
         (nested == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
          nested == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)))
        return PR_U86_12A5_TRANSFER;
    if (status != PR_U86_07D6_OK)
        return PR_U86_12A5_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x134Cu ? PR_U86_12A5_RETURNED : PR_U86_12A5_TRANSFER;
}

pr_u86_12a5_status pr_u86_enlarge_12a5_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_12a5_cpu *cpu, unsigned max_random_calls,
    pr_u86_12a5_host host, void *context)
{
    pr_u86_12a5_status status;
    uint16_t frame_flags;
    uint8_t accepted;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x12A5u || cpu->sp < 0x0040u || cpu->sp > 0xFFFCu)
        return PR_U86_12A5_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->bp - 14u);
    frame_flags = (cpu->bp & 0xFu) < 14u ? 0x0010u : 0u;
    if ((cpu->bp & 0x8000u) != 0u && (cpu->sp & 0x8000u) == 0u)
        frame_flags |= 0x0800u;
    set_result_flags(cpu, cpu->sp, 0x8000u, frame_flags);

    status = classify_target_growth(ram, ram_size, cpu);
    if (status != PR_U86_12A5_RETURNED)
        return status;
    cpu->ip = 0x12F9u;
    if (cpu->sp < 16u || cpu->bp == 0u)
        return PR_U86_12A5_FRAME;

    push_target(ram, cpu);
    push_al(ram, cpu, ram[physical(cpu->ds, 0x4844u)]);
    push_al(ram, cpu, ram[physical(cpu->ds, 0x4845u)]);
    cpu->di = (uint16_t)(cpu->bp - 1u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    status = call_host(ram, ram_size, cpu, 0x130Eu, 0x007Au, host, context);
    if (status != PR_U86_12A5_RETURNED)
        return status;

    accepted = (uint8_t)cpu->ax;
    set_result_flags(cpu, accepted, 0x0080u, 0u);
    if (accepted != 0u) {
        status = display_message(ram, ram_size, cpu, host, context);
        if (status != PR_U86_12A5_RETURNED)
            return status;
    }

    cpu->ip = 0x1339u;
    if (cpu->sp < 0x0030u)
        return PR_U86_12A5_FRAME;
    push_target(ram, cpu);
    push_al(ram, cpu, 0x0Cu);
    push_al(ram, cpu, ram[physical(cpu->ds, 0x681Bu)]);
    status = roll_value(ram, ram_size, cpu, max_random_calls);
    if (status != PR_U86_12A5_RETURNED)
        return status;

    cpu->ip = 0x134Cu;
    if (cpu->sp < 10u || cpu->bp == 0u)
        return PR_U86_12A5_FRAME;
    push_word(ram, cpu, cpu->ax);
    push_al(ram, cpu, ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))]);
    push_al(ram, cpu, 1u);
    status = call_host(ram, ram_size, cpu, 0x1354u, 0x0052u, host, context);
    if (status != PR_U86_12A5_RETURNED)
        return status;

    cpu->sp = cpu->bp;
    cpu->ip = 0x135Bu;
    if (cpu->sp > 0xFFFAu)
        return PR_U86_12A5_FRAME;
    cpu->bp = pop_word(ram, cpu);
    cpu->ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    return PR_U86_12A5_RETURNED;
}
