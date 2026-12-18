/* GAME.OVR U38 slot 30: readable translation of [0A65,0B11). */
#include "poolrad/recovered/overlay_u38_handler_0a65.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_0a65_status call_host(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_0a65_call call, void *context, pr_u38_0a65_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_0A65_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_0A65_TRANSFER;
    return PR_U38_0A65_OK;
}

static void load_record(uint8_t *ram, pr_u38_101d_cpu *cpu)
{
    cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu));
    cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu));
}

static void load_q(uint8_t *ram, pr_u38_101d_cpu *cpu)
{
    uint16_t q_off, q_seg;
    load_record(ram, cpu);
    q_off = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x108u));
    q_seg = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x10Au));
    cpu->di = q_off;
    cpu->es = q_seg;
}

static void push_record(uint8_t *ram, pr_u38_101d_cpu *cpu)
{
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp + 0x0Cu)));
}

pr_u38_0a65_status pr_u38_handler_0a65(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_0a65_call call, void *context)
{
    pr_u38_0a65_status status;
    uint8_t field;
    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x0A65u)
        return PR_U38_0A65_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = u38b1_sub(cpu, cpu->sp, 0x0Cu, 16u);
    load_q(ram, cpu);
    (void)u38b1_sub(cpu,
        u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 2u)), 0u, 8u);
    if (u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 2u)) != 0u) {
        push_record(ram, cpu);
        cpu->di = (uint16_t)(cpu->bp - 0x0Cu);
        u38b1_push16(ram, cpu, cpu->ss);
        u38b1_push16(ram, cpu, cpu->di);
        cpu->di = 0x0A59u;
        u38b1_push16(ram, cpu, cpu->cs);
        u38b1_push16(ram, cpu, cpu->di);
        status = call_host(ram, ram_size, cpu, call, context,
                           PR_U38_0A65_STRLOAD_0B0B, 0x0A8Du, 0x0A8Fu);
        if (status != PR_U38_0A65_OK) return status;
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x0Au);
        u38b1_push16(ram, cpu, cpu->ax);
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 1u);
        u38b1_push16(ram, cpu, cpu->ax);
        status = call_host(ram, ram_size, cpu, call, context,
                           PR_U38_0A65_DISPLAY_16EC, 0x0A98u, 0x0A9Au);
        if (status != PR_U38_0A65_OK) return status;
    }

    load_q(ram, cpu);
    u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 2u), 0u);
    load_q(ram, cpu);
    u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 1u), 0u);
    push_record(ram, cpu);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_0A65_RECALC_0BB8, 0x0ABDu, 0x0ABFu);
    if (status != PR_U38_0A65_OK) return status;

    load_record(ram, cpu);
    field = u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x112u));
    (void)u38b1_sub(cpu, field, 0x34u, 8u);
    if (field > 0x34u) {
        load_record(ram, cpu);
        field = (uint8_t)u38b1_sub(cpu,
            u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x112u)), 2u, 8u);
        u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 0x112u), field);
    } else {
        load_record(ram, cpu);
        u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 0x112u), 0x32u);
        field = 0x32u;
    }
    load_record(ram, cpu);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |
        u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x112u)));
    load_record(ram, cpu);
    u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 0x111u), (uint8_t)cpu->ax);

    cpu->ax = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu));
    cpu->dx = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu));
    (void)u38b1_sub(cpu, cpu->dx, u38b1_read16(ram, cpu->ds, 0x5D94u), 16u);
    if (cpu->dx == u38b1_read16(ram, cpu->ds, 0x5D94u)) {
        (void)u38b1_sub(cpu, cpu->ax, u38b1_read16(ram, cpu->ds, 0x5D92u), 16u);
        if (cpu->ax == u38b1_read16(ram, cpu->ds, 0x5D92u)) {
            push_record(ram, cpu);
            status = call_host(ram, ram_size, cpu, call, context,
                               PR_U38_0A65_ACTIVE_09E3, 0x0B09u, 0x0B0Bu);
            if (status != PR_U38_0A65_OK) return status;
        }
    }

    cpu->sp = cpu->bp;
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_0A65_OK;
}
