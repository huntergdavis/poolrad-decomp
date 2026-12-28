/* SUPERSEDED for OVL_0086_2BB7 by src/game/spells/cast_lightning_bolt.c; kept for its own tests and audits. */ /* GAME.OVR U86 [2BB7,2BFF); docs/re/U86_LIGHTNING_BOLT_2BB7_CPU.md. */
#include "poolrad/recovered/overlay_u86_lightning_bolt_2bb7_cpu.h"

#include <string.h>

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

static void set_result_flags(pr_u86_2bb7_cpu *cpu, uint16_t value,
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

static void push_word(uint8_t *ram, pr_u86_2bb7_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_2bb7_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far_call(uint8_t *ram, pr_u86_2bb7_cpu *cpu, uint16_t site,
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

static pr_u86_2bb7_status roll_damage(uint8_t *ram, size_t ram_size,
                                      pr_u86_2bb7_cpu *cpu, unsigned max_random_calls)
{
    const uint16_t caller = cpu->cs;
    pr_u9e_entry8_compose_cpu roll_cpu;
    pr_u9e_entry8_compose_status result;
    size_t stub;

    if (!enter_far_call(ram, cpu, 0x2BCAu, 0x0048u))
        return PR_U86_2BB7_CODE;
    stub = physical(cpu->cs, cpu->ip);
    if (ram[stub] != 0xEAu || word_at(ram, (stub + 1u) & MASK) != 0x0DE3u)
        return PR_U86_2BB7_DISPATCH_STOP;
    cpu->cs = word_at(ram, (stub + 3u) & MASK);
    cpu->ip = 0x0DE3u;

    _Static_assert(sizeof(roll_cpu) == sizeof(*cpu), "CPU layout (U9E dice)");
    memcpy(&roll_cpu, cpu, sizeof roll_cpu);
    result = pr_u9e_entry8_fullstate_compose_0de3(ram, ram_size, &roll_cpu,
                                                  max_random_calls);
    memcpy(cpu, &roll_cpu, sizeof roll_cpu);
    if (result == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U86_2BB7_ROLL_LIMIT;
    if (result == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
        result == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return PR_U86_2BB7_TRANSFER;
    if (result != PR_U9E_ENTRY8_COMPOSE_RETURNED)
        return PR_U86_2BB7_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x2BCFu ? PR_U86_2BB7_RETURNED : PR_U86_2BB7_TRANSFER;
}

static void push_al(uint8_t *ram, pr_u86_2bb7_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static pr_u86_2bb7_status call_worker(uint8_t *ram, size_t ram_size,
                                      pr_u86_2bb7_cpu *cpu, uint16_t site,
                                      uint16_t target, pr_u86_2bb7_host host,
                                      void *context)
{
    const uint16_t caller = cpu->cs;
    const uint16_t continuation = (uint16_t)(site + 3u);
    const size_t at = physical(caller, site);

    push_word(ram, cpu, caller);
    cpu->ip = site;
    if (ram[at] != 0xE8u ||
        word_at(ram, (at + 1u) & MASK) != (uint16_t)(target - continuation))
        return PR_U86_2BB7_CODE;

    push_word(ram, cpu, continuation);
    cpu->ip = target;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_2BB7_HOST_STOP;
    return cpu->cs == caller && cpu->ip == continuation
        ? PR_U86_2BB7_RETURNED : PR_U86_2BB7_TRANSFER;
}

static pr_u86_2bb7_status class_value(uint8_t *ram, size_t ram_size,
                                      pr_u86_2bb7_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    pr_res_26c2_cpu inner;
    pr_res_26c2_status result;

    push_al(ram, cpu, ram[physical(cpu->ds, 0x681Bu)]);
    if (!enter_far_call(ram, cpu, 0x2BC1u, 0x26C2u))
        return PR_U86_2BB7_CODE;

    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (class value)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_res_00ba_26c2_cpu(ram, ram_size, &inner);
    memcpy(cpu, &inner, sizeof inner);
    if (result != PR_RES_26C2_OK)
        return PR_U86_2BB7_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x2BC6u ? PR_U86_2BB7_RETURNED : PR_U86_2BB7_TRANSFER;
}

pr_u86_2bb7_status pr_u86_lightning_bolt_2bb7_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2bb7_cpu *cpu, unsigned max_random_calls,
    pr_u86_2bb7_host host, void *context)
{
    pr_u86_2bb7_status status;
    uint16_t frame_flags;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x2BB7u || cpu->sp < 0x0030u || cpu->sp > 0xFFFCu)
        return PR_U86_2BB7_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->bp - 2u);
    frame_flags = (cpu->bp & 0xFu) < 2u ? 0x0010u : 0u;
    if ((cpu->bp & 0x8000u) != 0u && (cpu->sp & 0x8000u) == 0u)
        frame_flags |= 0x0800u;
    set_result_flags(cpu, cpu->sp, 0x8000u, frame_flags);

    status = class_value(ram, ram_size, cpu);
    if (status != PR_U86_2BB7_RETURNED)
        return status;

    push_word(ram, cpu, cpu->ax);
    push_al(ram, cpu, 6u);
    status = roll_damage(ram, ram_size, cpu, max_random_calls);
    if (status != PR_U86_2BB7_RETURNED)
        return status;

    cpu->ip = 0x2BCFu;
    if (cpu->sp < 16u || cpu->bp < 2u)
        return PR_U86_2BB7_FRAME;
    ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = (uint8_t)cpu->ax;
    push_al(ram, cpu, ram[physical(cpu->ds, 0x6DB9u)]);
    push_al(ram, cpu, ram[physical(cpu->ds, 0x6DBAu)]);
    push_al(ram, cpu, ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))]);
    push_al(ram, cpu, 4u);
    cpu->di = (uint16_t)(cpu->bp - 2u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    status = call_worker(ram, ram_size, cpu, 0x2BE7u, 0x28BCu, host, context);
    if (status != PR_U86_2BB7_RETURNED)
        return status;

    cpu->ip = 0x2BEAu;
    if (cpu->sp < 12u || cpu->bp == 0u)
        return PR_U86_2BB7_FRAME;
    push_al(ram, cpu, 8u);
    push_al(ram, cpu, ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))]);
    push_al(ram, cpu, 4u);
    push_al(ram, cpu, 1u);
    status = call_worker(ram, ram_size, cpu, 0x2BF8u, 0x295Bu, host, context);
    if (status != PR_U86_2BB7_RETURNED)
        return status;

    cpu->sp = cpu->bp;
    cpu->ip = 0x2BFDu;
    if (cpu->sp > 0xFFFAu)
        return PR_U86_2BB7_FRAME;
    cpu->bp = pop_word(ram, cpu);
    cpu->ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    return PR_U86_2BB7_RETURNED;
}
