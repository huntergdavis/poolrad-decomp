/* GAME.OVR U86 [2C43,2DF8); docs/re/U86_RESTORATION_2C43_CPU.md. */
#include "poolrad/recovered/overlay_u86_restoration_2c43_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t word_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void set_result_flags(pr_u86_2c43_cpu *cpu, uint16_t value,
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

static void push_word(uint8_t *ram, pr_u86_2c43_cpu *cpu, uint16_t value)
{
    size_t at;

    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop_word(const uint8_t *ram, pr_u86_2c43_cpu *cpu)
{
    const uint16_t value = word_at(ram, physical(cpu->ss, cpu->sp));

    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static int enter_far_call(uint8_t *ram, pr_u86_2c43_cpu *cpu, uint16_t site,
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

static uint8_t read_byte(const uint8_t *ram, uint16_t segment, uint16_t offset)
{
    return ram[physical(segment, offset)];
}

static uint16_t read_word(const uint8_t *ram, uint16_t segment, uint16_t offset)
{
    return word_at(ram, physical(segment, offset));
}

static void write_word(uint8_t *ram, uint16_t segment, uint16_t offset, uint16_t value)
{
    const size_t at = physical(segment, offset);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static uint16_t local(const pr_u86_2c43_cpu *cpu, uint16_t displacement)
{
    return (uint16_t)(cpu->bp - displacement);
}

static uint16_t extend_byte(uint8_t value)
{
    return (uint16_t)(value | ((value & 0x80u) ? 0xFF00u : 0u));
}

static void set_al(pr_u86_2c43_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
}

static void compare(pr_u86_2c43_cpu *cpu, uint16_t left, uint16_t right,
                    uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((left - right) & mask);
    uint16_t arithmetic = left < right ? 0x0001u : 0u;

    if (((left ^ right ^ result) & 0x10u) != 0u)
        arithmetic |= 0x0010u;
    if (((left ^ right) & (left ^ result) & sign) != 0u)
        arithmetic |= 0x0800u;
    set_result_flags(cpu, result, sign, arithmetic);
}

static int less_than_saved_threshold(uint8_t *ram, pr_u86_2c43_cpu *cpu)
{
    const uint16_t high = read_word(ram, cpu->ss, local(cpu, 9u));
    uint16_t low;

    compare(cpu, cpu->dx, high, 0xFFFFu, 0x8000u);
    if (cpu->dx != high)
        return (cpu->dx ^ 0x8000u) < (high ^ 0x8000u);
    low = read_word(ram, cpu->ss, local(cpu, 11u));
    compare(cpu, cpu->ax, low, 0xFFFFu, 0x8000u);
    return cpu->ax < low;
}

static void load_member(const uint8_t *ram, pr_u86_2c43_cpu *cpu)
{
    const size_t at = physical(cpu->ss, local(cpu, 4u));

    cpu->di = word_at(ram, at);
    cpu->es = word_at(ram, (at + 2u) & MASK);
}

static void push_member(uint8_t *ram, pr_u86_2c43_cpu *cpu)
{
    push_word(ram, cpu, read_word(ram, cpu->ss, local(cpu, 2u)));
    push_word(ram, cpu, read_word(ram, cpu->ss, local(cpu, 4u)));
}

static void adjust_health(uint8_t *ram, pr_u86_2c43_cpu *cpu)
{
    static const uint16_t fields[] = {0x32u, 0x11Bu, 0xB1u};
    uint16_t dividend;
    size_t at;

    load_member(ram, cpu);
    cpu->cx = read_byte(ram, cpu->es, (uint16_t)(cpu->di + 0x74u));
    load_member(ram, cpu);
    dividend = read_byte(ram, cpu->es, (uint16_t)(cpu->di + 0x75u));
    cpu->ax = (uint16_t)(dividend / cpu->cx);
    cpu->dx = (uint16_t)(dividend % cpu->cx);
    ram[physical(cpu->ss, local(cpu, 5u))] = (uint8_t)cpu->ax;

    for (size_t i = 0u; i < sizeof fields / sizeof fields[0]; ++i) {
        set_al(cpu, read_byte(ram, cpu->ss, local(cpu, 5u)));
        load_member(ram, cpu);
        at = physical(cpu->es, (uint16_t)(cpu->di + fields[i]));
        ram[at] = (uint8_t)(ram[at] + (uint8_t)cpu->ax);
    }

    set_al(cpu, read_byte(ram, cpu->ss, local(cpu, 5u)));
    load_member(ram, cpu);
    at = physical(cpu->es, (uint16_t)(cpu->di + 0x75u));
    ram[at] = (uint8_t)(ram[at] - (uint8_t)cpu->ax);
    load_member(ram, cpu);
    at = physical(cpu->es, (uint16_t)(cpu->di + 0x74u));
    ram[at] = (uint8_t)(ram[at] - 1u);
}

static void threshold_address(const uint8_t *ram, pr_u86_2c43_cpu *cpu)
{
    const uint8_t next = (uint8_t)(read_byte(ram, cpu->ss, local(cpu, 7u)) + 1u);
    const uint16_t index = extend_byte(read_byte(ram, cpu->ss, local(cpu, 13u)));
    const uint32_t row = (uint32_t)index * 0x38u;

    cpu->cx = (uint16_t)(4u * extend_byte(next));
    cpu->ax = (uint16_t)row;
    cpu->dx = (uint16_t)(row >> 16u);
    cpu->di = (uint16_t)(cpu->ax + cpu->cx);
}

static void load_threshold(const uint8_t *ram, pr_u86_2c43_cpu *cpu)
{
    threshold_address(ram, cpu);
    cpu->ax = read_word(ram, cpu->ds, (uint16_t)(cpu->di + 0x409Bu));
    cpu->dx = read_word(ram, cpu->ds, (uint16_t)(cpu->di + 0x409Du));
}

static pr_u86_2c43_status call_host(uint8_t *ram, size_t ram_size,
                                     pr_u86_2c43_cpu *cpu, uint16_t site,
                                     uint16_t target, pr_u86_2c43_host host,
                                     void *context)
{
    const uint16_t caller = cpu->cs;

    if (!enter_far_call(ram, cpu, site, target))
        return PR_U86_2C43_CODE;
    if (!host || host(context, ram, ram_size, cpu))
        return PR_U86_2C43_HOST_STOP;
    return cpu->cs == caller && cpu->ip == (uint16_t)(site + 5u)
        ? PR_U86_2C43_RETURNED : PR_U86_2C43_TRANSFER;
}

static pr_u86_2c43_status scan_classes(uint8_t *ram, size_t ram_size,
                                        pr_u86_2c43_cpu *cpu,
                                        pr_u86_2c43_host host, void *context)
{
    uint8_t index, level;
    uint16_t high;
    pr_u86_2c43_status status;

    ram[physical(cpu->ss, local(cpu, 6u))] = 13u;
    write_word(ram, cpu->ss, local(cpu, 11u), 0x9680u);
    write_word(ram, cpu->ss, local(cpu, 9u), 0x0098u);
    ram[physical(cpu->ss, local(cpu, 13u))] = 0u;

    for (unsigned step = 0u; step < 8u; ++step) {
        index = read_byte(ram, cpu->ss, local(cpu, 13u));
        cpu->ax = extend_byte(index);
        load_member(ram, cpu);
        cpu->di = (uint16_t)(cpu->di + cpu->ax);
        level = read_byte(ram, cpu->es, (uint16_t)(cpu->di + 0x96u));
        set_al(cpu, level);
        ram[physical(cpu->ss, local(cpu, 7u))] = level;

        if (level != 0u && level < 0x80u &&
            (extend_byte(level) ^ 0x8000u) <=
            (extend_byte(read_byte(ram, cpu->ss, local(cpu, 6u))) ^ 0x8000u)) {
            threshold_address(ram, cpu);
            high = read_word(ram, cpu->ds, (uint16_t)(cpu->di + 0x409Du));
            if (high < 0x8000u &&
                (high != 0u || read_word(ram, cpu->ds, (uint16_t)(cpu->di + 0x409Bu)) != 0u)) {
                load_threshold(ram, cpu);
                if (less_than_saved_threshold(ram, cpu)) {
                    cpu->ip = 0x2D40u;
                    if (cpu->sp < 10u)
                        return PR_U86_2C43_FRAME;
                    push_member(ram, cpu);
                    set_al(cpu, read_byte(ram, cpu->ss, local(cpu, 13u)));
                    push_word(ram, cpu, cpu->ax);
                    status = call_host(ram, ram_size, cpu, 0x2D4Au, 0x2F57u, host, context);
                    if (status != PR_U86_2C43_RETURNED)
                        return status;
                    if ((uint8_t)cpu->ax == 0u) {
                        set_al(cpu, read_byte(ram, cpu->ss, local(cpu, 7u)));
                        ram[physical(cpu->ss, local(cpu, 6u))] = (uint8_t)cpu->ax;
                        set_al(cpu, read_byte(ram, cpu->ss, local(cpu, 13u)));
                        ram[physical(cpu->ss, local(cpu, 12u))] = (uint8_t)cpu->ax;
                        load_threshold(ram, cpu);
                        write_word(ram, cpu->ss, local(cpu, 11u), cpu->ax);
                        write_word(ram, cpu->ss, local(cpu, 9u), cpu->dx);
                    }
                }
            }
        }

        index = read_byte(ram, cpu->ss, local(cpu, 13u));
        compare(cpu, index, 7u, 0xFFu, 0x80u);
        if (index == 7u)
            return PR_U86_2C43_RETURNED;
        if (step == 7u) {
            cpu->ip = 0x2CC2u;
            return PR_U86_2C43_SCAN_LIMIT;
        }
        ram[physical(cpu->ss, local(cpu, 13u))] = (uint8_t)(index + 1u);
    }

    return PR_U86_2C43_SCAN_LIMIT;
}

static void restore_level(uint8_t *ram, pr_u86_2c43_cpu *cpu)
{
    size_t at;

    cpu->ax = extend_byte(read_byte(ram, cpu->ss, local(cpu, 12u)));
    load_member(ram, cpu);
    cpu->di = (uint16_t)(cpu->di + cpu->ax);
    at = physical(cpu->es, (uint16_t)(cpu->di + 0x96u));
    ram[at] = (uint8_t)(ram[at] + 1u);

    load_member(ram, cpu);
    cpu->ax = read_word(ram, cpu->es, (uint16_t)(cpu->di + 0xACu));
    cpu->dx = read_word(ram, cpu->es, (uint16_t)(cpu->di + 0xAEu));
    if (less_than_saved_threshold(ram, cpu)) {
        cpu->ax = read_word(ram, cpu->ss, local(cpu, 11u));
        cpu->dx = read_word(ram, cpu->ss, local(cpu, 9u));
        load_member(ram, cpu);
        write_word(ram, cpu->es, (uint16_t)(cpu->di + 0xACu), cpu->ax);
        write_word(ram, cpu->es, (uint16_t)(cpu->di + 0xAEu), cpu->dx);
    }
}

static pr_u86_2c43_status notify_restored(uint8_t *ram, size_t ram_size,
                                          pr_u86_2c43_cpu *cpu,
                                          pr_u86_2c43_host host, void *context)
{
    const uint16_t caller = cpu->cs;
    pr_u86_2c43_status status;

    cpu->ip = 0x2DC9u;
    if (cpu->sp < 8u)
        return PR_U86_2C43_FRAME;
    push_member(ram, cpu);
    status = call_host(ram, ram_size, cpu, 0x2DCFu, 0x0025u, host, context);
    if (status != PR_U86_2C43_RETURNED)
        return status;

    cpu->ip = 0x2DD4u;
    if (cpu->sp < 16u || cpu->bp < 25u)
        return PR_U86_2C43_FRAME;
    push_member(ram, cpu);
    cpu->di = local(cpu, 25u);
    push_word(ram, cpu, cpu->ss);
    push_word(ram, cpu, cpu->di);
    cpu->di = 0x2C37u;
    push_word(ram, cpu, caller);
    push_word(ram, cpu, cpu->di);
    if (!enter_far_call(ram, cpu, 0x2DE4u, 0x0B0Bu))
        return PR_U86_2C43_CODE;
    if (pr_system_strload_0b0b(ram, ram_size, cpu) != PR_SYSTEM_LEAF_RETURNED)
        return PR_U86_2C43_CALLEE_STOP;
    if (cpu->cs != caller || cpu->ip != 0x2DE9u)
        return PR_U86_2C43_TRANSFER;

    set_al(cpu, 10u);
    push_word(ram, cpu, cpu->ax);
    set_al(cpu, 1u);
    push_word(ram, cpu, cpu->ax);
    return call_host(ram, ram_size, cpu, 0x2DEFu, 0x16ECu, host, context);
}

pr_u86_2c43_status pr_u86_restoration_2c43_cpu(
    uint8_t *ram, size_t ram_size, pr_u86_2c43_cpu *cpu,
    pr_u86_2c43_host host, void *context)
{
    pr_u86_2c43_status status;
    uint8_t drained;

    if (!ram || ram_size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu ||
        cpu->ip != 0x2C43u || cpu->sp < 0x0030u || cpu->sp > 0xFFFCu)
        return PR_U86_2C43_ARGUMENT;

    push_word(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = local(cpu, 26u);
    cpu->ax = read_word(ram, cpu->ds, 0x6C95u);
    cpu->dx = read_word(ram, cpu->ds, 0x6C97u);
    write_word(ram, cpu->ss, local(cpu, 4u), cpu->ax);
    write_word(ram, cpu->ss, local(cpu, 2u), cpu->dx);
    load_member(ram, cpu);
    drained = read_byte(ram, cpu->es, (uint16_t)(cpu->di + 0x74u));
    compare(cpu, drained, 0u, 0xFFu, 0x80u);
    if (drained != 0u) {
        adjust_health(ram, cpu);
        status = scan_classes(ram, ram_size, cpu, host, context);
        if (status != PR_U86_2C43_RETURNED)
            return status;
        restore_level(ram, cpu);
        status = notify_restored(ram, ram_size, cpu, host, context);
        if (status != PR_U86_2C43_RETURNED)
            return status;
    }

    cpu->sp = cpu->bp;
    cpu->ip = 0x2DF6u;
    if (cpu->sp > 0xFFFAu)
        return PR_U86_2C43_FRAME;
    cpu->bp = pop_word(ram, cpu);
    cpu->ip = pop_word(ram, cpu);
    cpu->cs = pop_word(ram, cpu);
    return PR_U86_2C43_RETURNED;
}
