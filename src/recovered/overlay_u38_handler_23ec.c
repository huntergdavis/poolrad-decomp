/* GAME.OVR U38: readable translation of [23EC,2490). */
#include "poolrad/recovered/overlay_u38_handler_23ec.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_23ec_status call_host(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_23ec_call call, void *context, pr_u38_23ec_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_23EC_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_23EC_TRANSFER;
    return PR_U38_23EC_OK;
}

pr_u38_23ec_status pr_u38_handler_23ec(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_23ec_call call, void *context)
{
    pr_u38_23ec_status status;
    uint16_t off;
    uint16_t seg;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x23ECu)
        return PR_U38_23EC_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = u38b1_sub(cpu, cpu->sp, 0x0010u, 16u);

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

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6828u));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6826u));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x32u);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->di = (uint16_t)(cpu->bp - 4u);
    u38b1_push16(ram, cpu, cpu->ss);
    u38b1_push16(ram, cpu, cpu->di);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_23EC_PARSE_2199, 0x241Cu, 0x241Eu);
    if (status != PR_U38_23EC_OK) return status;

    (void)u38b1_logic(cpu, (uint16_t)((uint8_t)cpu->ax | (uint8_t)cpu->ax), 8u);
    if (((uint8_t)cpu->ax) != 0u)
        goto done;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6828u));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6826u));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x32u);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = 0x3840u;
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0xFFu);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_23EC_FMT_0052, 0x243Au, 0x243Cu);
    if (status != PR_U38_23EC_OK) return status;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6828u));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6826u));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x39u);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = 0xA8C0u;
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x06u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_23EC_ROLL_0048, 0x2454u, 0x2456u);
    if (status != PR_U38_23EC_OK) return status;

    cpu->ax = (uint16_t)(cpu->ax & 0x00FFu); /* xor ah,ah */
    (void)u38b1_logic(cpu, 0u, 8u);
    cpu->cx = (uint16_t)((cpu->cx & 0xFF00u) | 0x04u);
    cpu->ax = (uint16_t)(cpu->ax << 4); /* shl ax,cl (cl=4) */
    cpu->ax = u38b1_add(cpu, cpu->ax, 0x000Fu, 16u);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_23EC_FMT_0052, 0x2466u, 0x2468u);
    if (status != PR_U38_23EC_OK) return status;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6828u));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ds, 0x6826u));
    cpu->di = (uint16_t)(cpu->bp - 0x10u);
    u38b1_push16(ram, cpu, cpu->ss);
    u38b1_push16(ram, cpu, cpu->di);
    cpu->di = 0x23E0u;
    u38b1_push16(ram, cpu, cpu->cs);
    u38b1_push16(ram, cpu, cpu->di);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_23EC_STRLOAD_0B0B, 0x247Du, 0x247Fu);
    if (status != PR_U38_23EC_OK) return status;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x0Au);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_23EC_DISPLAY_16EC, 0x2488u, 0x248Au);
    if (status != PR_U38_23EC_OK) return status;

done:
    cpu->sp = cpu->bp;
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_23EC_OK;
}
