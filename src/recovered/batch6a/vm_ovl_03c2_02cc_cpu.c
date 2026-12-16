#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C2_02CC: canonical_seg=0x03C2 entry=0x02CC reachable_end=0x0422 (342 code B, 342 bound B) */
pr_vm_status pr_vm_body_ovl_03c2_02cc(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x02CCu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x02CCu:
            vm->cpu.ip = 0x02CCu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x02CDu; break;
        case 0x02CDu:
            vm->cpu.ip = 0x02CDu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x02CFu; break;
        case 0x02CFu:
            vm->cpu.ip = 0x02CFu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x02D2u; break;
        case 0x02D2u:
            vm->cpu.ip = 0x02D2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x02D6u; break;
        case 0x02D6u:
            vm->cpu.ip = 0x02D6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x02DAu; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x02DEu; break;
        case 0x02DEu:
            vm->cpu.ip = 0x02DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x02E1u; break;
        case 0x02E1u:
            vm->cpu.ip = 0x02E1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.di));
            pc = 0x02E4u; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.es));
            pc = 0x02E7u; break;
        case 0x02E7u:
            vm->cpu.ip = 0x02E7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x02EAu; break;
        case 0x02EAu:
            vm->cpu.ip = 0x02EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x02EEu; break;
        case 0x02EEu:
            vm->cpu.ip = 0x02EEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x02F5u; break;
        case 0x02F5u:
            vm->cpu.ip = 0x02F5u;
            pc = pr_cc_g(&vm->cpu) ? 0x02FAu : 0x02F7u; break;
        case 0x02F7u:
            vm->cpu.ip = 0x02F7u;
            pc = 0x037Au; break;
        case 0x02FAu:
            vm->cpu.ip = 0x02FAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x02FDu; break;
        case 0x02FDu:
            vm->cpu.ip = 0x02FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0014u)));
            pc = 0x0301u; break;
        case 0x0301u:
            vm->cpu.ip = 0x0301u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0304u; break;
        case 0x0304u:
            vm->cpu.ip = 0x0304u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x0308u; break;
        case 0x0308u:
            vm->cpu.ip = 0x0308u;
            pc = pr_cc_e(&vm->cpu) ? 0x0378u : 0x030Au; break;
        case 0x030Au:
            vm->cpu.ip = 0x030Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x030Du; break;
        case 0x030Du:
            vm->cpu.ip = 0x030Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0012u))));
            pc = 0x0311u; break;
        case 0x0311u:
            vm->cpu.ip = 0x0311u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0314u; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0317u; break;
        case 0x0317u:
            vm->cpu.ip = 0x0317u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0008u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x031Cu; break;
        case 0x031Cu:
            vm->cpu.ip = 0x031Cu;
            pc = pr_cc_l(&vm->cpu) ? 0x034Fu : 0x031Eu; break;
        case 0x031Eu:
            vm->cpu.ip = 0x031Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0321u; break;
        case 0x0321u:
            vm->cpu.ip = 0x0321u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u))));
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u))));
            pc = 0x032Fu; break;
        case 0x032Fu:
            vm->cpu.ip = 0x032Fu;
            pr_vm_cbw(vm);
            pc = 0x0330u; break;
        case 0x0330u:
            vm->cpu.ip = 0x0330u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0333u; break;
        case 0x0333u:
            vm->cpu.ip = 0x0333u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0016u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0337u; break;
        case 0x0337u:
            vm->cpu.ip = 0x0337u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x033Au; break;
        case 0x033Au:
            vm->cpu.ip = 0x033Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Eu)));
            pc = 0x033Eu; break;
        case 0x033Eu:
            vm->cpu.ip = 0x033Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0341u; break;
        case 0x0341u:
            vm->cpu.ip = 0x0341u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0008u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0345u; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0348u; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0018u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x03u))); }
            pc = 0x034Du; break;
        case 0x034Du:
            vm->cpu.ip = 0x034Du;
            pc = 0x0365u; break;
        case 0x034Fu:
            vm->cpu.ip = 0x034Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0352u; break;
        case 0x0352u:
            vm->cpu.ip = 0x0352u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u)));
            pc = 0x0356u; break;
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0359u; break;
        case 0x0359u:
            vm->cpu.ip = 0x0359u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0008u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x035Du; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0360u; break;
        case 0x0360u:
            vm->cpu.ip = 0x0360u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0018u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x0365u; break;
        case 0x0365u:
            vm->cpu.ip = 0x0365u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0368u; break;
        case 0x0368u:
            vm->cpu.ip = 0x0368u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0012u))));
            pc = 0x036Cu; break;
        case 0x036Cu:
            vm->cpu.ip = 0x036Cu;
            pr_vm_cbw(vm);
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0370u; break;
        case 0x0370u:
            vm->cpu.ip = 0x0370u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0374u; break;
        case 0x0374u:
            vm->cpu.ip = 0x0374u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            pc = 0x03F8u; break;
        case 0x037Au:
            vm->cpu.ip = 0x037Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x037Du; break;
        case 0x037Du:
            vm->cpu.ip = 0x037Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u)));
            pc = 0x0381u; break;
        case 0x0381u:
            vm->cpu.ip = 0x0381u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0384u; break;
        case 0x0384u:
            vm->cpu.ip = 0x0384u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u)));
            pc = 0x0388u; break;
        case 0x0388u:
            vm->cpu.ip = 0x0388u;
            pc = pr_cc_e(&vm->cpu) ? 0x03F8u : 0x038Au; break;
        case 0x038Au:
            vm->cpu.ip = 0x038Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u))));
            pc = 0x0391u; break;
        case 0x0391u:
            vm->cpu.ip = 0x0391u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0394u; break;
        case 0x0394u:
            vm->cpu.ip = 0x0394u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0397u; break;
        case 0x0397u:
            vm->cpu.ip = 0x0397u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0008u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x039Cu; break;
        case 0x039Cu:
            vm->cpu.ip = 0x039Cu;
            pc = pr_cc_l(&vm->cpu) ? 0x03CFu : 0x039Eu; break;
        case 0x039Eu:
            vm->cpu.ip = 0x039Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03A1u; break;
        case 0x03A1u:
            vm->cpu.ip = 0x03A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0012u))));
            pc = 0x03A5u; break;
        case 0x03A5u:
            vm->cpu.ip = 0x03A5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x03A8u; break;
        case 0x03A8u:
            vm->cpu.ip = 0x03A8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03ABu; break;
        case 0x03ABu:
            vm->cpu.ip = 0x03ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0012u))));
            pc = 0x03AFu; break;
        case 0x03AFu:
            vm->cpu.ip = 0x03AFu;
            pr_vm_cbw(vm);
            pc = 0x03B0u; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03B3u; break;
        case 0x03B3u:
            vm->cpu.ip = 0x03B3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0014u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03BAu; break;
        case 0x03BAu:
            vm->cpu.ip = 0x03BAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Eu)));
            pc = 0x03BEu; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03C1u; break;
        case 0x03C1u:
            vm->cpu.ip = 0x03C1u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0008u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x03C5u; break;
        case 0x03C5u:
            vm->cpu.ip = 0x03C5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03C8u; break;
        case 0x03C8u:
            vm->cpu.ip = 0x03C8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0018u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x03u))); }
            pc = 0x03CDu; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            pc = 0x03E5u; break;
        case 0x03CFu:
            vm->cpu.ip = 0x03CFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03D2u; break;
        case 0x03D2u:
            vm->cpu.ip = 0x03D2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u)));
            pc = 0x03D6u; break;
        case 0x03D6u:
            vm->cpu.ip = 0x03D6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0008u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x03DDu; break;
        case 0x03DDu:
            vm->cpu.ip = 0x03DDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03E0u; break;
        case 0x03E0u:
            vm->cpu.ip = 0x03E0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0018u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x03E5u; break;
        case 0x03E5u:
            vm->cpu.ip = 0x03E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03E8u; break;
        case 0x03E8u:
            vm->cpu.ip = 0x03E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u))));
            pc = 0x03ECu; break;
        case 0x03ECu:
            vm->cpu.ip = 0x03ECu;
            pr_vm_cbw(vm);
            pc = 0x03EDu; break;
        case 0x03EDu:
            vm->cpu.ip = 0x03EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0016u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x03F4u; break;
        case 0x03F4u:
            vm->cpu.ip = 0x03F4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x03F8u; break;
        case 0x03F8u:
            vm->cpu.ip = 0x03F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x03FBu; break;
        case 0x03FBu:
            vm->cpu.ip = 0x03FBu;
            pr_vm_cbw(vm);
            pc = 0x03FCu; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x03FDu; break;
        case 0x03FDu:
            vm->cpu.ip = 0x03FDu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x03FFu; break;
        case 0x03FFu:
            vm->cpu.ip = 0x03FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0402u; break;
        case 0x0402u:
            vm->cpu.ip = 0x0402u;
            pr_vm_cbw(vm);
            pc = 0x0403u; break;
        case 0x0403u:
            vm->cpu.ip = 0x0403u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0404u; break;
        case 0x0404u:
            vm->cpu.ip = 0x0404u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0406u; break;
        case 0x0406u:
            vm->cpu.ip = 0x0406u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0408u; break;
        case 0x0408u:
            vm->cpu.ip = 0x0408u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x040Au; break;
        case 0x040Au:
            vm->cpu.ip = 0x040Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x040Cu; break;
        case 0x040Cu:
            vm->cpu.ip = 0x040Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x040Eu; break;
        case 0x040Eu:
            vm->cpu.ip = 0x040Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25C0u))));
            pc = 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0019u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x041Cu; break;
        case 0x041Cu:
            vm->cpu.ip = 0x041Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c2_02cc(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_03c2_02cc(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
