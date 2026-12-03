/* GAME.OVR U38 [1399,1452) and [19D9,1A19).
 * Evidence: docs/re/U38_HANDLER_1399_CPU.md and docs/re/U38_HANDLER_19D9_CPU.md. */
#include "poolrad/recovered/overlay_u38_handler_1399_cpu.h"

#include "poolrad/recovered/system_string_leaves_cpu.h"

#include <string.h>

#define RAM_MASK (PR_U38_001F_RAM_SIZE - 1u)
#define ARITH_FLAGS 0x08D5u

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & RAM_MASK;
}

static uint16_t read16_at(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & RAM_MASK] << 8u));
}

static uint16_t read16(const uint8_t *ram, uint16_t segment, uint16_t offset)
{
    return read16_at(ram, physical(segment, offset));
}

static void push16(uint8_t *ram, pr_u38_001f_cpu *cpu, uint16_t value)
{
    size_t at;
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & RAM_MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop16(const uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    uint16_t value = read16(ram, cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static uint16_t subtract_flags(pr_u38_001f_cpu *cpu, uint16_t left,
                               uint16_t right, uint16_t mask, uint16_t sign)
{
    uint16_t result = (uint16_t)((left - right) & mask);
    uint16_t flags = (uint16_t)(cpu->flags & ~ARITH_FLAGS);
    uint8_t parity = (uint8_t)result;

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u)
        flags |= 0x0004u;
    if (left < right)
        flags |= 0x0001u;
    if (((left ^ right ^ result) & 0x0010u) != 0u)
        flags |= 0x0010u;
    if (result == 0u)
        flags |= 0x0040u;
    if ((result & sign) != 0u)
        flags |= 0x0080u;
    if (((left ^ right) & (left ^ result) & sign) != 0u)
        flags |= 0x0800u;
    cpu->flags = flags;
    return result;
}

static uint8_t *record_field(uint8_t *ram, pr_u38_001f_cpu *cpu,
                             uint16_t argument, uint16_t field)
{
    cpu->di = read16(ram, cpu->ss, (uint16_t)(cpu->bp + argument));
    cpu->es = read16(ram, cpu->ss, (uint16_t)(cpu->bp + argument + 2u));
    return &ram[physical(cpu->es, (uint16_t)(cpu->di + field))];
}

static void push_record(uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    push16(ram, cpu, read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    push16(ram, cpu, read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
}

static void push_al(uint8_t *ram, pr_u38_001f_cpu *cpu, uint8_t al)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | al);
    push16(ram, cpu, cpu->ax);
}

static void enter_call(uint8_t *ram, pr_u38_001f_cpu *cpu,
                       uint16_t cs, uint16_t ip, uint16_t return_ip)
{
    push16(ram, cpu, cpu->cs);
    push16(ram, cpu, return_ip);
    cpu->cs = cs;
    cpu->ip = ip;
}

static pr_u38_1399_status check_return(const pr_u38_001f_cpu *cpu, int stopped,
                                      uint16_t cs, uint16_t ip)
{
    if (stopped)
        return PR_U38_1399_CALLEE_STOP;
    if (cpu->cs != cs || cpu->ip != ip)
        return PR_U38_1399_TRANSFER;
    return PR_U38_1399_RETURNED;
}

static pr_u38_1399_status load_literal(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                      uint16_t local, uint16_t literal,
                                      uint16_t segment_operand, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    pr_system_leaf_cpu load;
    pr_system_leaf_status result;

    cpu->di = (uint16_t)(cpu->bp - local);
    push16(ram, cpu, cpu->ss);
    push16(ram, cpu, cpu->di);
    cpu->di = literal;
    push16(ram, cpu, caller_cs);
    push16(ram, cpu, cpu->di);
    enter_call(ram, cpu, read16(ram, caller_cs, segment_operand), 0x0B0Bu, return_ip);
    _Static_assert(sizeof(load) == sizeof(*cpu), "CPU layout (SYSTEM StrLoad)");
    memcpy(&load, cpu, sizeof load);
    result = pr_system_strload_0b0b(ram, size, &load);
    memcpy(cpu, &load, sizeof load);
    return check_return(cpu, result != PR_SYSTEM_LEAF_RETURNED, caller_cs, return_ip);
}

static pr_u38_1399_status call_host(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                   const pr_u38_1399_io *io, pr_u38_1399_target target,
                                   uint16_t cs, uint16_t ip, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    enter_call(ram, cpu, cs, ip, return_ip);
    return check_return(cpu, !io->call || io->call(io->context, target, ram, size, cpu),
                        caller_cs, return_ip);
}

pr_u38_1399_status pr_u38_handler_1399_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_1399_io *io)
{
    uint16_t caller_cs;
    uint8_t field;
    pr_u38_1399_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x1399u || !io)
        return PR_U38_1399_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 0x0010u, 0xFFFFu, 0x8000u);
    if (subtract_flags(cpu, ram[physical(cpu->ds, 0x681Fu)], 0u, 0x00FFu, 0x0080u) != 0u)
        goto finish;

    push_record(ram, cpu);
    status = load_literal(ram, size, cpu, 8u, 0x1382u, 0x13BCu, 0x13BEu);
    if (status != PR_U38_1399_RETURNED)
        return status;
    push_al(ram, cpu, 0x0Au);
    push_al(ram, cpu, 1u);
    status = call_host(ram, size, cpu, io, PR_U38_1399_WINDOW_16EC,
                       read16(ram, caller_cs, 0x13C7u), 0x16ECu, 0x13C9u);
    if (status != PR_U38_1399_RETURNED)
        return status;

    field = *record_field(ram, cpu, 0x0Cu, 0x15u);
    (void)subtract_flags(cpu, field, 2u, 0x00FFu, 0x0080u);
    if (field > 2u) {
        uint8_t *cell = record_field(ram, cpu, 0x0Cu, 0x15u);
        *cell = (uint8_t)subtract_flags(cpu, *cell, 2u, 0x00FFu, 0x0080u);
    } else {
        *record_field(ram, cpu, 0x0Cu, 0x15u) = 0u;
    }
    field = *record_field(ram, cpu, 0x0Cu, 0x15u);
    (void)subtract_flags(cpu, field, 3u, 0x00FFu, 0x0080u);
    if (field < 3u)
        *record_field(ram, cpu, 0x0Cu, 0x15u) = 3u;

    cpu->ax = *record_field(ram, cpu, 8u, 3u);
    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 4u);
    cpu->ax >>= 4u; /* CMP below replaces all arithmetic flags from XOR and SHR. */
    (void)subtract_flags(cpu, cpu->ax, 1u, 0xFFFFu, 0x8000u);
    if (cpu->ax > 1u) {
        pr_u38_001f_status gate;
        uint8_t *cell = record_field(ram, cpu, 8u, 3u);
        *cell = (uint8_t)subtract_flags(cpu, *cell, 0x10u, 0x00FFu, 0x0080u);
        push_record(ram, cpu);
        push_al(ram, cpu, 0x39u);
        push_al(ram, cpu, *record_field(ram, cpu, 8u, 3u));
        cpu->ax = 0xA8C0u;
        push16(ram, cpu, cpu->ax);
        enter_call(ram, cpu, caller_cs, 0x001Fu, 0x142Au);
        gate = pr_u38_gated_append_001f_cpu(ram, size, cpu, io->heap_steps, io->links, NULL);
        if (gate == PR_U38_001F_TRANSFER)
            return PR_U38_1399_TRANSFER;
        status = check_return(cpu, gate != PR_U38_001F_OK, caller_cs, 0x142Au);
        if (status != PR_U38_1399_RETURNED)
            return status;
        /* OR AL,AL publishes stored flags. Either branch reaches the epilogue. */
        (void)subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0x00FFu, 0x0080u);
    } else {
        push_record(ram, cpu);
        push_al(ram, cpu, 8u);
        status = load_literal(ram, size, cpu, 0x0Fu, 0x138Au, 0x1446u, 0x1448u);
        if (status != PR_U38_1399_RETURNED)
            return status;
        status = call_host(ram, size, cpu, io, PR_U38_1399_MESSAGE_0058,
                           caller_cs, 0x0058u, 0x144Cu);
        if (status != PR_U38_1399_RETURNED)
            return status;
    }

