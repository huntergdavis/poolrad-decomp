/* SUPERSEDED for OVL_0038_19D9 by src/game/spells/request_effect_4eh_if_get_up_returns_zero.c; kept for its own tests and audits. */ /* GAME.OVR U38: readable translation of [19D9,1A19). */
#include "poolrad/recovered/overlay_u38_handler_19d9.h"
#include "overlay_u38_batch1_internal.h"

static pr_u38_19d9_status call_probe(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_19d9_call call, void *context, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, 0x19F1u, (uint16_t)PR_U38_19D9_PROBE_008E, return_ip);
    if (!call(context, PR_U38_19D9_PROBE_008E, ram, ram_size, cpu))
        return PR_U38_19D9_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_19D9_TRANSFER;
    return PR_U38_19D9_OK;
}

static pr_u38_19d9_status call_gated_append(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_19d9_call call, void *context, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_push16(ram, cpu, caller_cs);
    u38b1_push16(ram, cpu, return_ip);
    cpu->ip = (uint16_t)PR_U38_19D9_GATED_APPEND_001F;
    if (!call(context, PR_U38_19D9_GATED_APPEND_001F, ram, ram_size, cpu))
        return PR_U38_19D9_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_19D9_TRANSFER;
    return PR_U38_19D9_OK;
}

pr_u38_19d9_status pr_u38_handler_19d9(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_19d9_call call, void *context)
{
    pr_u38_19d9_status status;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x19D9u)
        return PR_U38_19D9_ARGUMENT;

    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = u38b1_sub(cpu, cpu->sp, 0x0002u, 16u);

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x000Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x000Cu)));

    cpu->di = (uint16_t)u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x000Cu));
    cpu->es = (uint16_t)u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x000Eu));

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x011Bu)));
    u38b1_push16(ram, cpu, cpu->ax);

    status = call_probe(ram, ram_size, cpu, call, context, 0x19F3u);
    if (status != PR_U38_19D9_OK) return status;

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | (uint8_t)((cpu->ax & 0xFFu) | (cpu->ax & 0xFFu)));
    if (u38b1_logic(cpu, (uint16_t)(cpu->ax & 0xFFu), 8u) != 0u) {
        goto store_probe_result;
    }

    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x000Eu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x000Cu)));

    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | 0x4Eu);
    u38b1_push16(ram, cpu, cpu->ax);

    cpu->di = (uint16_t)u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0008u));
    cpu->es = (uint16_t)u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x000Au));
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | u38b1_read8(ram, cpu->es, (uint16_t)(cpu->di + 0x0003u)));
    u38b1_push16(ram, cpu, cpu->ax);

    cpu->ax = 0x0001u;
    u38b1_push16(ram, cpu, cpu->ax);

    status = call_gated_append(ram, ram_size, cpu, call, context, 0x1A10u);
    if (status != PR_U38_19D9_OK) return status;

    u38b1_write8(ram, cpu->ss, (uint16_t)(cpu->bp - 1u), (uint8_t)(cpu->ax & 0xFFu));

store_probe_result:
    cpu->sp = cpu->bp;
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_19D9_OK;
}