/* GAME.OVR U1C [2DD3,2E10), 61 bytes. Evidence: docs/re/U1C_SEARCH_2DD3_CPU.md. */
#include "poolrad/recovered/overlay_u1c_search_2dd3_cpu.h"

#define RAM_MASK (PR_U1C_2DD3_RAM_SIZE - 1u)
#define ARITH_FLAGS 0x08D5u

static size_t physical(uint16_t segment, uint16_t offset)
{
    return (((size_t)segment << 4u) + offset) & RAM_MASK;
}

static uint16_t read16(const uint8_t *ram, uint16_t segment, uint16_t offset)
{
    size_t at = physical(segment, offset);
    return (uint16_t)(ram[at] | ((uint16_t)ram[(at + 1u) & RAM_MASK] << 8u));
}

static void push16(uint8_t *ram, pr_u1c_3171_cpu *cpu, uint16_t value)
{
    size_t at;
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    at = physical(cpu->ss, cpu->sp);
    ram[at] = (uint8_t)value;
    ram[(at + 1u) & RAM_MASK] = (uint8_t)(value >> 8u);
}

static uint16_t pop16(const uint8_t *ram, pr_u1c_3171_cpu *cpu)
{
    uint16_t value = read16(ram, cpu->ss, cpu->sp);
    cpu->sp = (uint16_t)(cpu->sp + 2u);
    return value;
}

static void set_sub_flags(pr_u1c_3171_cpu *cpu, uint16_t left,
                          uint16_t right, uint16_t mask, uint16_t sign)
{
    uint16_t result = (uint16_t)((left - right) & mask);
    uint8_t parity = (uint8_t)result;
    uint16_t flags = (uint16_t)(cpu->flags & ~ARITH_FLAGS);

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
}

static pr_u1c_2dd3_status call_far(
    uint8_t *ram, pr_u1c_3171_cpu *cpu, const pr_u1c_2dd3_io *io,
    pr_u1c_2dd3_target target, uint16_t cs, uint16_t ip, uint16_t return_ip)
{
    uint16_t return_cs = cpu->cs;
    push16(ram, cpu, return_cs);
    push16(ram, cpu, return_ip);
    cpu->cs = cs;
    cpu->ip = ip;
    if (!io->call || io->call(io->context, target, ram, PR_U1C_2DD3_RAM_SIZE, cpu) != 0)
        return PR_U1C_2DD3_CALLEE_STOP;
    if (cpu->cs != return_cs || cpu->ip != return_ip)
        return PR_U1C_2DD3_TRANSFER;
    return PR_U1C_2DD3_RETURNED;
}

pr_u1c_2dd3_status pr_u1c_search_2dd3_cpu(
    uint8_t *ram, size_t ram_size, pr_u1c_3171_cpu *cpu,
    const pr_u1c_2dd3_io *io)
{
    pr_u1c_2dd3_status status;
    uint8_t menu_result;
    if (!ram || ram_size != PR_U1C_2DD3_RAM_SIZE ||
        !cpu || cpu->ip != 0x2DD3u || !io)
        return PR_U1C_2DD3_ARGUMENT;

    push16(ram, cpu, cpu->bp); /* +2DD3 */
    cpu->bp = cpu->sp;
    set_sub_flags(cpu, cpu->sp, 2u, 0xFFFFu, 0x8000u);
    cpu->sp = (uint16_t)(cpu->sp - 2u);
    ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))] = 0u;

    /* +2DDD: CS-pushed near call with a one-word script entry. */
    push16(ram, cpu, read16(ram, cpu->ds, 0x49E7u));
    status = call_far(ram, cpu, io, PR_U1C_2DD3_RUN_SCRIPT,
                      cpu->cs, 0x3171u, 0x2DE5u);
    if (status != PR_U1C_2DD3_RETURNED)
        return status;

    /* +2DE5: pass SS:[BP-1] by far pointer, then reread the local. */
    cpu->di = (uint16_t)(cpu->bp - 1u);
    push16(ram, cpu, cpu->ss);
    push16(ram, cpu, cpu->di);
    status = call_far(ram, cpu, io, PR_U1C_2DD3_SEARCH_MENU,
                      io->menu_cs, 0x0025u, 0x2DEFu);
    if (status != PR_U1C_2DD3_RETURNED)
        return status;
    menu_result = ram[physical(cpu->ss, (uint16_t)(cpu->bp - 1u))];
    set_sub_flags(cpu, menu_result, 0u, 0x00FFu, 0x0080u);
    if (menu_result != 0u) {
        status = call_far(ram, cpu, io, PR_U1C_2DD3_LOAD_ROUTE,
                          io->load_cs, 0x27D9u, 0x2DFAu);
        if (status != PR_U1C_2DD3_RETURNED)
            return status;
        push16(ram, cpu, read16(ram, cpu->ds, 0x49E9u));
        status = call_far(ram, cpu, io, PR_U1C_2DD3_RUN_SCRIPT,
                          cpu->cs, 0x3171u, 0x2E02u);
        if (status != PR_U1C_2DD3_RETURNED)
            return status;
    }

    status = call_far(ram, cpu, io, PR_U1C_2DD3_REFRESH_VIEW,
                      io->view_cs, 0x0025u, 0x2E07u);
    if (status != PR_U1C_2DD3_RETURNED)
        return status;
    ram[physical(cpu->ds, 0x557Du)] = 0u;
    cpu->sp = cpu->bp;
    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    return PR_U1C_2DD3_RETURNED;
}
