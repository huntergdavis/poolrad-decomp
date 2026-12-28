/* SUPERSEDED for OVL_0086_106B by src/game/spells/cast_cure_light_wounds.c; kept for its own tests and audits. */ /* GAME.OVR U86 [106B,10A6); docs/re/U86_CURE_LIGHT_WOUNDS_106B_CPU.md. */
#include "poolrad/recovered/overlay_u86_cure_light_wounds_106b_cpu.h"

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

static void set_byte_flags(pr_u86_106b_cpu *cpu, uint8_t value)
{
    uint8_t parity = value;
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08D5u);

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u)
        flags |= 0x0004u;
    if (value == 0u)
        flags |= 0x0040u;
    cpu->flags = (uint16_t)(flags | (value & 0x0080u));
}

static void push_word(uint8_t *ram, pr_u86_106b_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_106b_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far_call(uint8_t *ram, pr_u86_106b_cpu *cpu, uint16_t site,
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

static pr_u86_106b_status roll_healing(uint8_t *ram, size_t ram_size,
                                      pr_u86_106b_cpu *cpu, unsigned max_random_calls)
{
    const uint16_t caller = cpu->cs;
    pr_u9e_entry8_compose_cpu roll_cpu;
    pr_u9e_entry8_compose_status result;
    size_t stub;

    if (!enter_far_call(ram, cpu, 0x1085u, 0x0048u))
        return PR_U86_106B_CODE;
    stub = physical(cpu->cs, cpu->ip);
    if (ram[stub] != 0xEAu || word_at(ram, (stub + 1u) & MASK) != 0x0DE3u)
        return PR_U86_106B_DISPATCH_STOP;
    cpu->cs = word_at(ram, (stub + 3u) & MASK);
    cpu->ip = 0x0DE3u;

    _Static_assert(sizeof(roll_cpu) == sizeof(*cpu), "CPU layout (U9E dice)");
    memcpy(&roll_cpu, cpu, sizeof roll_cpu);
    result = pr_u9e_entry8_fullstate_compose_0de3(ram, ram_size, &roll_cpu,
                                                  max_random_calls);
    memcpy(cpu, &roll_cpu, sizeof roll_cpu);
    if (result == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U86_106B_ROLL_LIMIT;
    if (result == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
        result == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return PR_U86_106B_TRANSFER;
    if (result != PR_U9E_ENTRY8_COMPOSE_RETURNED)
        return PR_U86_106B_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x108Au ? PR_U86_106B_RETURNED : PR_U86_106B_TRANSFER;
}

static void push_target(uint8_t *ram, pr_u86_106b_cpu *cpu)
{
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C97u)));
    push_word(ram, cpu, word_at(ram, physical(cpu->ds, 0x6C95u)));
}

static pr_u86_106b_status call_host(uint8_t *ram, size_t ram_size,
                                     pr_u86_106b_cpu *cpu, uint16_t site,
                                     uint16_t target, pr_u86_106b_host host,
                                     void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far_call(ram, cpu, site, target))
        return PR_U86_106B_CODE;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_106B_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_106B_RETURNED : PR_U86_106B_TRANSFER;
}

pr_u86_106b_status pr_u86_cure_light_wounds_106b_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_106b_cpu *cpu, unsigned max_random_calls,
    pr_u86_106b_host host, void *context)
{
    pr_u86_106b_status status;
    uint8_t gate;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x106Bu || cpu->sp < 0x0028u || cpu->sp > 0xFFFCu)
        return PR_U86_106B_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    gate = ram[physical(cpu->ds, 0x6C94u)];
    set_byte_flags(cpu, gate); /* CMP byte,0 and OR AL,AL share these stored flags. */
    if (gate != 0u) {
        push_target(ram, cpu);
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 1u);
        push_word(ram, cpu, cpu->ax);
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 8u);
        push_word(ram, cpu, cpu->ax);
        status = roll_healing(ram, ram_size, cpu, max_random_calls);
        if (status != PR_U86_106B_RETURNED)
            return status;

        push_word(ram, cpu, cpu->ax);
        cpu->ax &= 0xFF00u;
        push_word(ram, cpu, cpu->ax);
        status = call_host(ram, ram_size, cpu, 0x108Eu, 0x0089u, host, context);
        if (status != PR_U86_106B_RETURNED)
            return status;

        gate = (uint8_t)cpu->ax;
        set_byte_flags(cpu, gate);
        if (gate != 0u) {
            if (cpu->sp < 8u) {
                cpu->ip = 0x1097u;
                return PR_U86_106B_FRAME;
            }
            push_target(ram, cpu);
            status = call_host(ram, ram_size, cpu, 0x109Fu, 0x234Au, host, context);
            if (status != PR_U86_106B_RETURNED)
                return status;
        }
    }

    cpu->ip = 0x10A4u;
    if (cpu->sp > 0xFFFAu)
        return PR_U86_106B_FRAME;
    cpu->bp = pop_word(ram, cpu);
    cpu->ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    return PR_U86_106B_RETURNED;
}
