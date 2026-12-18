/* GAME.OVR U38: readable translation of [1935,19D9). */
#include "poolrad/recovered/overlay_u38_handler_1935.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_1935_status call_host(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1935_call call, void *context, pr_u38_1935_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_1935_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_1935_TRANSFER;
    return PR_U38_1935_OK;
}

pr_u38_1935_status pr_u38_handler_1935(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1935_call call, void *context)
{
    pr_u38_1935_status status;
    uint16_t off;
    uint16_t seg;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x1935u)
        return PR_U38_1935_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = u38b1_sub(cpu, cpu->sp, 0x0Eu, 16u);

    cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu));
    cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu));
    off = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x108u));
    seg = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x10Au));
    cpu->di = off;
    cpu->es = seg;
    cpu->ax = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Au));
    cpu->dx = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Cu));
    u38b1_write16(ram, cpu->ds, 0x6826u, cpu->ax);
    u38b1_write16(ram, cpu->ds, 0x6828u, cpu->dx);

    cpu->di = u38b1_read16(ram, cpu->ds, 0x6826u);
    cpu->es = u38b1_read16(ram, cpu->ds, 0x6828u);
    (void)u38b1_sub(cpu, u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x10u)),
                    0x13u, 8u);
    if (u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x10u)) >= 0x13u)
        goto done;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu)));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x4Au);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = u38b1_logic(cpu, 0u, 16u);
    u38b1_push16(ram, cpu, cpu->ax);
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6828u));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6826u));
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_1935_DISPATCH_006B, 0x1974u, 0x1976u);
    if (status != PR_U38_1935_OK) return status;

    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_1935_FMT_0052, 0x197Du, 0x197Fu);
    if (status != PR_U38_1935_OK) return status;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6828u));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6826u));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x3Au);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = u38b1_logic(cpu, 0u, 16u);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0xFFu);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)(cpu->ax & 0xFF00u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_1935_FMT_0052, 0x1996u, 0x1998u);
    if (status != PR_U38_1935_OK) return status;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x3Au);
    u38b1_push16(ram, cpu, cpu->ax);
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6828u));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6826u));
    cpu->ax = u38b1_logic(cpu, 0u, 16u);
    cpu->dx = u38b1_logic(cpu, 0u, 16u);
    u38b1_push16(ram, cpu, cpu->dx);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)(cpu->ax & 0xFF00u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_1935_FMT_0025, 0x19AFu, 0x19B1u);
    if (status != PR_U38_1935_OK) return status;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6828u));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6826u));
    cpu->di = (uint16_t)(cpu->bp - 0x0Du);
    u38b1_push16(ram, cpu, cpu->ss);
    u38b1_push16(ram, cpu, cpu->di);
    cpu->di = 0x1928u;
    u38b1_push16(ram, cpu, cpu->cs);
    u38b1_push16(ram, cpu, cpu->di);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_1935_STRLOAD_0B0B, 0x19C6u, 0x19C8u);
    if (status != PR_U38_1935_OK) return status;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x0Au);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_1935_DISPLAY_16EC, 0x19D1u, 0x19D3u);
    if (status != PR_U38_1935_OK) return status;

done:
    cpu->sp = cpu->bp;
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_1935_OK;
}
