/* GAME.OVR U25 [1DF0,1EA6); docs/re/U25_ITEM_LOSS_1DF0_CPU.md. */
#include "poolrad/recovered/overlay_u25_item_loss_1df0_cpu.h"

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

static uint16_t subtract_flags(pr_u25_1df0_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u25_1df0_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u25_1df0_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far_call(uint8_t *ram, pr_u25_1df0_cpu *cpu, uint16_t site,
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

static pr_u25_1df0_status roll_percent(uint8_t *ram, size_t ram_size,
                                      pr_u25_1df0_cpu *cpu, unsigned max_random_calls)
{
    const uint16_t caller = cpu->cs;
    pr_u9e_entry8_compose_cpu roll_cpu;
    pr_u9e_entry8_compose_status result;
    size_t stub;

    if (!enter_far_call(ram, cpu, 0x1E5Fu, 0x0048u))
        return PR_U25_1DF0_CODE;
    stub = physical(cpu->cs, cpu->ip);
    if (ram[stub] != 0xEAu || word_at(ram, (stub + 1u) & MASK) != 0x0DE3u)
        return PR_U25_1DF0_DISPATCH_STOP;
    cpu->cs = word_at(ram, (stub + 3u) & MASK);
    cpu->ip = 0x0DE3u;

    _Static_assert(sizeof(roll_cpu) == sizeof(*cpu), "CPU layout (U9E dice)");
    memcpy(&roll_cpu, cpu, sizeof roll_cpu);
    result = pr_u9e_entry8_fullstate_compose_0de3(ram, ram_size, &roll_cpu,
                                                  max_random_calls);
    memcpy(cpu, &roll_cpu, sizeof roll_cpu);
    if (result == PR_U9E_ENTRY8_COMPOSE_LIMIT)
        return PR_U25_1DF0_ROLL_LIMIT;
    if (result == PR_U9E_ENTRY8_COMPOSE_SYSTEM_TRANSFER ||
        result == PR_U9E_ENTRY8_COMPOSE_RETURN_TRANSFER)
        return PR_U25_1DF0_TRANSFER;
    if (result != PR_U9E_ENTRY8_COMPOSE_RETURNED)
        return PR_U25_1DF0_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x1E64u ? PR_U25_1DF0_RETURNED : PR_U25_1DF0_TRANSFER;
}



static size_t frame_at(const pr_u25_1df0_cpu *cpu, int offset)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp + offset));
}

static void store_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static void load_far(const uint8_t *ram, pr_u25_1df0_cpu *cpu, int offset)
{
    const size_t at = frame_at(cpu, offset);

    cpu->di = word_at(ram, at);
    cpu->es = word_at(ram, (at + 2u) & MASK);
}

static void read_link(const uint8_t *ram, pr_u25_1df0_cpu *cpu, uint16_t offset)
{
    cpu->ax = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + offset)));
    cpu->dx = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + offset + 2u)));
}

static void store_current(uint8_t *ram, const pr_u25_1df0_cpu *cpu)
{
    store_word(ram, frame_at(cpu, -5), cpu->ax);
    store_word(ram, frame_at(cpu, -3), cpu->dx);
}

static void adjust_chance(uint8_t *ram, pr_u25_1df0_cpu *cpu)
{
    const size_t chance = frame_at(cpu, 10);
    uint16_t value, penalty;

    load_far(ram, cpu, -5);
    value = word_at(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x37u)));
    subtract_flags(cpu, value, 255u, 0xFFFFu, 0x8000u);
    if (value > 255u) {
        penalty = 90u;
    } else {
        subtract_flags(cpu, value, 24u, 0xFFFFu, 0x8000u);
        if (value <= 24u)
            return;
        penalty = 50u;
    }

    value = ram[chance];
    subtract_flags(cpu, value, penalty, 0xFFu, 0x80u);
    if (value <= penalty) {
        ram[chance] = 0u;
    } else {
        cpu->ax = subtract_flags(cpu, value, penalty, 0xFFFFu, 0x8000u);
        ram[chance] = (uint8_t)cpu->ax;
    }
}

