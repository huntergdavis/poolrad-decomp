/* SUPERSEDED for OVL_0038_23A4 by overlay_u38_handler_23a4_dos16.c; kept for its own tests and audits. */ /* GAME.OVR U38: readable translation of [23A4,23C2). */
#include "poolrad/recovered/overlay_u38_handler_23a4.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_23a4_status call_same_seg(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_23a4_call call, void *context, pr_u38_23a4_target target,
    uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_push16(ram, cpu, caller_cs);
    u38b1_push16(ram, cpu, return_ip);
    cpu->ip = (uint16_t)target;
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_23A4_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_23A4_TRANSFER;
    return PR_U38_23A4_OK;
}

pr_u38_23a4_status pr_u38_handler_23a4(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_23a4_call call, void *context)
{
    pr_u38_23a4_status status;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x23A4u)
        return PR_U38_23A4_ARGUMENT;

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

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Cu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Au)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_same_seg(ram, ram_size, cpu, call, context,
                           PR_U38_23A4_HELPER_2122, 0x23BEu);
    if (status != PR_U38_23A4_OK) return status;

    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_23A4_OK;
}
