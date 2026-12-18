/* GAME.OVR U38: readable translation of [1BA8,1C8D). */
#include "poolrad/recovered/overlay_u38_handler_1ba8.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_1ba8_status call_host(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1ba8_call call, void *context, pr_u38_1ba8_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_1BA8_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_1BA8_TRANSFER;
    return PR_U38_1BA8_OK;
}

pr_u38_1ba8_status pr_u38_handler_1ba8(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1ba8_call call, void *context)
{
    pr_u38_1ba8_status status;
    uint16_t ptr_off;
    uint16_t ptr_seg;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x1BA8u)
        return PR_U38_1BA8_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = u38b1_sub(cpu, cpu->sp, 0x001Eu, 16u);

    cpu->ax = u38b1_read16(ram, cpu->ds, 0x5D96u);
    cpu->dx = u38b1_read16(ram, cpu->ds, 0x5D98u);
    u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u), cpu->ax);
    u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u), cpu->dx);

    for (;;) {
        ptr_off = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u));
        ptr_seg = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u));
        cpu->ax = ptr_off;
        cpu->ax = u38b1_logic(cpu, (uint16_t)(cpu->ax | ptr_seg), 16u);
        if ((uint16_t)(ptr_off | ptr_seg) == 0u)
            break;

        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u)));
        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u)));
        cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x52u);
        u38b1_push16(ram, cpu, cpu->ax);
        cpu->ax = u38b1_logic(cpu, 0u, 16u);
        cpu->dx = u38b1_logic(cpu, 0u, 16u);
        u38b1_push16(ram, cpu, cpu->dx);
        u38b1_push16(ram, cpu, cpu->ax);
        status = call_host(ram, ram_size, cpu, call, context,
                           PR_U38_1BA8_DISPATCH_002A, 0x1BD8u, 0x1BDAu);
        if (status != PR_U38_1BA8_OK) return status;

        cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u));
        cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u));
        (void)u38b1_sub(cpu,
                        u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x10Du)),
                        0u, 8u);
        if (u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x10Du)) != 0u) {
            u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                          (uint16_t)(cpu->bp + 0x0Eu)));
            u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                          (uint16_t)(cpu->bp + 0x0Cu)));
            status = call_host(ram, ram_size, cpu, call, context,
                               PR_U38_1BA8_ZERO_TEST_23B7, 0x1BF1u, 0x1BF3u);
            if (status != PR_U38_1BA8_OK) return status;

            cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u));
            cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u));
            (void)u38b1_sub(cpu, (uint8_t)cpu->ax,
                            u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x10Eu)),
                            8u);
            if ((uint8_t)cpu->ax ==
                u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x10Eu))) {
                u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u), 0u);

                cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u));
                cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u));
                cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |
                    u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x10Eu)));
                if ((uint8_t)cpu->ax >= 0x80u)
                    cpu->ax = (uint16_t)(cpu->ax | 0xFF00u);
                else
                    cpu->ax = (uint16_t)(cpu->ax & 0x00FFu);
                cpu->di = cpu->ax;
                (void)u38b1_sub(cpu,
                    u38b1_read8(ram, cpu->ds, (uint16_t)(cpu->di + 0x6814u)),
                    6u, 8u);
                if (u38b1_read8(ram, cpu->ds, (uint16_t)(cpu->di + 0x6814u)) >= 6u) {
                    uint8_t v = u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u));
                    uint16_t cf = cpu->flags & 1u;
                    uint8_t r = (uint8_t)u38b1_add(cpu, v, 1u, 8u);
                    cpu->flags = (uint16_t)((cpu->flags & ~1u) | cf);
                    u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u), r);
                }

                cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u));
                cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u));
                (void)u38b1_sub(cpu,
                    u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x2Eu)),
                    7u, 8u);
                if (u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x2Eu)) == 7u) {
                    uint8_t v = u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u));
                    uint8_t r = (uint8_t)u38b1_add(cpu, v, 2u, 8u);
                    u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u), r);
                }

                u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u)));
                u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u)));
                cpu->ax = (uint16_t)(cpu->ax & 0xFF00u);
                u38b1_push16(ram, cpu, cpu->ax);
                cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |
                    u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u)));
                u38b1_push16(ram, cpu, cpu->ax);
                status = call_host(ram, ram_size, cpu, call, context,
                                   PR_U38_1BA8_ROLL_0043, 0x1C34u, 0x1C36u);
                if (status != PR_U38_1BA8_OK) return status;
                u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 6u), (uint8_t)cpu->ax);

                u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u)));
                u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u)));
                cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x34u);
                u38b1_push16(ram, cpu, cpu->ax);
                cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
                u38b1_push16(ram, cpu, cpu->ax);
                cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x04u);
                u38b1_push16(ram, cpu, cpu->ax);
                status = call_host(ram, ram_size, cpu, call, context,
                                   PR_U38_1BA8_ROLL_0048, 0x1C4Bu, 0x1C4Du);
                if (status != PR_U38_1BA8_OK) return status;

                cpu->ax = (uint16_t)(cpu->ax & 0x00FFu); /* xor ah,ah */
                (void)u38b1_logic(cpu, 0u, 8u);
                u38b1_push16(ram, cpu, cpu->ax);
                cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x0Cu);
                u38b1_push16(ram, cpu, cpu->ax);
                cpu->ax = (uint16_t)(cpu->ax & 0xFF00u);
                u38b1_push16(ram, cpu, cpu->ax);
                cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x01u);
                u38b1_push16(ram, cpu, cpu->ax);
                cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) |
                    u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 6u)));
                u38b1_push16(ram, cpu, cpu->ax);
                cpu->di = (uint16_t)(cpu->bp - 0x1Du);
                u38b1_push16(ram, cpu, cpu->ss);
                u38b1_push16(ram, cpu, cpu->di);
                cpu->di = 0x1B91u;
                u38b1_push16(ram, cpu, cpu->cs);
                u38b1_push16(ram, cpu, cpu->di);
                status = call_host(ram, ram_size, cpu, call, context,
                                   PR_U38_1BA8_STRLOAD_0B0B, 0x1C6Au, 0x1C6Cu);
                if (status != PR_U38_1BA8_OK) return status;

                status = call_host(ram, ram_size, cpu, call, context,
                                   PR_U38_1BA8_DISPLAY_0084, 0x1C6Fu, 0x1C71u);
                if (status != PR_U38_1BA8_OK) return status;
            }
        }

        cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u));
        cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u));
        cpu->ax = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x104u));
        cpu->dx = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x106u));
        u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u), cpu->ax);
        u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u), cpu->dx);
    }

    cpu->sp = cpu->bp;
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_1BA8_OK;
}
