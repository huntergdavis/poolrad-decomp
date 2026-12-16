#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C2_002E: canonical_seg=0x03C2 entry=0x002E reachable_end=0x01A0 (370 code B, 370 bound B) */
pr_vm_status pr_vm_body_ovl_03c2_002e(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x002Eu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x002Eu:
            vm->cpu.ip = 0x002Eu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0031u; break;
        case 0x0031u:
            vm->cpu.ip = 0x0031u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x0034u; break;
        case 0x0034u:
            vm->cpu.ip = 0x0034u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x671Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0039u; break;
        case 0x0039u:
            vm->cpu.ip = 0x0039u;
            pc = pr_cc_a(&vm->cpu) ? 0x003Eu : 0x003Bu; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            pc = 0x019Cu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x0041u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0043u; break;
        case 0x0043u:
            vm->cpu.ip = 0x0043u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0044u; break;
        case 0x0044u:
            vm->cpu.ip = 0x0044u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0047u; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0049u; break;
        case 0x0049u:
            vm->cpu.ip = 0x0049u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x004Cu; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x0051u : 0x004Eu; break;
        case 0x004Eu:
            vm->cpu.ip = 0x004Eu;
            pc = 0x019Cu; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0054u; break;
        case 0x0054u:
            vm->cpu.ip = 0x0054u;
            pc = 0x0059u; break;
        case 0x0056u:
            vm->cpu.ip = 0x0056u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x005Cu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0062u; break;
        case 0x0062u:
            vm->cpu.ip = 0x0062u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0064u; break;
        case 0x0064u:
            vm->cpu.ip = 0x0064u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0065u; break;
        case 0x0065u:
            vm->cpu.ip = 0x0065u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            pc = pr_cc_be(&vm->cpu) ? 0x006Du : 0x006Au; break;
        case 0x006Au:
            vm->cpu.ip = 0x006Au;
            pc = 0x0191u; break;
        case 0x006Du:
            vm->cpu.ip = 0x006Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0070u; break;
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            pc = 0x0075u; break;
        case 0x0072u:
            vm->cpu.ip = 0x0072u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0075u; break;
        case 0x0075u:
            vm->cpu.ip = 0x0075u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0078u; break;
        case 0x0078u:
            vm->cpu.ip = 0x0078u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x007Au; break;
        case 0x007Au:
            vm->cpu.ip = 0x007Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x007Cu; break;
        case 0x007Cu:
            vm->cpu.ip = 0x007Cu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x007Eu; break;
        case 0x007Eu:
            vm->cpu.ip = 0x007Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0080u; break;
        case 0x0080u:
            vm->cpu.ip = 0x0080u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0082u; break;
        case 0x0082u:
            vm->cpu.ip = 0x0082u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x671Au))));
            pc = 0x0086u; break;
        case 0x0086u:
            vm->cpu.ip = 0x0086u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0089u; break;
        case 0x0089u:
            vm->cpu.ip = 0x0089u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x008Cu; break;
        case 0x008Cu:
            vm->cpu.ip = 0x008Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x008Eu; break;
        case 0x008Eu:
            vm->cpu.ip = 0x008Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0090u; break;
        case 0x0090u:
            vm->cpu.ip = 0x0090u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0092u; break;
        case 0x0092u:
            vm->cpu.ip = 0x0092u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0094u; break;
        case 0x0094u:
            vm->cpu.ip = 0x0094u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0096u; break;
        case 0x0096u:
            vm->cpu.ip = 0x0096u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x671Au))));
            pc = 0x009Au; break;
        case 0x009Au:
            vm->cpu.ip = 0x009Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x009Du; break;
        case 0x009Du:
            vm->cpu.ip = 0x009Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00A2u; break;
        case 0x00A2u:
            vm->cpu.ip = 0x00A2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00A4u; break;
        case 0x00A4u:
            vm->cpu.ip = 0x00A4u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x00A6u; break;
        case 0x00A6u:
            vm->cpu.ip = 0x00A6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x00A8u; break;
        case 0x00A8u:
            vm->cpu.ip = 0x00A8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x00AAu; break;
        case 0x00AAu:
            vm->cpu.ip = 0x00AAu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6719u))));
            pc = 0x00AEu; break;
        case 0x00AEu:
            vm->cpu.ip = 0x00AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00B5u; break;
        case 0x00B5u:
            vm->cpu.ip = 0x00B5u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x00B7u; break;
        case 0x00B7u:
            vm->cpu.ip = 0x00B7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x00B9u; break;
        case 0x00B9u:
            vm->cpu.ip = 0x00B9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x00BBu; break;
        case 0x00BBu:
            vm->cpu.ip = 0x00BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6719u))));
            pc = 0x00BFu; break;
        case 0x00BFu:
            vm->cpu.ip = 0x00BFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x00C1u; break;
        case 0x00C1u:
            vm->cpu.ip = 0x00C1u;
            pc = pr_cc_b(&vm->cpu) ? 0x0115u : 0x00C3u; break;
        case 0x00C3u:
            vm->cpu.ip = 0x00C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x00C6u; break;
        case 0x00C6u:
            vm->cpu.ip = 0x00C6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x00CEu; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6719u))));
            pc = 0x00D4u; break;
        case 0x00D4u:
            vm->cpu.ip = 0x00D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x00D7u; break;
        case 0x00D7u:
            vm->cpu.ip = 0x00D7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00D9u; break;
        case 0x00D9u:
            vm->cpu.ip = 0x00D9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x00DDu; break;
        case 0x00DDu:
            vm->cpu.ip = 0x00DDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6719u))));
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu));
            pc = 0x00E7u; break;
        case 0x00E7u:
            vm->cpu.ip = 0x00E7u;
            pc = pr_cc_e(&vm->cpu) ? 0x00ECu : 0x00E9u; break;
        case 0x00E9u:
            vm->cpu.ip = 0x00E9u;
            pc = 0x0186u; break;
        case 0x00ECu:
            vm->cpu.ip = 0x00ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x00EFu; break;
        case 0x00EFu:
            vm->cpu.ip = 0x00EFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x00F2u; break;
        case 0x00F2u:
            vm->cpu.ip = 0x00F2u;
            pc = pr_cc_b(&vm->cpu) ? 0x00F7u : 0x00F4u; break;
        case 0x00F4u:
            vm->cpu.ip = 0x00F4u;
            pc = 0x0186u; break;
        case 0x00F7u:
            vm->cpu.ip = 0x00F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x00FAu; break;
        case 0x00FAu:
            vm->cpu.ip = 0x00FAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00FCu; break;
        case 0x00FCu:
            vm->cpu.ip = 0x00FCu;
            pr_vm_cwd(vm);
            pc = 0x00FDu; break;
        case 0x00FDu:
            vm->cpu.ip = 0x00FDu;
            vm->cpu.cx = (uint16_t)(0x0002u);
            pc = 0x0100u; break;
        case 0x0100u:
            vm->cpu.ip = 0x0100u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0102u; break;
        case 0x0102u:
            vm->cpu.ip = 0x0102u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0103u; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x0105u; break;
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0108u; break;
        case 0x0108u:
            vm->cpu.ip = 0x0108u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x010Au; break;
        case 0x010Au:
            vm->cpu.ip = 0x010Au;
            pr_vm_cwd(vm);
            pc = 0x010Bu; break;
        case 0x010Bu:
            vm->cpu.ip = 0x010Bu;
            vm->cpu.cx = (uint16_t)(0x0002u);
            pc = 0x010Eu; break;
        case 0x010Eu:
            vm->cpu.ip = 0x010Eu;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0111u; break;
        case 0x0111u:
            vm->cpu.ip = 0x0111u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.bx);
            pc = 0x0113u; break;
        case 0x0113u:
            vm->cpu.ip = 0x0113u;
            pc = pr_cc_g(&vm->cpu) ? 0x0186u : 0x0115u; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0118u; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x011Au; break;
        case 0x011Au:
            vm->cpu.ip = 0x011Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x011Cu; break;
        case 0x011Cu:
            vm->cpu.ip = 0x011Cu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x011Eu; break;
        case 0x011Eu:
            vm->cpu.ip = 0x011Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0120u; break;
        case 0x0120u:
            vm->cpu.ip = 0x0120u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0122u; break;
        case 0x0122u:
            vm->cpu.ip = 0x0122u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6718u));
            pc = 0x0126u; break;
        case 0x0126u:
            vm->cpu.ip = 0x0126u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0127u; break;
        case 0x0127u:
            vm->cpu.ip = 0x0127u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0128u; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x012Bu; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x012Cu; break;
        case 0x012Cu:
            vm->cpu.ip = 0x012Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x012Du; break;
        case 0x012Du:
            vm->cpu.ip = 0x012Du;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x0130u; break;
        case 0x0130u:
            vm->cpu.ip = 0x0130u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0131u; break;
        case 0x0131u:
            vm->cpu.ip = 0x0131u;
            st = pr_vm_call_far(vm, 0x0136u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0136u:
            vm->cpu.ip = 0x0136u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0139u; break;
        case 0x0139u:
            vm->cpu.ip = 0x0139u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x013Bu; break;
        case 0x013Bu:
            vm->cpu.ip = 0x013Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x013Du; break;
        case 0x013Du:
            vm->cpu.ip = 0x013Du;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x013Fu; break;
        case 0x013Fu:
            vm->cpu.ip = 0x013Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0141u; break;
        case 0x0141u:
            vm->cpu.ip = 0x0141u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0143u; break;
        case 0x0143u:
            vm->cpu.ip = 0x0143u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6718u));
            pc = 0x0147u; break;
        case 0x0147u:
            vm->cpu.ip = 0x0147u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0148u; break;
        case 0x0148u:
            vm->cpu.ip = 0x0148u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0149u; break;
        case 0x0149u:
            vm->cpu.ip = 0x0149u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x014Cu; break;
        case 0x014Cu:
            vm->cpu.ip = 0x014Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x014Eu; break;
        case 0x014Eu:
            vm->cpu.ip = 0x014Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0150u; break;
        case 0x0150u:
            vm->cpu.ip = 0x0150u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0152u; break;
        case 0x0152u:
            vm->cpu.ip = 0x0152u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0154u; break;
        case 0x0154u:
            vm->cpu.ip = 0x0154u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0156u; break;
        case 0x0156u:
            vm->cpu.ip = 0x0156u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6718u));
            pc = 0x015Au; break;
        case 0x015Au:
            vm->cpu.ip = 0x015Au;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x015Bu; break;
        case 0x015Bu:
            vm->cpu.ip = 0x015Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x015Cu; break;
        case 0x015Cu:
            vm->cpu.ip = 0x015Cu;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x015Fu; break;
        case 0x015Fu:
            vm->cpu.ip = 0x015Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0160u; break;
        case 0x0160u:
            vm->cpu.ip = 0x0160u;
            st = pr_vm_call_far(vm, 0x0165u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0165u:
            vm->cpu.ip = 0x0165u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x0168u; break;
        case 0x0168u:
            vm->cpu.ip = 0x0168u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0169u; break;
        case 0x0169u:
            vm->cpu.ip = 0x0169u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x016Au; break;
        case 0x016Au:
            vm->cpu.ip = 0x016Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x016Du; break;
        case 0x016Du:
            vm->cpu.ip = 0x016Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x016Fu; break;
        case 0x016Fu:
            vm->cpu.ip = 0x016Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0171u; break;
        case 0x0171u:
            vm->cpu.ip = 0x0171u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0173u; break;
        case 0x0173u:
            vm->cpu.ip = 0x0173u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0175u; break;
        case 0x0175u:
            vm->cpu.ip = 0x0175u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0177u; break;
        case 0x0177u:
            vm->cpu.ip = 0x0177u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6718u));
            pc = 0x017Bu; break;
        case 0x017Bu:
            vm->cpu.ip = 0x017Bu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x017Cu; break;
        case 0x017Cu:
            vm->cpu.ip = 0x017Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x017Du; break;
        case 0x017Du:
            vm->cpu.ip = 0x017Du;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x0180u; break;
        case 0x0180u:
            vm->cpu.ip = 0x0180u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0181u; break;
        case 0x0181u:
            vm->cpu.ip = 0x0181u;
            st = pr_vm_call_far(vm, 0x0186u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0186u:
            vm->cpu.ip = 0x0186u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0189u; break;
        case 0x0189u:
            vm->cpu.ip = 0x0189u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x018Cu; break;
        case 0x018Cu:
            vm->cpu.ip = 0x018Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0191u : 0x018Eu; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            pc = 0x0072u; break;
        case 0x0191u:
            vm->cpu.ip = 0x0191u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0197u; break;
        case 0x0197u:
            vm->cpu.ip = 0x0197u;
            pc = pr_cc_e(&vm->cpu) ? 0x019Cu : 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            pc = 0x0056u; break;
        case 0x019Cu:
            vm->cpu.ip = 0x019Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x019Eu; break;
        case 0x019Eu:
            vm->cpu.ip = 0x019Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x019Fu; break;
        case 0x019Fu:
            vm->cpu.ip = 0x019Fu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c2_002e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C2u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c2_002e(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
