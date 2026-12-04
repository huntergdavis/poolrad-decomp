/* GAME.OVR U86 [328A,3305); docs/re/U86_ITEM_SPELL_CLEAR_328A_CPU.md. */
#include "poolrad/recovered/overlay_u86_item_spell_clear_328a_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void set_result_flags(pr_u86_328a_cpu *cpu, uint16_t value,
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

static void push_word(uint8_t *ram, pr_u86_328a_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_328a_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}


static size_t local(const pr_u86_328a_cpu *cpu, unsigned distance)
{
    return physical(cpu->ss, (uint16_t)(cpu->bp - distance));
}

static uint16_t argument(const uint8_t *ram, const pr_u86_328a_cpu *cpu, unsigned offset)
{
    return word_at(ram, physical(cpu->ss, (uint16_t)(cpu->bp + offset)));
}

static size_t item_field(const uint8_t *ram, pr_u86_328a_cpu *cpu,
                         uint16_t index, uint16_t field)
{
    cpu->di = (uint16_t)(argument(ram, cpu, 8u) + index);
    cpu->es = argument(ram, cpu, 10u);
    return physical(cpu->es, (uint16_t)(cpu->di + field));
}

static void compare_byte(pr_u86_328a_cpu *cpu, uint8_t left, uint8_t right)
{
    const uint8_t result = (uint8_t)(left - right);
    const uint16_t arithmetic = (uint16_t)((left < right ? 1u : 0u) |
        ((left ^ right ^ result) & 0x10u) |
        (((left ^ right) & (left ^ result) & 0x80u) << 4u));

    set_result_flags(cpu, result, 0x80u, arithmetic);
}

static pr_u86_328a_status release_item(
    uint8_t *ram, size_t size, pr_u86_328a_cpu *cpu, pr_u86_328a_host host, void *context)
{
    const uint16_t caller = cpu->cs;
    const size_t site = physical(caller, 0x32FAu);
    uint16_t segment;

    push_word(ram, cpu, argument(ram, cpu, 14u));
    push_word(ram, cpu, argument(ram, cpu, 12u));
    push_word(ram, cpu, argument(ram, cpu, 10u));
    push_word(ram, cpu, argument(ram, cpu, 8u));
    cpu->ip = 0x32FAu;
    if (ram[site] != 0x9Au || word_at(ram, (site + 1u) & MASK) != 0x1509u)
        return PR_U86_328A_CODE;
    segment = word_at(ram, (site + 3u) & MASK);
    push_word(ram, cpu, caller);
    push_word(ram, cpu, 0x32FFu);
    cpu->cs = segment;
    cpu->ip = 0x1509u;
    if (!host || host(context, ram, size, cpu))
        return PR_U86_328A_HOST_STOP;
    return cpu->cs == caller && cpu->ip == 0x32FFu ? PR_U86_328A_RETURNED : PR_U86_328A_TRANSFER;
}

pr_u86_328a_status pr_u86_item_spell_clear_328a_cpu(
    uint8_t *ram, size_t size, pr_u86_328a_cpu *cpu, pr_u86_328a_host host, void *context)
{
    uint16_t ip;
    uint8_t index, match, count;
    size_t address;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || cpu->ip != 0x328Au ||
        cpu->sp < 0x0012u || cpu->sp > 0xFFF2u)
        return PR_U86_328A_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(cpu->sp - 4u);
    ram[local(cpu, 1u)] = (uint8_t)(argument(ram, cpu, 6u) & 0x7Fu);
    ram[local(cpu, 3u)] = 0u;

    /* The comparison after the scan overwrites all scan status flags. */
    for (index = 1u; index <= 3u; ++index) {
        ram[local(cpu, 2u)] = index;
        address = item_field(ram, cpu, index, 0x3Bu);
        cpu->ax = (uint16_t)(ram[address] & 0x7Fu);
        if (cpu->ax == ram[local(cpu, 1u)]) {
            cpu->ax = index;
            ram[local(cpu, 3u)] = index;
        }
    }

    match = ram[local(cpu, 3u)];
    compare_byte(cpu, match, 0u);
    if (match != 0u) {
        cpu->ax = match;
        ram[item_field(ram, cpu, match, 0x3Bu)] = 0u;
        address = item_field(ram, cpu, 0u, 0x30u);
        ram[address] = (uint8_t)(ram[address] - 1u);
        count = ram[item_field(ram, cpu, 0u, 0x30u)];
        compare_byte(cpu, count, 0xD2u);
        if (count < 0xD2u) {
            const pr_u86_328a_status status = release_item(ram, size, cpu, host, context);
            if (status != PR_U86_328A_RETURNED)
                return status;
        }
    }

    cpu->ip = 0x32FFu;
    if (cpu->bp > 0xFFFAu)
        return PR_U86_328A_FRAME;
    cpu->sp = cpu->bp;
    cpu->bp = pop_word(ram, cpu);
    ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    cpu->ip = ip;
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U86_328A_RETURNED;
}
