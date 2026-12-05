/* GAME.OVR U86 [0F4F,1004); docs/re/U86_TARGET_FILTER_0F4F_CPU.md. */
#include "poolrad/recovered/overlay_u86_target_filter_0f4f_cpu.h"

#include <string.h>

#define MASK (PR_SYSTEM_0B25_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static uint16_t subtract_flags(pr_u86_0f4f_cpu *cpu, uint16_t left, uint16_t right,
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

static void push_word(uint8_t *ram, pr_u86_0f4f_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_0f4f_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}


static size_t local(const pr_u86_0f4f_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static size_t global(const pr_u86_0f4f_cpu *cpu, uint16_t offset)
{
    return physical(cpu->ds, offset);
}

static void push_byte_argument(uint8_t *ram, pr_u86_0f4f_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push_word(ram, cpu, cpu->ax);
}

static int enter_far(uint8_t *ram, pr_u86_0f4f_cpu *cpu, uint16_t site, uint16_t target)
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

static pr_u86_0f4f_status copy_text(uint8_t *ram, size_t size, pr_u86_0f4f_cpu *cpu)
{
    const uint16_t caller = cpu->cs;
    const size_t source = physical(cpu->ss, (uint16_t)(cpu->bp + 6u));

    cpu->di = word_at(ram, source);
    cpu->es = word_at(ram, (source + 2u) & MASK);
    push_word(ram, cpu, cpu->es);
    push_word(ram, cpu, cpu->di);
    cpu->di = (uint16_t)(cpu->bp - 41u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->ax = 40u;
    push_word(ram, cpu, cpu->ax);
    if (!enter_far(ram, cpu, 0x0F63u, 0x0B25u))
        return PR_U86_0F4F_CODE;
    if (pr_system_strstore_0b25(ram, size, cpu) != PR_SYSTEM_0B25_RETURNED)
        return PR_U86_0F4F_CALLEE_STOP;
    return cpu->cs == caller && cpu->ip == 0x0F68u
        ? PR_U86_0F4F_RETURNED : PR_U86_0F4F_TRANSFER;
}

static uint16_t index_slot(const uint8_t *ram, pr_u86_0f4f_cpu *cpu)
{
    cpu->ax = ram[local(cpu, 42u)];
    cpu->di = (uint16_t)(4u * cpu->ax);
    /* Both SHLs have zero shifted-out bits for an index byte. */
    subtract_flags(cpu, cpu->di, 0u, 0xFFFFu, 0x8000u);
    return (uint16_t)(0x6C91u + cpu->di);
}

static pr_u86_0f4f_status filter_slot(
    uint8_t *ram, size_t size, pr_u86_0f4f_cpu *cpu, pr_u86_0f4f_host host, void *context)
{
    const uint16_t caller = cpu->cs;
    uint16_t slot = index_slot(ram, cpu);
    const size_t pointer = global(cpu, slot);
    uint8_t selector;
    int clear;

    cpu->di = word_at(ram, pointer);
    cpu->es = word_at(ram, (pointer + 2u) & MASK);
    selector = ram[physical(cpu->ss, (uint16_t)(cpu->bp + 10u))];
    cpu->ax = ram[physical(cpu->es, (uint16_t)(cpu->di + 0x10Eu))];
    clear = cpu->ax != selector;
    if (!clear && ram[global(cpu, 0x681Bu)] == 1u && ram[global(cpu, 0x49F3u)] == 5u) {
        cpu->ip = 0x0FA9u;
        if (cpu->sp < 10u) {
            subtract_flags(cpu, 5u, 5u, 0xFFu, 0x80u);
            return PR_U86_0F4F_FRAME;
        }
        slot = index_slot(ram, cpu);
        push_word(ram, cpu, word_at(ram, global(cpu, (uint16_t)(slot + 2u))));
        push_word(ram, cpu, word_at(ram, global(cpu, slot)));
        push_byte_argument(ram, cpu, 1u);
        if (!enter_far(ram, cpu, 0x0FBFu, 0x2433u))
            return PR_U86_0F4F_CODE;
        if (!host || host(context, PR_U86_0F4F_PREDICATE, ram, size, cpu))
            return PR_U86_0F4F_HOST_STOP;
        if (cpu->cs != caller || cpu->ip != 0x0FC4u)
            return PR_U86_0F4F_TRANSFER;
        clear = (uint8_t)cpu->ax != 0u;
    }

    if (clear) {
        size_t at;

        slot = index_slot(ram, cpu);
        cpu->ax = 0u;
        at = global(cpu, slot);
        ram[at] = 0u;
        ram[(at + 1u) & MASK] = 0u;
        at = global(cpu, (uint16_t)(slot + 2u));
        ram[at] = 0u;
        ram[(at + 1u) & MASK] = 0u;
    }
    return PR_U86_0F4F_RETURNED;
}

static pr_u86_0f4f_status filter_targets(
    uint8_t *ram, size_t size, pr_u86_0f4f_cpu *cpu, unsigned max_targets,
    pr_u86_0f4f_host host, void *context)
{
    unsigned visited = 0u;
    uint8_t index, count, next;

    ram[global(cpu, 0x6820u)] = 1u;
    count = ram[global(cpu, 0x6C94u)];
    ram[local(cpu, 43u)] = count;
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 1u);
    subtract_flags(cpu, 1u, count, 0xFFu, 0x80u);
    if (count == 0u)
        return PR_U86_0F4F_RETURNED;
    ram[local(cpu, 42u)] = 1u;

    for (;;) {
        pr_u86_0f4f_status status;
        uint16_t carry;

        if (visited == max_targets) {
            cpu->ip = 0x0F82u;
            return PR_U86_0F4F_LIMIT;
        }
        ++visited;
        status = filter_slot(ram, size, cpu, host, context);
        if (status != PR_U86_0F4F_RETURNED)
            return status;
        index = ram[local(cpu, 42u)];
        count = ram[local(cpu, 43u)];
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | index);
        subtract_flags(cpu, index, count, 0xFFu, 0x80u);
        if (index == count)
            return PR_U86_0F4F_RETURNED;

        carry = (uint16_t)(cpu->flags & 1u);
        next = (uint8_t)(index + 1u);
        ram[local(cpu, 42u)] = next;
        subtract_flags(cpu, next, 0u, 0xFFu, 0x80u);
        cpu->flags |= (uint16_t)(carry | (index == 0x7Fu ? 0x0800u : 0u) |
                                 ((index & 0x0Fu) == 0x0Fu ? 0x0010u : 0u));
    }
}

