#include "poolrad/batch16a_vm.h"

/* OVL_001C_2F2D: canonical_seg=0x001C entry=0x2F2D reachable_end=0x3171 (580 code B, 580 bound B) */
pr_vm_status pr_vm_body_ovl_001c_2f2d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2F2Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2F2Du:
            vm->cpu.ip = 0x2F2Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2F2Eu; break;
        case 0x2F2Eu:
            vm->cpu.ip = 0x2F2Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2F30u; break;
        case 0x2F30u:
            vm->cpu.ip = 0x2F30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F7Fu))));
            pc = 0x2F33u; break;
        case 0x2F33u:
            vm->cpu.ip = 0x2F33u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x2F35u; break;
        case 0x2F35u:
            vm->cpu.ip = 0x2F35u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F3Eu : 0x2F37u; break;
        case 0x2F37u:
            vm->cpu.ip = 0x2F37u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F38u; break;
        case 0x2F38u:
            vm->cpu.ip = 0x2F38u;
            st = pr_vm_call_near(vm, 0x2F3Bu, 0x0001u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F3Bu:
            vm->cpu.ip = 0x2F3Bu;
            pc = 0x316Fu; break;
        case 0x2F3Eu:
            vm->cpu.ip = 0x2F3Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x2F40u; break;
        case 0x2F40u:
            vm->cpu.ip = 0x2F40u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F49u : 0x2F42u; break;
        case 0x2F42u:
            vm->cpu.ip = 0x2F42u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F43u; break;
        case 0x2F43u:
            vm->cpu.ip = 0x2F43u;
            st = pr_vm_call_near(vm, 0x2F46u, 0x00F4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F46u:
            vm->cpu.ip = 0x2F46u;
            pc = 0x316Fu; break;
        case 0x2F49u:
            vm->cpu.ip = 0x2F49u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x2F4Bu; break;
        case 0x2F4Bu:
            vm->cpu.ip = 0x2F4Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F54u : 0x2F4Du; break;
        case 0x2F4Du:
            vm->cpu.ip = 0x2F4Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F4Eu; break;
        case 0x2F4Eu:
            vm->cpu.ip = 0x2F4Eu;
            st = pr_vm_call_near(vm, 0x2F51u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F51u:
            vm->cpu.ip = 0x2F51u;
            pc = 0x316Fu; break;
        case 0x2F54u:
            vm->cpu.ip = 0x2F54u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x2F56u; break;
        case 0x2F56u:
            vm->cpu.ip = 0x2F56u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F5Fu : 0x2F58u; break;
        case 0x2F58u:
            vm->cpu.ip = 0x2F58u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F59u; break;
        case 0x2F59u:
            vm->cpu.ip = 0x2F59u;
            st = pr_vm_call_near(vm, 0x2F5Cu, 0x0126u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F5Cu:
            vm->cpu.ip = 0x2F5Cu;
            pc = 0x316Fu; break;
        case 0x2F5Fu:
            vm->cpu.ip = 0x2F5Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x2F61u; break;
        case 0x2F61u:
            vm->cpu.ip = 0x2F61u;
            pc = pr_cc_e(&vm->cpu) ? 0x2F6Fu : 0x2F63u; break;
        case 0x2F63u:
            vm->cpu.ip = 0x2F63u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x2F65u; break;
        case 0x2F65u:
            vm->cpu.ip = 0x2F65u;
            pc = pr_cc_e(&vm->cpu) ? 0x2F6Fu : 0x2F67u; break;
        case 0x2F67u:
            vm->cpu.ip = 0x2F67u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x2F69u; break;
        case 0x2F69u:
            vm->cpu.ip = 0x2F69u;
            pc = pr_cc_e(&vm->cpu) ? 0x2F6Fu : 0x2F6Bu; break;
        case 0x2F6Bu:
            vm->cpu.ip = 0x2F6Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x2F6Du; break;
        case 0x2F6Du:
            vm->cpu.ip = 0x2F6Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F76u : 0x2F6Fu; break;
        case 0x2F6Fu:
            vm->cpu.ip = 0x2F6Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F70u; break;
        case 0x2F70u:
            vm->cpu.ip = 0x2F70u;
            st = pr_vm_call_near(vm, 0x2F73u, 0x01A3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F73u:
            vm->cpu.ip = 0x2F73u;
            pc = 0x316Fu; break;
        case 0x2F76u:
            vm->cpu.ip = 0x2F76u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x2F78u; break;
        case 0x2F78u:
            vm->cpu.ip = 0x2F78u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F81u : 0x2F7Au; break;
        case 0x2F7Au:
            vm->cpu.ip = 0x2F7Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F7Bu; break;
        case 0x2F7Bu:
            vm->cpu.ip = 0x2F7Bu;
            st = pr_vm_call_near(vm, 0x2F7Eu, 0x0234u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F7Eu:
            vm->cpu.ip = 0x2F7Eu;
            pc = 0x316Fu; break;
        case 0x2F81u:
            vm->cpu.ip = 0x2F81u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x2F83u; break;
        case 0x2F83u:
            vm->cpu.ip = 0x2F83u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F8Cu : 0x2F85u; break;
        case 0x2F85u:
            vm->cpu.ip = 0x2F85u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F86u; break;
        case 0x2F86u:
            vm->cpu.ip = 0x2F86u;
            st = pr_vm_call_near(vm, 0x2F89u, 0x0292u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F89u:
            vm->cpu.ip = 0x2F89u;
            pc = 0x316Fu; break;
        case 0x2F8Cu:
            vm->cpu.ip = 0x2F8Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Au);
            pc = 0x2F8Eu; break;
        case 0x2F8Eu:
            vm->cpu.ip = 0x2F8Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F97u : 0x2F90u; break;
        case 0x2F90u:
            vm->cpu.ip = 0x2F90u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F91u; break;
        case 0x2F91u:
            vm->cpu.ip = 0x2F91u;
            st = pr_vm_call_near(vm, 0x2F94u, 0x02E0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F94u:
            vm->cpu.ip = 0x2F94u;
            pc = 0x316Fu; break;
        case 0x2F97u:
            vm->cpu.ip = 0x2F97u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Bu);
            pc = 0x2F99u; break;
        case 0x2F99u:
            vm->cpu.ip = 0x2F99u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FA2u : 0x2F9Bu; break;
        case 0x2F9Bu:
            vm->cpu.ip = 0x2F9Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F9Cu; break;
        case 0x2F9Cu:
            vm->cpu.ip = 0x2F9Cu;
            st = pr_vm_call_near(vm, 0x2F9Fu, 0x0450u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F9Fu:
            vm->cpu.ip = 0x2F9Fu;
            pc = 0x316Fu; break;
        case 0x2FA2u:
            vm->cpu.ip = 0x2FA2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Cu);
            pc = 0x2FA4u; break;
        case 0x2FA4u:
            vm->cpu.ip = 0x2FA4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FADu : 0x2FA6u; break;
        case 0x2FA6u:
            vm->cpu.ip = 0x2FA6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FA7u; break;
        case 0x2FA7u:
            vm->cpu.ip = 0x2FA7u;
            st = pr_vm_call_near(vm, 0x2FAAu, 0x03B4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FAAu:
            vm->cpu.ip = 0x2FAAu;
            pc = 0x316Fu; break;
        case 0x2FADu:
            vm->cpu.ip = 0x2FADu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x2FAFu; break;
        case 0x2FAFu:
            vm->cpu.ip = 0x2FAFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FB8u : 0x2FB1u; break;
        case 0x2FB1u:
            vm->cpu.ip = 0x2FB1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FB2u; break;
        case 0x2FB2u:
            vm->cpu.ip = 0x2FB2u;
            st = pr_vm_call_near(vm, 0x2FB5u, 0x0817u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FB5u:
            vm->cpu.ip = 0x2FB5u;
            pc = 0x316Fu; break;
        case 0x2FB8u:
            vm->cpu.ip = 0x2FB8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Eu);
            pc = 0x2FBAu; break;
        case 0x2FBAu:
            vm->cpu.ip = 0x2FBAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FC3u : 0x2FBCu; break;
        case 0x2FBCu:
            vm->cpu.ip = 0x2FBCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FBDu; break;
        case 0x2FBDu:
            vm->cpu.ip = 0x2FBDu;
            st = pr_vm_call_near(vm, 0x2FC0u, 0x0856u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FC0u:
            vm->cpu.ip = 0x2FC0u;
            pc = 0x316Fu; break;
        case 0x2FC3u:
            vm->cpu.ip = 0x2FC3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Fu);
            pc = 0x2FC5u; break;
        case 0x2FC5u:
            vm->cpu.ip = 0x2FC5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FCEu : 0x2FC7u; break;
        case 0x2FC7u:
            vm->cpu.ip = 0x2FC7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FC8u; break;
        case 0x2FC8u:
            vm->cpu.ip = 0x2FC8u;
            st = pr_vm_call_near(vm, 0x2FCBu, 0x0951u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FCBu:
            vm->cpu.ip = 0x2FCBu;
            pc = 0x316Fu; break;
        case 0x2FCEu:
            vm->cpu.ip = 0x2FCEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x2FD0u; break;
        case 0x2FD0u:
            vm->cpu.ip = 0x2FD0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FD9u : 0x2FD2u; break;
        case 0x2FD2u:
            vm->cpu.ip = 0x2FD2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FD3u; break;
        case 0x2FD3u:
            vm->cpu.ip = 0x2FD3u;
            st = pr_vm_call_near(vm, 0x2FD6u, 0x0994u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FD6u:
            vm->cpu.ip = 0x2FD6u;
            pc = 0x316Fu; break;
        case 0x2FD9u:
            vm->cpu.ip = 0x2FD9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x11u);
            pc = 0x2FDBu; break;
        case 0x2FDBu:
            vm->cpu.ip = 0x2FDBu;
            pc = pr_cc_e(&vm->cpu) ? 0x2FE1u : 0x2FDDu; break;
        case 0x2FDDu:
            vm->cpu.ip = 0x2FDDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x12u);
            pc = 0x2FDFu; break;
        case 0x2FDFu:
            vm->cpu.ip = 0x2FDFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FE8u : 0x2FE1u; break;
        case 0x2FE1u:
            vm->cpu.ip = 0x2FE1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FE2u; break;
        case 0x2FE2u:
            vm->cpu.ip = 0x2FE2u;
            st = pr_vm_call_near(vm, 0x2FE5u, 0x0A09u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FE5u:
            vm->cpu.ip = 0x2FE5u;
            pc = 0x316Fu; break;
        case 0x2FE8u:
            vm->cpu.ip = 0x2FE8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x13u);
            pc = 0x2FEAu; break;
        case 0x2FEAu:
            vm->cpu.ip = 0x2FEAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FF3u : 0x2FECu; break;
        case 0x2FECu:
            vm->cpu.ip = 0x2FECu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FEDu; break;
        case 0x2FEDu:
            vm->cpu.ip = 0x2FEDu;
            st = pr_vm_call_near(vm, 0x2FF0u, 0x0A9Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FF0u:
            vm->cpu.ip = 0x2FF0u;
            pc = 0x316Fu; break;
        case 0x2FF3u:
            vm->cpu.ip = 0x2FF3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x14u);
            pc = 0x2FF5u; break;
        case 0x2FF5u:
            vm->cpu.ip = 0x2FF5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FFEu : 0x2FF7u; break;
        case 0x2FF7u:
            vm->cpu.ip = 0x2FF7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FF8u; break;
        case 0x2FF8u:
            vm->cpu.ip = 0x2FF8u;
            st = pr_vm_call_near(vm, 0x2FFBu, 0x0AEDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FFBu:
            vm->cpu.ip = 0x2FFBu;
            pc = 0x316Fu; break;
        case 0x2FFEu:
            vm->cpu.ip = 0x2FFEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x15u);
            pc = 0x3000u; break;
        case 0x3000u:
            vm->cpu.ip = 0x3000u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3009u : 0x3002u; break;
        case 0x3002u:
            vm->cpu.ip = 0x3002u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3003u; break;
        case 0x3003u:
            vm->cpu.ip = 0x3003u;
            st = pr_vm_call_near(vm, 0x3006u, 0x0F08u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3006u:
            vm->cpu.ip = 0x3006u;
            pc = 0x316Fu; break;
        case 0x3009u:
            vm->cpu.ip = 0x3009u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x16u);
            pc = 0x300Bu; break;
        case 0x300Bu:
            vm->cpu.ip = 0x300Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x3021u : 0x300Du; break;
        case 0x300Du:
            vm->cpu.ip = 0x300Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x17u);
            pc = 0x300Fu; break;
        case 0x300Fu:
            vm->cpu.ip = 0x300Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x3021u : 0x3011u; break;
        case 0x3011u:
            vm->cpu.ip = 0x3011u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x18u);
            pc = 0x3013u; break;
        case 0x3013u:
            vm->cpu.ip = 0x3013u;
            pc = pr_cc_e(&vm->cpu) ? 0x3021u : 0x3015u; break;
        case 0x3015u:
            vm->cpu.ip = 0x3015u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x3017u; break;
        case 0x3017u:
            vm->cpu.ip = 0x3017u;
            pc = pr_cc_e(&vm->cpu) ? 0x3021u : 0x3019u; break;
        case 0x3019u:
            vm->cpu.ip = 0x3019u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Au);
            pc = 0x301Bu; break;
        case 0x301Bu:
            vm->cpu.ip = 0x301Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x3021u : 0x301Du; break;
        case 0x301Du:
            vm->cpu.ip = 0x301Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Bu);
            pc = 0x301Fu; break;
        case 0x301Fu:
            vm->cpu.ip = 0x301Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3028u : 0x3021u; break;
        case 0x3021u:
            vm->cpu.ip = 0x3021u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3022u; break;
        case 0x3022u:
            vm->cpu.ip = 0x3022u;
            st = pr_vm_call_near(vm, 0x3025u, 0x0B52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3025u:
            vm->cpu.ip = 0x3025u;
            pc = 0x316Fu; break;
        case 0x3028u:
            vm->cpu.ip = 0x3028u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Cu);
            pc = 0x302Au; break;
        case 0x302Au:
            vm->cpu.ip = 0x302Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x3033u : 0x302Cu; break;
        case 0x302Cu:
            vm->cpu.ip = 0x302Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x302Du; break;
        case 0x302Du:
            vm->cpu.ip = 0x302Du;
            st = pr_vm_call_near(vm, 0x3030u, 0x125Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3030u:
            vm->cpu.ip = 0x3030u;
            pc = 0x316Fu; break;
        case 0x3033u:
            vm->cpu.ip = 0x3033u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Du);
            pc = 0x3035u; break;
        case 0x3035u:
            vm->cpu.ip = 0x3035u;
            pc = pr_cc_ne(&vm->cpu) ? 0x303Eu : 0x3037u; break;
        case 0x3037u:
            vm->cpu.ip = 0x3037u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3038u; break;
        case 0x3038u:
            vm->cpu.ip = 0x3038u;
            st = pr_vm_call_near(vm, 0x303Bu, 0x12C6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x303Bu:
            vm->cpu.ip = 0x303Bu;
            pc = 0x316Fu; break;
        case 0x303Eu:
            vm->cpu.ip = 0x303Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Eu);
            pc = 0x3040u; break;
        case 0x3040u:
            vm->cpu.ip = 0x3040u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3049u : 0x3042u; break;
        case 0x3042u:
            vm->cpu.ip = 0x3042u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3043u; break;
        case 0x3043u:
            vm->cpu.ip = 0x3043u;
            st = pr_vm_call_near(vm, 0x3046u, 0x1435u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3046u:
            vm->cpu.ip = 0x3046u;
            pc = 0x316Fu; break;
        case 0x3049u:
            vm->cpu.ip = 0x3049u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x20u);
            pc = 0x304Bu; break;
        case 0x304Bu:
            vm->cpu.ip = 0x304Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3054u : 0x304Du; break;
        case 0x304Du:
            vm->cpu.ip = 0x304Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x304Eu; break;
        case 0x304Eu:
            vm->cpu.ip = 0x304Eu;
            st = pr_vm_call_near(vm, 0x3051u, 0x0BD1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3051u:
            vm->cpu.ip = 0x3051u;
            pc = 0x316Fu; break;
        case 0x3054u:
            vm->cpu.ip = 0x3054u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x21u);
            pc = 0x3056u; break;
        case 0x3056u:
            vm->cpu.ip = 0x3056u;
            pc = pr_cc_e(&vm->cpu) ? 0x305Cu : 0x3058u; break;
        case 0x3058u:
            vm->cpu.ip = 0x3058u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x37u);
            pc = 0x305Au; break;
        case 0x305Au:
            vm->cpu.ip = 0x305Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x3063u : 0x305Cu; break;
        case 0x305Cu:
            vm->cpu.ip = 0x305Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x305Du; break;
        case 0x305Du:
            vm->cpu.ip = 0x305Du;
            st = pr_vm_call_near(vm, 0x3060u, 0x0C74u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3060u:
            vm->cpu.ip = 0x3060u;
            pc = 0x316Fu; break;
        case 0x3063u:
            vm->cpu.ip = 0x3063u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x22u);
            pc = 0x3065u; break;
        case 0x3065u:
            vm->cpu.ip = 0x3065u;
            pc = pr_cc_ne(&vm->cpu) ? 0x306Eu : 0x3067u; break;
        case 0x3067u:
            vm->cpu.ip = 0x3067u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3068u; break;
        case 0x3068u:
            vm->cpu.ip = 0x3068u;
            st = pr_vm_call_near(vm, 0x306Bu, 0x1629u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x306Bu:
            vm->cpu.ip = 0x306Bu;
            pc = 0x316Fu; break;
        case 0x306Eu:
            vm->cpu.ip = 0x306Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x23u);
            pc = 0x3070u; break;
        case 0x3070u:
            vm->cpu.ip = 0x3070u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3079u : 0x3072u; break;
        case 0x3072u:
            vm->cpu.ip = 0x3072u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3073u; break;
        case 0x3073u:
            vm->cpu.ip = 0x3073u;
            st = pr_vm_call_near(vm, 0x3076u, 0x16C9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3076u:
            vm->cpu.ip = 0x3076u;
            pc = 0x316Fu; break;
        case 0x3079u:
            vm->cpu.ip = 0x3079u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x24u);
            pc = 0x307Bu; break;
        case 0x307Bu:
            vm->cpu.ip = 0x307Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3084u : 0x307Du; break;
        case 0x307Du:
            vm->cpu.ip = 0x307Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x307Eu; break;
        case 0x307Eu:
            vm->cpu.ip = 0x307Eu;
            st = pr_vm_call_near(vm, 0x3081u, 0x179Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3081u:
            vm->cpu.ip = 0x3081u;
            pc = 0x316Fu; break;
        case 0x3084u:
            vm->cpu.ip = 0x3084u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x25u);
            pc = 0x3086u; break;
        case 0x3086u:
            vm->cpu.ip = 0x3086u;
            pc = pr_cc_e(&vm->cpu) ? 0x308Cu : 0x3088u; break;
        case 0x3088u:
            vm->cpu.ip = 0x3088u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x26u);
            pc = 0x308Au; break;
        case 0x308Au:
            vm->cpu.ip = 0x308Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x3093u : 0x308Cu; break;
        case 0x308Cu:
            vm->cpu.ip = 0x308Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x308Du; break;
        case 0x308Du:
            vm->cpu.ip = 0x308Du;
            st = pr_vm_call_near(vm, 0x3090u, 0x18F8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3090u:
            vm->cpu.ip = 0x3090u;
            pc = 0x316Fu; break;
        case 0x3093u:
            vm->cpu.ip = 0x3093u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x27u);
            pc = 0x3095u; break;
        case 0x3095u:
            vm->cpu.ip = 0x3095u;
            pc = pr_cc_ne(&vm->cpu) ? 0x309Eu : 0x3097u; break;
        case 0x3097u:
            vm->cpu.ip = 0x3097u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3098u; break;
        case 0x3098u:
            vm->cpu.ip = 0x3098u;
            st = pr_vm_call_near(vm, 0x309Bu, 0x19B0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x309Bu:
            vm->cpu.ip = 0x309Bu;
            pc = 0x316Fu; break;
        case 0x309Eu:
            vm->cpu.ip = 0x309Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x28u);
            pc = 0x30A0u; break;
        case 0x30A0u:
            vm->cpu.ip = 0x30A0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30A9u : 0x30A2u; break;
        case 0x30A2u:
            vm->cpu.ip = 0x30A2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30A3u; break;
        case 0x30A3u:
            vm->cpu.ip = 0x30A3u;
            st = pr_vm_call_near(vm, 0x30A6u, 0x1DB1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30A6u:
            vm->cpu.ip = 0x30A6u;
            pc = 0x316Fu; break;
        case 0x30A9u:
            vm->cpu.ip = 0x30A9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x29u);
            pc = 0x30ABu; break;
        case 0x30ABu:
            vm->cpu.ip = 0x30ABu;
            pc = pr_cc_ne(&vm->cpu) ? 0x30B4u : 0x30ADu; break;
        case 0x30ADu:
            vm->cpu.ip = 0x30ADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30AEu; break;
        case 0x30AEu:
            vm->cpu.ip = 0x30AEu;
            st = pr_vm_call_near(vm, 0x30B1u, 0x1EF8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30B1u:
            vm->cpu.ip = 0x30B1u;
            pc = 0x316Fu; break;
        case 0x30B4u:
            vm->cpu.ip = 0x30B4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Au);
            pc = 0x30B6u; break;
        case 0x30B6u:
            vm->cpu.ip = 0x30B6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30BFu : 0x30B8u; break;
        case 0x30B8u:
            vm->cpu.ip = 0x30B8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30B9u; break;
        case 0x30B9u:
            vm->cpu.ip = 0x30B9u;
            st = pr_vm_call_near(vm, 0x30BCu, 0x0E5Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30BCu:
            vm->cpu.ip = 0x30BCu;
            pc = 0x316Fu; break;
        case 0x30BFu:
            vm->cpu.ip = 0x30BFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Bu);
            pc = 0x30C1u; break;
        case 0x30C1u:
            vm->cpu.ip = 0x30C1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30CAu : 0x30C3u; break;
        case 0x30C3u:
            vm->cpu.ip = 0x30C3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30C4u; break;
        case 0x30C4u:
            vm->cpu.ip = 0x30C4u;
            st = pr_vm_call_near(vm, 0x30C7u, 0x10D1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30C7u:
            vm->cpu.ip = 0x30C7u;
            pc = 0x316Fu; break;
        case 0x30CAu:
            vm->cpu.ip = 0x30CAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Cu);
            pc = 0x30CCu; break;
        case 0x30CCu:
            vm->cpu.ip = 0x30CCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x30D5u : 0x30CEu; break;
        case 0x30CEu:
            vm->cpu.ip = 0x30CEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30CFu; break;
        case 0x30CFu:
            vm->cpu.ip = 0x30CFu;
            st = pr_vm_call_near(vm, 0x30D2u, 0x25CBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30D2u:
            vm->cpu.ip = 0x30D2u;
            pc = 0x316Fu; break;
        case 0x30D5u:
            vm->cpu.ip = 0x30D5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Du);
            pc = 0x30D7u; break;
        case 0x30D7u:
            vm->cpu.ip = 0x30D7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30E0u : 0x30D9u; break;
        case 0x30D9u:
            vm->cpu.ip = 0x30D9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30DAu; break;
        case 0x30DAu:
            vm->cpu.ip = 0x30DAu;
            st = pr_vm_call_near(vm, 0x30DDu, 0x2CCFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30DDu:
            vm->cpu.ip = 0x30DDu;
            pc = 0x316Fu; break;
        case 0x30E0u:
            vm->cpu.ip = 0x30E0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Eu);
            pc = 0x30E2u; break;
        case 0x30E2u:
            vm->cpu.ip = 0x30E2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30EBu : 0x30E4u; break;
        case 0x30E4u:
            vm->cpu.ip = 0x30E4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30E5u; break;
        case 0x30E5u:
            vm->cpu.ip = 0x30E5u;
            st = pr_vm_call_near(vm, 0x30E8u, 0x2775u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30E8u:
            vm->cpu.ip = 0x30E8u;
            pc = 0x316Fu; break;
        case 0x30EBu:
            vm->cpu.ip = 0x30EBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Fu);
            pc = 0x30EDu; break;
        case 0x30EDu:
            vm->cpu.ip = 0x30EDu;
            pc = pr_cc_e(&vm->cpu) ? 0x30F3u : 0x30EFu; break;
        case 0x30EFu:
            vm->cpu.ip = 0x30EFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x30u);
            pc = 0x30F1u; break;
        case 0x30F1u:
            vm->cpu.ip = 0x30F1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30F9u : 0x30F3u; break;
        case 0x30F3u:
            vm->cpu.ip = 0x30F3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30F4u; break;
        case 0x30F4u:
            vm->cpu.ip = 0x30F4u;
            st = pr_vm_call_near(vm, 0x30F7u, 0x0DEFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30F7u:
            vm->cpu.ip = 0x30F7u;
            pc = 0x316Fu; break;
        case 0x30F9u:
            vm->cpu.ip = 0x30F9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x31u);
            pc = 0x30FBu; break;
        case 0x30FBu:
            vm->cpu.ip = 0x30FBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3103u : 0x30FDu; break;
        case 0x30FDu:
            vm->cpu.ip = 0x30FDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30FEu; break;
        case 0x30FEu:
            vm->cpu.ip = 0x30FEu;
            st = pr_vm_call_near(vm, 0x3101u, 0x2AA2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3101u:
            vm->cpu.ip = 0x3101u;
            pc = 0x316Fu; break;
        case 0x3103u:
            vm->cpu.ip = 0x3103u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x3105u; break;
        case 0x3105u:
            vm->cpu.ip = 0x3105u;
            pc = pr_cc_ne(&vm->cpu) ? 0x310Du : 0x3107u; break;
        case 0x3107u:
            vm->cpu.ip = 0x3107u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3108u; break;
        case 0x3108u:
            vm->cpu.ip = 0x3108u;
            st = pr_vm_call_near(vm, 0x310Bu, 0x266Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x310Bu:
            vm->cpu.ip = 0x310Bu;
            pc = 0x316Fu; break;
        case 0x310Du:
            vm->cpu.ip = 0x310Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x33u);
            pc = 0x310Fu; break;
        case 0x310Fu:
            vm->cpu.ip = 0x310Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3117u : 0x3111u; break;
        case 0x3111u:
            vm->cpu.ip = 0x3111u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3112u; break;
        case 0x3112u:
            vm->cpu.ip = 0x3112u;
            st = pr_vm_call_near(vm, 0x3115u, 0x2AEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3115u:
            vm->cpu.ip = 0x3115u;
            pc = 0x316Fu; break;
        case 0x3117u:
            vm->cpu.ip = 0x3117u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x34u);
            pc = 0x3119u; break;
        case 0x3119u:
            vm->cpu.ip = 0x3119u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3121u : 0x311Bu; break;
        case 0x311Bu:
            vm->cpu.ip = 0x311Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x311Cu; break;
        case 0x311Cu:
            vm->cpu.ip = 0x311Cu;
            st = pr_vm_call_near(vm, 0x311Fu, 0x2AC1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x311Fu:
            vm->cpu.ip = 0x311Fu;
            pc = 0x316Fu; break;
        case 0x3121u:
            vm->cpu.ip = 0x3121u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x35u);
            pc = 0x3123u; break;
        case 0x3123u:
            vm->cpu.ip = 0x3123u;
            pc = pr_cc_ne(&vm->cpu) ? 0x312Bu : 0x3125u; break;
        case 0x3125u:
            vm->cpu.ip = 0x3125u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3126u; break;
        case 0x3126u:
            vm->cpu.ip = 0x3126u;
            st = pr_vm_call_near(vm, 0x3129u, 0x0EBCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3129u:
            vm->cpu.ip = 0x3129u;
            pc = 0x316Fu; break;
        case 0x312Bu:
            vm->cpu.ip = 0x312Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x36u);
            pc = 0x312Du; break;
        case 0x312Du:
            vm->cpu.ip = 0x312Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x3135u : 0x312Fu; break;
        case 0x312Fu:
            vm->cpu.ip = 0x312Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3130u; break;
        case 0x3130u:
            vm->cpu.ip = 0x3130u;
            st = pr_vm_call_near(vm, 0x3133u, 0x2B7Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3133u:
            vm->cpu.ip = 0x3133u;
            pc = 0x316Fu; break;
        case 0x3135u:
            vm->cpu.ip = 0x3135u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x38u);
            pc = 0x3137u; break;
        case 0x3137u:
            vm->cpu.ip = 0x3137u;
            pc = pr_cc_ne(&vm->cpu) ? 0x313Fu : 0x3139u; break;
        case 0x3139u:
            vm->cpu.ip = 0x3139u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x313Au; break;
        case 0x313Au:
            vm->cpu.ip = 0x313Au;
            st = pr_vm_call_near(vm, 0x313Du, 0x2E10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x313Du:
            vm->cpu.ip = 0x313Du;
            pc = 0x316Fu; break;
        case 0x313Fu:
            vm->cpu.ip = 0x313Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x39u);
            pc = 0x3141u; break;
        case 0x3141u:
            vm->cpu.ip = 0x3141u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3149u : 0x3143u; break;
        case 0x3143u:
            vm->cpu.ip = 0x3143u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3144u; break;
        case 0x3144u:
            vm->cpu.ip = 0x3144u;
            st = pr_vm_call_near(vm, 0x3147u, 0x2B33u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3147u:
            vm->cpu.ip = 0x3147u;
            pc = 0x316Fu; break;
        case 0x3149u:
            vm->cpu.ip = 0x3149u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Au);
            pc = 0x314Bu; break;
        case 0x314Bu:
            vm->cpu.ip = 0x314Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3153u : 0x314Du; break;
        case 0x314Du:
            vm->cpu.ip = 0x314Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x314Eu; break;
        case 0x314Eu:
            vm->cpu.ip = 0x314Eu;
            st = pr_vm_call_near(vm, 0x3151u, 0x271Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3151u:
            vm->cpu.ip = 0x3151u;
            pc = 0x316Fu; break;
        case 0x3153u:
            vm->cpu.ip = 0x3153u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Bu);
            pc = 0x3155u; break;
        case 0x3155u:
            vm->cpu.ip = 0x3155u;
            pc = pr_cc_ne(&vm->cpu) ? 0x315Du : 0x3157u; break;
        case 0x3157u:
            vm->cpu.ip = 0x3157u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3158u; break;
        case 0x3158u:
            vm->cpu.ip = 0x3158u;
            st = pr_vm_call_near(vm, 0x315Bu, 0x2C03u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x315Bu:
            vm->cpu.ip = 0x315Bu;
            pc = 0x316Fu; break;
        case 0x315Du:
            vm->cpu.ip = 0x315Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Cu);
            pc = 0x315Fu; break;
        case 0x315Fu:
            vm->cpu.ip = 0x315Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3167u : 0x3161u; break;
        case 0x3161u:
            vm->cpu.ip = 0x3161u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3162u; break;
        case 0x3162u:
            vm->cpu.ip = 0x3162u;
            st = pr_vm_call_near(vm, 0x3165u, 0x2E7Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3165u:
            vm->cpu.ip = 0x3165u;
            pc = 0x316Fu; break;
        case 0x3167u:
            vm->cpu.ip = 0x3167u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Du);
            pc = 0x3169u; break;
        case 0x3169u:
            vm->cpu.ip = 0x3169u;
            pc = pr_cc_ne(&vm->cpu) ? 0x316Fu : 0x316Bu; break;
        case 0x316Bu:
            vm->cpu.ip = 0x316Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x316Cu; break;
        case 0x316Cu:
            vm->cpu.ip = 0x316Cu;
            st = pr_vm_call_near(vm, 0x316Fu, 0x2B14u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x316Fu:
            vm->cpu.ip = 0x316Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3170u; break;
        case 0x3170u:
            vm->cpu.ip = 0x3170u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_2f2d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_2f2d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
