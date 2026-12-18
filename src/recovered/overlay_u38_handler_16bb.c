/* GAME.OVR U38: readable translation of [16BB,16E6). */
#include "poolrad/recovered/overlay_u38_handler_16bb.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_16bb_status call_same_seg(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_16bb_call call, void *context, pr_u38_16bb_target target,
    uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_push16(ram, cpu, caller_cs);
    u38b1_push16(ram, cpu, return_ip);
    cpu->ip = (uint16_t)target;
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_16BB_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_16BB_TRANSFER;
    return PR_U38_16BB_OK;
}

pr_u38_16bb_status pr_u38_handler_16bb(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_16bb_call call, void *context)
{
    pr_u38_16bb_status status;
    uint8_t field;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x16BBu)
        return PR_U38_16BB_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;

    cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu));
    cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu));
    {
        uint16_t off = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x108u));
        uint16_t seg = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x10Au));
        cpu->di = off;
        cpu->es = seg;
    }
    {
        uint16_t off = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Au));
        uint16_t seg = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Cu));
        cpu->di = off;
        cpu->es = seg;
    }

    field = u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x2Eu));
    (void)u38b1_sub(cpu, field, 2u, 8u);
    if (field != 2u) {
        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
        cpu->ax = 0x003Fu;
        u38b1_push16(ram, cpu, cpu->ax);
        cpu->ax = (uint16_t)(cpu->ax & 0xFF00u);
        u38b1_push16(ram, cpu, cpu->ax);
        status = call_same_seg(ram, ram_size, cpu, call, context,
                               PR_U38_16BB_CHECK_15EB, 0x16E2u);
        if (status != PR_U38_16BB_OK) return status;
    }

    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_16BB_OK;
}
