/* GAME.OVR unit 3B4h +0000, composed through the real draw and flush models.
 * Only the flush can access the EGA aperture; the caller and draw require ordinary RAM.
 * The effects-only callback API remains in overlay_u3b4_entry2_0000_effects.c. */
#include "poolrad/recovered/overlay_u3b4_entry2_0000_composed.h"
#include "poolrad/recovered/resident_0464_flush_1b52_cpu.h"

#include <string.h>

_Static_assert(sizeof(pr_cpu) == sizeof(pr_u3ce_04fc_cpu), "CPU14 layout");

static int plain_segment(uint16_t seg)
{
    return seg <= 0x9000u || seg >= 0xB000u;
}

static uint16_t record(pr_vm *vm, uint16_t field)
{
    vm->cpu.di = pr_vm_les(vm, vm->cpu.ds, 0x49D2u);
    return (uint16_t)(vm->cpu.di + field);
}

static void load_al_clear_ah(pr_vm *vm, uint16_t off)
{
    pr_cpu *c = &vm->cpu;
    pr_cpu_set_al(c, pr_vm_rd8(vm, c->ds, off));
    pr_cpu_set_ah(c, pr_vm_xor8(vm, pr_cpu_ah(c), pr_cpu_ah(c)));
}

static void div_byte(pr_vm *vm, uint16_t divisor)
{
    /* The zero-extended byte (possibly incremented) cannot fault here. */
    uint16_t quotient;
    pr_vm_cwd(vm);
    vm->cpu.cx = divisor;
    (void)pr_vm_idiv16(vm, divisor);
    quotient = vm->cpu.ax;
    vm->cpu.ax = vm->cpu.dx;
    vm->cpu.dx = quotient;
}

static int far_entry(pr_vm *vm, uint16_t site, uint16_t operand_cs, uint16_t operand_ip,
                     uint16_t live_cs, uint16_t live_ip)
{
    pr_cpu *c = &vm->cpu;
    c->ip = site;
    if (pr_vm_rd16(vm, c->cs, (uint16_t)(site + 1u)) != operand_ip ||
        pr_vm_rd16(vm, c->cs, (uint16_t)(site + 3u)) != operand_cs)
        return 0;
    pr_vm_push16(vm, c->cs);
    pr_vm_push16(vm, (uint16_t)(site + 5u));
    c->cs = live_cs;
    c->ip = live_ip;
    return 1;
}

