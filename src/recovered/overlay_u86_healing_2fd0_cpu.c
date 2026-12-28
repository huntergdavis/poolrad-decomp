/* SUPERSEDED for OVL_0086_2FD0 by src/game/spells/roll_2d4_plus_two_healing_wrapper.c; kept for its own tests and audits. */ /* GAME.OVR U86 [2FD0,301D); docs/re/U86_HEALING_2FD0_CPU.md. */
#include "poolrad/recovered/overlay_u86_healing_2fd0_cpu.h"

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

static void set_result_flags(pr_u86_2fd0_cpu *cpu, uint16_t value,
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

static void push_word(uint8_t *ram, pr_u86_2fd0_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_2fd0_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far_call(uint8_t *ram, pr_u86_2fd0_cpu *cpu, uint16_t site,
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

static pr_u86_2fd0_status roll_healing(uint8_t *ram, size_t ram_size,
                                      pr_u86_2fd0_cpu *cpu, unsigned max_random_calls)
{
    const uint16_t caller = cpu->cs;
    pr_u9e_entry8_compose_cpu roll_cpu;
    pr_u9e_entry8_compose_status result;
    size_t stub;

    if (!enter_far_call(ram, cpu, 0x2FE4u, 0x0048u))
        return PR_U86_2FD0_CODE;
    stub = physical(cpu->cs, cpu->ip);
    if (ram[stub] != 0xEAu || word_at(ram, (stub + 1u) & MASK) != 0x0DE3u)
        return PR_U86_2FD0_DISPATCH_STOP;
    cpu->cs = word_at(ram, (stub + 3u) & MASK);
    cpu->ip = 0x0DE3u;

    _Static_assert(sizeof(roll_cpu) == sizeof(*cpu), "CPU layout (U9E dice)");
    memcpy(&roll_cpu, cpu, sizeof roll_cpu);
    result = pr_u9e_entry8_fullstate_compose_0de3(ram, ram_size, &roll_cpu,
                                                  max_random_calls);
    memcpy(cpu, &roll_cpu, sizeof roll_cpu);
    if (result == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U86_2FD0_ROLL_LIMIT;
    if (result == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
        result == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return PR_U86_2FD0_TRANSFER;
    if (result != PR_U9E_ENTRY8_COMPOSE_RETURNED)
        return PR_U86_2FD0_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x2FE9u ? PR_U86_2FD0_RETURNED : PR_U86_2FD0_TRANSFER;
}

static void push_target(uint8_t *ram, pr_u86_2fd0_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C95u)));
}

static pr_u86_2fd0_status call_host(uint8_t *ram, size_t ram_size,
                                     pr_u86_2fd0_cpu *cpu, uint16_t site,
                                     uint16_t target, pr_u86_2fd0_host host,
                                     void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far_call(ram, cpu, site, target))
        return PR_U86_2FD0_CODE;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_2FD0_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_2FD0_RETURNED : PR_U86_2FD0_TRANSFER;
}

static pr_u86_2fd0_status show_healing(uint8_t *ram, size_t ram_size,
                                      pr_u86_2fd0_cpu *cpu, pr_u86_2fd0_host host,
                                      void *context)
{
    const uint16_t caller = cpu->cs;

    if (cpu->sp < 18u || cpu->bp < 10u) {
        cpu->ip = 0x2FFAu;
        return PR_U86_2FD0_FRAME;
    }
    push_target(ram, cpu);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 1u);
    push_word(ram, cpu, cpu->ax);
    cpu->di = (uint16_t)(cpu->bp - 10u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x2FC6u;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far_call(ram, cpu, 0x300Fu, 0x0B0Bu))
        return PR_U86_2FD0_CODE;
    if (pr_system_strload_0b0b(ram, ram_size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_2FD0_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x3014u)
        return PR_U86_2FD0_TRANSFER;

    return call_host(ram, ram_size, cpu, 0x3014u, 0x1FEBu, host, context);
}

pr_u86_2fd0_status pr_u86_healing_2fd0_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2fd0_cpu *cpu, unsigned max_random_calls,
    pr_u86_2fd0_host host, void *context)
{
    pr_u86_2fd0_status status;
    uint16_t frame_flags;
    uint8_t accepted;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x2FD0u || cpu->sp < 0x0034u || cpu->sp > 0xFFFCu)
        return PR_U86_2FD0_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->bp - 10u);
    frame_flags = (cpu->bp & 0xFu) < 10u ? 0x0010u : 0u;
    if ((cpu->bp & 0x8000u) != 0u && (cpu->sp & 0x8000u) == 0u)
        frame_flags |= 0x0800u;
    set_result_flags(cpu, cpu->sp, 0x8000u, frame_flags);

    push_target(ram, cpu);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 2u);
    push_word(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 4u);
    push_word(ram, cpu, cpu->ax);
    status = roll_healing(ram, ram_size, cpu, max_random_calls);
    if (status != PR_U86_2FD0_RETURNED)
        return status;

    /* XOR AH,AH clears CF. The two INC AX preserve CF, and the second
     * supplies all remaining arithmetic flags for this byte-sized input. */
    cpu->ax = (uint16_t)((uint8_t)cpu->ax + 2u);
    set_result_flags(cpu, cpu->ax, 0x8000u, (cpu->ax & 0xFu) == 0u ? 0x0010u : 0u);
    push_word(ram, cpu, cpu->ax);
    cpu->ax &= 0xFF00u;
    push_word(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, 0x2FF1u, 0x0089u, host, context);
    if (status != PR_U86_2FD0_RETURNED)
        return status;

    accepted = (uint8_t)cpu->ax;
    set_result_flags(cpu, accepted, 0x0080u, 0u);
    if (accepted != 0u) {
        status = show_healing(ram, ram_size, cpu, host, context);
        if (status != PR_U86_2FD0_RETURNED)
            return status;
    }

    cpu->sp = cpu->bp;
    cpu->ip = 0x301Bu;
    if (cpu->sp > 0xFFFAu)
        return PR_U86_2FD0_FRAME;
    cpu->bp = pop_word(ram, cpu);
    cpu->ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    return PR_U86_2FD0_RETURNED;
}
