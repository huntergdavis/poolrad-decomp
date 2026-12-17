#include "poolrad/batch16b_vm.h"

/* OVL_005E_2C3D: canonical_seg=0x005E entry=0x2C3D reachable_end=0x2DA7 (362 code B, 445 bound B) */
pr_vm_status pr_vm_body_ovl_005e_2c3d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2C3Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2C3Du:
            vm->cpu.ip = 0x2C3Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2C3Eu; break;
        case 0x2C3Eu:
            vm->cpu.ip = 0x2C3Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2C40u; break;
        case 0x2C40u:
            vm->cpu.ip = 0x2C40u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x2C43u; break;
        case 0x2C43u:
            vm->cpu.ip = 0x2C43u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2C45u; break;
        case 0x2C45u:
            vm->cpu.ip = 0x2C45u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x2C48u; break;
        case 0x2C48u:
            vm->cpu.ip = 0x2C48u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.ax));
            pc = 0x2C4Bu; break;
        case 0x2C4Bu:
            vm->cpu.ip = 0x2C4Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2C4Eu; break;
        case 0x2C4Eu:
            vm->cpu.ip = 0x2C4Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x2C52u; break;
        case 0x2C52u:
            vm->cpu.ip = 0x2C52u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x2C56u; break;
        case 0x2C56u:
            vm->cpu.ip = 0x2C56u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2C73u : 0x2C58u; break;
        case 0x2C58u:
            vm->cpu.ip = 0x2C58u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2C5Bu; break;
        case 0x2C5Bu:
            vm->cpu.ip = 0x2C5Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2C5Eu; break;
        case 0x2C5Eu:
            vm->cpu.ip = 0x2C5Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2C61u; break;
        case 0x2C61u:
            vm->cpu.ip = 0x2C61u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2C64u; break;
        case 0x2C64u:
            vm->cpu.ip = 0x2C64u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2C65u; break;
        case 0x2C65u:
            vm->cpu.ip = 0x2C65u;
            st = pr_vm_call_near(vm, 0x2C68u, 0x2998u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C68u:
            vm->cpu.ip = 0x2C68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2C6Au; break;
        case 0x2C6Au:
            vm->cpu.ip = 0x2C6Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2C73u : 0x2C6Cu; break;
        case 0x2C6Cu:
            vm->cpu.ip = 0x2C6Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2C6Fu; break;
        case 0x2C6Fu:
            vm->cpu.ip = 0x2C6Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x2C73u; break;
        case 0x2C73u:
            vm->cpu.ip = 0x2C73u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2C76u; break;
        case 0x2C76u:
            vm->cpu.ip = 0x2C76u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2C7Au; break;
        case 0x2C7Au:
            vm->cpu.ip = 0x2C7Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2C7Fu : 0x2C7Cu; break;
        case 0x2C7Cu:
            vm->cpu.ip = 0x2C7Cu;
            pc = 0x2D90u; break;
        case 0x2C7Fu:
            vm->cpu.ip = 0x2C7Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2C82u; break;
        case 0x2C82u:
            vm->cpu.ip = 0x2C82u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2C85u; break;
        case 0x2C85u:
            vm->cpu.ip = 0x2C85u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2C88u; break;
        case 0x2C88u:
            vm->cpu.ip = 0x2C88u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x2C8Bu; break;
        case 0x2C8Bu:
            vm->cpu.ip = 0x2C8Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x2C8Fu; break;
        case 0x2C8Fu:
            vm->cpu.ip = 0x2C8Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2C92u; break;
        case 0x2C92u:
            vm->cpu.ip = 0x2C92u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2C95u; break;
        case 0x2C95u:
            vm->cpu.ip = 0x2C95u;
            st = pr_vm_call_far(vm, 0x2C9Au, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C9Au:
            vm->cpu.ip = 0x2C9Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2C9Du; break;
        case 0x2C9Du:
            vm->cpu.ip = 0x2C9Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2CA1u; break;
        case 0x2CA1u:
            vm->cpu.ip = 0x2CA1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2CA4u; break;
        case 0x2CA4u:
            vm->cpu.ip = 0x2CA4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2CA7u; break;
        case 0x2CA7u:
            vm->cpu.ip = 0x2CA7u;
            st = pr_vm_call_far(vm, 0x2CACu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CACu:
            vm->cpu.ip = 0x2CACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2CAFu; break;
        case 0x2CAFu:
            vm->cpu.ip = 0x2CAFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2CB3u; break;
        case 0x2CB3u:
            vm->cpu.ip = 0x2CB3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x2CB7u; break;
        case 0x2CB7u:
            vm->cpu.ip = 0x2CB7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x00u));
            pc = 0x2CBCu; break;
        case 0x2CBCu:
            vm->cpu.ip = 0x2CBCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x2CC0u; break;
        case 0x2CC0u:
            vm->cpu.ip = 0x2CC0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x2CC4u; break;
        case 0x2CC4u:
            vm->cpu.ip = 0x2CC4u;
            pr_vm_cbw(vm);
            pc = 0x2CC5u; break;
        case 0x2CC5u:
            vm->cpu.ip = 0x2CC5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x2CC8u; break;
        case 0x2CC8u:
            vm->cpu.ip = 0x2CC8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CC9u; break;
        case 0x2CC9u:
            vm->cpu.ip = 0x2CC9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x2CCDu; break;
        case 0x2CCDu:
            vm->cpu.ip = 0x2CCDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x2CD1u; break;
        case 0x2CD1u:
            vm->cpu.ip = 0x2CD1u;
            pr_vm_cbw(vm);
            pc = 0x2CD2u; break;
        case 0x2CD2u:
            vm->cpu.ip = 0x2CD2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x2CD5u; break;
        case 0x2CD5u:
            vm->cpu.ip = 0x2CD5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CD6u; break;
        case 0x2CD6u:
            vm->cpu.ip = 0x2CD6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x2CD8u; break;
        case 0x2CD8u:
            vm->cpu.ip = 0x2CD8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CD9u; break;
        case 0x2CD9u:
            vm->cpu.ip = 0x2CD9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x2CDBu; break;
        case 0x2CDBu:
            vm->cpu.ip = 0x2CDBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CDCu; break;
        case 0x2CDCu:
            vm->cpu.ip = 0x2CDCu;
            st = pr_vm_call_far(vm, 0x2CE1u, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CE1u:
            vm->cpu.ip = 0x2CE1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x2CE5u; break;
        case 0x2CE5u:
            vm->cpu.ip = 0x2CE5u;
            pc = pr_cc_e(&vm->cpu) ? 0x2CEAu : 0x2CE7u; break;
        case 0x2CE7u:
            vm->cpu.ip = 0x2CE7u;
            pc = 0x2D8Eu; break;
        case 0x2CEAu:
            vm->cpu.ip = 0x2CEAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2CEDu; break;
        case 0x2CEDu:
            vm->cpu.ip = 0x2CEDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2CF0u; break;
        case 0x2CF0u:
            vm->cpu.ip = 0x2CF0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2CF3u; break;
        case 0x2CF3u:
            vm->cpu.ip = 0x2CF3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2CF6u; break;
        case 0x2CF6u:
            vm->cpu.ip = 0x2CF6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2CF7u; break;
        case 0x2CF7u:
            vm->cpu.ip = 0x2CF7u;
            st = pr_vm_call_near(vm, 0x2CFAu, 0x0E82u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CFAu:
            vm->cpu.ip = 0x2CFAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2CFCu; break;
        case 0x2CFCu:
            vm->cpu.ip = 0x2CFCu;
            pc = pr_cc_e(&vm->cpu) ? 0x2D11u : 0x2CFEu; break;
        case 0x2CFEu:
            vm->cpu.ip = 0x2CFEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2D01u; break;
        case 0x2D01u:
            vm->cpu.ip = 0x2D01u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2D04u; break;
        case 0x2D04u:
            vm->cpu.ip = 0x2D04u;
            st = pr_vm_call_far(vm, 0x2D09u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D09u:
            vm->cpu.ip = 0x2D09u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2D0Cu; break;
        case 0x2D0Cu:
            vm->cpu.ip = 0x2D0Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2D0Fu; break;
        case 0x2D0Fu:
            vm->cpu.ip = 0x2D0Fu;
            pc = 0x2D8Eu; break;
        case 0x2D11u:
            vm->cpu.ip = 0x2D11u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2D14u; break;
        case 0x2D14u:
            vm->cpu.ip = 0x2D14u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2D17u; break;
        case 0x2D17u:
            vm->cpu.ip = 0x2D17u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2D1Au; break;
        case 0x2D1Au:
            vm->cpu.ip = 0x2D1Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2D1Du; break;
        case 0x2D1Du:
            vm->cpu.ip = 0x2D1Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2D1Eu; break;
        case 0x2D1Eu:
            vm->cpu.ip = 0x2D1Eu;
            st = pr_vm_call_near(vm, 0x2D21u, 0x17F6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D21u:
            vm->cpu.ip = 0x2D21u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2D24u; break;
        case 0x2D24u:
            vm->cpu.ip = 0x2D24u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2D27u; break;
        case 0x2D27u:
            vm->cpu.ip = 0x2D27u;
            st = pr_vm_call_far(vm, 0x2D2Cu, 0x00BAu, 0x2E03u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D2Cu:
            vm->cpu.ip = 0x2D2Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2D2Eu; break;
        case 0x2D2Eu:
            vm->cpu.ip = 0x2D2Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x2D70u : 0x2D30u; break;
        case 0x2D30u:
            vm->cpu.ip = 0x2D30u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2D33u; break;
        case 0x2D33u:
            vm->cpu.ip = 0x2D33u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2D36u; break;
        case 0x2D36u:
            vm->cpu.ip = 0x2D36u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x2D39u; break;
        case 0x2D39u:
            vm->cpu.ip = 0x2D39u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2D3Au; break;
        case 0x2D3Au:
            vm->cpu.ip = 0x2D3Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2D3Bu; break;
        case 0x2D3Bu:
            vm->cpu.ip = 0x2D3Bu;
            st = pr_vm_call_far(vm, 0x2D40u, 0x00BAu, 0x2E8Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D40u:
            vm->cpu.ip = 0x2D40u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2D42u; break;
        case 0x2D42u:
            vm->cpu.ip = 0x2D42u;
            pc = pr_cc_e(&vm->cpu) ? 0x2D70u : 0x2D44u; break;
        case 0x2D44u:
            vm->cpu.ip = 0x2D44u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2D47u; break;
        case 0x2D47u:
            vm->cpu.ip = 0x2D47u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2D4Au; break;
        case 0x2D4Au:
            vm->cpu.ip = 0x2D4Au;
            st = pr_vm_call_far(vm, 0x2D4Fu, 0x00BAu, 0x2E46u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D4Fu:
            vm->cpu.ip = 0x2D4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2D51u; break;
        case 0x2D51u:
            vm->cpu.ip = 0x2D51u;
            pc = pr_cc_e(&vm->cpu) ? 0x2D70u : 0x2D53u; break;
        case 0x2D53u:
            vm->cpu.ip = 0x2D53u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2D56u; break;
        case 0x2D56u:
            vm->cpu.ip = 0x2D56u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2D59u; break;
        case 0x2D59u:
            vm->cpu.ip = 0x2D59u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2D5Cu; break;
        case 0x2D5Cu:
            vm->cpu.ip = 0x2D5Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2D5Fu; break;
        case 0x2D5Fu:
            vm->cpu.ip = 0x2D5Fu;
            st = pr_vm_call_far(vm, 0x2D64u, 0x00BAu, 0x255Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D64u:
            vm->cpu.ip = 0x2D64u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x2D66u; break;
        case 0x2D66u:
            vm->cpu.ip = 0x2D66u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D70u : 0x2D68u; break;
        case 0x2D68u:
            vm->cpu.ip = 0x2D68u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2D6Au; break;
        case 0x2D6Au:
            vm->cpu.ip = 0x2D6Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x2D6Du; break;
        case 0x2D6Du:
            vm->cpu.ip = 0x2D6Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.ax));
            pc = 0x2D70u; break;
        case 0x2D70u:
            vm->cpu.ip = 0x2D70u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2D73u; break;
        case 0x2D73u:
            vm->cpu.ip = 0x2D73u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2D76u; break;
        case 0x2D76u:
            vm->cpu.ip = 0x2D76u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x2D79u; break;
        case 0x2D79u:
            vm->cpu.ip = 0x2D79u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2D7Cu; break;
        case 0x2D7Cu:
            vm->cpu.ip = 0x2D7Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2D7Eu; break;
        case 0x2D7Eu:
            vm->cpu.ip = 0x2D7Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D7Fu; break;
        case 0x2D7Fu:
            vm->cpu.ip = 0x2D7Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x2D82u; break;
        case 0x2D82u:
            vm->cpu.ip = 0x2D82u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2D85u; break;
        case 0x2D85u:
            vm->cpu.ip = 0x2D85u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2D88u; break;
        case 0x2D88u:
            vm->cpu.ip = 0x2D88u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2D89u; break;
        case 0x2D89u:
            vm->cpu.ip = 0x2D89u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2D8Au; break;
        case 0x2D8Au:
            vm->cpu.ip = 0x2D8Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2D8Bu; break;
        case 0x2D8Bu:
            vm->cpu.ip = 0x2D8Bu;
            st = pr_vm_call_near(vm, 0x2D8Eu, 0x1884u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D8Eu:
            vm->cpu.ip = 0x2D8Eu;
            pc = 0x2DA1u; break;
        case 0x2D90u:
            vm->cpu.ip = 0x2D90u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2D93u; break;
        case 0x2D93u:
            vm->cpu.ip = 0x2D93u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2D94u; break;
        case 0x2D94u:
            vm->cpu.ip = 0x2D94u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2D95u; break;
        case 0x2D95u:
            vm->cpu.ip = 0x2D95u;
            vm->cpu.ax = (uint16_t)(0x0007u);
            pc = 0x2D98u; break;
        case 0x2D98u:
            vm->cpu.ip = 0x2D98u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D99u; break;
        case 0x2D99u:
            vm->cpu.ip = 0x2D99u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2D9Bu; break;
        case 0x2D9Bu:
            vm->cpu.ip = 0x2D9Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D9Cu; break;
        case 0x2D9Cu:
            vm->cpu.ip = 0x2D9Cu;
            st = pr_vm_call_far(vm, 0x2DA1u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DA1u:
            vm->cpu.ip = 0x2DA1u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2DA3u; break;
        case 0x2DA3u:
            vm->cpu.ip = 0x2DA3u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2DA4u; break;
        case 0x2DA4u:
            vm->cpu.ip = 0x2DA4u;
            pr_vm_retf(vm, 0x0012u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_2c3d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_2c3d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
