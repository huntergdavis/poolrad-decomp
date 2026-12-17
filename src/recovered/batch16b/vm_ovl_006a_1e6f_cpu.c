#include "poolrad/batch16b_vm.h"

/* OVL_006A_1E6F: canonical_seg=0x006A entry=0x1E6F reachable_end=0x1FD9 (362 code B, 362 bound B) */
pr_vm_status pr_vm_body_ovl_006a_1e6f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1E6Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1E6Fu:
            vm->cpu.ip = 0x1E6Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1E70u; break;
        case 0x1E70u:
            vm->cpu.ip = 0x1E70u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1E72u; break;
        case 0x1E72u:
            vm->cpu.ip = 0x1E72u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Cu));
            pc = 0x1E75u; break;
        case 0x1E75u:
            vm->cpu.ip = 0x1E75u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49F3u))));
            pc = 0x1E78u; break;
        case 0x1E78u:
            vm->cpu.ip = 0x1E78u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1E7Bu; break;
        case 0x1E7Bu:
            vm->cpu.ip = 0x1E7Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x02u));
            pc = 0x1E80u; break;
        case 0x1E80u:
            vm->cpu.ip = 0x1E80u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1E82u; break;
        case 0x1E82u:
            vm->cpu.ip = 0x1E82u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DD8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E85u; break;
        case 0x1E85u:
            vm->cpu.ip = 0x1E85u;
            vm->cpu.di = (uint16_t)(0x6DC2u);
            pc = 0x1E88u; break;
        case 0x1E88u:
            vm->cpu.ip = 0x1E88u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1E89u; break;
        case 0x1E89u:
            vm->cpu.ip = 0x1E89u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E8Au; break;
        case 0x1E8Au:
            vm->cpu.ip = 0x1E8Au;
            vm->cpu.ax = (uint16_t)(0x000Eu);
            pc = 0x1E8Du; break;
        case 0x1E8Du:
            vm->cpu.ip = 0x1E8Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E8Eu; break;
        case 0x1E8Eu:
            vm->cpu.ip = 0x1E8Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1E90u; break;
        case 0x1E90u:
            vm->cpu.ip = 0x1E90u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E91u; break;
        case 0x1E91u:
            vm->cpu.ip = 0x1E91u;
            st = pr_vm_call_far(vm, 0x1E96u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E96u:
            vm->cpu.ip = 0x1E96u;
            st = pr_vm_call_far(vm, 0x1E9Bu, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E9Bu:
            vm->cpu.ip = 0x1E9Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1E9Du; break;
        case 0x1E9Du:
            vm->cpu.ip = 0x1E9Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E9Eu; break;
        case 0x1E9Eu:
            vm->cpu.ip = 0x1E9Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x1EA0u; break;
        case 0x1EA0u:
            vm->cpu.ip = 0x1EA0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EA1u; break;
        case 0x1EA1u:
            vm->cpu.ip = 0x1EA1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1EA3u; break;
        case 0x1EA3u:
            vm->cpu.ip = 0x1EA3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EA4u; break;
        case 0x1EA4u:
            vm->cpu.ip = 0x1EA4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1EA6u; break;
        case 0x1EA6u:
            vm->cpu.ip = 0x1EA6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EA7u; break;
        case 0x1EA7u:
            vm->cpu.ip = 0x1EA7u;
            st = pr_vm_call_far(vm, 0x1EACu, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EACu:
            vm->cpu.ip = 0x1EACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1EAEu; break;
        case 0x1EAEu:
            vm->cpu.ip = 0x1EAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EAFu; break;
        case 0x1EAFu:
            vm->cpu.ip = 0x1EAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x1EB1u; break;
        case 0x1EB1u:
            vm->cpu.ip = 0x1EB1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EB2u; break;
        case 0x1EB2u:
            vm->cpu.ip = 0x1EB2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1EB4u; break;
        case 0x1EB4u:
            vm->cpu.ip = 0x1EB4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EB5u; break;
        case 0x1EB5u:
            vm->cpu.ip = 0x1EB5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE4u));
            pc = 0x1EB8u; break;
        case 0x1EB8u:
            vm->cpu.ip = 0x1EB8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1EB9u; break;
        case 0x1EB9u:
            vm->cpu.ip = 0x1EB9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EBAu; break;
        case 0x1EBAu:
            vm->cpu.ip = 0x1EBAu;
            vm->cpu.di = (uint16_t)(0x1E23u);
            pc = 0x1EBDu; break;
        case 0x1EBDu:
            vm->cpu.ip = 0x1EBDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1EBEu; break;
        case 0x1EBEu:
            vm->cpu.ip = 0x1EBEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EBFu; break;
        case 0x1EBFu:
            vm->cpu.ip = 0x1EBFu;
            st = pr_vm_call_far(vm, 0x1EC4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EC4u:
            vm->cpu.ip = 0x1EC4u;
            st = pr_vm_call_far(vm, 0x1EC9u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EC9u:
            vm->cpu.ip = 0x1EC9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1ECAu; break;
        case 0x1ECAu:
            vm->cpu.ip = 0x1ECAu;
            st = pr_vm_call_near(vm, 0x1ECDu, 0x0214u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ECDu:
            vm->cpu.ip = 0x1ECDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1ED0u; break;
        case 0x1ED0u:
            vm->cpu.ip = 0x1ED0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x1ED4u; break;
        case 0x1ED4u:
            vm->cpu.ip = 0x1ED4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x20u));
            pc = 0x1ED8u; break;
        case 0x1ED8u:
            vm->cpu.ip = 0x1ED8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1EDBu; break;
        case 0x1EDBu:
            vm->cpu.ip = 0x1EDBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1EDFu; break;
        case 0x1EDFu:
            vm->cpu.ip = 0x1EDFu;
            pc = pr_cc_e(&vm->cpu) ? 0x1EE4u : 0x1EE1u; break;
        case 0x1EE1u:
            vm->cpu.ip = 0x1EE1u;
            pc = 0x1FB2u; break;
        case 0x1EE4u:
            vm->cpu.ip = 0x1EE4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1EE7u; break;
        case 0x1EE7u:
            vm->cpu.ip = 0x1EE7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EE8u; break;
        case 0x1EE8u:
            vm->cpu.ip = 0x1EE8u;
            vm->cpu.di = (uint16_t)(0x1E3Bu);
            pc = 0x1EEBu; break;
        case 0x1EEBu:
            vm->cpu.ip = 0x1EEBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1EECu; break;
        case 0x1EECu:
            vm->cpu.ip = 0x1EECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EEDu; break;
        case 0x1EEDu:
            vm->cpu.ip = 0x1EEDu;
            st = pr_vm_call_far(vm, 0x1EF2u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EF2u:
            vm->cpu.ip = 0x1EF2u;
            pc = pr_cc_e(&vm->cpu) ? 0x1EF7u : 0x1EF4u; break;
        case 0x1EF4u:
            vm->cpu.ip = 0x1EF4u;
            pc = 0x1FB2u; break;
        case 0x1EF7u:
            vm->cpu.ip = 0x1EF7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x1EFAu; break;
        case 0x1EFAu:
            vm->cpu.ip = 0x1EFAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1EFBu; break;
        case 0x1EFBu:
            vm->cpu.ip = 0x1EFBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1EFCu; break;
        case 0x1EFCu:
            vm->cpu.ip = 0x1EFCu;
            vm->cpu.di = (uint16_t)(0x1E5Bu);
            pc = 0x1EFFu; break;
        case 0x1EFFu:
            vm->cpu.ip = 0x1EFFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1F00u; break;
        case 0x1F00u:
            vm->cpu.ip = 0x1F00u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F01u; break;
        case 0x1F01u:
            vm->cpu.ip = 0x1F01u;
            st = pr_vm_call_far(vm, 0x1F06u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F06u:
            vm->cpu.ip = 0x1F06u;
            vm->cpu.di = (uint16_t)(0x0508u);
            pc = 0x1F09u; break;
        case 0x1F09u:
            vm->cpu.ip = 0x1F09u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1F0Au; break;
        case 0x1F0Au:
            vm->cpu.ip = 0x1F0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F0Bu; break;
        case 0x1F0Bu:
            vm->cpu.ip = 0x1F0Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1F0Du; break;
        case 0x1F0Du:
            vm->cpu.ip = 0x1F0Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F0Eu; break;
        case 0x1F0Eu:
            vm->cpu.ip = 0x1F0Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1F10u; break;
        case 0x1F10u:
            vm->cpu.ip = 0x1F10u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F11u; break;
        case 0x1F11u:
            vm->cpu.ip = 0x1F11u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1F13u; break;
        case 0x1F13u:
            vm->cpu.ip = 0x1F13u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F14u; break;
        case 0x1F14u:
            vm->cpu.ip = 0x1F14u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F16u; break;
        case 0x1F16u:
            vm->cpu.ip = 0x1F16u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F17u; break;
        case 0x1F17u:
            vm->cpu.ip = 0x1F17u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F19u; break;
        case 0x1F19u:
            vm->cpu.ip = 0x1F19u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F1Au; break;
        case 0x1F1Au:
            vm->cpu.ip = 0x1F1Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x1F1Du; break;
        case 0x1F1Du:
            vm->cpu.ip = 0x1F1Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F1Eu; break;
        case 0x1F1Eu:
            vm->cpu.ip = 0x1F1Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F1Fu; break;
        case 0x1F1Fu:
            vm->cpu.ip = 0x1F1Fu;
            st = pr_vm_call_far(vm, 0x1F24u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F24u:
            vm->cpu.ip = 0x1F24u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F27u; break;
        case 0x1F27u:
            vm->cpu.ip = 0x1F27u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1F2Bu; break;
        case 0x1F2Bu:
            vm->cpu.ip = 0x1F2Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x1F45u : 0x1F2Du; break;
        case 0x1F2Du:
            vm->cpu.ip = 0x1F2Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1F30u; break;
        case 0x1F30u:
            vm->cpu.ip = 0x1F30u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F31u; break;
        case 0x1F31u:
            vm->cpu.ip = 0x1F31u;
            st = pr_vm_call_far(vm, 0x1F36u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F36u:
            vm->cpu.ip = 0x1F36u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1F3Au; break;
        case 0x1F3Au:
            vm->cpu.ip = 0x1F3Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1F3Eu; break;
        case 0x1F3Eu:
            vm->cpu.ip = 0x1F3Eu;
            st = pr_vm_call_far(vm, 0x1F43u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F43u:
            vm->cpu.ip = 0x1F43u;
            pc = 0x1FAFu; break;
        case 0x1F45u:
            vm->cpu.ip = 0x1F45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1F48u; break;
        case 0x1F48u:
            vm->cpu.ip = 0x1F48u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x1F4Au; break;
        case 0x1F4Au:
            vm->cpu.ip = 0x1F4Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F79u : 0x1F4Cu; break;
        case 0x1F4Cu:
            vm->cpu.ip = 0x1F4Cu;
            st = pr_vm_call_far(vm, 0x1F51u, 0x007Cu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F51u:
            vm->cpu.ip = 0x1F51u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x1F54u; break;
        case 0x1F54u:
            vm->cpu.ip = 0x1F54u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F55u; break;
        case 0x1F55u:
            vm->cpu.ip = 0x1F55u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F56u; break;
        case 0x1F56u:
            vm->cpu.ip = 0x1F56u;
            vm->cpu.di = (uint16_t)(0x1E62u);
            pc = 0x1F59u; break;
        case 0x1F59u:
            vm->cpu.ip = 0x1F59u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1F5Au; break;
        case 0x1F5Au:
            vm->cpu.ip = 0x1F5Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F5Bu; break;
        case 0x1F5Bu:
            vm->cpu.ip = 0x1F5Bu;
            st = pr_vm_call_far(vm, 0x1F60u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F60u:
            vm->cpu.ip = 0x1F60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x1F62u; break;
        case 0x1F62u:
            vm->cpu.ip = 0x1F62u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F63u; break;
        case 0x1F63u:
            vm->cpu.ip = 0x1F63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1F65u; break;
        case 0x1F65u:
            vm->cpu.ip = 0x1F65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F66u; break;
        case 0x1F66u:
            vm->cpu.ip = 0x1F66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1F68u; break;
        case 0x1F68u:
            vm->cpu.ip = 0x1F68u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F69u; break;
        case 0x1F69u:
            vm->cpu.ip = 0x1F69u;
            st = pr_vm_call_far(vm, 0x1F6Eu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F6Eu:
            vm->cpu.ip = 0x1F6Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x1F70u; break;
        case 0x1F70u:
            vm->cpu.ip = 0x1F70u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F77u : 0x1F72u; break;
        case 0x1F72u:
            vm->cpu.ip = 0x1F72u;
            st = pr_vm_call_far(vm, 0x1F77u, 0x0899u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F77u:
            vm->cpu.ip = 0x1F77u;
            pc = 0x1FAFu; break;
        case 0x1F79u:
            vm->cpu.ip = 0x1F79u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x1F7Bu; break;
        case 0x1F7Bu:
            vm->cpu.ip = 0x1F7Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F89u : 0x1F7Du; break;
        case 0x1F7Du:
            vm->cpu.ip = 0x1F7Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x1F80u; break;
        case 0x1F80u:
            vm->cpu.ip = 0x1F80u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F81u; break;
        case 0x1F81u:
            vm->cpu.ip = 0x1F81u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F82u; break;
        case 0x1F82u:
            vm->cpu.ip = 0x1F82u;
            st = pr_vm_call_far(vm, 0x1F87u, 0x0085u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F87u:
            vm->cpu.ip = 0x1F87u;
            pc = 0x1FAFu; break;
        case 0x1F89u:
            vm->cpu.ip = 0x1F89u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x1F8Bu; break;
        case 0x1F8Bu:
            vm->cpu.ip = 0x1F8Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F98u : 0x1F8Du; break;
        case 0x1F8Du:
            vm->cpu.ip = 0x1F8Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1F90u; break;
        case 0x1F90u:
            vm->cpu.ip = 0x1F90u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1F91u; break;
        case 0x1F91u:
            vm->cpu.ip = 0x1F91u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F92u; break;
        case 0x1F92u:
            vm->cpu.ip = 0x1F92u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1F93u; break;
        case 0x1F93u:
            vm->cpu.ip = 0x1F93u;
            st = pr_vm_call_near(vm, 0x1F96u, 0x13F1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F96u:
            vm->cpu.ip = 0x1F96u;
            pc = 0x1FAFu; break;
        case 0x1F98u:
            vm->cpu.ip = 0x1F98u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x52u);
            pc = 0x1F9Au; break;
        case 0x1F9Au:
            vm->cpu.ip = 0x1F9Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1FA7u : 0x1F9Cu; break;
        case 0x1F9Cu:
            vm->cpu.ip = 0x1F9Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1F9Fu; break;
        case 0x1F9Fu:
            vm->cpu.ip = 0x1F9Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1FA0u; break;
        case 0x1FA0u:
            vm->cpu.ip = 0x1FA0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FA1u; break;
        case 0x1FA1u:
            vm->cpu.ip = 0x1FA1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1FA2u; break;
        case 0x1FA2u:
            vm->cpu.ip = 0x1FA2u;
            st = pr_vm_call_near(vm, 0x1FA5u, 0x077Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FA5u:
            vm->cpu.ip = 0x1FA5u;
            pc = 0x1FAFu; break;
        case 0x1FA7u:
            vm->cpu.ip = 0x1FA7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x41u);
            pc = 0x1FA9u; break;
        case 0x1FA9u:
            vm->cpu.ip = 0x1FA9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1FAFu : 0x1FABu; break;
        case 0x1FABu:
            vm->cpu.ip = 0x1FABu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1FACu; break;
        case 0x1FACu:
            vm->cpu.ip = 0x1FACu;
            st = pr_vm_call_near(vm, 0x1FAFu, 0x1C59u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FAFu:
            vm->cpu.ip = 0x1FAFu;
            pc = 0x1ED8u; break;
        case 0x1FB2u:
            vm->cpu.ip = 0x1FB2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1FB3u; break;
        case 0x1FB3u:
            vm->cpu.ip = 0x1FB3u;
            st = pr_vm_call_near(vm, 0x1FB6u, 0x0214u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FB6u:
            vm->cpu.ip = 0x1FB6u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1FB8u; break;
        case 0x1FB8u:
            vm->cpu.ip = 0x1FB8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DB5u), (uint16_t)(vm->cpu.ax));
            pc = 0x1FBBu; break;
        case 0x1FBBu:
            vm->cpu.ip = 0x1FBBu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DB7u), (uint16_t)(vm->cpu.ax));
            pc = 0x1FBEu; break;
        case 0x1FBEu:
            vm->cpu.ip = 0x1FBEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1FC1u; break;
        case 0x1FC1u:
            vm->cpu.ip = 0x1FC1u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1FC4u; break;
        case 0x1FC4u:
            vm->cpu.ip = 0x1FC4u;
            st = pr_vm_call_far(vm, 0x1FC9u, 0x00BAu, 0x290Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FC9u:
            vm->cpu.ip = 0x1FC9u;
            st = pr_vm_call_far(vm, 0x1FCEu, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FCEu:
            vm->cpu.ip = 0x1FCEu;
            st = pr_vm_call_far(vm, 0x1FD3u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FD3u:
            vm->cpu.ip = 0x1FD3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1FD5u; break;
        case 0x1FD5u:
            vm->cpu.ip = 0x1FD5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1FD6u; break;
        case 0x1FD6u:
            vm->cpu.ip = 0x1FD6u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_1e6f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_1e6f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
