/* GAME.OVR U38 [12FB,133F), 68 bytes. Evidence: docs/re/U38_HANDLER_12FB_CPU.md. */
#include "poolrad/recovered/overlay_u38_handler_12fb_cpu.h"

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

static uint8_t or_al(pr_u38_001f_cpu *cpu)
{
    uint8_t al = (uint8_t)cpu->ax;
    uint8_t parity = al;
    uint16_t flags = (uint16_t)(cpu->flags & ~ARITH_FLAGS);

    parity ^= (uint8_t)(parity >> 4u);
    parity ^= (uint8_t)(parity >> 2u);
    parity ^= (uint8_t)(parity >> 1u);
    if ((parity & 1u) == 0u)
        flags |= 0x0004u;
    if (al == 0u)
        flags |= 0x0040u;
    flags |= al & 0x0080u;
    cpu->flags = flags;
    return al;
}

static pr_u38_12fb_status call_host(uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
                                   const pr_u38_12fb_io *io, pr_u38_12fb_target target,
                                   uint16_t segment_operand, uint16_t ip, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    uint16_t segment = read16(ram, caller_cs, segment_operand);
    push16(ram, cpu, caller_cs);
    push16(ram, cpu, return_ip);
    cpu->cs = segment;
    cpu->ip = ip;
    if (!io->call || io->call(io->context, target, ram, size, cpu))
        return PR_U38_12FB_CALLEE_STOP;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_12FB_TRANSFER;
    return PR_U38_12FB_RETURNED;
}

pr_u38_12fb_status pr_u38_handler_12fb_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu, const pr_u38_12fb_io *io)
{
    uint16_t caller_cs;
    pr_u38_001f_status gate;
    pr_u38_12fb_status status;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x12FBu || !io)
        return PR_U38_12FB_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push_record(ram, cpu);
    push_al(ram, cpu, 0x32u);
    cpu->di = read16(ram, cpu->ss, (uint16_t)(cpu->bp + 8u));
    cpu->es = read16(ram, cpu->ss, (uint16_t)(cpu->bp + 10u));
    push_al(ram, cpu, ram[physical(cpu->es, (uint16_t)(cpu->di + 3u))]);
    cpu->ax = 0x3840u;
    push16(ram, cpu, cpu->ax);
    push16(ram, cpu, caller_cs);
    push16(ram, cpu, 0x1317u);
    cpu->ip = 0x001Fu;
    gate = pr_u38_gated_append_001f_cpu(ram, size, cpu, io->heap_steps, io->links, NULL);
    if (gate == PR_U38_001F_TRANSFER)
        return PR_U38_12FB_TRANSFER;
    if (gate != PR_U38_001F_OK)
        return PR_U38_12FB_CALLEE_STOP;
    if (cpu->cs != caller_cs || cpu->ip != 0x1317u)
        return PR_U38_12FB_TRANSFER;

    if (or_al(cpu) != 0u) {
        push_record(ram, cpu);
        push_al(ram, cpu, 1u);
        push_al(ram, cpu, 1u);
        status = call_host(ram, size, cpu, io, PR_U38_12FB_U9E_175D,
                           0x132Au, 0x0089u, 0x132Cu);
        if (status != PR_U38_12FB_RETURNED)
            return status;

        if (or_al(cpu) != 0u) {
            push_record(ram, cpu);
            status = call_host(ram, size, cpu, io, PR_U38_12FB_RES_234A,
                               0x1339u, 0x234Au, 0x133Bu);
            if (status != PR_U38_12FB_RETURNED)
                return status;
        }
    }

    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_12FB_RETURNED;
}
