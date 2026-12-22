/* GAME.OVR U38: readable translation of [05EB,0647). */
#include "poolrad/recovered/overlay_u38_handler_05eb.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_05eb_status call_far(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_05eb_call call, void *context, pr_u38_05eb_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_05EB_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_05EB_TRANSFER;
    return PR_U38_05EB_OK;
}

static pr_u38_05eb_status call_same_seg(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_05eb_call call, void *context, pr_u38_05eb_target target,
    uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_push16(ram, cpu, caller_cs);
    u38b1_push16(ram, cpu, return_ip);
    cpu->ip = (uint16_t)target;
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_05EB_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_05EB_TRANSFER;
    return PR_U38_05EB_OK;
}

pr_u38_05eb_status pr_u38_handler_05eb(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_05eb_call call, void *context)
{
    pr_u38_05eb_status status;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x05EBu)
        return PR_U38_05EB_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x0Fu);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x08u));
    cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Au));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |
        u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 3u)));
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = 0x000Au;
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_same_seg(ram, ram_size, cpu, call, context,
                           PR_U38_05EB_CHECK_001F, 0x0607u);
    if (status != PR_U38_05EB_OK) return status;

    (void)u38b1_logic(cpu, (uint16_t)((uint8_t)cpu->ax | (uint8_t)cpu->ax), 8u);
    if (((uint8_t)cpu->ax) == 0u)
        goto done;

    cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu));
    cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu));
    {
        uint16_t gate = u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x11Bu));
        (void)u38b1_sub(cpu, gate, 1u, 8u);
        if (gate <= 1)
            goto done;
    }

    u38b1_write8(ram, cpu->ds, (uint16_t)0x6819u, 0u);

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x00u);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x00u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_far(ram, ram_size, cpu, call, context,
                      PR_U38_05EB_DISPATCH_007F, 0x062Du, 0x062Fu);
    if (status != PR_U38_05EB_OK) return status;

    {
        uint16_t state = u38b1_read8(ram, cpu->ds, (uint16_t)0x49F3u);
        (void)u38b1_sub(cpu, state, 5u, 8u);
        if (state == 5)
            goto done;
    }

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, (uint16_t)0x5D94u));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, (uint16_t)0x5D92u));
    status = call_far(ram, ram_size, cpu, call, context,
                      PR_U38_05EB_LOAD_0767, 0x0641u, 0x0643u);
    if (status != PR_U38_05EB_OK) return status;

done:
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_05EB_OK;
}
