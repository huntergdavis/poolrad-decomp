#include "poolrad/batch16a_vm.h"

/* OVL_002F_0E45: canonical_seg=0x002F entry=0x0E45 reachable_end=0x0FF3 (430 code B, 442 bound B) */
pr_vm_status pr_vm_body_ovl_002f_0e45(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0E45u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0E45u:
            vm->cpu.ip = 0x0E45u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0E46u; break;
        case 0x0E46u:
            vm->cpu.ip = 0x0E46u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0E48u; break;
        case 0x0E48u:
            vm->cpu.ip = 0x0E48u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x012Au));
            pc = 0x0E4Cu; break;
        case 0x0E4Cu:
            vm->cpu.ip = 0x0E4Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E4Fu; break;
        case 0x0E4Fu:
            vm->cpu.ip = 0x0E4Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0E53u; break;
        case 0x0E53u:
            vm->cpu.ip = 0x0E53u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u), (uint8_t)(0x00u));
            pc = 0x0E57u; break;
        case 0x0E57u:
            vm->cpu.ip = 0x0E57u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0E5Au; break;
        case 0x0E5Au:
            vm->cpu.ip = 0x0E5Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0E5Du; break;
        case 0x0E5Du:
            vm->cpu.ip = 0x0E5Du;
            st = pr_vm_call_far(vm, 0x0E62u, 0x00BAu, 0x2E03u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E62u:
            vm->cpu.ip = 0x0E62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0E64u; break;
        case 0x0E64u:
            vm->cpu.ip = 0x0E64u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E75u : 0x0E66u; break;
        case 0x0E66u:
            vm->cpu.ip = 0x0E66u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0E69u; break;
        case 0x0E69u:
            vm->cpu.ip = 0x0E69u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0E6Cu; break;
        case 0x0E6Cu:
            vm->cpu.ip = 0x0E6Cu;
            st = pr_vm_call_far(vm, 0x0E71u, 0x00BAu, 0x2E46u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E71u:
            vm->cpu.ip = 0x0E71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0E73u; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E9Du : 0x0E75u; break;
        case 0x0E75u:
            vm->cpu.ip = 0x0E75u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x0E79u; break;
        case 0x0E79u:
            vm->cpu.ip = 0x0E79u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E7Au; break;
        case 0x0E7Au:
            vm->cpu.ip = 0x0E7Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E7Bu; break;
        case 0x0E7Bu:
            vm->cpu.ip = 0x0E7Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0E7Eu; break;
        case 0x0E7Eu:
            vm->cpu.ip = 0x0E7Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E7Fu; break;
        case 0x0E7Fu:
            vm->cpu.ip = 0x0E7Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E80u; break;
        case 0x0E80u:
            vm->cpu.ip = 0x0E80u;
            st = pr_vm_call_far(vm, 0x0E85u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E85u:
            vm->cpu.ip = 0x0E85u;
            vm->cpu.di = (uint16_t)(0x0DFEu);
            pc = 0x0E88u; break;
        case 0x0E88u:
            vm->cpu.ip = 0x0E88u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E89u; break;
        case 0x0E89u:
            vm->cpu.ip = 0x0E89u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E8Au; break;
        case 0x0E8Au:
            vm->cpu.ip = 0x0E8Au;
            st = pr_vm_call_far(vm, 0x0E8Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E8Fu:
            vm->cpu.ip = 0x0E8Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0E92u; break;
        case 0x0E92u:
            vm->cpu.ip = 0x0E92u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E93u; break;
        case 0x0E93u:
            vm->cpu.ip = 0x0E93u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E94u; break;
        case 0x0E94u:
            vm->cpu.ip = 0x0E94u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0E97u; break;
        case 0x0E97u:
            vm->cpu.ip = 0x0E97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E98u; break;
        case 0x0E98u:
            vm->cpu.ip = 0x0E98u;
            st = pr_vm_call_far(vm, 0x0E9Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E9Du:
            vm->cpu.ip = 0x0E9Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x0EA1u; break;
        case 0x0EA1u:
            vm->cpu.ip = 0x0EA1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EA2u; break;
        case 0x0EA2u:
            vm->cpu.ip = 0x0EA2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EA3u; break;
        case 0x0EA3u:
            vm->cpu.ip = 0x0EA3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0EA6u; break;
        case 0x0EA6u:
            vm->cpu.ip = 0x0EA6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EA7u; break;
        case 0x0EA7u:
            vm->cpu.ip = 0x0EA7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EA8u; break;
        case 0x0EA8u:
            vm->cpu.ip = 0x0EA8u;
            st = pr_vm_call_far(vm, 0x0EADu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EADu:
            vm->cpu.ip = 0x0EADu;
            vm->cpu.di = (uint16_t)(0x0E05u);
            pc = 0x0EB0u; break;
        case 0x0EB0u:
            vm->cpu.ip = 0x0EB0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EB1u; break;
        case 0x0EB1u:
            vm->cpu.ip = 0x0EB1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EB2u; break;
        case 0x0EB2u:
            vm->cpu.ip = 0x0EB2u;
            st = pr_vm_call_far(vm, 0x0EB7u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EB7u:
            vm->cpu.ip = 0x0EB7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0EBAu; break;
        case 0x0EBAu:
            vm->cpu.ip = 0x0EBAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EBBu; break;
        case 0x0EBBu:
            vm->cpu.ip = 0x0EBBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EBCu; break;
        case 0x0EBCu:
            vm->cpu.ip = 0x0EBCu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0EBFu; break;
        case 0x0EBFu:
            vm->cpu.ip = 0x0EBFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EC0u; break;
        case 0x0EC0u:
            vm->cpu.ip = 0x0EC0u;
            st = pr_vm_call_far(vm, 0x0EC5u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EC5u:
            vm->cpu.ip = 0x0EC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0EC7u; break;
        case 0x0EC7u:
            vm->cpu.ip = 0x0EC7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EC8u; break;
        case 0x0EC8u:
            vm->cpu.ip = 0x0EC8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EC9u; break;
        case 0x0EC9u:
            vm->cpu.ip = 0x0EC9u;
            st = pr_vm_call_near(vm, 0x0ECCu, 0x0FFFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ECCu:
            vm->cpu.ip = 0x0ECCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0ECEu; break;
        case 0x0ECEu:
            vm->cpu.ip = 0x0ECEu;
            pc = pr_cc_e(&vm->cpu) ? 0x0EF8u : 0x0ED0u; break;
        case 0x0ED0u:
            vm->cpu.ip = 0x0ED0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x0ED4u; break;
        case 0x0ED4u:
            vm->cpu.ip = 0x0ED4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0ED5u; break;
        case 0x0ED5u:
            vm->cpu.ip = 0x0ED5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0ED6u; break;
        case 0x0ED6u:
            vm->cpu.ip = 0x0ED6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0ED9u; break;
        case 0x0ED9u:
            vm->cpu.ip = 0x0ED9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EDAu; break;
        case 0x0EDAu:
            vm->cpu.ip = 0x0EDAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EDBu; break;
        case 0x0EDBu:
            vm->cpu.ip = 0x0EDBu;
            st = pr_vm_call_far(vm, 0x0EE0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EE0u:
            vm->cpu.ip = 0x0EE0u;
            vm->cpu.di = (uint16_t)(0x0E11u);
            pc = 0x0EE3u; break;
        case 0x0EE3u:
            vm->cpu.ip = 0x0EE3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EE4u; break;
        case 0x0EE4u:
            vm->cpu.ip = 0x0EE4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EE5u; break;
        case 0x0EE5u:
            vm->cpu.ip = 0x0EE5u;
            st = pr_vm_call_far(vm, 0x0EEAu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EEAu:
            vm->cpu.ip = 0x0EEAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0EEDu; break;
        case 0x0EEDu:
            vm->cpu.ip = 0x0EEDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EEEu; break;
        case 0x0EEEu:
            vm->cpu.ip = 0x0EEEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EEFu; break;
        case 0x0EEFu:
            vm->cpu.ip = 0x0EEFu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0EF2u; break;
        case 0x0EF2u:
            vm->cpu.ip = 0x0EF2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EF3u; break;
        case 0x0EF3u:
            vm->cpu.ip = 0x0EF3u;
            st = pr_vm_call_far(vm, 0x0EF8u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EF8u:
            vm->cpu.ip = 0x0EF8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x0EFCu; break;
        case 0x0EFCu:
            vm->cpu.ip = 0x0EFCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EFDu; break;
        case 0x0EFDu:
            vm->cpu.ip = 0x0EFDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EFEu; break;
        case 0x0EFEu:
            vm->cpu.ip = 0x0EFEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0F01u; break;
        case 0x0F01u:
            vm->cpu.ip = 0x0F01u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F02u; break;
        case 0x0F02u:
            vm->cpu.ip = 0x0F02u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F03u; break;
        case 0x0F03u:
            vm->cpu.ip = 0x0F03u;
            st = pr_vm_call_far(vm, 0x0F08u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F08u:
            vm->cpu.ip = 0x0F08u;
            vm->cpu.di = (uint16_t)(0x0E1Au);
            pc = 0x0F0Bu; break;
        case 0x0F0Bu:
            vm->cpu.ip = 0x0F0Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F0Cu; break;
        case 0x0F0Cu:
            vm->cpu.ip = 0x0F0Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F0Du; break;
        case 0x0F0Du:
            vm->cpu.ip = 0x0F0Du;
            st = pr_vm_call_far(vm, 0x0F12u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F12u:
            vm->cpu.ip = 0x0F12u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0F15u; break;
        case 0x0F15u:
            vm->cpu.ip = 0x0F15u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F16u; break;
        case 0x0F16u:
            vm->cpu.ip = 0x0F16u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F17u; break;
        case 0x0F17u:
            vm->cpu.ip = 0x0F17u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F1Au; break;
        case 0x0F1Au:
            vm->cpu.ip = 0x0F1Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F1Bu; break;
        case 0x0F1Bu:
            vm->cpu.ip = 0x0F1Bu;
            st = pr_vm_call_far(vm, 0x0F20u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(0x20u));
            pc = 0x0F24u; break;
        case 0x0F24u:
            vm->cpu.ip = 0x0F24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0F27u; break;
        case 0x0F27u:
            vm->cpu.ip = 0x0F27u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F28u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            vm->cpu.di = (uint16_t)(0x0E25u);
            pc = 0x0F2Bu; break;
        case 0x0F2Bu:
            vm->cpu.ip = 0x0F2Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F2Cu; break;
        case 0x0F2Cu:
            vm->cpu.ip = 0x0F2Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F2Du; break;
        case 0x0F2Du:
            vm->cpu.ip = 0x0F2Du;
            st = pr_vm_call_far(vm, 0x0F32u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F32u:
            vm->cpu.ip = 0x0F32u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F37u : 0x0F34u; break;
        case 0x0F34u:
            vm->cpu.ip = 0x0F34u;
            pc = 0x0FEDu; break;
        case 0x0F37u:
            vm->cpu.ip = 0x0F37u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F3Au; break;
        case 0x0F3Au:
            vm->cpu.ip = 0x0F3Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F3Eu; break;
        case 0x0F3Eu:
            vm->cpu.ip = 0x0F3Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0F43u : 0x0F40u; break;
        case 0x0F40u:
            vm->cpu.ip = 0x0F40u;
            pc = 0x0FEDu; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F47u; break;
        case 0x0F47u:
            vm->cpu.ip = 0x0F47u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F48u; break;
        case 0x0F48u:
            vm->cpu.ip = 0x0F48u;
            vm->cpu.di = (uint16_t)(0x0E26u);
            pc = 0x0F4Bu; break;
        case 0x0F4Bu:
            vm->cpu.ip = 0x0F4Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F4Cu; break;
        case 0x0F4Cu:
            vm->cpu.ip = 0x0F4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F4Du; break;
        case 0x0F4Du:
            vm->cpu.ip = 0x0F4Du;
            st = pr_vm_call_far(vm, 0x0F52u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F52u:
            vm->cpu.ip = 0x0F52u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0F55u; break;
        case 0x0F55u:
            vm->cpu.ip = 0x0F55u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F56u; break;
        case 0x0F56u:
            vm->cpu.ip = 0x0F56u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F57u; break;
        case 0x0F57u:
            vm->cpu.ip = 0x0F57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0F59u; break;
        case 0x0F59u:
            vm->cpu.ip = 0x0F59u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F5Au; break;
        case 0x0F5Au:
            vm->cpu.ip = 0x0F5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0F5Cu; break;
        case 0x0F5Cu:
            vm->cpu.ip = 0x0F5Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F5Du; break;
        case 0x0F5Du:
            vm->cpu.ip = 0x0F5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0F5Fu; break;
        case 0x0F5Fu:
            vm->cpu.ip = 0x0F5Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F60u; break;
        case 0x0F60u:
            vm->cpu.ip = 0x0F60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0F62u; break;
        case 0x0F62u:
            vm->cpu.ip = 0x0F62u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F63u; break;
        case 0x0F63u:
            vm->cpu.ip = 0x0F63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0F65u; break;
        case 0x0F65u:
            vm->cpu.ip = 0x0F65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F66u; break;
        case 0x0F66u:
            vm->cpu.ip = 0x0F66u;
            vm->cpu.di = (uint16_t)(0x6E31u);
            pc = 0x0F69u; break;
        case 0x0F69u:
            vm->cpu.ip = 0x0F69u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0F6Au; break;
        case 0x0F6Au:
            vm->cpu.ip = 0x0F6Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F6Bu; break;
        case 0x0F6Bu:
            vm->cpu.ip = 0x0F6Bu;
            st = pr_vm_call_far(vm, 0x0F70u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F70u:
            vm->cpu.ip = 0x0F70u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F73u; break;
        case 0x0F73u:
            vm->cpu.ip = 0x0F73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0F76u; break;
        case 0x0F76u:
            vm->cpu.ip = 0x0F76u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x0F78u; break;
        case 0x0F78u:
            vm->cpu.ip = 0x0F78u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F8Du : 0x0F7Au; break;
        case 0x0F7Au:
            vm->cpu.ip = 0x0F7Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F7Du; break;
        case 0x0F7Du:
            vm->cpu.ip = 0x0F7Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F80u; break;
        case 0x0F80u:
            vm->cpu.ip = 0x0F80u;
            st = pr_vm_call_far(vm, 0x0F85u, 0x00BAu, 0x2686u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F85u:
            vm->cpu.ip = 0x0F85u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F88u; break;
        case 0x0F88u:
            vm->cpu.ip = 0x0F88u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F8Bu; break;
        case 0x0F8Bu:
            vm->cpu.ip = 0x0F8Bu;
            pc = 0x0FEAu; break;
        case 0x0F8Du:
            vm->cpu.ip = 0x0F8Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x44u);
            pc = 0x0F8Fu; break;
        case 0x0F8Fu:
            vm->cpu.ip = 0x0F8Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FA7u : 0x0F91u; break;
        case 0x0F91u:
            vm->cpu.ip = 0x0F91u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F94u; break;
        case 0x0F94u:
            vm->cpu.ip = 0x0F94u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0F99u; break;
        case 0x0F99u:
            vm->cpu.ip = 0x0F99u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(0x01u));
            pc = 0x0F9Eu; break;
        case 0x0F9Eu:
            vm->cpu.ip = 0x0F9Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FA1u; break;
        case 0x0FA1u:
            vm->cpu.ip = 0x0FA1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x0FA5u; break;
        case 0x0FA5u:
            vm->cpu.ip = 0x0FA5u;
            pc = 0x0FEAu; break;
        case 0x0FA7u:
            vm->cpu.ip = 0x0FA7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x51u);
            pc = 0x0FA9u; break;
        case 0x0FA9u:
            vm->cpu.ip = 0x0FA9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FBEu : 0x0FABu; break;
        case 0x0FABu:
            vm->cpu.ip = 0x0FABu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0FAEu; break;
        case 0x0FAEu:
            vm->cpu.ip = 0x0FAEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0FB1u; break;
        case 0x0FB1u:
            vm->cpu.ip = 0x0FB1u;
            st = pr_vm_call_far(vm, 0x0FB6u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FB6u:
            vm->cpu.ip = 0x0FB6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FB9u; break;
        case 0x0FB9u:
            vm->cpu.ip = 0x0FB9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FBCu; break;
        case 0x0FBCu:
            vm->cpu.ip = 0x0FBCu;
            pc = 0x0FEAu; break;
        case 0x0FBEu:
            vm->cpu.ip = 0x0FBEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x42u);
            pc = 0x0FC0u; break;
        case 0x0FC0u:
            vm->cpu.ip = 0x0FC0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FE2u : 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0FC4u; break;
        case 0x0FC4u:
            vm->cpu.ip = 0x0FC4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FC5u; break;
        case 0x0FC5u:
            vm->cpu.ip = 0x0FC5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FC6u; break;
        case 0x0FC6u:
            vm->cpu.ip = 0x0FC6u;
            st = pr_vm_call_near(vm, 0x0FC9u, 0x0FFFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FC9u:
            vm->cpu.ip = 0x0FC9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FCCu; break;
        case 0x0FCCu:
            vm->cpu.ip = 0x0FCCu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FCFu; break;
        case 0x0FCFu:
            vm->cpu.ip = 0x0FCFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0FD2u; break;
        case 0x0FD2u:
            vm->cpu.ip = 0x0FD2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0FD5u; break;
        case 0x0FD5u:
            vm->cpu.ip = 0x0FD5u;
            st = pr_vm_call_far(vm, 0x0FDAu, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FDAu:
            vm->cpu.ip = 0x0FDAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FDDu; break;
        case 0x0FDDu:
            vm->cpu.ip = 0x0FDDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FE0u; break;
        case 0x0FE0u:
            vm->cpu.ip = 0x0FE0u;
            pc = 0x0FEAu; break;
        case 0x0FE2u:
            vm->cpu.ip = 0x0FE2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x0FE4u; break;
        case 0x0FE4u:
            vm->cpu.ip = 0x0FE4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FEAu : 0x0FE6u; break;
        case 0x0FE6u:
            vm->cpu.ip = 0x0FE6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FE7u; break;
        case 0x0FE7u:
            vm->cpu.ip = 0x0FE7u;
            st = pr_vm_call_near(vm, 0x0FEAu, 0x10F6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FEAu:
            vm->cpu.ip = 0x0FEAu;
            pc = 0x0F24u; break;
        case 0x0FEDu:
            vm->cpu.ip = 0x0FEDu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0FEFu; break;
        case 0x0FEFu:
            vm->cpu.ip = 0x0FEFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0FF0u; break;
        case 0x0FF0u:
            vm->cpu.ip = 0x0FF0u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_0e45(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_002f_0e45(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
