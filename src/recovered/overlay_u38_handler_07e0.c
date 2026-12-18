/* GAME.OVR U38 slot 23: readable translation of [07E0,0918). */
#include "poolrad/recovered/overlay_u38_handler_07e0.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_07e0_status call_host(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_07e0_call call, void *context, pr_u38_07e0_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    uint16_t target_ip = (uint16_t)target;
    u38b1_enter_far(ram, cpu, segment_fixup, target_ip, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_07E0_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_07E0_TRANSFER;
    return PR_U38_07E0_OK;
}

static void load_chain(uint8_t *ram, pr_u38_101d_cpu *cpu, uint16_t offset)
{
    cpu->di = u38b1_read16(ram, cpu->ss, offset);
    cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(offset + 2u));
}

static void save_chain(uint8_t *ram, pr_u38_101d_cpu *cpu, uint16_t value_ax,
                       uint16_t value_dx)
{
    u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u), value_ax);
    u38b1_write16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u), value_dx);
}

static uint16_t chain_nonzero(const uint8_t *ram, pr_u38_101d_cpu *cpu)
{
    cpu->ax = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 4u));
    cpu->ax |= u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp - 2u));
    return u38b1_logic(cpu, cpu->ax, 16u);
}

pr_u38_07e0_status pr_u38_handler_07e0(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_07e0_call call, void *context)
{
    pr_u38_07e0_status status;
    uint8_t selector;
    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x07E0u)
        return PR_U38_07E0_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = u38b1_sub(cpu, cpu->sp, 0x14u, 16u);
    load_chain(ram, cpu, (uint16_t)(cpu->bp + 0x0Cu));
    cpu->ax = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0xC8u));
    cpu->dx = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0xCAu));
    save_chain(ram, cpu, cpu->ax, cpu->dx);
    u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u), 0u);

    while (chain_nonzero(ram, cpu) != 0u &&
           u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u)) == 0u) {
        load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
        (void)u38b1_sub(cpu,
            u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x2Eu)), 0x14u, 8u);
        if (u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x2Eu)) == 0x14u) {
            load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
            (void)u38b1_sub(cpu,
                u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x31u)), 0xF3u, 8u);
            if (u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x31u)) == 0xF3u) {
                u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u), 1u);
                continue;
            }
        }
        load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
        cpu->ax = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x2Au));
        cpu->dx = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x2Cu));
        save_chain(ram, cpu, cpu->ax, cpu->dx);
    }

    selector = u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp + 6u));
    (void)u38b1_sub(cpu, selector, 0u, 8u);
    if (selector != 0u && chain_nonzero(ram, cpu) != 0u) {
        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                      (uint16_t)(cpu->bp + 0x0Eu)));
        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                      (uint16_t)(cpu->bp + 0x0Cu)));
        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                      (uint16_t)(cpu->bp - 2u)));
        u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                      (uint16_t)(cpu->bp - 4u)));
        status = call_host(ram, ram_size, cpu, call, context,
                           PR_U38_07E0_REMOVE_1509, 0x0855u, 0x0857u);
        if (status != PR_U38_07E0_OK) return status;
    }

    (void)u38b1_sub(cpu, selector, 0u, 8u);
    if (selector != 0u) goto finish;
    (void)u38b1_sub(cpu,
        u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u)), 0u, 8u);
    if (u38b1_read8(ram, cpu->ss, (uint16_t)(cpu->bp - 5u)) != 0u) goto finish;
    load_chain(ram, cpu, (uint16_t)(cpu->bp + 0x0Cu));
    (void)u38b1_sub(cpu,
        u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0xC7u)), 0x10u, 8u);
    if (u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0xC7u)) >= 0x10u)
        goto finish;

    cpu->ax = 0x003Fu;
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_07E0_GETMEM_023F, 0x087Eu, 0x0880u);
    if (status != PR_U38_07E0_OK) return status;
    save_chain(ram, cpu, cpu->ax, cpu->dx);

    load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
    u38b1_push16(ram, cpu, cpu->es);
    u38b1_push16(ram, cpu, cpu->di);
    cpu->ax = 0x003Fu;
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)(cpu->ax & 0xFF00u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_07E0_FILLCHAR_16A8, 0x0895u, 0x0897u);
    if (status != PR_U38_07E0_OK) return status;

    load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
    u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 0x2Eu), 0x14u);
    load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
    u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 0x30u), 0x14u);
    load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
    u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 0x31u), 0xF3u);
    load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
    u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 0x32u), 1u);
    load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
    u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 0x3Du), 0x17u);
    load_chain(ram, cpu, (uint16_t)(cpu->bp - 4u));
    u38b1_write8(ram, cpu->es, (uint16_t)(cpu->di + 0x3Eu), 0x89u);

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp + 0x0Cu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp - 2u)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp - 4u)));
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_07E0_INSERT_15F7, 0x08D6u, 0x08D8u);
    if (status != PR_U38_07E0_OK) return status;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp - 2u)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp - 4u)));
    cpu->ax = 0x003Fu;
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_07E0_FREEMEM_0254, 0x08E5u, 0x08E7u);
    if (status != PR_U38_07E0_OK) return status;

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp + 0x0Cu)));
    cpu->di = (uint16_t)(cpu->bp - 0x13u);
    u38b1_push16(ram, cpu, cpu->ss);
    u38b1_push16(ram, cpu, cpu->di);
    cpu->di = 0x07D2u;
    u38b1_push16(ram, cpu, cpu->cs);
    u38b1_push16(ram, cpu, cpu->di);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_07E0_STRLOAD_0B0B, 0x08FAu, 0x08FCu);
    if (status != PR_U38_07E0_OK) return status;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x0Au);
    u38b1_push16(ram, cpu, cpu->ax);
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 1u);
    u38b1_push16(ram, cpu, cpu->ax);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_07E0_DISPLAY_16EC, 0x0905u, 0x0907u);
    if (status != PR_U38_07E0_OK) return status;

finish:
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp + 0x0Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss,
                                  (uint16_t)(cpu->bp + 0x0Cu)));
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_07E0_RECALC_0BB8, 0x0910u, 0x0912u);
    if (status != PR_U38_07E0_OK) return status;
    cpu->sp = cpu->bp;
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_07E0_OK;
}
