#include "poolrad/recovered/resident_00ba_guard_2686_cpu.h"

#define MASK (PR_SYSTEM_LEAF_RAM_SIZE - 1u)

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & MASK;
}

static uint16_t read_word(const uint8_t *ram, size_t at)
{
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & MASK] << 8u));
}

static void push(uint8_t *ram, pr_system_leaf_cpu *cpu, uint16_t value)
{
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    const size_t at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & MASK] = (uint8_t)(value >> 8u);
}

static void set_al(pr_system_leaf_cpu *cpu, uint8_t value)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xff00u) | value);
}

static void set_sub_flags(pr_system_leaf_cpu *cpu, uint16_t a, uint16_t b,
                          uint16_t mask, uint16_t sign)
{
    const uint16_t result = (uint16_t)((a - b) & mask);
    uint8_t parity = (uint8_t)result;
    uint16_t flags = (uint16_t)(cpu->flags & ~0x08d5u);

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u) flags |= 0x0004u;
    if (a < b) flags |= 0x0001u;
    if (((a ^ b ^ result) & 0x10u) != 0u) flags |= 0x0010u;
    if (result == 0u) flags |= 0x0040u;
    if ((result & sign) != 0u) flags |= 0x0080u;
    if (((a ^ b) & (a ^ result) & sign) != 0u) flags |= 0x0800u;
    cpu->flags = flags;
}

static pr_res_2686_status call(uint8_t *ram, pr_system_leaf_cpu *cpu,
                              pr_res_2686_call invoke, void *context,
                              uint16_t site, uint16_t target, int far_call)
{
    const uint16_t caller_cs = cpu->cs;
    const size_t at = physical(caller_cs, site);
    const uint16_t resume = (uint16_t)(site + (far_call ? 5u : 3u));
    uint16_t segment = caller_cs;
    cpu->ip = site;
    const uint16_t operand = read_word(ram, (at + 1u) & MASK);
    if (far_call) {
        if (ram[at] != 0x9au || operand != target)
            return PR_RES_2686_CODE;
        segment = read_word(ram, (at + 3u) & MASK);
        push(ram, cpu, caller_cs);
    } else if (ram[at] != 0xe8u || (uint16_t)(resume + operand) != target) {
        return PR_RES_2686_CODE;
    }
    push(ram, cpu, resume);
    cpu->cs = segment;
    cpu->ip = target;
    if (invoke(context, site, ram, cpu) != 0)
        return PR_RES_2686_CALLEE_STOP;
    if (cpu->cs != caller_cs || cpu->ip != resume)
        return PR_RES_2686_TRANSFER;
    return PR_RES_2686_RETURNED;
}

static void load_far(const uint8_t *ram, pr_system_leaf_cpu *cpu, size_t at)
{
    cpu->di = read_word(ram, at);
    cpu->es = read_word(ram, (at + 2u) & MASK);
}

pr_res_2686_status pr_res_00ba_guard_2686_cpu(
    uint8_t *ram, size_t size, pr_system_leaf_cpu *cpu,
    pr_res_2686_call invoke, void *context)
{
    pr_res_2686_status status;
    size_t frame;

    if (!ram || size != PR_SYSTEM_LEAF_RAM_SIZE || !cpu || !invoke ||
        cpu->ip != 0x2686u || cpu->sp < 0x20u || cpu->sp > 0xfff8u)
        return PR_RES_2686_ARGUMENT;

    push(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    set_sub_flags(cpu, cpu->sp, 10u, 0xffffu, 0x8000u);
    cpu->sp = (uint16_t)(cpu->sp - 10u);
    push(ram, cpu, read_word(ram, physical(cpu->ss, (uint16_t)(cpu->bp + 8u))));
    push(ram, cpu, read_word(ram, physical(cpu->ss, (uint16_t)(cpu->bp + 6u))));
    push(ram, cpu, cpu->cs);
    status = call(ram, cpu, invoke, context, 0x2693u, 0x2637u, 0);
    if (status != PR_RES_2686_RETURNED) return status;

    ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = (uint8_t)cpu->ax;
    load_far(ram, cpu, physical(cpu->ss, (uint16_t)(cpu->bp + 6u)));
    load_far(ram, cpu, physical(cpu->es, (uint16_t)(cpu->di + 0x108u)));
    ram[physical(cpu->es, (uint16_t)(cpu->di + 7u))] = 1u;

    cpu->di = (uint16_t)(cpu->bp - 10u);
    push(ram, cpu, cpu->ss);
    push(ram, cpu, cpu->di);
    cpu->di = 0x267du;
    push(ram, cpu, cpu->cs);
    push(ram, cpu, cpu->di);
    status = call(ram, cpu, invoke, context, 0x26b0u, 0x0b0bu, 1);
    if (status != PR_RES_2686_RETURNED) return status;

    push(ram, cpu, cpu->cs);
    status = call(ram, cpu, invoke, context, 0x26b6u, 0x1693u, 0);
    if (status != PR_RES_2686_RETURNED) return status;

    set_al(cpu, ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))]);
    cpu->sp = cpu->bp;
    cpu->bp = read_word(ram, physical(cpu->ss, cpu->sp));
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    frame = physical(cpu->ss, cpu->sp);
    cpu->ip = read_word(ram, frame);
    cpu->cs = read_word(ram, (frame + 2u) & MASK);
    cpu->sp = (uint16_t)(cpu->sp + 8u);
    return PR_RES_2686_RETURNED;
}
