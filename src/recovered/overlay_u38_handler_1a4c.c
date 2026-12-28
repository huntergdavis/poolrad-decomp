/* SUPERSEDED for OVL_0038_1A4C by src/game/spells/flag_10h_dice_damage_stage.c; kept for its own tests and audits. */ /* GAME.OVR U38: readable translation of [1A4C,1A7F).
 *
 * Sets latch flags DS:6819 to 10h, rolls 1d4 through U9E entry 9 and hands
 * the roll to U9E entry 19 together with the far pointer stored at +0Ah of
 * the record's +108h node.  The node pointer is pushed before the roll and
 * stays on the stack across it: the roll pops only its two words, so the
 * pointer becomes the first two argument words of the second call. */
#include "poolrad/recovered/overlay_u38_handler_1a4c.h"
#include "overlay_u38_batch1_internal.h"

#define LATCH_FLAGS 0x6819u

static pr_u38_1a4c_status call_host(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1a4c_call call, void *context, pr_u38_1a4c_target target,
    uint16_t segment_fixup, uint16_t return_ip)
{
    uint16_t caller_cs = cpu->cs;
    u38b1_enter_far(ram, cpu, segment_fixup, (uint16_t)target, return_ip);
    if (!call(context, target, ram, ram_size, cpu))
        return PR_U38_1A4C_CALL_ABORT;
    if (cpu->cs != caller_cs || cpu->ip != return_ip)
        return PR_U38_1A4C_TRANSFER;
    return PR_U38_1A4C_OK;
}

static void push_al(uint8_t *ram, pr_u38_101d_cpu *cpu, uint8_t al)
{
    cpu->ax = (uint16_t)((cpu->ax & 0xFF00u) | al);
    u38b1_push16(ram, cpu, cpu->ax);
}

pr_u38_1a4c_status pr_u38_handler_1a4c(
    uint8_t *ram, size_t ram_size, pr_u38_101d_cpu *cpu,
    pr_u38_1a4c_call call, void *context)
{
    pr_u38_1a4c_status status;
    uint16_t off;
    uint16_t seg;

    if (!ram || !cpu || !call || ram_size < PR_U38_101D_RAM_SIZE ||
        cpu->ip != 0x1A4Cu)
        return PR_U38_1A4C_ARGUMENT;

    /* +1A4C: PUSH BP; MOV BP,SP (no locals). */
    u38b1_push16(ram, cpu, cpu->bp);
    cpu->bp = cpu->sp;

    /* +1A4F: MOV BYTE [6819],10h. */
    u38b1_write8(ram, cpu->ds, LATCH_FLAGS, 0x10u);

    /* +1A54..+1A57: ES:DI = record (arg at [bp+0Ch]), then its +108h node. */
    cpu->di = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Cu));
    cpu->es = u38b1_read16(ram, cpu->ss, (uint16_t)(cpu->bp + 0x0Eu));
    off = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x108u));
    seg = u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x10Au));
    cpu->di = off;
    cpu->es = seg;

    /* +1A5C..+1A60: push the node's far pointer at +0Ah (segment first). */
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Cu)));
    u38b1_push16(ram, cpu, u38b1_read16(ram, cpu->es, (uint16_t)(cpu->di + 0x0Au)));

    /* +1A64..+1A6A: roll(1, 4) through 00B0:004D; AX = result. */
    push_al(ram, cpu, 0x01u);
    push_al(ram, cpu, 0x04u);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_1A4C_ROLL_004D, 0x1A6Du, 0x1A6Fu);
    if (status != PR_U38_1A4C_OK) return status;

    /* +1A6F..+1A76: entry19(node ptr, roll, 0, 0) through 00B0:007F. */
    u38b1_push16(ram, cpu, cpu->ax);
    push_al(ram, cpu, 0x00u);
    push_al(ram, cpu, 0x00u);
    status = call_host(ram, ram_size, cpu, call, context,
                       PR_U38_1A4C_APPLY_007F, 0x1A79u, 0x1A7Bu);
    if (status != PR_U38_1A4C_OK) return status;

    /* +1A7B: POP BP at the SP the callee left (no MOV SP,BP); RETF 0Ah. */
    cpu->bp = u38b1_pop16(ram, cpu);
    cpu->ip = u38b1_pop16(ram, cpu);
    cpu->cs = u38b1_pop16(ram, cpu);
    cpu->sp = (uint16_t)(cpu->sp + 10u);
    return PR_U38_1A4C_OK;
}
