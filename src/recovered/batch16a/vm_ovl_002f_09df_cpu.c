#include "poolrad/batch16a_vm.h"

/* OVL_002F_09DF: canonical_seg=0x002F entry=0x09DF reachable_end=0x0D30 (849 code B, 870 bound B) */
pr_vm_status pr_vm_body_ovl_002f_09df(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x09DFu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x09DFu:
            vm->cpu.ip = 0x09DFu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x09E0u; break;
        case 0x09E0u:
            vm->cpu.ip = 0x09E0u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x09E2u; break;
        case 0x09E2u:
            vm->cpu.ip = 0x09E2u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x020Cu));
            pc = 0x09E6u; break;
        case 0x09E6u:
            vm->cpu.ip = 0x09E6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x09E9u; break;
        case 0x09E9u:
            vm->cpu.ip = 0x09E9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x09EEu; break;
        case 0x09EEu:
            vm->cpu.ip = 0x09EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u))));
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09F5u; break;
        case 0x09F5u:
            vm->cpu.ip = 0x09F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x09F8u; break;
        case 0x09F8u:
            vm->cpu.ip = 0x09F8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x09FDu; break;
        case 0x09FDu:
            vm->cpu.ip = 0x09FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A04u; break;
        case 0x0A04u:
            vm->cpu.ip = 0x0A04u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0A07u; break;
        case 0x0A07u:
            vm->cpu.ip = 0x0A07u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A0Au; break;
        case 0x0A0Au:
            vm->cpu.ip = 0x0A0Au;
            st = pr_vm_call_far(vm, 0x0A0Fu, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A0Fu:
            vm->cpu.ip = 0x0A0Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A12u; break;
        case 0x0A12u:
            vm->cpu.ip = 0x0A12u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0A15u; break;
        case 0x0A15u:
            vm->cpu.ip = 0x0A15u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A18u; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            st = pr_vm_call_far(vm, 0x0A1Du, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A20u; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(0x20u));
            pc = 0x0A24u; break;
        case 0x0A24u:
            vm->cpu.ip = 0x0A24u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A27u; break;
        case 0x0A27u:
            vm->cpu.ip = 0x0A27u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0A2Bu; break;
        case 0x0A2Bu:
            vm->cpu.ip = 0x0A2Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x08u));
            pc = 0x0A2Fu; break;
        case 0x0A2Fu:
            vm->cpu.ip = 0x0A2Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A32u; break;
        case 0x0A32u:
            vm->cpu.ip = 0x0A32u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0A37u; break;
        case 0x0A37u:
            vm->cpu.ip = 0x0A37u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0A3Cu; break;
        case 0x0A3Cu:
            vm->cpu.ip = 0x0A3Cu;
            pc = pr_cc_a(&vm->cpu) ? 0x0A41u : 0x0A3Eu; break;
        case 0x0A3Eu:
            vm->cpu.ip = 0x0A3Eu;
            pc = 0x0D0Eu; break;
        case 0x0A41u:
            vm->cpu.ip = 0x0A41u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A45u; break;
        case 0x0A45u:
            vm->cpu.ip = 0x0A45u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A4Au : 0x0A47u; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            pc = 0x0D0Eu; break;
        case 0x0A4Au:
            vm->cpu.ip = 0x0A4Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x0A4Eu; break;
        case 0x0A4Eu:
            vm->cpu.ip = 0x0A4Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A53u : 0x0A50u; break;
        case 0x0A50u:
            vm->cpu.ip = 0x0A50u;
            pc = 0x0D0Eu; break;
        case 0x0A53u:
            vm->cpu.ip = 0x0A53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x0A55u; break;
        case 0x0A55u:
            vm->cpu.ip = 0x0A55u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A56u; break;
        case 0x0A56u:
            vm->cpu.ip = 0x0A56u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x0A58u; break;
        case 0x0A58u:
            vm->cpu.ip = 0x0A58u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A59u; break;
        case 0x0A59u:
            vm->cpu.ip = 0x0A59u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x0A5Bu; break;
        case 0x0A5Bu:
            vm->cpu.ip = 0x0A5Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A5Cu; break;
        case 0x0A5Cu:
            vm->cpu.ip = 0x0A5Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x0A5Eu; break;
        case 0x0A5Eu:
            vm->cpu.ip = 0x0A5Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A5Fu; break;
        case 0x0A5Fu:
            vm->cpu.ip = 0x0A5Fu;
            st = pr_vm_call_far(vm, 0x0A64u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A64u:
            vm->cpu.ip = 0x0A64u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF6u));
            pc = 0x0A68u; break;
        case 0x0A68u:
            vm->cpu.ip = 0x0A68u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A69u; break;
        case 0x0A69u:
            vm->cpu.ip = 0x0A69u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A6Au; break;
        case 0x0A6Au:
            vm->cpu.ip = 0x0A6Au;
            vm->cpu.di = (uint16_t)(0x09B4u);
            pc = 0x0A6Du; break;
        case 0x0A6Du:
            vm->cpu.ip = 0x0A6Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A6Eu; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A6Fu; break;
        case 0x0A6Fu:
            vm->cpu.ip = 0x0A6Fu;
            st = pr_vm_call_far(vm, 0x0A74u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A74u:
            vm->cpu.ip = 0x0A74u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF6u));
            pc = 0x0A78u; break;
        case 0x0A78u:
            vm->cpu.ip = 0x0A78u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A79u; break;
        case 0x0A79u:
            vm->cpu.ip = 0x0A79u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A7Au; break;
        case 0x0A7Au:
            vm->cpu.ip = 0x0A7Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0A7Du; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0A82u; break;
        case 0x0A82u:
            vm->cpu.ip = 0x0A82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u))));
            pc = 0x0A86u; break;
        case 0x0A86u:
            vm->cpu.ip = 0x0A86u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A88u; break;
        case 0x0A88u:
            vm->cpu.ip = 0x0A88u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0A8Au; break;
        case 0x0A8Au:
            vm->cpu.ip = 0x0A8Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A8Bu; break;
        case 0x0A8Bu:
            vm->cpu.ip = 0x0A8Bu;
            st = pr_vm_call_far(vm, 0x0A90u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A90u:
            vm->cpu.ip = 0x0A90u;
            st = pr_vm_call_far(vm, 0x0A95u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A95u:
            vm->cpu.ip = 0x0A95u;
            vm->cpu.di = (uint16_t)(0x09CEu);
            pc = 0x0A98u; break;
        case 0x0A98u:
            vm->cpu.ip = 0x0A98u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A99u; break;
        case 0x0A99u:
            vm->cpu.ip = 0x0A99u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A9Au; break;
        case 0x0A9Au:
            vm->cpu.ip = 0x0A9Au;
            st = pr_vm_call_far(vm, 0x0A9Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A9Fu:
            vm->cpu.ip = 0x0A9Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF5u));
            pc = 0x0AA3u; break;
        case 0x0AA3u:
            vm->cpu.ip = 0x0AA3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AA4u; break;
        case 0x0AA4u:
            vm->cpu.ip = 0x0AA4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AA5u; break;
        case 0x0AA5u:
            vm->cpu.ip = 0x0AA5u;
            vm->cpu.di = (uint16_t)(0x09D0u);
            pc = 0x0AA8u; break;
        case 0x0AA8u:
            vm->cpu.ip = 0x0AA8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AA9u; break;
        case 0x0AA9u:
            vm->cpu.ip = 0x0AA9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AAAu; break;
        case 0x0AAAu:
            vm->cpu.ip = 0x0AAAu;
            st = pr_vm_call_far(vm, 0x0AAFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AAFu:
            vm->cpu.ip = 0x0AAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0AB1u; break;
        case 0x0AB1u:
            vm->cpu.ip = 0x0AB1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB2u; break;
        case 0x0AB2u:
            vm->cpu.ip = 0x0AB2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0AB4u; break;
        case 0x0AB4u:
            vm->cpu.ip = 0x0AB4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB5u; break;
        case 0x0AB5u:
            vm->cpu.ip = 0x0AB5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0AB7u; break;
        case 0x0AB7u:
            vm->cpu.ip = 0x0AB7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB8u; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0ABAu; break;
        case 0x0ABAu:
            vm->cpu.ip = 0x0ABAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ABBu; break;
        case 0x0ABBu:
            vm->cpu.ip = 0x0ABBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0ABDu; break;
        case 0x0ABDu:
            vm->cpu.ip = 0x0ABDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ABEu; break;
        case 0x0ABEu:
            vm->cpu.ip = 0x0ABEu;
            vm->cpu.di = (uint16_t)(0x6E31u);
            pc = 0x0AC1u; break;
        case 0x0AC1u:
            vm->cpu.ip = 0x0AC1u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0AC2u; break;
        case 0x0AC2u:
            vm->cpu.ip = 0x0AC2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AC3u; break;
        case 0x0AC3u:
            vm->cpu.ip = 0x0AC3u;
            st = pr_vm_call_far(vm, 0x0AC8u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AC8u:
            vm->cpu.ip = 0x0AC8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0ACBu; break;
        case 0x0ACBu:
            vm->cpu.ip = 0x0ACBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x0ACEu; break;
        case 0x0ACEu:
            vm->cpu.ip = 0x0ACEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0AD0u; break;
        case 0x0AD0u:
            vm->cpu.ip = 0x0AD0u;
            pc = pr_cc_e(&vm->cpu) ? 0x0AD5u : 0x0AD2u; break;
        case 0x0AD2u:
            vm->cpu.ip = 0x0AD2u;
            pc = 0x0B56u; break;
        case 0x0AD5u:
            vm->cpu.ip = 0x0AD5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0AD8u; break;
        case 0x0AD8u:
            vm->cpu.ip = 0x0AD8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0ADBu; break;
        case 0x0ADBu:
            vm->cpu.ip = 0x0ADBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0AE0u; break;
        case 0x0AE0u:
            vm->cpu.ip = 0x0AE0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AE4u; break;
        case 0x0AE4u:
            vm->cpu.ip = 0x0AE4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0AE6u; break;
        case 0x0AE6u:
            vm->cpu.ip = 0x0AE6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AE7u; break;
        case 0x0AE7u:
            vm->cpu.ip = 0x0AE7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0AE9u; break;
        case 0x0AE9u:
            vm->cpu.ip = 0x0AE9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AEAu; break;
        case 0x0AEAu:
            vm->cpu.ip = 0x0AEAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0AEDu; break;
        case 0x0AEDu:
            vm->cpu.ip = 0x0AEDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0AF0u; break;
        case 0x0AF0u:
            vm->cpu.ip = 0x0AF0u;
            st = pr_vm_call_far(vm, 0x0AF5u, 0x03E0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AF5u:
            vm->cpu.ip = 0x0AF5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AF6u; break;
        case 0x0AF6u:
            vm->cpu.ip = 0x0AF6u;
            st = pr_vm_call_far(vm, 0x0AFBu, 0x03E0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AFBu:
            vm->cpu.ip = 0x0AFBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0B01u; break;
        case 0x0B01u:
            vm->cpu.ip = 0x0B01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0B04u; break;
        case 0x0B04u:
            vm->cpu.ip = 0x0B04u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B05u; break;
        case 0x0B05u:
            vm->cpu.ip = 0x0B05u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0B08u; break;
        case 0x0B08u:
            vm->cpu.ip = 0x0B08u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B09u; break;
        case 0x0B09u:
            vm->cpu.ip = 0x0B09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B0Bu; break;
        case 0x0B0Bu:
            vm->cpu.ip = 0x0B0Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B0Cu; break;
        case 0x0B0Cu:
            vm->cpu.ip = 0x0B0Cu;
            st = pr_vm_call_far(vm, 0x0B11u, 0x03E0u, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B11u:
            vm->cpu.ip = 0x0B11u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0B13u; break;
        case 0x0B13u:
            vm->cpu.ip = 0x0B13u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B15u; break;
        case 0x0B15u:
            vm->cpu.ip = 0x0B15u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B18u : 0x0B17u; break;
        case 0x0B17u:
            vm->cpu.ip = 0x0B17u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0B18u; break;
        case 0x0B18u:
            vm->cpu.ip = 0x0B18u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B1Bu; break;
        case 0x0B1Bu:
            vm->cpu.ip = 0x0B1Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B1Eu; break;
        case 0x0B1Eu:
            vm->cpu.ip = 0x0B1Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0B21u; break;
        case 0x0B21u:
            vm->cpu.ip = 0x0B21u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0B24u; break;
        case 0x0B24u:
            vm->cpu.ip = 0x0B24u;
            st = pr_vm_call_far(vm, 0x0B29u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B29u:
            vm->cpu.ip = 0x0B29u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B2Au; break;
        case 0x0B2Au:
            vm->cpu.ip = 0x0B2Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0B2Du; break;
        case 0x0B2Du:
            vm->cpu.ip = 0x0B2Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0B30u; break;
        case 0x0B30u:
            vm->cpu.ip = 0x0B30u;
            st = pr_vm_call_far(vm, 0x0B35u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B35u:
            vm->cpu.ip = 0x0B35u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B36u; break;
        case 0x0B36u:
            vm->cpu.ip = 0x0B36u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0B38u; break;
        case 0x0B38u:
            vm->cpu.ip = 0x0B38u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0B3Bu; break;
        case 0x0B3Bu:
            vm->cpu.ip = 0x0B3Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B3Cu; break;
        case 0x0B3Cu:
            vm->cpu.ip = 0x0B3Cu;
            st = pr_vm_call_far(vm, 0x0B41u, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B41u:
            vm->cpu.ip = 0x0B41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0B44u; break;
        case 0x0B44u:
            vm->cpu.ip = 0x0B44u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0B47u; break;
        case 0x0B47u:
            vm->cpu.ip = 0x0B47u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0B4Cu; break;
        case 0x0B4Cu:
            vm->cpu.ip = 0x0B4Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B50u; break;
        case 0x0B50u:
            vm->cpu.ip = 0x0B50u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x08u));
            pc = 0x0B54u; break;
        case 0x0B54u:
            vm->cpu.ip = 0x0B54u;
            pc = 0x0BAAu; break;
        case 0x0B56u:
            vm->cpu.ip = 0x0B56u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x0B58u; break;
        case 0x0B58u:
            vm->cpu.ip = 0x0B58u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B60u : 0x0B5Au; break;
        case 0x0B5Au:
            vm->cpu.ip = 0x0B5Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x00u));
            pc = 0x0B5Eu; break;
        case 0x0B5Eu:
            vm->cpu.ip = 0x0B5Eu;
            pc = 0x0BAAu; break;
        case 0x0B60u:
            vm->cpu.ip = 0x0B60u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x49u);
            pc = 0x0B62u; break;
        case 0x0B62u:
            vm->cpu.ip = 0x0B62u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B6Au : 0x0B64u; break;
        case 0x0B64u:
            vm->cpu.ip = 0x0B64u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x01u));
            pc = 0x0B68u; break;
        case 0x0B68u:
            vm->cpu.ip = 0x0B68u;
            pc = 0x0BAAu; break;
        case 0x0B6Au:
            vm->cpu.ip = 0x0B6Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x0B6Cu; break;
        case 0x0B6Cu:
            vm->cpu.ip = 0x0B6Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B74u : 0x0B6Eu; break;
        case 0x0B6Eu:
            vm->cpu.ip = 0x0B6Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x02u));
            pc = 0x0B72u; break;
        case 0x0B72u:
            vm->cpu.ip = 0x0B72u;
            pc = 0x0BAAu; break;
        case 0x0B74u:
            vm->cpu.ip = 0x0B74u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x51u);
            pc = 0x0B76u; break;
        case 0x0B76u:
            vm->cpu.ip = 0x0B76u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B7Eu : 0x0B78u; break;
        case 0x0B78u:
            vm->cpu.ip = 0x0B78u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x03u));
            pc = 0x0B7Cu; break;
        case 0x0B7Cu:
            vm->cpu.ip = 0x0B7Cu;
            pc = 0x0BAAu; break;
        case 0x0B7Eu:
            vm->cpu.ip = 0x0B7Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x0B80u; break;
        case 0x0B80u:
            vm->cpu.ip = 0x0B80u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B88u : 0x0B82u; break;
        case 0x0B82u:
            vm->cpu.ip = 0x0B82u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x04u));
            pc = 0x0B86u; break;
        case 0x0B86u:
            vm->cpu.ip = 0x0B86u;
            pc = 0x0BAAu; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x0B8Au; break;
        case 0x0B8Au:
            vm->cpu.ip = 0x0B8Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B92u : 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x05u));
            pc = 0x0B90u; break;
        case 0x0B90u:
            vm->cpu.ip = 0x0B90u;
            pc = 0x0BAAu; break;
        case 0x0B92u:
            vm->cpu.ip = 0x0B92u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x0B94u; break;
        case 0x0B94u:
            vm->cpu.ip = 0x0B94u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B9Cu : 0x0B96u; break;
        case 0x0B96u:
            vm->cpu.ip = 0x0B96u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x06u));
            pc = 0x0B9Au; break;
        case 0x0B9Au:
            vm->cpu.ip = 0x0B9Au;
            pc = 0x0BAAu; break;
        case 0x0B9Cu:
            vm->cpu.ip = 0x0B9Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x0B9Eu; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BA6u : 0x0BA0u; break;
        case 0x0BA0u:
            vm->cpu.ip = 0x0BA0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x07u));
            pc = 0x0BA4u; break;
        case 0x0BA4u:
            vm->cpu.ip = 0x0BA4u;
            pc = 0x0BAAu; break;
        case 0x0BA6u:
            vm->cpu.ip = 0x0BA6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x08u));
            pc = 0x0BAAu; break;
        case 0x0BAAu:
            vm->cpu.ip = 0x0BAAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x08u); }
            pc = 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pc = pr_cc_b(&vm->cpu) ? 0x0BB3u : 0x0BB0u; break;
        case 0x0BB0u:
            vm->cpu.ip = 0x0BB0u;
            pc = 0x0D0Bu; break;
        case 0x0BB3u:
            vm->cpu.ip = 0x0BB3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0BB6u; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0BB9u; break;
        case 0x0BB9u:
            vm->cpu.ip = 0x0BB9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0BBCu; break;
        case 0x0BBCu:
            vm->cpu.ip = 0x0BBCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BBDu; break;
        case 0x0BBDu:
            vm->cpu.ip = 0x0BBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0BBFu; break;
        case 0x0BBFu:
            vm->cpu.ip = 0x0BBFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC0u; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0BC2u; break;
        case 0x0BC2u:
            vm->cpu.ip = 0x0BC2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BC3u; break;
        case 0x0BC3u:
            vm->cpu.ip = 0x0BC3u;
            st = pr_vm_call_far(vm, 0x0BC8u, 0x03E0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BC8u:
            vm->cpu.ip = 0x0BC8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0BCBu; break;
        case 0x0BCBu:
            vm->cpu.ip = 0x0BCBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0BCEu; break;
        case 0x0BCEu:
            vm->cpu.ip = 0x0BCEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0BD1u; break;
        case 0x0BD1u:
            vm->cpu.ip = 0x0BD1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BD2u; break;
        case 0x0BD2u:
            vm->cpu.ip = 0x0BD2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x0BD5u; break;
        case 0x0BD5u:
            vm->cpu.ip = 0x0BD5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BD7u; break;
        case 0x0BD7u:
            vm->cpu.ip = 0x0BD7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x0BDAu; break;
        case 0x0BDAu:
            vm->cpu.ip = 0x0BDAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BDBu; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BDCu; break;
        case 0x0BDCu:
            vm->cpu.ip = 0x0BDCu;
            st = pr_vm_call_far(vm, 0x0BE1u, 0x03E0u, 0x0070u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BE1u:
            vm->cpu.ip = 0x0BE1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BE5u; break;
        case 0x0BE5u:
            vm->cpu.ip = 0x0BE5u;
            pc = pr_cc_be(&vm->cpu) ? 0x0C0Cu : 0x0BE7u; break;
        case 0x0BE7u:
            vm->cpu.ip = 0x0BE7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0BEAu; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0BEDu; break;
        case 0x0BEDu:
            vm->cpu.ip = 0x0BEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x0BF0u; break;
        case 0x0BF0u:
            vm->cpu.ip = 0x0BF0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BF2u; break;
        case 0x0BF2u:
            vm->cpu.ip = 0x0BF2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0BF4u; break;
        case 0x0BF4u:
            vm->cpu.ip = 0x0BF4u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0BF6u; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0BF8u; break;
        case 0x0BF8u:
            vm->cpu.ip = 0x0BF8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x0BFCu; break;
        case 0x0BFCu:
            vm->cpu.ip = 0x0BFCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x0C00u; break;
        case 0x0C00u:
            vm->cpu.ip = 0x0C00u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C03u; break;
        case 0x0C03u:
            vm->cpu.ip = 0x0C03u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0C04u; break;
        case 0x0C04u:
            vm->cpu.ip = 0x0C04u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C05u; break;
        case 0x0C05u:
            vm->cpu.ip = 0x0C05u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C06u; break;
        case 0x0C06u:
            vm->cpu.ip = 0x0C06u;
            st = pr_vm_call_near(vm, 0x0C09u, 0x0D45u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C09u:
            vm->cpu.ip = 0x0C09u;
            pc = 0x0D0Bu; break;
        case 0x0C0Cu:
            vm->cpu.ip = 0x0C0Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C10u; break;
        case 0x0C10u:
            vm->cpu.ip = 0x0C10u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C54u : 0x0C12u; break;
        case 0x0C12u:
            vm->cpu.ip = 0x0C12u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0C15u; break;
        case 0x0C15u:
            vm->cpu.ip = 0x0C15u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C16u; break;
        case 0x0C16u:
            vm->cpu.ip = 0x0C16u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C17u; break;
        case 0x0C17u:
            vm->cpu.ip = 0x0C17u;
            vm->cpu.di = (uint16_t)(0x09D1u);
            pc = 0x0C1Au; break;
        case 0x0C1Au:
            vm->cpu.ip = 0x0C1Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C1Bu; break;
        case 0x0C1Bu:
            vm->cpu.ip = 0x0C1Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C1Cu; break;
        case 0x0C1Cu:
            vm->cpu.ip = 0x0C1Cu;
            st = pr_vm_call_far(vm, 0x0C21u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C21u:
            vm->cpu.ip = 0x0C21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0C23u; break;
        case 0x0C23u:
            vm->cpu.ip = 0x0C23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C24u; break;
        case 0x0C24u:
            vm->cpu.ip = 0x0C24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0C26u; break;
        case 0x0C26u:
            vm->cpu.ip = 0x0C26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C27u; break;
        case 0x0C27u:
            vm->cpu.ip = 0x0C27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0C29u; break;
        case 0x0C29u:
            vm->cpu.ip = 0x0C29u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C2Au; break;
        case 0x0C2Au:
            vm->cpu.ip = 0x0C2Au;
            st = pr_vm_call_far(vm, 0x0C2Fu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C2Fu:
            vm->cpu.ip = 0x0C2Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x0C31u; break;
        case 0x0C31u:
            vm->cpu.ip = 0x0C31u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C46u : 0x0C33u; break;
        case 0x0C33u:
            vm->cpu.ip = 0x0C33u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0C36u; break;
        case 0x0C36u:
            vm->cpu.ip = 0x0C36u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C39u; break;
        case 0x0C39u:
            vm->cpu.ip = 0x0C39u;
            st = pr_vm_call_far(vm, 0x0C3Eu, 0x0068u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C41u; break;
        case 0x0C41u:
            vm->cpu.ip = 0x0C41u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C44u; break;
        case 0x0C44u:
            vm->cpu.ip = 0x0C44u;
            pc = 0x0C51u; break;
        case 0x0C46u:
            vm->cpu.ip = 0x0C46u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x0C48u; break;
        case 0x0C48u:
            vm->cpu.ip = 0x0C48u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C51u : 0x0C4Au; break;
        case 0x0C4Au:
            vm->cpu.ip = 0x0C4Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C4Du; break;
        case 0x0C4Du:
            vm->cpu.ip = 0x0C4Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0C51u; break;
        case 0x0C51u:
            vm->cpu.ip = 0x0C51u;
            pc = 0x0D0Bu; break;
        case 0x0C54u:
            vm->cpu.ip = 0x0C54u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x0C57u; break;
        case 0x0C57u:
            vm->cpu.ip = 0x0C57u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C59u; break;
        case 0x0C59u:
            vm->cpu.ip = 0x0C59u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0C5Bu; break;
        case 0x0C5Bu:
            vm->cpu.ip = 0x0C5Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0C5Du; break;
        case 0x0C5Du:
            vm->cpu.ip = 0x0C5Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0C5Fu; break;
        case 0x0C5Fu:
            vm->cpu.ip = 0x0C5Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2744u))));
            pc = 0x0C63u; break;
        case 0x0C63u:
            vm->cpu.ip = 0x0C63u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C66u; break;
        case 0x0C66u:
            vm->cpu.ip = 0x0C66u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0C6Bu; break;
        case 0x0C6Bu:
            vm->cpu.ip = 0x0C6Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u)));
            pc = 0x0C6Fu; break;
        case 0x0C6Fu:
            vm->cpu.ip = 0x0C6Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x0C88u : 0x0C71u; break;
        case 0x0C71u:
            vm->cpu.ip = 0x0C71u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C75u; break;
        case 0x0C75u:
            vm->cpu.ip = 0x0C75u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C76u; break;
        case 0x0C76u:
            vm->cpu.ip = 0x0C76u;
            vm->cpu.di = (uint16_t)(0x09D7u);
            pc = 0x0C79u; break;
        case 0x0C79u:
            vm->cpu.ip = 0x0C79u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C7Au; break;
        case 0x0C7Au:
            vm->cpu.ip = 0x0C7Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C7Bu; break;
        case 0x0C7Bu:
            vm->cpu.ip = 0x0C7Bu;
            st = pr_vm_call_far(vm, 0x0C80u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C80u:
            vm->cpu.ip = 0x0C80u;
            st = pr_vm_call_far(vm, 0x0C85u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C85u:
            vm->cpu.ip = 0x0C85u;
            pc = 0x0D0Bu; break;
        case 0x0C88u:
            vm->cpu.ip = 0x0C88u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0C8Bu; break;
        case 0x0C8Bu:
            vm->cpu.ip = 0x0C8Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C8Eu; break;
        case 0x0C8Eu:
            vm->cpu.ip = 0x0C8Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0C91u; break;
        case 0x0C91u:
            vm->cpu.ip = 0x0C91u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C92u; break;
        case 0x0C92u:
            vm->cpu.ip = 0x0C92u;
            st = pr_vm_call_far(vm, 0x0C97u, 0x0068u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C97u:
            vm->cpu.ip = 0x0C97u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C9Au; break;
        case 0x0C9Au:
            vm->cpu.ip = 0x0C9Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0CA0u; break;
        case 0x0CA0u:
            vm->cpu.ip = 0x0CA0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CB5u : 0x0CA2u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0CA5u; break;
        case 0x0CA5u:
            vm->cpu.ip = 0x0CA5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CA8u; break;
        case 0x0CA8u:
            vm->cpu.ip = 0x0CA8u;
            st = pr_vm_call_far(vm, 0x0CADu, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CADu:
            vm->cpu.ip = 0x0CADu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CB0u; break;
        case 0x0CB0u:
            vm->cpu.ip = 0x0CB0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0CB3u; break;
        case 0x0CB3u:
            vm->cpu.ip = 0x0CB3u;
            pc = 0x0D0Bu; break;
        case 0x0CB5u:
            vm->cpu.ip = 0x0CB5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0CB8u; break;
        case 0x0CB8u:
            vm->cpu.ip = 0x0CB8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CBBu; break;
        case 0x0CBBu:
            vm->cpu.ip = 0x0CBBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0CBEu; break;
        case 0x0CBEu:
            vm->cpu.ip = 0x0CBEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CBFu; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            st = pr_vm_call_far(vm, 0x0CC4u, 0x0068u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CC4u:
            vm->cpu.ip = 0x0CC4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CC7u; break;
        case 0x0CC7u:
            vm->cpu.ip = 0x0CC7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0CCDu; break;
        case 0x0CCDu:
            vm->cpu.ip = 0x0CCDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CE0u : 0x0CCFu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0CD2u; break;
        case 0x0CD2u:
            vm->cpu.ip = 0x0CD2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CD5u; break;
        case 0x0CD5u:
            vm->cpu.ip = 0x0CD5u;
            st = pr_vm_call_far(vm, 0x0CDAu, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CDAu:
            vm->cpu.ip = 0x0CDAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CDDu; break;
        case 0x0CDDu:
            vm->cpu.ip = 0x0CDDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0CE0u; break;
        case 0x0CE0u:
            vm->cpu.ip = 0x0CE0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0CE3u; break;
        case 0x0CE3u:
            vm->cpu.ip = 0x0CE3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CE6u; break;
        case 0x0CE6u:
            vm->cpu.ip = 0x0CE6u;
            st = pr_vm_call_far(vm, 0x0CEBu, 0x00B0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0CEEu; break;
        case 0x0CEEu:
            vm->cpu.ip = 0x0CEEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CF1u; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            st = pr_vm_call_far(vm, 0x0CF6u, 0x00BAu, 0x0B73u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0CF8u; break;
        case 0x0CF8u:
            vm->cpu.ip = 0x0CF8u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D0Bu : 0x0CFAu; break;
        case 0x0CFAu:
            vm->cpu.ip = 0x0CFAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0CFDu; break;
        case 0x0CFDu:
            vm->cpu.ip = 0x0CFDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0D00u; break;
        case 0x0D00u:
            vm->cpu.ip = 0x0D00u;
            st = pr_vm_call_far(vm, 0x0D05u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D05u:
            vm->cpu.ip = 0x0D05u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D08u; break;
        case 0x0D08u:
            vm->cpu.ip = 0x0D08u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D0Bu; break;
        case 0x0D0Bu:
            vm->cpu.ip = 0x0D0Bu;
            pc = 0x0A2Fu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0D11u; break;
        case 0x0D11u:
            vm->cpu.ip = 0x0D11u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0D16u; break;
        case 0x0D16u:
            vm->cpu.ip = 0x0D16u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0D1Bu; break;
        case 0x0D1Bu:
            vm->cpu.ip = 0x0D1Bu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0D2Au : 0x0D1Du; break;
        case 0x0D1Du:
            vm->cpu.ip = 0x0D1Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0D20u; break;
        case 0x0D20u:
            vm->cpu.ip = 0x0D20u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0D25u; break;
        case 0x0D25u:
            vm->cpu.ip = 0x0D25u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x00u));
            pc = 0x0D2Au; break;
        case 0x0D2Au:
            vm->cpu.ip = 0x0D2Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0D2Cu; break;
        case 0x0D2Cu:
            vm->cpu.ip = 0x0D2Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_09df(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x002Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_002f_09df(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