finish:
    cpu->sp = cpu->bp;
    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_1399_RETURNED;
}

static uint8_t load_argument_byte(const uint8_t *ram, pr_u38_001f_cpu *cpu,
                                  uint16_t argument, uint16_t field)
{
    size_t at = physical(cpu->ss, (uint16_t)(cpu->bp + argument));

    cpu->di = read16_at(ram, at);
    cpu->es = read16_at(ram, (at + 2u) & RAM_MASK);
    return ram[physical(cpu->es, (uint16_t)(cpu->di + field))];
}

pr_u38_1399_status pr_u38_handler_19d9_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_19d9_io *io)
{
    uint16_t caller_cs;
    pr_u38_1399_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x19D9u || !io)
        return PR_U38_1399_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 2u, 0xFFFFu, 0x8000u);
    push_record(ram, cpu);
    push_al(ram, cpu, load_argument_byte(ram, cpu, 0x0Cu, 0x011Bu));
    enter_call(ram, cpu, read16(ram, caller_cs, 0x19F1u), 0x008Eu, 0x19F3u);
    status = check_return(cpu, !io->probe || io->probe(io->context, ram, size, cpu),
                          caller_cs, 0x19F3u);
    if (status != PR_U38_1399_RETURNED)
        return status;

    /* For the stored flags, OR AL,AL is equivalent to subtracting zero. */
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0xFFu, 0x80u) == 0u) {
        pr_u38_001f_status gate;

        push_record(ram, cpu);
        push_al(ram, cpu, 0x4Eu);
        push_al(ram, cpu, load_argument_byte(ram, cpu, 8u, 3u));
        cpu->ax = 1u;
        push16(ram, cpu, cpu->ax);
        enter_call(ram, cpu, caller_cs, 0x001Fu, 0x1A10u);
        gate = pr_u38_gated_append_001f_cpu(ram, size, cpu, io->heap_steps, io->links, NULL);
        if (gate == PR_U38_001F_TRANSFER)
            return PR_U38_1399_TRANSFER;
        status = check_return(cpu, gate != PR_U38_001F_OK, caller_cs, 0x1A10u);
        if (status != PR_U38_1399_RETURNED)
            return status;
        ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = (uint8_t)cpu->ax;
    }

    cpu->sp = cpu->bp;
    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_1399_RETURNED;
}
