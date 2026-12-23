/* SUPERSEDED for OVL_0086_2EE5 by overlay_u86_handler_2ee5_dos16.c; kept for its own tests and audits. */ /* GAME.OVR U86 [2EE5,2F4D); docs/re/U86_STRENGTHEN_2EE5_CPU.md. */
#include "poolrad/recovered/overlay_u86_strengthen_2ee5_cpu.h"

#include <string.h>

#include "poolrad/recovered/overlay_u86_roll_value_07d6.h"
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

static void set_result_flags(pr_u86_2ee5_cpu *cpu, uint16_t value,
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

static void push_word(uint8_t *ram, pr_u86_2ee5_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_2ee5_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far_call(uint8_t *ram, pr_u86_2ee5_cpu *cpu, uint16_t site,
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

static void push_target(uint8_t *ram, pr_u86_2ee5_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C95u)));
}

static pr_u86_2ee5_status call_host(uint8_t *ram, size_t ram_size,
                                     pr_u86_2ee5_cpu *cpu, uint16_t site,
                                     uint16_t target, pr_u86_2ee5_host host,
                                     void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far_call(ram, cpu, site, target))
        return PR_U86_2EE5_CODE;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_2EE5_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_2EE5_RETURNED : PR_U86_2EE5_TRANSFER;
}

static void push_al(uint8_t *ram, pr_u86_2ee5_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static pr_u86_2ee5_status display_message(uint8_t *ram, size_t ram_size,
                                          pr_u86_2ee5_cpu *cpu,
                                          pr_u86_2ee5_host host, void *context)
{
    const uint16_t caller = cpu->cs;

    cpu->ip = 0x2F07u;
    if (cpu->sp < 16u || cpu->bp < 13u)
        return PR_U86_2EE5_FRAME;

    push_target(ram, cpu);
    cpu->di = (uint16_t)(cpu->bp - 13u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x2ED9u;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far_call(ram, cpu, 0x2F19u, 0x0B0Bu))
        return PR_U86_2EE5_CODE;
    if (pr_system_strload_0b0b(ram, ram_size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_2EE5_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x2F1Eu)
        return PR_U86_2EE5_TRANSFER;

    push_al(ram, cpu, 10u);
    push_al(ram, cpu, 1u);
    return call_host(ram, ram_size, cpu, 0x2F24u, 0x16ECu, host, context);
}

static pr_u86_2ee5_status roll_value(uint8_t *ram, size_t ram_size,
                                     pr_u86_2ee5_cpu *cpu, unsigned max_random_calls)
{
    const uint16_t caller = cpu->cs;
    const size_t at = physical(caller, 0x2F39u);
    pr_u86_07d6_cpu roll_cpu;
    pr_u86_07d6_status status;
    int nested;

    push_word(ram, cpu, caller);
    cpu->ip = 0x2F39u;
    if (ram[at] != 0xE8u || word_at(ram, (at + 1u) & MASK) != 0xD89Au)
        return PR_U86_2EE5_CODE;

    push_word(ram, cpu, 0x2F3Cu);
    cpu->ip = 0x07D6u;
    _Static_assert(sizeof(roll_cpu) == sizeof(*cpu), "CPU layout (U86 roll value)");
    memcpy(&roll_cpu, cpu, sizeof roll_cpu);
    status = pr_u86_roll_value_07d6(ram, ram_size, &roll_cpu, max_random_calls, &nested);
    memcpy(cpu, &roll_cpu, sizeof roll_cpu);
    if (status == PR_U86_07D6_CALLEE && nested == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U86_2EE5_ROLL_LIMIT;
    if (status == PR_U86_07D6_TRANSFER ||
        (status == PR_U86_07D6_CALLEE &&
         (nested == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
          nested == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)))
        return PR_U86_2EE5_TRANSFER;
    if (status != PR_U86_07D6_OK)
        return PR_U86_2EE5_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x2F3Cu ? PR_U86_2EE5_RETURNED : PR_U86_2EE5_TRANSFER;
}

pr_u86_2ee5_status pr_u86_strengthen_2ee5_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2ee5_cpu *cpu, unsigned max_random_calls,
    pr_u86_2ee5_host host, void *context)
{
    pr_u86_2ee5_status status;
    uint16_t frame_flags;
    uint8_t accepted;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x2EE5u || cpu->sp < 0x0040u || cpu->sp > 0xFFFCu)
        return PR_U86_2EE5_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->bp - 14u);
    frame_flags = (cpu->bp & 0xFu) < 14u ? 0x0010u : 0u;
    if ((cpu->bp & 0x8000u) != 0u && (cpu->sp & 0x8000u) == 0u)
        frame_flags |= 0x0800u;
    set_result_flags(cpu, cpu->sp, 0x8000u, frame_flags);

    push_target(ram, cpu);
    push_al(ram, cpu, 0x15u);
    push_al(ram, cpu, 0u);
    cpu->di = (uint16_t)(cpu->bp - 1u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    status = call_host(ram, ram_size, cpu, 0x2EFEu, 0x007Au, host, context);
    if (status != PR_U86_2EE5_RETURNED)
        return status;

    accepted = (uint8_t)cpu->ax;
    set_result_flags(cpu, accepted, 0x0080u, 0u);
    if (accepted != 0u) {
        status = display_message(ram, ram_size, cpu, host, context);
        if (status != PR_U86_2EE5_RETURNED)
            return status;
    }

    cpu->ip = 0x2F29u;
    if (cpu->sp < 0x0030u)
        return PR_U86_2EE5_FRAME;
    push_target(ram, cpu);
    push_al(ram, cpu, 0x26u);
    push_al(ram, cpu, ram[physical(cpu->ds, 0x681Bu)]);
    status = roll_value(ram, ram_size, cpu, max_random_calls);
    if (status != PR_U86_2EE5_RETURNED)
        return status;

    cpu->ip = 0x2F3Cu;
    if (cpu->sp < 10u || cpu->bp == 0u)
        return PR_U86_2EE5_FRAME;
    push_word(ram, cpu, cpu->ax);
    push_al(ram, cpu, ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))]);
    push_al(ram, cpu, 1u);
    status = call_host(ram, ram_size, cpu, 0x2F44u, 0x0052u, host, context);
    if (status != PR_U86_2EE5_RETURNED)
        return status;

    cpu->sp = cpu->bp;
    cpu->ip = 0x2F4Bu;
    if (cpu->sp > 0xFFFAu)
        return PR_U86_2EE5_FRAME;
    cpu->bp = pop_word(ram, cpu);
    cpu->ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    return PR_U86_2EE5_RETURNED;
}
