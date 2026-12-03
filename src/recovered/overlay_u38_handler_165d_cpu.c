/* GAME.OVR U38 [165D,1671), 20 bytes. Evidence: docs/re/U38_HANDLER_165D_CPU.md. */
#include "poolrad/recovered/overlay_u38_handler_165d_cpu.h"

#define RAM_MASK (PR_U38_001F_RAM_SIZE - 1u)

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

pr_u38_165d_status pr_u38_handler_165d_cpu(
    uint8_t *ram, size_t size, pr_u38_001f_cpu *cpu,
    pr_u38_165d_call call_1545, void *context)
{
    uint16_t caller_cs;

    if (!ram || size != PR_U38_001F_RAM_SIZE || !cpu || cpu->ip != 0x165Du)
        return PR_U38_165D_ARGUMENT;

    caller_cs = cpu->cs;
    push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(ram, cpu, read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    push16(ram, cpu, read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    cpu->ax &= 0xFF00u; /* MOV AL,0 keeps AH and FLAGS. */
    push16(ram, cpu, cpu->ax);
    push16(ram, cpu, caller_cs);
    push16(ram, cpu, 0x166Du);
    cpu->ip = 0x1545u;

    if (!call_1545 || call_1545(context, ram, size, cpu))
        return PR_U38_165D_CALLEE_STOP;
    if (cpu->cs != caller_cs || cpu->ip != 0x166Du)
        return PR_U38_165D_TRANSFER;

    cpu->bp = pop16(ram, cpu);
    cpu->ip = pop16(ram, cpu);
    cpu->cs = pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_165D_RETURNED;
}
