/* GAME.OVR U38 [18B5,1928). Evidence: docs/re/U38_HANDLER_18B5_CPU.md. */
#include "poolrad/recovered/overlay_u38_handler_18b5_cpu.h"

#include "poolrad/recovered/overlay_u3c6_slot_getters_cpu.h"
#include "poolrad/recovered/overlay_u9e_list_append_0e52_cpu.h"

#include <string.h>

#define RAM_MASK (PR_U38_001F_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & RAM_MASK;
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & RAM_MASK] << 8u));
}

static void write_word(uint8_t *ram, size_t at, uint16_t value)
{
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & RAM_MASK] = (uint8_t)(value >> 8u);
}

static void push16(uint8_t *ram, pr_u38_001f_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    write_word(ram, physical(cpu->ss, cpu->sp), value);
}

static uint16_t pop16(const uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    uint16_t value = read_word(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void load_far(const uint8_t *ram, pr_u38_001f_cpu *cpu, size_t at)
{
    cpu->di = read_word(ram, at);
    cpu->es = read_word(ram, (at + 2u) & RAM_MASK);
}

static void push_target(uint8_t *ram, pr_u38_001f_cpu *cpu)
{
    push16(ram, cpu, read_word(ram, physical(cpu->ds, 0x6828u)));
    push16(ram, cpu, read_word(ram, physical(cpu->ds, 0x6826u)));
}

static void push_al(uint8_t *ram, pr_u38_001f_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | value);
    push16(ram, cpu, cpu->ax);
}

static void zero_ax(pr_u38_001f_cpu *cpu)
{
    cpu->ax = 0u;
    cpu->flags = (uint16_t)((cpu->flags & ~0x08D5u) | 0x0044u);
}

/* A nonzero entry resolves the loaded stub for a composed callee. The
 * dispatcher host receives the state before the stub executes. */
static pr_u38_18b5_status enter_call(uint8_t *ram, pr_u38_001f_cpu *cpu,
                                     uint16_t site, uint16_t stub, uint16_t entry)
{
    size_t at = physical(cpu->cs, site);
    uint16_t target_segment;
    uint16_t target_offset = stub;

    cpu->ip = site;
    if (ram[at] != 0x9Au || read_word(ram, (at + 1u) & RAM_MASK) != stub)
        return PR_U38_18B5_CODE;
    target_segment = read_word(ram, (at + 3u) & RAM_MASK);
    if (entry != 0u) {
        at = physical(target_segment, stub);
        if (ram[at] != 0xEAu || read_word(ram, (at + 1u) & RAM_MASK) != entry)
            return PR_U38_18B5_CODE;
        target_segment = read_word(ram, (at + 3u) & RAM_MASK);
        target_offset = entry;
    }
    push16(ram, cpu, cpu->cs);
    push16(ram, cpu, (uint16_t)(site + 5u));
    cpu->cs = target_segment;
    cpu->ip = target_offset;
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status check_return(const pr_u38_001f_cpu *cpu, int stopped,
                                       uint16_t caller_cs, uint16_t return_ip)
{
    if (stopped)
        return PR_U38_18B5_CALLEE_STOP;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_18B5_TRANSFER;
    return PR_U38_18B5_RETURNED;
}

static pr_u38_18b5_status get_slot(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                   size_t slot_visits)
{
    uint16_t caller_cs = cpu->cs;
    pr_u3c6_getter_cpu inner;
    pr_u3c6_getter_status result;
    pr_u38_18b5_status status = enter_call(ram, cpu, 0x18E4u, 0x006Bu, 0x0C5Fu);

    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (slot getter)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u3c6_slot_getter_cpu(ram, size, &inner, slot_visits);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_U3C6_GETTER_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    return check_return(cpu, result != PR_U3C6_GETTER_OK, caller_cs, 0x18E9u);
}

static pr_u38_18b5_status append(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                 const pr_u38_18b5_io *io, uint16_t site)
{
    uint16_t caller_cs = cpu->cs;
    pr_u9e_0e52_cpu inner;
    pr_u9e_0e52_status result;
    pr_u38_18b5_status status = enter_call(ram, cpu, site, 0x0052u, 0x0E52u);

    if (status != PR_U38_18B5_RETURNED)
        return status;
    _Static_assert(sizeof(inner) == sizeof(*cpu), "CPU layout (append)");
    memcpy(&inner, cpu, sizeof inner);
    result = pr_u9e_list_append_0e52_cpu(ram, size, &inner, io->heap_steps, io->links, NULL);
    memcpy(cpu, &inner, sizeof inner);
    if (result == PR_U9E_0E52_TRANSFER)
        return PR_U38_18B5_TRANSFER;
    return check_return(cpu, result != PR_U9E_0E52_OK, caller_cs, (uint16_t)(site + 5u));
}

pr_u38_18b5_status pr_u38_handler_18b5_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_18b5_io *io)
{
    uint16_t caller_cs;
    pr_u38_18b5_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || !io || cpu->ip != 0x18B5u ||
        cpu->sp < 0x40u || cpu->sp > 0xFFF2u)
        return PR_U38_18B5_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    load_far(ram, cpu, physical(cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    load_far(ram, cpu, physical(cpu->es, (uint16_t)(cpu->di + 0x0108u)));
    cpu->ax = read_word(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x0Au)));
    cpu->dx = read_word(ram, physical(cpu->es, (uint16_t)(cpu->di + 0x0Cu)));
    write_word(ram, physical(cpu->ds, 0x6826u), cpu->ax);
    write_word(ram, physical(cpu->ds, 0x6828u), cpu->dx);

    push16(ram, cpu, read_word(ram, physical(cpu->ss, (uint16_t)(cpu->bp + 0x0Eu))));
    push16(ram, cpu, read_word(ram, physical(cpu->ss, (uint16_t)(cpu->bp + 0x0Cu))));
    push_al(ram, cpu, 0x4Bu);
    cpu->ax = 0x00CFu;
    push16(ram, cpu, cpu->ax);
    push_target(ram, cpu);
    status = get_slot(ram, size, cpu, io->slot_visits);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 1u);
    status = append(ram, size, cpu, io, 0x18EDu);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_target(ram, cpu);
    push_al(ram, cpu, 0x3Au);
    zero_ax(cpu);
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0xFFu);
    push_al(ram, cpu, 0u);
    status = append(ram, size, cpu, io, 0x1906u);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    push_al(ram, cpu, 0x3Au);
    push_target(ram, cpu);
    zero_ax(cpu);
    cpu->dx = 0u;
    push16(ram, cpu, cpu->dx);
    push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0u);
    status = enter_call(ram, cpu, 0x191Fu, 0x0025u, 0u);
    if (status != PR_U38_18B5_RETURNED)
        return status;
    status = check_return(cpu, !io->dispatch || io->dispatch(io->context, ram, size, cpu),
                          caller_cs, 0x1924u);
    if (status != PR_U38_18B5_RETURNED)
        return status;

    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_18B5_RETURNED;
}
