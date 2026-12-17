#include "poolrad/batch16c_vm.h"

/* OVL_007D_0C9A: canonical_seg=0x007D entry=0x0C9A reachable_end=0x0E60 (454 code B, 454 bound B) */
pr_vm_status pr_vm_body_ovl_007d_0c9a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0C9Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0C9Au:
            vm->cpu.ip = 0x0C9Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0C9Bu; break;
        case 0x0C9Bu:
            vm->cpu.ip = 0x0C9Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0C9Du; break;
        case 0x0C9Du:
            vm->cpu.ip = 0x0C9Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0030u));
            pc = 0x0CA0u; break;
        case 0x0CA0u:
            vm->cpu.ip = 0x0CA0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x00u));
            pc = 0x0CA8u; break;
        case 0x0CA8u:
            vm->cpu.ip = 0x0CA8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x01u));
            pc = 0x0CACu; break;
        case 0x0CACu:
            vm->cpu.ip = 0x0CACu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0CAFu; break;
        case 0x0CAFu:
            vm->cpu.ip = 0x0CAFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x0CB3u; break;
        case 0x0CB3u:
            vm->cpu.ip = 0x0CB3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0CB6u; break;
        case 0x0CB6u:
            vm->cpu.ip = 0x0CB6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x0CB9u; break;
        case 0x0CB9u:
            vm->cpu.ip = 0x0CB9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0CBCu; break;
        case 0x0CBCu:
            vm->cpu.ip = 0x0CBCu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0CBFu; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            pc = pr_cc_e(&vm->cpu) ? 0x0CE5u : 0x0CC1u; break;
        case 0x0CC1u:
            vm->cpu.ip = 0x0CC1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x0CC4u; break;
        case 0x0CC4u:
            vm->cpu.ip = 0x0CC4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0CC6u; break;
        case 0x0CC6u:
            vm->cpu.ip = 0x0CC6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0CC8u; break;
        case 0x0CC8u:
            vm->cpu.ip = 0x0CC8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6DCFu), (uint8_t)(0x00u));
            pc = 0x0CCDu; break;
        case 0x0CCDu:
            vm->cpu.ip = 0x0CCDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0CD0u; break;
        case 0x0CD0u:
            vm->cpu.ip = 0x0CD0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0CD3u; break;
        case 0x0CD3u:
            vm->cpu.ip = 0x0CD3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x0CD8u; break;
        case 0x0CD8u:
            vm->cpu.ip = 0x0CD8u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x0CDDu; break;
        case 0x0CDDu:
            vm->cpu.ip = 0x0CDDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0CE0u; break;
        case 0x0CE0u:
            vm->cpu.ip = 0x0CE0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x0CE3u; break;
        case 0x0CE3u:
            vm->cpu.ip = 0x0CE3u;
            pc = 0x0CB9u; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            vm->cpu.di = (uint16_t)(0x471Eu);
            pc = 0x0CE8u; break;
        case 0x0CE8u:
            vm->cpu.ip = 0x0CE8u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0CE9u; break;
        case 0x0CE9u:
            vm->cpu.ip = 0x0CE9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CEAu; break;
        case 0x0CEAu:
            vm->cpu.ip = 0x0CEAu;
            vm->cpu.ax = (uint16_t)(0x0048u);
            pc = 0x0CEDu; break;
        case 0x0CEDu:
            vm->cpu.ip = 0x0CEDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CEEu; break;
        case 0x0CEEu:
            vm->cpu.ip = 0x0CEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0CF0u; break;
        case 0x0CF0u:
            vm->cpu.ip = 0x0CF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CF1u; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            st = pr_vm_call_far(vm, 0x0CF6u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(0x00u));
            pc = 0x0CFAu; break;
        case 0x0CFAu:
            vm->cpu.ip = 0x0CFAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x0CFEu; break;
        case 0x0CFEu:
            vm->cpu.ip = 0x0CFEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D00u; break;
        case 0x0D00u:
            vm->cpu.ip = 0x0D00u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D01u; break;
        case 0x0D01u:
            vm->cpu.ip = 0x0D01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0D03u; break;
        case 0x0D03u:
            vm->cpu.ip = 0x0D03u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D04u; break;
        case 0x0D04u:
            vm->cpu.ip = 0x0D04u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0D06u; break;
        case 0x0D06u:
            vm->cpu.ip = 0x0D06u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D07u; break;
        case 0x0D07u:
            vm->cpu.ip = 0x0D07u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0D09u; break;
        case 0x0D09u:
            vm->cpu.ip = 0x0D09u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D0Au; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            st = pr_vm_call_far(vm, 0x0D0Fu, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D0Fu:
            vm->cpu.ip = 0x0D0Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D11u; break;
        case 0x0D11u:
            vm->cpu.ip = 0x0D11u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D12u; break;
        case 0x0D12u:
            vm->cpu.ip = 0x0D12u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D13u; break;
        case 0x0D13u:
            vm->cpu.ip = 0x0D13u;
            st = pr_vm_call_near(vm, 0x0D16u, 0x05F0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D16u:
            vm->cpu.ip = 0x0D16u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DDAu), (uint8_t)(0x01u));
            pc = 0x0D1Bu; break;
        case 0x0D1Bu:
            vm->cpu.ip = 0x0D1Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D1Cu; break;
        case 0x0D1Cu:
            vm->cpu.ip = 0x0D1Cu;
            st = pr_vm_call_near(vm, 0x0D1Fu, 0x0721u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D1Fu:
            vm->cpu.ip = 0x0D1Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D21u; break;
        case 0x0D21u:
            vm->cpu.ip = 0x0D21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D23u; break;
        case 0x0D23u:
            vm->cpu.ip = 0x0D23u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D26u : 0x0D25u; break;
        case 0x0D25u:
            vm->cpu.ip = 0x0D25u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0D26u; break;
        case 0x0D26u:
            vm->cpu.ip = 0x0D26u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D29u; break;
        case 0x0D29u:
            vm->cpu.ip = 0x0D29u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0D32u : 0x0D2Fu; break;
        case 0x0D2Fu:
            vm->cpu.ip = 0x0D2Fu;
            pc = 0x0E43u; break;
        case 0x0D32u:
            vm->cpu.ip = 0x0D32u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DCAu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0D37u; break;
        case 0x0D37u:
            vm->cpu.ip = 0x0D37u;
            pc = pr_cc_a(&vm->cpu) ? 0x0D51u : 0x0D39u; break;
        case 0x0D39u:
            vm->cpu.ip = 0x0D39u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DC8u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0D3Eu; break;
        case 0x0D3Eu:
            vm->cpu.ip = 0x0D3Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x0D51u : 0x0D40u; break;
        case 0x0D40u:
            vm->cpu.ip = 0x0D40u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DC6u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0D45u; break;
        case 0x0D45u:
            vm->cpu.ip = 0x0D45u;
            pc = pr_cc_a(&vm->cpu) ? 0x0D51u : 0x0D47u; break;
        case 0x0D47u:
            vm->cpu.ip = 0x0D47u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DC4u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0D4Cu; break;
        case 0x0D4Cu:
            vm->cpu.ip = 0x0D4Cu;
            pc = pr_cc_a(&vm->cpu) ? 0x0D51u : 0x0D4Eu; break;
        case 0x0D4Eu:
            vm->cpu.ip = 0x0D4Eu;
            pc = 0x0E43u; break;
        case 0x0D51u:
            vm->cpu.ip = 0x0D51u;
            st = pr_vm_call_far(vm, 0x0D56u, 0x0A40u, 0x02FDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D56u:
            vm->cpu.ip = 0x0D56u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D58u; break;
        case 0x0D58u:
            vm->cpu.ip = 0x0D58u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D8Du : 0x0D5Au; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D5Cu; break;
        case 0x0D5Cu:
            vm->cpu.ip = 0x0D5Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D5Du; break;
        case 0x0D5Du:
            vm->cpu.ip = 0x0D5Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D5Eu; break;
        case 0x0D5Eu:
            vm->cpu.ip = 0x0D5Eu;
            st = pr_vm_call_near(vm, 0x0D61u, 0x05F0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D61u:
            vm->cpu.ip = 0x0D61u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE2u));
            pc = 0x0D64u; break;
        case 0x0D64u:
            vm->cpu.ip = 0x0D64u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D65u; break;
        case 0x0D65u:
            vm->cpu.ip = 0x0D65u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D66u; break;
        case 0x0D66u:
            vm->cpu.ip = 0x0D66u;
            vm->cpu.di = (uint16_t)(0x0C6Au);
            pc = 0x0D69u; break;
        case 0x0D69u:
            vm->cpu.ip = 0x0D69u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D6Au; break;
        case 0x0D6Au:
            vm->cpu.ip = 0x0D6Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D6Bu; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            st = pr_vm_call_far(vm, 0x0D70u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D70u:
            vm->cpu.ip = 0x0D70u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0D72u; break;
        case 0x0D72u:
            vm->cpu.ip = 0x0D72u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D73u; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0D75u; break;
        case 0x0D75u:
            vm->cpu.ip = 0x0D75u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D76u; break;
        case 0x0D76u:
            vm->cpu.ip = 0x0D76u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0D78u; break;
        case 0x0D78u:
            vm->cpu.ip = 0x0D78u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D79u; break;
        case 0x0D79u:
            vm->cpu.ip = 0x0D79u;
            st = pr_vm_call_far(vm, 0x0D7Eu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D7Eu:
            vm->cpu.ip = 0x0D7Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x0D80u; break;
        case 0x0D80u:
            vm->cpu.ip = 0x0D80u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D88u : 0x0D82u; break;
        case 0x0D82u:
            vm->cpu.ip = 0x0D82u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(0x01u));
            pc = 0x0D86u; break;
        case 0x0D86u:
            vm->cpu.ip = 0x0D86u;
            pc = 0x0D8Du; break;
        case 0x0D88u:
            vm->cpu.ip = 0x0D88u;
            st = pr_vm_call_far(vm, 0x0D8Du, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D8Du:
            vm->cpu.ip = 0x0D8Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D91u; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D96u : 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            pc = 0x0E40u; break;
        case 0x0D96u:
            vm->cpu.ip = 0x0D96u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0D98u; break;
        case 0x0D98u:
            vm->cpu.ip = 0x0D98u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D99u; break;
        case 0x0D99u:
            vm->cpu.ip = 0x0D99u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D9Bu; break;
        case 0x0D9Bu:
            vm->cpu.ip = 0x0D9Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D9Cu; break;
        case 0x0D9Cu:
            vm->cpu.ip = 0x0D9Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D9Du; break;
        case 0x0D9Du:
            vm->cpu.ip = 0x0D9Du;
            st = pr_vm_call_near(vm, 0x0DA0u, 0x047Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0DA3u; break;
        case 0x0DA3u:
            vm->cpu.ip = 0x0DA3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0DA7u; break;
        case 0x0DA7u:
            vm->cpu.ip = 0x0DA7u;
            pc = pr_cc_b(&vm->cpu) ? 0x0DB4u : 0x0DA9u; break;
        case 0x0DA9u:
            vm->cpu.ip = 0x0DA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0DABu; break;
        case 0x0DABu:
            vm->cpu.ip = 0x0DABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DACu; break;
        case 0x0DACu:
            vm->cpu.ip = 0x0DACu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DADu; break;
        case 0x0DADu:
            vm->cpu.ip = 0x0DADu;
            st = pr_vm_call_near(vm, 0x0DB0u, 0x05F0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DB0u:
            vm->cpu.ip = 0x0DB0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x00u));
            pc = 0x0DB4u; break;
        case 0x0DB4u:
            vm->cpu.ip = 0x0DB4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0DB6u; break;
        case 0x0DB6u:
            vm->cpu.ip = 0x0DB6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DB7u; break;
        case 0x0DB7u:
            vm->cpu.ip = 0x0DB7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DBAu; break;
        case 0x0DBAu:
            vm->cpu.ip = 0x0DBAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DBBu; break;
        case 0x0DBBu:
            vm->cpu.ip = 0x0DBBu;
            st = pr_vm_call_near(vm, 0x0DBEu, 0x03D5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DBFu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            st = pr_vm_call_near(vm, 0x0DC2u, 0x0871u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DC2u:
            vm->cpu.ip = 0x0DC2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DC3u; break;
        case 0x0DC3u:
            vm->cpu.ip = 0x0DC3u;
            st = pr_vm_call_near(vm, 0x0DC6u, 0x0B0Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0DC9u; break;
        case 0x0DC9u:
            vm->cpu.ip = 0x0DC9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DCAu; break;
        case 0x0DCAu:
            vm->cpu.ip = 0x0DCAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DCBu; break;
        case 0x0DCBu:
            vm->cpu.ip = 0x0DCBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DCCu; break;
        case 0x0DCCu:
            vm->cpu.ip = 0x0DCCu;
            st = pr_vm_call_near(vm, 0x0DCFu, 0x0BB2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DCFu:
            vm->cpu.ip = 0x0DCFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0DD3u; break;
        case 0x0DD3u:
            vm->cpu.ip = 0x0DD3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x05A4u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0DD9u; break;
        case 0x0DD9u:
            vm->cpu.ip = 0x0DD9u;
            pc = pr_cc_be(&vm->cpu) ? 0x0E40u : 0x0DDBu; break;
        case 0x0DDBu:
            vm->cpu.ip = 0x0DDBu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FBu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49FBu)));
            pc = 0x0DE2u; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0DE6u; break;
        case 0x0DE6u:
            vm->cpu.ip = 0x0DE6u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05A4u)));
            pc = 0x0DEBu; break;
        case 0x0DEBu:
            vm->cpu.ip = 0x0DEBu;
            pc = pr_cc_b(&vm->cpu) ? 0x0E40u : 0x0DEDu; break;
        case 0x0DEDu:
            vm->cpu.ip = 0x0DEDu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0DEFu; break;
        case 0x0DEFu:
            vm->cpu.ip = 0x0DEFu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49FBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0DF2u; break;
        case 0x0DF2u:
            vm->cpu.ip = 0x0DF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DF4u; break;
        case 0x0DF4u:
            vm->cpu.ip = 0x0DF4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DF5u; break;
        case 0x0DF5u:
            vm->cpu.ip = 0x0DF5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x0DF7u; break;
        case 0x0DF7u:
            vm->cpu.ip = 0x0DF7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DF8u; break;
        case 0x0DF8u:
            vm->cpu.ip = 0x0DF8u;
            st = pr_vm_call_far(vm, 0x0DFDu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DFDu:
            vm->cpu.ip = 0x0DFDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DFFu; break;
        case 0x0DFFu:
            vm->cpu.ip = 0x0DFFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0E03u; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05A6u)));
            pc = 0x0E08u; break;
        case 0x0E08u:
            vm->cpu.ip = 0x0E08u;
            pc = pr_cc_a(&vm->cpu) ? 0x0E40u : 0x0E0Au; break;
        case 0x0E0Au:
            vm->cpu.ip = 0x0E0Au;
            st = pr_vm_call_far(vm, 0x0E0Fu, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E0Fu:
            vm->cpu.ip = 0x0E0Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0E11u; break;
        case 0x0E11u:
            vm->cpu.ip = 0x0E11u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E12u; break;
        case 0x0E12u:
            vm->cpu.ip = 0x0E12u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E13u; break;
        case 0x0E13u:
            vm->cpu.ip = 0x0E13u;
            st = pr_vm_call_near(vm, 0x0E16u, 0x05F0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E16u:
            vm->cpu.ip = 0x0E16u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E18u; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E19u; break;
        case 0x0E19u:
            vm->cpu.ip = 0x0E19u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x0E1Bu; break;
        case 0x0E1Bu:
            vm->cpu.ip = 0x0E1Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0E1Eu; break;
        case 0x0E1Eu:
            vm->cpu.ip = 0x0E1Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E1Fu; break;
        case 0x0E1Fu:
            vm->cpu.ip = 0x0E1Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E23u; break;
        case 0x0E23u:
            vm->cpu.ip = 0x0E23u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E24u; break;
        case 0x0E24u:
            vm->cpu.ip = 0x0E24u;
            vm->cpu.di = (uint16_t)(0x0C79u);
            pc = 0x0E27u; break;
        case 0x0E27u:
            vm->cpu.ip = 0x0E27u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E28u; break;
        case 0x0E28u:
            vm->cpu.ip = 0x0E28u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E29u; break;
        case 0x0E29u:
            vm->cpu.ip = 0x0E29u;
            st = pr_vm_call_far(vm, 0x0E2Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E2Eu:
            vm->cpu.ip = 0x0E2Eu;
            st = pr_vm_call_far(vm, 0x0E33u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E33u:
            vm->cpu.ip = 0x0E33u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(0x01u));
            pc = 0x0E37u; break;
        case 0x0E37u:
            vm->cpu.ip = 0x0E37u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0E3Bu; break;
        case 0x0E3Bu:
            vm->cpu.ip = 0x0E3Bu;
            st = pr_vm_call_far(vm, 0x0E40u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E40u:
            vm->cpu.ip = 0x0E40u;
            pc = 0x0D29u; break;
        case 0x0E43u:
            vm->cpu.ip = 0x0E43u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E45u; break;
        case 0x0E45u:
            vm->cpu.ip = 0x0E45u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E46u; break;
        case 0x0E46u:
            vm->cpu.ip = 0x0E46u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0E48u; break;
        case 0x0E48u:
            vm->cpu.ip = 0x0E48u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E49u; break;
        case 0x0E49u:
            vm->cpu.ip = 0x0E49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0E4Bu; break;
        case 0x0E4Bu:
            vm->cpu.ip = 0x0E4Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E4Cu; break;
        case 0x0E4Cu:
            vm->cpu.ip = 0x0E4Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0E4Eu; break;
        case 0x0E4Eu:
            vm->cpu.ip = 0x0E4Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E4Fu; break;
        case 0x0E4Fu:
            vm->cpu.ip = 0x0E4Fu;
            st = pr_vm_call_far(vm, 0x0E54u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E54u:
            vm->cpu.ip = 0x0E54u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DDAu), (uint8_t)(0x00u));
            pc = 0x0E59u; break;
        case 0x0E59u:
            vm->cpu.ip = 0x0E59u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0E5Cu; break;
        case 0x0E5Cu:
            vm->cpu.ip = 0x0E5Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0E5Eu; break;
        case 0x0E5Eu:
            vm->cpu.ip = 0x0E5Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0E5Fu; break;
        case 0x0E5Fu:
            vm->cpu.ip = 0x0E5Fu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007d_0c9a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x007Du };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_007d_0c9a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
