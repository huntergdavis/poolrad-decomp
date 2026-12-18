/* GAME.OVR U38: readable translation of [14EB,152F). */
#include "poolrad/recovered/overlay_u38_handler_14eb.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_14eb_status call_far(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_14eb_call call, void *context, pr_u38_14eb_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_14EB_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_14EB_TRANSFER;
    return PR_U38_14EB_OK;
}

static pr_u38_14eb_status call_same_seg(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_14eb_call call, void *context, pr_u38_14eb_target target,
    uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_push16(ram, cpu, caller_cs);
    u38b1_push16(ram, cpu, return_ip);
    cpu->ip = (uint16_t)target;
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_14EB_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_14EB_TRANSFER;
    return PR_U38_14EB_OK;
}

pr_u38_14eb_status pr_u38_handler_14eb(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_14eb_call call, void *context)
{
    pr_u38_14eb_status status;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x14EBu)
        return PR_U38_14EB_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x3Eu);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x08u));
    cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Au));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |
        u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 3u)));
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = 0x003Cu;
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_same_seg(ram, ram_size, cpu, call, context,
                           PR_U38_14EB_CHECK_001F, 0x1507u);
    if (status != PR_U38_14EB_OK) return status;

    (void)u38b1_logic(cpu, (uint16_t)((uint8_t)cpu->ax | (uint8_t)cpu->ax), 8u);
    if (((uint8_t)cpu->ax) == 0u)
        goto done;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_far(ram, ram_size, cpu, call, context,
                      PR_U38_14EB_DISPATCH_0089, 0x151Au, 0x151Cu);
    if (status != PR_U38_14EB_OK) return status;

    (void)u38b1_logic(cpu, (uint16_t)((uint8_t)cpu->ax | (uint8_t)cpu->ax), 8u);
    if (((uint8_t)cpu->ax) == 0u)
        goto done;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    status = call_far(ram, ram_size, cpu, call, context,
                      PR_U38_14EB_ACTION_234A, 0x1529u, 0x152Bu);
    if (status != PR_U38_14EB_OK) return status;

done:
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_14EB_OK;
}
