/* GAME.OVR U38 [165D,1671), [1671,1685), [1685,1699), [170B,171F),
 * [23A4,23C2), and [23C2,23E0).
 * Evidence: docs/re/U38_HANDLER_165D_CPU.md, docs/re/U38_HANDLER_1671_CPU.md,
 * docs/re/U38_HANDLER_1685_CPU.md, docs/re/U38_HANDLER_170B_CPU.md,
 * docs/re/U38_HANDLER_23A4_CPU.md, and docs/re/U38_HANDLER_23C2_CPU.md. */
#include "poolrad/recovered/overlay_u38_handler_165d_cpu.h"

#define RAM_MASK (PR_U38_001F_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & RAM_MASK;
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & RAM_MASK] << 8u));
}

static uint16_t read16(const uint8_t *ram, uint16_t segment, uint16_t offset)
{
    return read_word(ram, physical(segment, offset));
}

static void load_far(const uint8_t *ram, pr_u38_001f_cpu *cpu, size_t at)
{
    cpu->di = read_word(ram, at);
    cpu->es = read_word(ram, (at + 2u) & RAM_MASK);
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

static pr_u38_165d_status call_and_return(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, pr_u38_165d_call call,
    void *context, uint16_t target_ip, uint16_t return_ip)
{
    const uint16_t caller_cs = cpu->cs;

    push16(ram, cpu, caller_cs);
    push16(ram, cpu, return_ip);
    cpu->ip = target_ip;

    if (!call || call(context, ram, size, cpu))
        return PR_U38_165D_CALLEE_STOP;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_165D_TRANSFER;

    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_165D_RETURNED;
}

static pr_u38_165d_status run_handler(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context, uint16_t entry, uint8_t selector)
{
    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != entry)
        return PR_U38_165D_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(ram, cpu, read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    push16(ram, cpu, read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | selector);
    push16(ram, cpu, cpu->ax);
    return call_and_return(ram, size, cpu, call_1545, context,
                           0x1545u, (uint16_t)(entry + 0x10u));
}

pr_u38_165d_status pr_u38_handler_165d_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context)
{
    return run_handler(ram, size, cpu, call_1545, context, 0x165Du, 0u);
}

pr_u38_165d_status pr_u38_handler_1671_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context)
{
    return run_handler(ram, size, cpu, call_1545, context, 0x1671u, 4u);
}

pr_u38_165d_status pr_u38_handler_1685_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context)
{
    return run_handler(ram, size, cpu, call_1545, context, 0x1685u, 2u);
}

pr_u38_165d_status pr_u38_handler_170b_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context)
{
    return run_handler(ram, size, cpu, call_1545, context, 0x170Bu, 0xFEu);
}

static pr_u38_165d_status run_sidecar_selector(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_2122, void *context, uint16_t entry, uint8_t selector)
{
    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != entry)
        return PR_U38_165D_ARGUMENT;

    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    load_far(ram, cpu, physical(cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    load_far(ram, cpu, physical(cpu->es, (uint16_t)(cpu->di + 0x0108u)));
    push16(ram, cpu, read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Cu)));
    push16(ram, cpu, read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Au)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | selector);
    push16(ram, cpu, cpu->ax);
    return call_and_return(ram, size, cpu, call_2122, context,
                           0x2122u, (uint16_t)(entry + 0x1Au));
}

pr_u38_165d_status pr_u38_handler_23a4_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_2122, void *context)
{
    return run_sidecar_selector(ram, size, cpu, call_2122, context, 0x23A4u, 1u);
}

pr_u38_165d_status pr_u38_handler_23c2_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_2122, void *context)
{
    return run_sidecar_selector(ram, size, cpu, call_2122, context, 0x23C2u, 2u);
}
