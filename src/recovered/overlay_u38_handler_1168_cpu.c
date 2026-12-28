/* SUPERSEDED for OVL_0038_1168 by src/game/spells/disease_linked_damage_refresh_stage.c; kept for its own tests and audits. */ /* GAME.OVR U38 [1168,11F9), 145 bytes. Evidence: docs/re/U38_HANDLER_1168_CPU.md. */
#include "poolrad/recovered/overlay_u38_handler_1168_cpu.h"

#include "poolrad/recovered/overlay_u9e_list_append_0e52_cpu.h"
#include "poolrad/recovered/resident_00ba_sidecar_lookup_2199_cpu.h"

#include <string.h>

#define RAM_MASK (PR_U38_001F_RAM_SIZE - 1u)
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

static void load_far(const uint8_t *ram, pr_u38_001f_cpu *cpu, uint16_t offset)
{
    cpu->di = read16(ram, cpu->ss, offset);
    cpu->es = read16(ram, cpu->ss, (uint16_t)(offset + 2u));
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

static pr_u38_1168_status check_return(const pr_u38_001f_cpu *cpu, int stopped,
                                      uint16_t cs, uint16_t ip)
{
    if (stopped)
        return PR_U38_1168_CALLEE_STOP;
    if (cpu->cs != cs || cpu->ip != ip)
        return PR_U38_1168_TRANSFER;
    return PR_U38_1168_RETURNED;
}

static pr_u38_1168_status call_host(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                   const pr_u38_1168_io *io, pr_u38_1168_target target,
                                   uint16_t segment_operand, uint16_t ip, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    enter_call(ram, cpu, read16(ram, caller_cs, segment_operand), ip, return_ip);
    return check_return(cpu, !io->call || io->call(io->context, target, ram, size, cpu),
                        caller_cs, return_ip);
}

pr_u38_1168_status pr_u38_handler_1168_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_1168_io *io)
{
    uint16_t caller_cs;
    uint8_t field;
    pr_u38_1168_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x1168u || !io)
        return PR_U38_1168_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = subtract_flags(cpu, cpu->sp, 4u, 0xFFFFu, 0x8000u);
    push_record(ram, cpu);
    push_al(ram, cpu, 0x2Cu);
    load_far(ram, cpu, (uint16_t)(cpu->bp + 8u));
    push_al(ram, cpu, ram[physical(cpu->es, (uint16_t)(cpu->di + 3u))]);
    cpu->ax = 0x000Au;
    push16(ram, cpu, cpu->ax);
    enter_call(ram, cpu, caller_cs, 0x001Fu, 0x1187u);
    status = check_return(cpu, pr_u38_gated_append_001f_cpu(
        ram, size, cpu, io->heap_steps, io->links, NULL) != PR_U38_001F_OK,
        caller_cs, 0x1187u);
    if (status != PR_U38_1168_RETURNED)
        return status;

    /* OR AL,AL has the same stored flags as subtraction by zero here. */
    if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0x00FFu, 0x0080u) == 0u)
        goto finish;

    load_far(ram, cpu, (uint16_t)(cpu->bp + 0x0Cu));
    field = ram[physical(cpu->es, (uint16_t)(cpu->di + 0x011Bu))];
    (void)subtract_flags(cpu, field, 1u, 0x00FFu, 0x0080u);
    if (field > 1u) {
        uint8_t mode;
        ram[physical(cpu->ds, 0x6819u)] = 0u;
        push_record(ram, cpu);
        push_al(ram, cpu, 1u);
        push_al(ram, cpu, 0u);
        push_al(ram, cpu, 0u);
        status = call_host(ram, size, cpu, io, PR_U38_1168_EFFECT_1344,
                           0x11ADu, 0x007Fu, 0x11AFu);
        if (status != PR_U38_1168_RETURNED)
            return status;

        mode = ram[physical(cpu->ds, 0x49F3u)];
        if (subtract_flags(cpu, mode, 5u, 0x00FFu, 0x0080u) != 0u) {
            push16(ram, cpu, read16(ram, cpu->ds, 0x5D94u));
            push16(ram, cpu, read16(ram, cpu->ds, 0x5D92u));
            status = call_host(ram, size, cpu, io, PR_U38_1168_LOAD_PIECES_0767,
                               0x11C1u, 0x0767u, 0x11C3u);
            if (status != PR_U38_1168_RETURNED)
                return status;
        }
    } else {
        pr_res_2199_cpu lookup;
        pr_res_2199_status lookup_status;

        push_record(ram, cpu);
        push_al(ram, cpu, 0x1Fu);
        cpu->di = (uint16_t)(cpu->bp - 4u);
        push16(ram, cpu, cpu->ss);
        push16(ram, cpu, cpu->di);
        enter_call(ram, cpu, read16(ram, caller_cs, 0x11D6u), 0x2199u, 0x11D8u);
        _Static_assert(sizeof(lookup) == sizeof(*cpu), "CPU layout (2199)");
        memcpy(&lookup, cpu, sizeof lookup);
        lookup_status = pr_res_00ba_2199_cpu(ram, size, &lookup, io->lookup_loopbacks);
        memcpy(cpu, &lookup, sizeof lookup);
        status = check_return(cpu, lookup_status != PR_RES_2199_OK, caller_cs, 0x11D8u);
        if (status != PR_U38_1168_RETURNED)
            return status;

        if (subtract_flags(cpu, (uint8_t)cpu->ax, 0u, 0x00FFu, 0x0080u) == 0u) {
            pr_u9e_0e52_cpu append;
            pr_u9e_0e52_status append_status;
            uint16_t stub;

            push_record(ram, cpu);
            push_al(ram, cpu, 0x1Fu);
            cpu->ax = subtract_flags(cpu, 0u, 0u, 0xFFFFu, 0x8000u); /* XOR AX,AX */
            push16(ram, cpu, cpu->ax);
            push_al(ram, cpu, 0xFFu);
            push_al(ram, cpu, 0u);

            stub = read16(ram, caller_cs, 0x11F1u);
            if (ram[physical(stub, 0x0052u)] != 0xEAu ||
                read16(ram, stub, 0x0053u) != 0x0E52u) {
                cpu->ip = 0x11EEu;
                return PR_U38_1168_CODE;
            }
            enter_call(ram, cpu, read16(ram, stub, 0x0055u), 0x0E52u, 0x11F3u);
            _Static_assert(sizeof(append) == sizeof(*cpu), "CPU layout (0E52)");
            memcpy(&append, cpu, sizeof append);
            append_status = pr_u9e_list_append_0e52_cpu(
                ram, size, &append, io->heap_steps, io->links, NULL);
            memcpy(cpu, &append, sizeof append);
            status = check_return(cpu, append_status != PR_U9E_0E52_OK, caller_cs, 0x11F3u);
            if (status != PR_U38_1168_RETURNED)
                return status;
        }
    }

finish:
    cpu->sp = cpu->bp;
    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_1168_RETURNED;
}
