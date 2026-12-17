#include "poolrad/batch16c_vm.h"

/* OVL_006C_42ED: canonical_seg=0x006C entry=0x42ED reachable_end=0x4454 (359 code B, 359 bound B) */
pr_vm_status pr_vm_body_ovl_006c_42ed(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x42EDu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x42EDu:
            vm->cpu.ip = 0x42EDu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x42EEu; break;
        case 0x42EEu:
            vm->cpu.ip = 0x42EEu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x42F0u; break;
        case 0x42F0u:
            vm->cpu.ip = 0x42F0u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x42F3u; break;
        case 0x42F3u:
            vm->cpu.ip = 0x42F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x42F6u; break;
        case 0x42F6u:
            vm->cpu.ip = 0x42F6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x42F9u; break;
        case 0x42F9u:
            vm->cpu.ip = 0x42F9u;
            vm->cpu.cx = (uint16_t)(0x00C8u);
            pc = 0x42FCu; break;
        case 0x42FCu:
            vm->cpu.ip = 0x42FCu;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x42FEu; break;
        case 0x42FEu:
            vm->cpu.ip = 0x42FEu;
            st = pr_vm_call_far(vm, 0x4303u, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x4303u:
            vm->cpu.ip = 0x4303u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x4306u; break;
        case 0x4306u:
            vm->cpu.ip = 0x4306u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x4309u; break;
        case 0x4309u:
            vm->cpu.ip = 0x4309u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x430Du; break;
        case 0x430Du:
            vm->cpu.ip = 0x430Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x4310u; break;
        case 0x4310u:
            vm->cpu.ip = 0x4310u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.di));
            pc = 0x4313u; break;
        case 0x4313u:
            vm->cpu.ip = 0x4313u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.es));
            pc = 0x4316u; break;
        case 0x4316u:
            vm->cpu.ip = 0x4316u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x431Au; break;
        case 0x431Au:
            vm->cpu.ip = 0x431Au;
            pc = pr_cc_g(&vm->cpu) ? 0x432Au : 0x431Cu; break;
        case 0x431Cu:
            vm->cpu.ip = 0x431Cu;
            pc = pr_cc_ge(&vm->cpu) ? 0x4321u : 0x431Eu; break;
        case 0x431Eu:
            vm->cpu.ip = 0x431Eu;
            pc = 0x43B8u; break;
        case 0x4321u:
            vm->cpu.ip = 0x4321u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x4325u; break;
        case 0x4325u:
            vm->cpu.ip = 0x4325u;
            pc = pr_cc_a(&vm->cpu) ? 0x432Au : 0x4327u; break;
        case 0x4327u:
            vm->cpu.ip = 0x4327u;
            pc = 0x43B8u; break;
        case 0x432Au:
            vm->cpu.ip = 0x432Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x432Du; break;
        case 0x432Du:
            vm->cpu.ip = 0x432Du;
            pr_vm_cbw(vm);
            pc = 0x432Eu; break;
        case 0x432Eu:
            vm->cpu.ip = 0x432Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x4330u; break;
        case 0x4330u:
            vm->cpu.ip = 0x4330u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x4332u; break;
        case 0x4332u:
            vm->cpu.ip = 0x4332u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x4334u; break;
        case 0x4334u:
            vm->cpu.ip = 0x4334u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D24u)));
            pc = 0x4338u; break;
        case 0x4338u:
            vm->cpu.ip = 0x4338u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D26u)));
            pc = 0x433Cu; break;
        case 0x433Cu:
            vm->cpu.ip = 0x433Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x433Fu; break;
        case 0x433Fu:
            vm->cpu.ip = 0x433Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x4342u; break;
        case 0x4342u:
            vm->cpu.ip = 0x4342u;
            st = pr_vm_call_far(vm, 0x4347u, 0x0AF8u, 0x0A76u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x4347u:
            vm->cpu.ip = 0x4347u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x434Au; break;
        case 0x434Au:
            vm->cpu.ip = 0x434Au;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x434Du; break;
        case 0x434Du:
            vm->cpu.ip = 0x434Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x4350u; break;
        case 0x4350u:
            vm->cpu.ip = 0x4350u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x4353u; break;
        case 0x4353u:
            vm->cpu.ip = 0x4353u;
            pr_vm_cbw(vm);
            pc = 0x4354u; break;
        case 0x4354u:
            vm->cpu.ip = 0x4354u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x4356u; break;
        case 0x4356u:
            vm->cpu.ip = 0x4356u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x4359u; break;
        case 0x4359u:
            vm->cpu.ip = 0x4359u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x435Bu; break;
        case 0x435Bu:
            vm->cpu.ip = 0x435Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0088u)));
            pc = 0x4360u; break;
        case 0x4360u:
            vm->cpu.ip = 0x4360u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x4363u; break;
        case 0x4363u:
            vm->cpu.ip = 0x4363u;
            pc = pr_cc_ae(&vm->cpu) ? 0x4378u : 0x4365u; break;
        case 0x4365u:
            vm->cpu.ip = 0x4365u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x4368u; break;
        case 0x4368u:
            vm->cpu.ip = 0x4368u;
            pr_vm_cbw(vm);
            pc = 0x4369u; break;
        case 0x4369u:
            vm->cpu.ip = 0x4369u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x436Bu; break;
        case 0x436Bu:
            vm->cpu.ip = 0x436Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x436Eu; break;
        case 0x436Eu:
            vm->cpu.ip = 0x436Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x4370u; break;
        case 0x4370u:
            vm->cpu.ip = 0x4370u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0088u)));
            pc = 0x4375u; break;
        case 0x4375u:
            vm->cpu.ip = 0x4375u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x4378u; break;
        case 0x4378u:
            vm->cpu.ip = 0x4378u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x437Bu; break;
        case 0x437Bu:
            vm->cpu.ip = 0x437Bu;
            pr_vm_cbw(vm);
            pc = 0x437Cu; break;
        case 0x437Cu:
            vm->cpu.ip = 0x437Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x437Eu; break;
        case 0x437Eu:
            vm->cpu.ip = 0x437Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x4380u; break;
        case 0x4380u:
            vm->cpu.ip = 0x4380u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x4382u; break;
        case 0x4382u:
            vm->cpu.ip = 0x4382u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D24u)));
            pc = 0x4386u; break;
        case 0x4386u:
            vm->cpu.ip = 0x4386u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D26u)));
            pc = 0x438Au; break;
        case 0x438Au:
            vm->cpu.ip = 0x438Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x438Du; break;
        case 0x438Du:
            vm->cpu.ip = 0x438Du;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x438Fu; break;
        case 0x438Fu:
            vm->cpu.ip = 0x438Fu;
            st = pr_vm_call_far(vm, 0x4394u, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x4394u:
            vm->cpu.ip = 0x4394u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x4397u; break;
        case 0x4397u:
            vm->cpu.ip = 0x4397u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sbb16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x439Au; break;
        case 0x439Au:
            vm->cpu.ip = 0x439Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x439Du; break;
        case 0x439Du:
            vm->cpu.ip = 0x439Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x43A0u; break;
        case 0x43A0u:
            vm->cpu.ip = 0x43A0u;
            pr_vm_cbw(vm);
            pc = 0x43A1u; break;
        case 0x43A1u:
            vm->cpu.ip = 0x43A1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x43A3u; break;
        case 0x43A3u:
            vm->cpu.ip = 0x43A3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x43A6u; break;
        case 0x43A6u:
            vm->cpu.ip = 0x43A6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x43A8u; break;
        case 0x43A8u:
            vm->cpu.ip = 0x43A8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0088u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x43ADu; break;
        case 0x43ADu:
            vm->cpu.ip = 0x43ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x43B0u; break;
        case 0x43B0u:
            vm->cpu.ip = 0x43B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x43B2u; break;
        case 0x43B2u:
            vm->cpu.ip = 0x43B2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x43B5u; break;
        case 0x43B5u:
            vm->cpu.ip = 0x43B5u;
            pc = 0x4316u; break;
        case 0x43B8u:
            vm->cpu.ip = 0x43B8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x43BCu; break;
        case 0x43BCu:
            vm->cpu.ip = 0x43BCu;
            pc = pr_cc_l(&vm->cpu) ? 0x43CCu : 0x43BEu; break;
        case 0x43BEu:
            vm->cpu.ip = 0x43BEu;
            pc = pr_cc_le(&vm->cpu) ? 0x43C3u : 0x43C0u; break;
        case 0x43C0u:
            vm->cpu.ip = 0x43C0u;
            pc = 0x444Eu; break;
        case 0x43C3u:
            vm->cpu.ip = 0x43C3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x43C7u; break;
        case 0x43C7u:
            vm->cpu.ip = 0x43C7u;
            pc = pr_cc_b(&vm->cpu) ? 0x43CCu : 0x43C9u; break;
        case 0x43C9u:
            vm->cpu.ip = 0x43C9u;
            pc = 0x444Eu; break;
        case 0x43CCu:
            vm->cpu.ip = 0x43CCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x43CFu; break;
        case 0x43CFu:
            vm->cpu.ip = 0x43CFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x43D2u; break;
        case 0x43D2u:
            vm->cpu.ip = 0x43D2u;
            st = pr_vm_call_far(vm, 0x43D7u, 0x0AF8u, 0x0AFCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x43D7u:
            vm->cpu.ip = 0x43D7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x43DAu; break;
        case 0x43DAu:
            vm->cpu.ip = 0x43DAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x43DDu; break;
        case 0x43DDu:
            vm->cpu.ip = 0x43DDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x04u));
            pc = 0x43E1u; break;
        case 0x43E1u:
            vm->cpu.ip = 0x43E1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x43E5u; break;
        case 0x43E5u:
            vm->cpu.ip = 0x43E5u;
            pc = pr_cc_g(&vm->cpu) ? 0x43EFu : 0x43E7u; break;
        case 0x43E7u:
            vm->cpu.ip = 0x43E7u;
            pc = pr_cc_l(&vm->cpu) ? 0x444Eu : 0x43E9u; break;
        case 0x43E9u:
            vm->cpu.ip = 0x43E9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x43EDu; break;
        case 0x43EDu:
            vm->cpu.ip = 0x43EDu;
            pc = pr_cc_be(&vm->cpu) ? 0x444Eu : 0x43EFu; break;
        case 0x43EFu:
            vm->cpu.ip = 0x43EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x43F2u; break;
        case 0x43F2u:
            vm->cpu.ip = 0x43F2u;
            pr_vm_cbw(vm);
            pc = 0x43F3u; break;
        case 0x43F3u:
            vm->cpu.ip = 0x43F3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x43F5u; break;
        case 0x43F5u:
            vm->cpu.ip = 0x43F5u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x43F7u; break;
        case 0x43F7u:
            vm->cpu.ip = 0x43F7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x43F9u; break;
        case 0x43F9u:
            vm->cpu.ip = 0x43F9u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D24u)));
            pc = 0x43FDu; break;
        case 0x43FDu:
            vm->cpu.ip = 0x43FDu;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D26u)));
            pc = 0x4401u; break;
        case 0x4401u:
            vm->cpu.ip = 0x4401u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x4404u; break;
        case 0x4404u:
            vm->cpu.ip = 0x4404u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x4407u; break;
        case 0x4407u:
            vm->cpu.ip = 0x4407u;
            st = pr_vm_call_far(vm, 0x440Cu, 0x0AF8u, 0x0A76u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x440Cu:
            vm->cpu.ip = 0x440Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x440Fu; break;
        case 0x440Fu:
            vm->cpu.ip = 0x440Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x4412u; break;
        case 0x4412u:
            vm->cpu.ip = 0x4412u;
            pr_vm_cbw(vm);
            pc = 0x4413u; break;
        case 0x4413u:
            vm->cpu.ip = 0x4413u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x4415u; break;
        case 0x4415u:
            vm->cpu.ip = 0x4415u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x4417u; break;
        case 0x4417u:
            vm->cpu.ip = 0x4417u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x4419u; break;
        case 0x4419u:
            vm->cpu.ip = 0x4419u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D24u)));
            pc = 0x441Du; break;
        case 0x441Du:
            vm->cpu.ip = 0x441Du;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D26u)));
            pc = 0x4421u; break;
        case 0x4421u:
            vm->cpu.ip = 0x4421u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x4424u; break;
        case 0x4424u:
            vm->cpu.ip = 0x4424u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x4426u; break;
        case 0x4426u:
            vm->cpu.ip = 0x4426u;
            st = pr_vm_call_far(vm, 0x442Bu, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x442Bu:
            vm->cpu.ip = 0x442Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x442Eu; break;
        case 0x442Eu:
            vm->cpu.ip = 0x442Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sbb16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x4431u; break;
        case 0x4431u:
            vm->cpu.ip = 0x4431u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x4434u; break;
        case 0x4434u:
            vm->cpu.ip = 0x4434u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x4437u; break;
        case 0x4437u:
            vm->cpu.ip = 0x4437u;
            pr_vm_cbw(vm);
            pc = 0x4438u; break;
        case 0x4438u:
            vm->cpu.ip = 0x4438u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x443Au; break;
        case 0x443Au:
            vm->cpu.ip = 0x443Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x443Du; break;
        case 0x443Du:
            vm->cpu.ip = 0x443Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x443Fu; break;
        case 0x443Fu:
            vm->cpu.ip = 0x443Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0088u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x4444u; break;
        case 0x4444u:
            vm->cpu.ip = 0x4444u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x4447u; break;
        case 0x4447u:
            vm->cpu.ip = 0x4447u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_dec8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x4449u; break;
        case 0x4449u:
            vm->cpu.ip = 0x4449u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x444Cu; break;
        case 0x444Cu:
            vm->cpu.ip = 0x444Cu;
            pc = 0x43E1u; break;
        case 0x444Eu:
            vm->cpu.ip = 0x444Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x4450u; break;
        case 0x4450u:
            vm->cpu.ip = 0x4450u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x4451u; break;
        case 0x4451u:
            vm->cpu.ip = 0x4451u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006c_42ed(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006c_42ed(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