pr_u86_0f4f_status pr_u86_target_filter_0f4f_cpu(
    uint8_t *ram, size_t size, pr_u86_0f4f_cpu *cpu, unsigned max_targets,
    pr_u86_0f4f_host host, void *context)
{
    pr_u86_0f4f_status status;
    uint16_t caller, ip;
    size_t at;

    if (!ram || size != PR_SYSTEM_0B25_RAM_SIZE || !cpu || cpu->ip != 0x0F4Fu ||
        cpu->sp < 0x0040u || cpu->sp > 0xFFF6u)
        return PR_U86_0F4F_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 44u, 0xFFFFu, 0x8000u);
    status = copy_text(ram, size, cpu);
    if (status != PR_U86_0F4F_RETURNED)
        return status;
    status = filter_targets(ram, size, cpu, max_targets, host, context);
    if (status != PR_U86_0F4F_RETURNED)
        return status;

    cpu->ip = 0x0FE5u;
    if (cpu->sp < 18u || cpu->bp < 41u)
        return PR_U86_0F4F_FRAME;
    push_byte_argument(ram, cpu, ram[global(cpu, 0x681Bu)]);
    for (unsigned i = 0u; i < 4u; ++i)
        push_byte_argument(ram, cpu, 0u);
    cpu->di = (uint16_t)(cpu->bp - 41u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    caller = cpu->cs;
    push_word(ram, cpu, caller);
    cpu->ip = 0x0FFBu;
    at = physical(caller, cpu->ip);
    if (ram[at] != 0xE8u || word_at(ram, (at + 1u) & MASK) != 0xF8C5u)
        return PR_U86_0F4F_CODE;
    push_word(ram, cpu, 0x0FFEu);
    cpu->ip = 0x08C3u;
    if (!host || host(context, PR_U86_0F4F_WORKER, ram, size, cpu))
        return PR_U86_0F4F_HOST_STOP;
    if (cpu->cs != caller || cpu->ip != 0x0FFEu)
        return PR_U86_0F4F_TRANSFER;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_0F4F_FRAME;

    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    cpu->sp = (uint16_t)(cpu->sp + 6u);
    return PR_U86_0F4F_RETURNED;
}