pr_u3b4_composed_status pr_u3b4_entry2_0000_composed(pr_bus *bus, size_t ram_size, pr_cpu *cpu,
                                                    const pr_u3b4_composed_env *env,
                                                    pr_u3b4_composed_diag *diag)
{
    pr_bus flat;
    pr_vm vm;
    pr_cpu *c = &vm.cpu;
    pr_u3ce_04fc_cpu sprite_cpu;
    uint16_t outer_cs, frame_sp, off, lo1, lo2, res_cs, sys_cs;
    int status;
    pr_u3b4_composed_status result;

    if (!bus || !bus->ram || !cpu || !env || ram_size != PR_BUS_RAM_SIZE || cpu->ip != 0 ||
        cpu->sp < PR_U3B4_COMPOSED_SP_MIN || cpu->sp > 0xFFFCu ||
        !plain_segment(cpu->cs) || !plain_segment(cpu->ds) || !plain_segment(cpu->ss) ||
        !plain_segment(env->sprite_cs))
        return PR_U3B4_COMPOSED_ARGUMENT;
    res_cs = (uint16_t)(env->load_base + 0x0464u);
    sys_cs = (uint16_t)(env->load_base + 0x0AF8u);
    if (!plain_segment(res_cs) || !plain_segment(sys_cs))
        return PR_U3B4_COMPOSED_ARGUMENT;

    flat = (pr_bus){.ram = bus->ram};
    pr_vm_init(&vm, &flat, 0u);
    *c = *cpu;
    if (pr_vm_rd16(&vm, c->ds, 0x4414u) != 0x00A9u || pr_vm_rd16(&vm, c->ds, 0x4416u) != sys_cs ||
        (pr_vm_rd8(&vm, c->ds, 0x4A1Eu) == 1u && !bus->ega))
        return PR_U3B4_COMPOSED_ARGUMENT;
    if (diag)
        *diag = (pr_u3b4_composed_diag){.callee_status = -1};
    outer_cs = c->cs;

    /* +0000..+001C: real BP frame, indexed table and first LES. */
    pr_vm_push16(&vm, c->bp);
    c->bp = c->sp;
    c->sp = pr_vm_sub16(&vm, c->sp, 2u);
    frame_sp = c->sp;
    lo1 = (uint16_t)(c->bp - 1u);
    lo2 = (uint16_t)(c->bp - 2u);
    load_al_clear_ah(&vm, 0x49FAu);
    c->di = c->ax;
    load_al_clear_ah(&vm, (uint16_t)(0x3C76u + c->di));
    off = record(&vm, 0x0186u);
    c->ax = pr_vm_add16(&vm, c->ax, pr_vm_rd16(&vm, c->es, off));
    pr_vm_wr8(&vm, c->ss, lo1, pr_cpu_al(c));

    /* +001F..+003F: the signed byte clamp, including both boundary tests. */
    pr_vm_cmp8(&vm, pr_vm_rd8(&vm, c->ss, lo1), 2u);
    if (pr_cc_ge(c)) {
        uint8_t b1;
        pr_vm_cmp8(&vm, pr_vm_rd8(&vm, c->ss, lo1), 0x2Au);
        if (pr_cc_l(c)) {
            b1 = 2u;
        } else {
            pr_vm_cmp8(&vm, pr_vm_rd8(&vm, c->ss, lo1), 0x2Bu);
            b1 = pr_cc_l(c) ? 3u : 4u;
        }
        pr_vm_wr8(&vm, c->ss, lo1, b1);
    }

    /* +0043..+0081: each branch reads the live far pointer again. */
    off = record(&vm, 0x0188u);
    pr_vm_cmp16(&vm, pr_vm_rd16(&vm, c->es, off), 2u);
    if (pr_cc_b(c)) {
        off = record(&vm, 0x0188u);
        pr_cpu_set_al(c, pr_vm_rd8(&vm, c->es, off));
        pr_vm_wr8(&vm, c->ss, lo2, pr_cpu_al(c));
    } else {
        uint8_t b2;
        off = record(&vm, 0x0188u);
        pr_vm_cmp16(&vm, pr_vm_rd16(&vm, c->es, off), 0x22u);
        if (pr_cc_b(c)) {
            b2 = 2u;
        } else {
            off = record(&vm, 0x0188u);
            pr_vm_cmp16(&vm, pr_vm_rd16(&vm, c->es, off), 0x23u);
            b2 = pr_cc_b(c) ? 3u : 4u;
        }
        pr_vm_wr8(&vm, c->ss, lo2, b2);
    }

    /* +0085..+00A9: w1..w3 retain AH; w4/w5 each reload the selector. */
    pr_cpu_set_al(c, pr_vm_rd8(&vm, c->ss, lo1));
    pr_vm_push16(&vm, c->ax);
    pr_cpu_set_al(c, pr_vm_rd8(&vm, c->ss, lo2));
    pr_vm_push16(&vm, c->ax);
    pr_cpu_set_al(c, pr_vm_rd8(&vm, c->ds, 0x6AAFu));
    pr_vm_push16(&vm, c->ax);
    load_al_clear_ah(&vm, 0x6DDCu);
    div_byte(&vm, 2u);
    pr_vm_push16(&vm, c->ax);
    load_al_clear_ah(&vm, 0x6DDCu);
    c->ax = pr_vm_shr16(&vm, c->ax, 1u);
    c->ax = pr_vm_add16(&vm, c->ax, 9u);
    pr_vm_push16(&vm, c->ax);

    /* The installed overlay-manager route resolves 03E9:0039 to 03CE:+04FC.
     * No manager execution is claimed; the live runtime CS is supplied by the loader. */
    if (diag)
        diag->site = 0x00A9u;
    result = PR_U3B4_COMPOSED_TRANSFER;
    if (!far_entry(&vm, 0x00A9u, (uint16_t)(env->load_base + 0x03E9u), 0x0039u, env->sprite_cs, 0x04FCu))
        goto out;
    memcpy(&sprite_cpu, c, sizeof sprite_cpu);
    status = pr_u3ce_sprite_04fc_cpu(bus->ram, ram_size, &sprite_cpu, &env->sprite, NULL);
    memcpy(c, &sprite_cpu, sizeof sprite_cpu);
    if (diag)
        diag->callee_status = status;
    if (status != PR_U3CE_04FC_OK) {
        result = PR_U3B4_COMPOSED_DRAW_STOP;
        goto out;
    }
    if (c->cs != outer_cs || c->ip != 0x00AEu || c->sp != frame_sp)
        goto out;

    /* +00AE..+00BE: update the live selector, then flush on the device bus. */
    load_al_clear_ah(&vm, 0x6DDCu); /* INC preserves the CF cleared by XOR. */
    c->ax = pr_vm_inc16(&vm, c->ax);
    div_byte(&vm, 6u);
    pr_vm_wr8(&vm, c->ds, 0x6DDCu, pr_cpu_al(c));
    if (diag)
        *diag = (pr_u3b4_composed_diag){.site = 0x00BEu, .callee_status = -1};
    if (!far_entry(&vm, 0x00BEu, res_cs, 0x1B52u, res_cs, 0x1B52u))
        goto out;
    pr_vm_register_res0464_flush_1b52();
    status = pr_vm_run_res_0464_1b52(c, bus, env->load_base, env->flush_steps);
    if (diag)
        diag->callee_status = status;
    if (status != PR_VM_OK) {
        result = PR_U3B4_COMPOSED_FLUSH_STOP;
        goto out;
    }
    if (c->cs != outer_cs || c->ip != 0x00C3u || c->sp != frame_sp)
        goto out;

    /* +00C3..+00C6: the original epilogue, including outer RETF. */
    c->sp = c->bp;
    c->bp = pr_vm_pop16(&vm);
    pr_vm_retf(&vm, 0u);
    result = PR_U3B4_COMPOSED_OK;
out:
    *cpu = *c;
    return result;
}
