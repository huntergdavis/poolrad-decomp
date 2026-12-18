/* GAME.OVR U38: readable translation of [0BCF,0C06). */
#include "poolrad/recovered/overlay_u38_handler_0bcf.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_0bcf_status call_host(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_0bcf_call call, void *context, pr_u38_0bcf_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_0BCF_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_0BCF_TRANSFER;
    return PR_U38_0BCF_OK;
}

pr_u38_0bcf_status pr_u38_handler_0bcf(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_0bcf_call call, void *context)
{
    pr_u38_0bcf_status status;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x0BCFu)
        return PR_U38_0BCF_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x2Bu);
    u38b1_push16(ram, cpu, cpu->ax);
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Au)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x08u)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |
        u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp + 0x06u)));
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_0BCF_FMT_0025, 0x0BE8u, 0x0BEAu);
    if (status != PR_U38_0BCF_OK) return status;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x2Cu);
    u38b1_push16(ram, cpu, cpu->ax);
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Au)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x08u)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |
        u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp + 0x06u)));
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_0BCF_FMT_0025, 0x0C00u, 0x0C02u);
    if (status != PR_U38_0BCF_OK) return status;

    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_0BCF_OK;
}
