#include "poolrad/recovered/resident_0709_timed_message_0d68_cpu.h"

#include "poolrad/recovered/resident_0709_delay_wrapper_0dbe_cpu.h"
#include "poolrad/recovered/resident_0709_space_05eb_cpu.h"
#include "poolrad/recovered/system_strstore_fullstate_0b25.h"

#include <string.h>

typedef pr_r0709_printer_cpu cpu_t;

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & (PR_BUS_RAM_SIZE - 1u);
}

static unsigned ordinary(uint16_t segment)
{
    return segment < 0x9000u || segment >= 0xB000u;
}

static uint16_t read_word(const pr_bus *bus, uint16_t segment, uint16_t offset)
{
    size_t address = physical(segment, offset);
    size_t next = (address + 1u) & (PR_BUS_RAM_SIZE - 1u);
    return (uint16_t)(bus->ram[address] | ((uint16_t)bus->ram[next] << 8u));
}

static void push(pr_bus *bus, cpu_t *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    size_t address = physical(cpu->ss, cpu->sp);
    bus->ram[address] = (uint8_t)value;
    bus->ram[(address + 1u) & (PR_BUS_RAM_SIZE - 1u)] = (uint8_t)(value >> 8u);
}

static uint16_t pop(const pr_bus *bus, cpu_t *cpu)
{
    uint16_t value = read_word(bus, cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void push_al(pr_bus *bus, cpu_t *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push(bus, cpu, cpu->ax);
}

static void reserve_locals(cpu_t *cpu)
{
    uint16_t before = cpu->sp;
    uint16_t after = (uint16_t)(before - 0x2Au);
    uint8_t parity = (uint8_t)after;
    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    cpu->flags &= (uint16_t)~0x08D5u;
    if (before < 0x2Au) cpu->flags |= 1u;
    if ((parity & 1u) == 0u) cpu->flags |= 4u;
    if ((before ^ 0x2Au ^ after) & 0x10u) cpu->flags |= 0x10u;
    if (after == 0u) cpu->flags |= 0x40u;
    if (after & 0x8000u) cpu->flags |= 0x80u;
    if ((before ^ 0x2Au) & (before ^ after) & 0x8000u) cpu->flags |= 0x800u;
    cpu->sp = after;
}

static pr_r0709_message_status finish_call(cpu_t *cpu, uint16_t cs, uint16_t next,
                                           pr_r0709_message_diagnostic *diag, int status)
{
    diag->callee_status = status;
    if (status != 0) return PR_R0709_MESSAGE_CALLEE;
    if (cpu->cs != cs || cpu->ip != next) return PR_R0709_MESSAGE_TRANSFER;
    return PR_R0709_MESSAGE_OK;
}

static pr_r0709_message_status call_near(
    pr_bus *bus, cpu_t *cpu, uint16_t site, uint16_t target,
    size_t display_budget, uint64_t delay_budget, pr_r0709_message_diagnostic *diag)
{
    uint16_t cs = cpu->cs;
    uint16_t next = (uint16_t)(site + 3u);
    int status;

    push(bus, cpu, cs);
    cpu->ip = site;
    diag->call_site = site;
    diag->callee_status = -1;
    if (bus->ram[physical(cs, site)] != 0xE8u ||
        read_word(bus, cs, (uint16_t)(site + 1u)) != (uint16_t)(target - next))
        return PR_R0709_MESSAGE_CODE;

    push(bus, cpu, next);
    cpu->ip = target;
    if (target == 0x05EBu) {
        pr_r0709_space_cpu inner;
        _Static_assert(sizeof inner == sizeof *cpu, "CPU layout");
        memcpy(&inner, cpu, sizeof inner);
        status = pr_r0709_space_05eb_cpu(bus, PR_BUS_RAM_SIZE, &inner, display_budget, NULL);
        memcpy(cpu, &inner, sizeof inner);
    } else if (target == 0x0626u) {
        status = pr_r0709_printer_0626_cpu(bus, PR_BUS_RAM_SIZE, cpu,
                                          display_budget, display_budget, NULL);
    } else {
        pr_r0709_delay_cpu inner;
        _Static_assert(sizeof inner == sizeof *cpu, "CPU layout");
        memcpy(&inner, cpu, sizeof inner);
        status = pr_r0709_delay_wrapper_0dbe_cpu(bus->ram, PR_BUS_RAM_SIZE, &inner,
                                               delay_budget, NULL);
        memcpy(cpu, &inner, sizeof inner);
    }
    return finish_call(cpu, cs, next, diag, status);
}

static pr_r0709_message_status clear_row(
    pr_bus *bus, cpu_t *cpu, uint16_t site, size_t budget, pr_r0709_message_diagnostic *diag)
{
    push_al(bus, cpu, 0);
    push_al(bus, cpu, 24);
    push_al(bus, cpu, 0);
    push_al(bus, cpu, 40);
    return call_near(bus, cpu, site, 0x05EBu, budget, 0, diag);
}

pr_r0709_message_status pr_r0709_timed_message_0d68_cpu(
    pr_bus *bus, size_t size, cpu_t *cpu, size_t display_budget,
    uint64_t delay_budget, pr_r0709_message_diagnostic *diag)
{
    pr_r0709_message_diagnostic fallback;
    pr_r0709_message_status result;
    pr_system_0b25_cpu store;
    uint16_t cs;

    if (diag == NULL) diag = &fallback;
    *diag = (pr_r0709_message_diagnostic){0, -1};
    if (bus == NULL || bus->ram == NULL || bus->ega == NULL || cpu == NULL ||
        size != PR_BUS_RAM_SIZE || cpu->ip != 0x0D68u ||
        cpu->sp < 0x0200u || cpu->sp > 0xFFF6u ||
        !ordinary(cpu->cs) || !ordinary(cpu->ds) || !ordinary(cpu->ss) ||
        !ordinary(read_word(bus, cpu->ss, (uint16_t)(cpu->sp + 8u))))
        return PR_R0709_MESSAGE_ARGUMENT;

    cs = cpu->cs;
    push(bus, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    reserve_locals(cpu);
    cpu->di = read_word(bus, cpu->ss, (uint16_t)(cpu->bp + 8u));
    cpu->es = read_word(bus, cpu->ss, (uint16_t)(cpu->bp + 10u));
    push(bus, cpu, cpu->es);
    push(bus, cpu, cpu->di);
    cpu->di = (uint16_t)(cpu->bp - 0x29u);
    push(bus, cpu, cpu->ss);
    push(bus, cpu, cpu->di);
    cpu->ax = 40u;
    push(bus, cpu, cpu->ax);
    cpu->ip = 0x0D7Cu;
    diag->call_site = cpu->ip;
    if (bus->ram[physical(cs, cpu->ip)] != 0x9Au ||
        read_word(bus, cs, 0x0D7Du) != 0x0B25u ||
        !ordinary(read_word(bus, cs, 0x0D7Fu)))
        return PR_R0709_MESSAGE_CODE;

    push(bus, cpu, cs);
    push(bus, cpu, 0x0D81u);
    cpu->cs = read_word(bus, cs, 0x0D7Fu);
    cpu->ip = 0x0B25u;
    _Static_assert(sizeof store == sizeof *cpu, "CPU layout");
    memcpy(&store, cpu, sizeof store);
    int store_status = pr_system_strstore_0b25(bus->ram, size, &store);
    memcpy(cpu, &store, sizeof store);
    result = finish_call(cpu, cs, 0x0D81u, diag, store_status);
    if (result != PR_R0709_MESSAGE_OK) return result;

    result = clear_row(bus, cpu, 0x0D8Eu, display_budget, diag);
    if (result != PR_R0709_MESSAGE_OK) return result;

    push_al(bus, cpu, 0);
    push_al(bus, cpu, 24);
    push_al(bus, cpu, bus->ram[physical(cpu->ss, (uint16_t)(cpu->bp + 6u))]);
    cpu->di = (uint16_t)(cpu->bp - 0x29u);
    push(bus, cpu, cpu->ss);
    push(bus, cpu, cpu->di);
    result = call_near(bus, cpu, 0x0DA1u, 0x0626u, display_budget, 0, diag);
    if (result != PR_R0709_MESSAGE_OK) return result;
    result = call_near(bus, cpu, 0x0DA5u, 0x0DBEu, 0, delay_budget, diag);
    if (result != PR_R0709_MESSAGE_OK) return result;
    result = clear_row(bus, cpu, 0x0DB5u, display_budget, diag);
    if (result != PR_R0709_MESSAGE_OK) return result;

    cpu->sp = cpu->bp;
    cpu->bp = pop(bus, cpu);
    cpu->ip = pop(bus, cpu);
    cpu->cs = pop(bus, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 6u);
    return PR_R0709_MESSAGE_OK;
}