static void push_byte_argument(uint8_t *ram, pr_u25_1df0_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static pr_u25_1df0_status try_item(
    uint8_t *ram, size_t size, pr_u25_1df0_cpu *cpu,
    pr_u25_1df0_host host, void *context)
{
    const uint16_t caller = cpu->cs;
    pr_u25_1df0_status status;
    uint8_t roll, chance;

    adjust_chance(ram, cpu);
    cpu->ip = 0x1E59u;
    if (cpu->sp < 40u)
        return PR_U25_1DF0_FRAME;
    push_byte_argument(ram, cpu, 1u);
    push_byte_argument(ram, cpu, 100u);
    status = roll_percent(ram, size, cpu, 1u);
    if (status != PR_U25_1DF0_RETURNED)
        return status;
    if (cpu->bp < 9u || cpu->bp > 0xFFF4u)
        return PR_U25_1DF0_FRAME;

    ram[frame_at(cpu, -1)] = (uint8_t)cpu->ax;
    load_far(ram, cpu, -5);
    read_link(ram, cpu, 0x2Au);
    store_word(ram, frame_at(cpu, -9), cpu->ax);
    store_word(ram, frame_at(cpu, -7), cpu->dx);

    roll = ram[frame_at(cpu, -1)];
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | roll);
    chance = ram[frame_at(cpu, 10)];
    subtract_flags(cpu, roll, chance, 0xFFu, 0x80u);
    if (roll > chance)
        return PR_U25_1DF0_RETURNED;

    cpu->ip = 0x1E80u;
    if (cpu->sp < 12u)
        return PR_U25_1DF0_FRAME;
    push_word(ram, cpu, word_at(ram, frame_at(cpu, 8)));
    push_word(ram, cpu, word_at(ram, frame_at(cpu, 6)));
    push_word(ram, cpu, word_at(ram, frame_at(cpu, -3)));
    push_word(ram, cpu, word_at(ram, frame_at(cpu, -5)));
    if (!enter_far_call(ram, cpu, 0x1E8Cu, 0x1509u))
        return PR_U25_1DF0_CODE;
    if (!host || host(context, ram, size, cpu))
        return PR_U25_1DF0_HOST_STOP;
    return cpu->cs == caller && cpu->ip == 0x1E91u
        ? PR_U25_1DF0_RETURNED : PR_U25_1DF0_TRANSFER;
}

pr_u25_1df0_status pr_u25_item_loss_1df0_cpu(
    uint8_t *ram, size_t size, pr_u25_1df0_cpu *cpu, unsigned max_items,
    pr_u25_1df0_host host, void *context)
{
    unsigned visited = 0u;
    uint16_t ip;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x1DF0u ||
        cpu->sp < 0x0034u || cpu->sp > 0xFFF6u)
        return PR_U25_1DF0_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 10u);
    load_far(ram, cpu, 6);
    read_link(ram, cpu, 0xC8u);
    store_current(ram, cpu);

    for (;;) {
        pr_u25_1df0_status status;

        cpu->ax = (uint16_t)(word_at(ram, frame_at(cpu, -5)) |
                             word_at(ram, frame_at(cpu, -3)));
        subtract_flags(cpu, cpu->ax, 0u, 0xFFFFu, 0x8000u);
        if (cpu->ax == 0u)
            break;
        if (visited == max_items) {
            cpu->ip = 0x1E14u;
            return PR_U25_1DF0_ITEM_LIMIT;
        }
        ++visited;
        status = try_item(ram, size, cpu, host, context);
        if (status != PR_U25_1DF0_RETURNED)
            return status;
        if (cpu->bp < 9u || cpu->bp > 0xFFF4u) {
            cpu->ip = 0x1E91u;
            return PR_U25_1DF0_FRAME;
        }
        cpu->ax = word_at(ram, frame_at(cpu, -9));
        cpu->dx = word_at(ram, frame_at(cpu, -7));
        store_current(ram, cpu);
    }

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    cpu->sp = (uint16_t)(cpu->sp + 6u);
    return PR_U25_1DF0_RETURNED;
}
