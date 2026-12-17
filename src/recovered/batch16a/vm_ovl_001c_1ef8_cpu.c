#include "poolrad/batch16a_vm.h"

/* OVL_001C_1EF8: canonical_seg=0x001C entry=0x1EF8 reachable_end=0x25A8 (1712 code B, 1747 bound B) */
pr_vm_status pr_vm_body_ovl_001c_1ef8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1EF8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1EF8u:
            vm->cpu.ip = 0x1EF8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1EF9u; break;
        case 0x1EF9u:
            vm->cpu.ip = 0x1EF9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1EFBu; break;
        case 0x1EFBu:
            vm->cpu.ip = 0x1EFBu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0450u));
            pc = 0x1EFFu; break;
        case 0x1EFFu:
            vm->cpu.ip = 0x1EFFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E9u), (uint8_t)(0x01u));
            pc = 0x1F04u; break;
        case 0x1F04u:
            vm->cpu.ip = 0x1F04u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E4u), (uint8_t)(0x00u));
            pc = 0x1F09u; break;
        case 0x1F09u:
            vm->cpu.ip = 0x1F09u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4A00u), (uint8_t)(0x01u));
            pc = 0x1F0Eu; break;
        case 0x1F0Eu:
            vm->cpu.ip = 0x1F0Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBF6u));
            pc = 0x1F12u; break;
        case 0x1F12u:
            vm->cpu.ip = 0x1F12u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F13u; break;
        case 0x1F13u:
            vm->cpu.ip = 0x1F13u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F14u; break;
        case 0x1F14u:
            vm->cpu.ip = 0x1F14u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBF5u));
            pc = 0x1F18u; break;
        case 0x1F18u:
            vm->cpu.ip = 0x1F18u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F19u; break;
        case 0x1F19u:
            vm->cpu.ip = 0x1F19u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F1Au; break;
        case 0x1F1Au:
            vm->cpu.ip = 0x1F1Au;
            st = pr_vm_call_far(vm, 0x1F1Fu, 0x002Bu, 0x0093u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F1Fu:
            vm->cpu.ip = 0x1F1Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC7u), (uint8_t)(0x00u));
            pc = 0x1F24u; break;
        case 0x1F24u:
            vm->cpu.ip = 0x1F24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x1F26u; break;
        case 0x1F26u:
            vm->cpu.ip = 0x1F26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F27u; break;
        case 0x1F27u:
            vm->cpu.ip = 0x1F27u;
            st = pr_vm_call_far(vm, 0x1F2Cu, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F2Cu:
            vm->cpu.ip = 0x1F2Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1F2Eu; break;
        case 0x1F2Eu:
            vm->cpu.ip = 0x1F2Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F2Fu; break;
        case 0x1F2Fu:
            vm->cpu.ip = 0x1F2Fu;
            st = pr_vm_call_far(vm, 0x1F34u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F34u:
            vm->cpu.ip = 0x1F34u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6F81u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F37u; break;
        case 0x1F37u:
            vm->cpu.ip = 0x1F37u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x1F39u; break;
        case 0x1F39u:
            vm->cpu.ip = 0x1F39u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F3Au; break;
        case 0x1F3Au:
            vm->cpu.ip = 0x1F3Au;
            st = pr_vm_call_far(vm, 0x1F3Fu, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F3Fu:
            vm->cpu.ip = 0x1F3Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1F43u; break;
        case 0x1F43u:
            vm->cpu.ip = 0x1F43u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0580u), (uint16_t)(vm->cpu.ax));
            pc = 0x1F48u; break;
        case 0x1F48u:
            vm->cpu.ip = 0x1F48u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x1F4Au; break;
        case 0x1F4Au:
            vm->cpu.ip = 0x1F4Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F4Bu; break;
        case 0x1F4Bu:
            vm->cpu.ip = 0x1F4Bu;
            st = pr_vm_call_far(vm, 0x1F50u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F50u:
            vm->cpu.ip = 0x1F50u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6F82u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F53u; break;
        case 0x1F53u:
            vm->cpu.ip = 0x1F53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7089u))));
            pc = 0x1F56u; break;
        case 0x1F56u:
            vm->cpu.ip = 0x1F56u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F57u; break;
        case 0x1F57u:
            vm->cpu.ip = 0x1F57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7049u))));
            pc = 0x1F5Au; break;
        case 0x1F5Au:
            vm->cpu.ip = 0x1F5Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F5Bu; break;
        case 0x1F5Bu:
            vm->cpu.ip = 0x1F5Bu;
            st = pr_vm_call_far(vm, 0x1F60u, 0x002Bu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F60u:
            vm->cpu.ip = 0x1F60u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u), (uint16_t)(vm->cpu.ax));
            pc = 0x1F64u; break;
        case 0x1F64u:
            vm->cpu.ip = 0x1F64u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF7u), (uint8_t)(0x00u));
            pc = 0x1F69u; break;
        case 0x1F69u:
            vm->cpu.ip = 0x1F69u;
            pc = 0x1F6Fu; break;
        case 0x1F6Bu:
            vm->cpu.ip = 0x1F6Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBF7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1F6Fu; break;
        case 0x1F6Fu:
            vm->cpu.ip = 0x1F6Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF7u))));
            pc = 0x1F73u; break;
        case 0x1F73u:
            vm->cpu.ip = 0x1F73u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F75u; break;
        case 0x1F75u:
            vm->cpu.ip = 0x1F75u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0005u));
            pc = 0x1F78u; break;
        case 0x1F78u:
            vm->cpu.ip = 0x1F78u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F79u; break;
        case 0x1F79u:
            vm->cpu.ip = 0x1F79u;
            st = pr_vm_call_far(vm, 0x1F7Eu, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F7Eu:
            vm->cpu.ip = 0x1F7Eu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F80u; break;
        case 0x1F80u:
            vm->cpu.ip = 0x1F80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF7u))));
            pc = 0x1F84u; break;
        case 0x1F84u:
            vm->cpu.ip = 0x1F84u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1F86u; break;
        case 0x1F86u:
            vm->cpu.ip = 0x1F86u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1F88u; break;
        case 0x1F88u:
            vm->cpu.ip = 0x1F88u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFFAu), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1F8Bu; break;
        case 0x1F8Bu:
            vm->cpu.ip = 0x1F8Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x1F90u; break;
        case 0x1F90u:
            vm->cpu.ip = 0x1F90u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F6Bu : 0x1F92u; break;
        case 0x1F92u:
            vm->cpu.ip = 0x1F92u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF7u), (uint8_t)(0x01u));
            pc = 0x1F97u; break;
        case 0x1F97u:
            vm->cpu.ip = 0x1F97u;
            pc = 0x1F9Du; break;
        case 0x1F99u:
            vm->cpu.ip = 0x1F99u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBF7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1F9Du; break;
        case 0x1F9Du:
            vm->cpu.ip = 0x1F9Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF7u))));
            pc = 0x1FA1u; break;
        case 0x1FA1u:
            vm->cpu.ip = 0x1FA1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FA3u; break;
        case 0x1FA3u:
            vm->cpu.ip = 0x1FA3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1FA5u; break;
        case 0x1FA5u:
            vm->cpu.ip = 0x1FA5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1FA7u; break;
        case 0x1FA7u:
            vm->cpu.ip = 0x1FA7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1FA9u; break;
        case 0x1FA9u:
            vm->cpu.ip = 0x1FA9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x1FADu; break;
        case 0x1FADu:
            vm->cpu.ip = 0x1FADu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1FAEu; break;
        case 0x1FAEu:
            vm->cpu.ip = 0x1FAEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FAFu; break;
        case 0x1FAFu:
            vm->cpu.ip = 0x1FAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF7u))));
            pc = 0x1FB3u; break;
        case 0x1FB3u:
            vm->cpu.ip = 0x1FB3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FB5u; break;
        case 0x1FB5u:
            vm->cpu.ip = 0x1FB5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1FB7u; break;
        case 0x1FB7u:
            vm->cpu.ip = 0x1FB7u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1FB9u; break;
        case 0x1FB9u:
            vm->cpu.ip = 0x1FB9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1FBBu; break;
        case 0x1FBBu:
            vm->cpu.ip = 0x1FBBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFBFAu));
            pc = 0x1FBFu; break;
        case 0x1FBFu:
            vm->cpu.ip = 0x1FBFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1FC0u; break;
        case 0x1FC0u:
            vm->cpu.ip = 0x1FC0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FC1u; break;
        case 0x1FC1u:
            vm->cpu.ip = 0x1FC1u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x1FC4u; break;
        case 0x1FC4u:
            vm->cpu.ip = 0x1FC4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FC5u; break;
        case 0x1FC5u:
            vm->cpu.ip = 0x1FC5u;
            st = pr_vm_call_far(vm, 0x1FCAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FCAu:
            vm->cpu.ip = 0x1FCAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x1FCFu; break;
        case 0x1FCFu:
            vm->cpu.ip = 0x1FCFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F99u : 0x1FD1u; break;
        case 0x1FD1u:
            vm->cpu.ip = 0x1FD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1FD3u; break;
        case 0x1FD3u:
            vm->cpu.ip = 0x1FD3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FD4u; break;
        case 0x1FD4u:
            vm->cpu.ip = 0x1FD4u;
            st = pr_vm_call_far(vm, 0x1FD9u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FD9u:
            vm->cpu.ip = 0x1FD9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1FDDu; break;
        case 0x1FDDu:
            vm->cpu.ip = 0x1FDDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x1FDFu; break;
        case 0x1FDFu:
            vm->cpu.ip = 0x1FDFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FE0u; break;
        case 0x1FE0u:
            vm->cpu.ip = 0x1FE0u;
            st = pr_vm_call_far(vm, 0x1FE5u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FE5u:
            vm->cpu.ip = 0x1FE5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1FE9u; break;
        case 0x1FE9u:
            vm->cpu.ip = 0x1FE9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x1FECu; break;
        case 0x1FECu:
            vm->cpu.ip = 0x1FECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FEDu; break;
        case 0x1FEDu:
            vm->cpu.ip = 0x1FEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x1FF0u; break;
        case 0x1FF0u:
            vm->cpu.ip = 0x1FF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FF1u; break;
        case 0x1FF1u:
            vm->cpu.ip = 0x1FF1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x1FF4u; break;
        case 0x1FF4u:
            vm->cpu.ip = 0x1FF4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FF5u; break;
        case 0x1FF5u:
            vm->cpu.ip = 0x1FF5u;
            st = pr_vm_call_far(vm, 0x1FFAu, 0x002Bu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FFAu:
            vm->cpu.ip = 0x1FFAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1FFCu; break;
        case 0x1FFCu:
            vm->cpu.ip = 0x1FFCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2000u; break;
        case 0x2000u:
            vm->cpu.ip = 0x2000u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u), (uint16_t)(vm->cpu.ax));
            pc = 0x2005u; break;
        case 0x2005u:
            vm->cpu.ip = 0x2005u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2009u; break;
        case 0x2009u:
            vm->cpu.ip = 0x2009u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0580u)));
            pc = 0x200Eu; break;
        case 0x200Eu:
            vm->cpu.ip = 0x200Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2012u; break;
        case 0x2012u:
            vm->cpu.ip = 0x2012u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u)));
            pc = 0x2017u; break;
        case 0x2017u:
            vm->cpu.ip = 0x2017u;
            pc = pr_cc_ae(&vm->cpu) ? 0x202Bu : 0x2019u; break;
        case 0x2019u:
            vm->cpu.ip = 0x2019u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x201Du; break;
        case 0x201Du:
            vm->cpu.ip = 0x201Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0580u)));
            pc = 0x2022u; break;
        case 0x2022u:
            vm->cpu.ip = 0x2022u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2026u; break;
        case 0x2026u:
            vm->cpu.ip = 0x2026u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u), (uint16_t)(vm->cpu.ax));
            pc = 0x202Bu; break;
        case 0x202Bu:
            vm->cpu.ip = 0x202Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F81u))));
            pc = 0x202Eu; break;
        case 0x202Eu:
            vm->cpu.ip = 0x202Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x202Fu; break;
        case 0x202Fu:
            vm->cpu.ip = 0x202Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F82u))));
            pc = 0x2032u; break;
        case 0x2032u:
            vm->cpu.ip = 0x2032u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2033u; break;
        case 0x2033u:
            vm->cpu.ip = 0x2033u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2037u; break;
        case 0x2037u:
            vm->cpu.ip = 0x2037u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u))));
            pc = 0x203Cu; break;
        case 0x203Cu:
            vm->cpu.ip = 0x203Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x203Du; break;
        case 0x203Du:
            vm->cpu.ip = 0x203Du;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x2040u; break;
        case 0x2040u:
            vm->cpu.ip = 0x2040u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2041u; break;
        case 0x2041u:
            vm->cpu.ip = 0x2041u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2042u; break;
        case 0x2042u:
            vm->cpu.ip = 0x2042u;
            st = pr_vm_call_far(vm, 0x2047u, 0x002Bu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2047u:
            vm->cpu.ip = 0x2047u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x204Cu; break;
        case 0x204Cu:
            vm->cpu.ip = 0x204Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x2055u : 0x204Eu; break;
        case 0x204Eu:
            vm->cpu.ip = 0x204Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2053u; break;
        case 0x2053u:
            vm->cpu.ip = 0x2053u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2059u : 0x2055u; break;
        case 0x2055u:
            vm->cpu.ip = 0x2055u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2057u; break;
        case 0x2057u:
            vm->cpu.ip = 0x2057u;
            pc = 0x205Bu; break;
        case 0x2059u:
            vm->cpu.ip = 0x2059u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x205Bu; break;
        case 0x205Bu:
            vm->cpu.ip = 0x205Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF2u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x205Fu; break;
        case 0x205Fu:
            vm->cpu.ip = 0x205Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF3u), (uint8_t)(0x01u));
            pc = 0x2064u; break;
        case 0x2064u:
            vm->cpu.ip = 0x2064u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF4u), (uint8_t)(0x00u));
            pc = 0x2069u; break;
        case 0x2069u:
            vm->cpu.ip = 0x2069u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E24u), (uint8_t)(0x01u));
            pc = 0x206Eu; break;
        case 0x206Eu:
            vm->cpu.ip = 0x206Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E25u), (uint8_t)(0x11u));
            pc = 0x2073u; break;
        case 0x2073u:
            vm->cpu.ip = 0x2073u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2077u; break;
        case 0x2077u:
            vm->cpu.ip = 0x2077u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u)));
            pc = 0x207Cu; break;
        case 0x207Cu:
            vm->cpu.ip = 0x207Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0000u);
            pc = 0x207Fu; break;
        case 0x207Fu:
            vm->cpu.ip = 0x207Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x20BCu : 0x2081u; break;
        case 0x2081u:
            vm->cpu.ip = 0x2081u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC5u), (uint8_t)(0x01u));
            pc = 0x2086u; break;
        case 0x2086u:
            vm->cpu.ip = 0x2086u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC5u))));
            pc = 0x208Au; break;
        case 0x208Au:
            vm->cpu.ip = 0x208Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x208Cu; break;
        case 0x208Cu:
            vm->cpu.ip = 0x208Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x208Eu; break;
        case 0x208Eu:
            vm->cpu.ip = 0x208Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x2090u; break;
        case 0x2090u:
            vm->cpu.ip = 0x2090u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2092u; break;
        case 0x2092u:
            vm->cpu.ip = 0x2092u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFBFAu));
            pc = 0x2096u; break;
        case 0x2096u:
            vm->cpu.ip = 0x2096u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2097u; break;
        case 0x2097u:
            vm->cpu.ip = 0x2097u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2098u; break;
        case 0x2098u:
            vm->cpu.ip = 0x2098u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFAu));
            pc = 0x209Cu; break;
        case 0x209Cu:
            vm->cpu.ip = 0x209Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x209Du; break;
        case 0x209Du:
            vm->cpu.ip = 0x209Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x209Eu; break;
        case 0x209Eu:
            vm->cpu.ip = 0x209Eu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x20A1u; break;
        case 0x20A1u:
            vm->cpu.ip = 0x20A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20A2u; break;
        case 0x20A2u:
            vm->cpu.ip = 0x20A2u;
            st = pr_vm_call_far(vm, 0x20A7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20A7u:
            vm->cpu.ip = 0x20A7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBC5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x20ABu; break;
        case 0x20ABu:
            vm->cpu.ip = 0x20ABu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x20B0u; break;
        case 0x20B0u:
            vm->cpu.ip = 0x20B0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x20B9u : 0x20B2u; break;
        case 0x20B2u:
            vm->cpu.ip = 0x20B2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBC5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x20B7u; break;
        case 0x20B7u:
            vm->cpu.ip = 0x20B7u;
            pc = pr_cc_be(&vm->cpu) ? 0x2086u : 0x20B9u; break;
        case 0x20B9u:
            vm->cpu.ip = 0x20B9u;
            pc = 0x2150u; break;
        case 0x20BCu:
            vm->cpu.ip = 0x20BCu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0001u);
            pc = 0x20BFu; break;
        case 0x20BFu:
            vm->cpu.ip = 0x20BFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2107u : 0x20C1u; break;
        case 0x20C1u:
            vm->cpu.ip = 0x20C1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC5u), (uint8_t)(0x02u));
            pc = 0x20C6u; break;
        case 0x20C6u:
            vm->cpu.ip = 0x20C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC5u))));
            pc = 0x20CAu; break;
        case 0x20CAu:
            vm->cpu.ip = 0x20CAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x20CCu; break;
        case 0x20CCu:
            vm->cpu.ip = 0x20CCu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x20CEu; break;
        case 0x20CEu:
            vm->cpu.ip = 0x20CEu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x20D0u; break;
        case 0x20D0u:
            vm->cpu.ip = 0x20D0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x20D2u; break;
        case 0x20D2u:
            vm->cpu.ip = 0x20D2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFBFAu));
            pc = 0x20D6u; break;
        case 0x20D6u:
            vm->cpu.ip = 0x20D6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20D7u; break;
        case 0x20D7u:
            vm->cpu.ip = 0x20D7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20D8u; break;
        case 0x20D8u:
            vm->cpu.ip = 0x20D8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFAu));
            pc = 0x20DCu; break;
        case 0x20DCu:
            vm->cpu.ip = 0x20DCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20DDu; break;
        case 0x20DDu:
            vm->cpu.ip = 0x20DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20DEu; break;
        case 0x20DEu:
            vm->cpu.ip = 0x20DEu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x20E1u; break;
        case 0x20E1u:
            vm->cpu.ip = 0x20E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20E2u; break;
        case 0x20E2u:
            vm->cpu.ip = 0x20E2u;
            st = pr_vm_call_far(vm, 0x20E7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20E7u:
            vm->cpu.ip = 0x20E7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBC5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x20EBu; break;
        case 0x20EBu:
            vm->cpu.ip = 0x20EBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBC5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x20F0u; break;
        case 0x20F0u:
            vm->cpu.ip = 0x20F0u;
            pc = pr_cc_be(&vm->cpu) ? 0x20F7u : 0x20F2u; break;
        case 0x20F2u:
            vm->cpu.ip = 0x20F2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC5u), (uint8_t)(0x01u));
            pc = 0x20F7u; break;
        case 0x20F7u:
            vm->cpu.ip = 0x20F7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x20FCu; break;
        case 0x20FCu:
            vm->cpu.ip = 0x20FCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2105u : 0x20FEu; break;
        case 0x20FEu:
            vm->cpu.ip = 0x20FEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBC5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x2103u; break;
        case 0x2103u:
            vm->cpu.ip = 0x2103u;
            pc = pr_cc_ne(&vm->cpu) ? 0x20C6u : 0x2105u; break;
        case 0x2105u:
            vm->cpu.ip = 0x2105u;
            pc = 0x2150u; break;
        case 0x2107u:
            vm->cpu.ip = 0x2107u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0002u);
            pc = 0x210Au; break;
        case 0x210Au:
            vm->cpu.ip = 0x210Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2150u : 0x210Cu; break;
        case 0x210Cu:
            vm->cpu.ip = 0x210Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC5u), (uint8_t)(0x03u));
            pc = 0x2111u; break;
        case 0x2111u:
            vm->cpu.ip = 0x2111u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC5u))));
            pc = 0x2115u; break;
        case 0x2115u:
            vm->cpu.ip = 0x2115u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2117u; break;
        case 0x2117u:
            vm->cpu.ip = 0x2117u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2119u; break;
        case 0x2119u:
            vm->cpu.ip = 0x2119u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x211Bu; break;
        case 0x211Bu:
            vm->cpu.ip = 0x211Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x211Du; break;
        case 0x211Du:
            vm->cpu.ip = 0x211Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFBFAu));
            pc = 0x2121u; break;
        case 0x2121u:
            vm->cpu.ip = 0x2121u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2122u; break;
        case 0x2122u:
            vm->cpu.ip = 0x2122u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2123u; break;
        case 0x2123u:
            vm->cpu.ip = 0x2123u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFAu));
            pc = 0x2127u; break;
        case 0x2127u:
            vm->cpu.ip = 0x2127u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2128u; break;
        case 0x2128u:
            vm->cpu.ip = 0x2128u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2129u; break;
        case 0x2129u:
            vm->cpu.ip = 0x2129u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x212Cu; break;
        case 0x212Cu:
            vm->cpu.ip = 0x212Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x212Du; break;
        case 0x212Du:
            vm->cpu.ip = 0x212Du;
            st = pr_vm_call_far(vm, 0x2132u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2132u:
            vm->cpu.ip = 0x2132u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBC5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2136u; break;
        case 0x2136u:
            vm->cpu.ip = 0x2136u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBC5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x213Bu; break;
        case 0x213Bu:
            vm->cpu.ip = 0x213Bu;
            pc = pr_cc_be(&vm->cpu) ? 0x2142u : 0x213Du; break;
        case 0x213Du:
            vm->cpu.ip = 0x213Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC5u), (uint8_t)(0x01u));
            pc = 0x2142u; break;
        case 0x2142u:
            vm->cpu.ip = 0x2142u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2147u; break;
        case 0x2147u:
            vm->cpu.ip = 0x2147u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2150u : 0x2149u; break;
        case 0x2149u:
            vm->cpu.ip = 0x2149u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBC5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x214Eu; break;
        case 0x214Eu:
            vm->cpu.ip = 0x214Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2111u : 0x2150u; break;
        case 0x2150u:
            vm->cpu.ip = 0x2150u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2155u; break;
        case 0x2155u:
            vm->cpu.ip = 0x2155u;
            pc = pr_cc_ne(&vm->cpu) ? 0x215Cu : 0x2157u; break;
        case 0x2157u:
            vm->cpu.ip = 0x2157u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF3u), (uint8_t)(0x00u));
            pc = 0x215Cu; break;
        case 0x215Cu:
            vm->cpu.ip = 0x215Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x215Eu; break;
        case 0x215Eu:
            vm->cpu.ip = 0x215Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x215Fu; break;
        case 0x215Fu:
            vm->cpu.ip = 0x215Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x2161u; break;
        case 0x2161u:
            vm->cpu.ip = 0x2161u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2162u; break;
        case 0x2162u:
            vm->cpu.ip = 0x2162u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2164u; break;
        case 0x2164u:
            vm->cpu.ip = 0x2164u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2165u; break;
        case 0x2165u:
            vm->cpu.ip = 0x2165u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x2167u; break;
        case 0x2167u:
            vm->cpu.ip = 0x2167u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2168u; break;
        case 0x2168u:
            vm->cpu.ip = 0x2168u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x216Au; break;
        case 0x216Au:
            vm->cpu.ip = 0x216Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x216Bu; break;
        case 0x216Bu:
            vm->cpu.ip = 0x216Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF3u))));
            pc = 0x216Fu; break;
        case 0x216Fu:
            vm->cpu.ip = 0x216Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2170u; break;
        case 0x2170u:
            vm->cpu.ip = 0x2170u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFAu));
            pc = 0x2174u; break;
        case 0x2174u:
            vm->cpu.ip = 0x2174u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2175u; break;
        case 0x2175u:
            vm->cpu.ip = 0x2175u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2176u; break;
        case 0x2176u:
            vm->cpu.ip = 0x2176u;
            st = pr_vm_call_far(vm, 0x217Bu, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x217Bu:
            vm->cpu.ip = 0x217Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x217Fu; break;
        case 0x217Fu:
            vm->cpu.ip = 0x217Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2185u; break;
        case 0x2185u:
            vm->cpu.ip = 0x2185u;
            pc = pr_cc_e(&vm->cpu) ? 0x2193u : 0x2187u; break;
        case 0x2187u:
            vm->cpu.ip = 0x2187u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x218Bu; break;
        case 0x218Bu:
            vm->cpu.ip = 0x218Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2191u; break;
        case 0x2191u:
            vm->cpu.ip = 0x2191u;
            pc = pr_cc_ne(&vm->cpu) ? 0x21A9u : 0x2193u; break;
        case 0x2193u:
            vm->cpu.ip = 0x2193u;
            vm->cpu.di = (uint16_t)(0x1E9Bu);
            pc = 0x2196u; break;
        case 0x2196u:
            vm->cpu.ip = 0x2196u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2197u; break;
        case 0x2197u:
            vm->cpu.ip = 0x2197u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2198u; break;
        case 0x2198u:
            vm->cpu.ip = 0x2198u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBC9u));
            pc = 0x219Cu; break;
        case 0x219Cu:
            vm->cpu.ip = 0x219Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x219Du; break;
        case 0x219Du:
            vm->cpu.ip = 0x219Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x219Eu; break;
        case 0x219Eu:
            vm->cpu.ip = 0x219Eu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x21A1u; break;
        case 0x21A1u:
            vm->cpu.ip = 0x21A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21A2u; break;
        case 0x21A2u:
            vm->cpu.ip = 0x21A2u;
            st = pr_vm_call_far(vm, 0x21A7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21A7u:
            vm->cpu.ip = 0x21A7u;
            pc = 0x21BDu; break;
        case 0x21A9u:
            vm->cpu.ip = 0x21A9u;
            vm->cpu.di = (uint16_t)(0x1EB7u);
            pc = 0x21ACu; break;
        case 0x21ACu:
            vm->cpu.ip = 0x21ACu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x21ADu; break;
        case 0x21ADu:
            vm->cpu.ip = 0x21ADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21AEu; break;
        case 0x21AEu:
            vm->cpu.ip = 0x21AEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBC9u));
            pc = 0x21B2u; break;
        case 0x21B2u:
            vm->cpu.ip = 0x21B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21B3u; break;
        case 0x21B3u:
            vm->cpu.ip = 0x21B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21B4u; break;
        case 0x21B4u:
            vm->cpu.ip = 0x21B4u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x21B7u; break;
        case 0x21B7u:
            vm->cpu.ip = 0x21B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21B8u; break;
        case 0x21B8u:
            vm->cpu.ip = 0x21B8u;
            st = pr_vm_call_far(vm, 0x21BDu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21BDu:
            vm->cpu.ip = 0x21BDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBC7u));
            pc = 0x21C1u; break;
        case 0x21C1u:
            vm->cpu.ip = 0x21C1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21C2u; break;
        case 0x21C2u:
            vm->cpu.ip = 0x21C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21C3u; break;
        case 0x21C3u:
            vm->cpu.ip = 0x21C3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBC9u));
            pc = 0x21C7u; break;
        case 0x21C7u:
            vm->cpu.ip = 0x21C7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x21C8u; break;
        case 0x21C8u:
            vm->cpu.ip = 0x21C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x21C9u; break;
        case 0x21C9u:
            vm->cpu.ip = 0x21C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x21CBu; break;
        case 0x21CBu:
            vm->cpu.ip = 0x21CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21CCu; break;
        case 0x21CCu:
            vm->cpu.ip = 0x21CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x21CEu; break;
        case 0x21CEu:
            vm->cpu.ip = 0x21CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21CFu; break;
        case 0x21CFu:
            vm->cpu.ip = 0x21CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x21D1u; break;
        case 0x21D1u:
            vm->cpu.ip = 0x21D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21D2u; break;
        case 0x21D2u:
            vm->cpu.ip = 0x21D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x21D4u; break;
        case 0x21D4u:
            vm->cpu.ip = 0x21D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21D5u; break;
        case 0x21D5u:
            vm->cpu.ip = 0x21D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF2u))));
            pc = 0x21D9u; break;
        case 0x21D9u:
            vm->cpu.ip = 0x21D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x21DAu; break;
        case 0x21DAu:
            vm->cpu.ip = 0x21DAu;
            st = pr_vm_call_far(vm, 0x21DFu, 0x002Bu, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x21DFu:
            vm->cpu.ip = 0x21DFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x21E2u; break;
        case 0x21E2u:
            vm->cpu.ip = 0x21E2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x21E6u; break;
        case 0x21E6u:
            vm->cpu.ip = 0x21E6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x21ECu; break;
        case 0x21ECu:
            vm->cpu.ip = 0x21ECu;
            pc = pr_cc_e(&vm->cpu) ? 0x21FAu : 0x21EEu; break;
        case 0x21EEu:
            vm->cpu.ip = 0x21EEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x21F2u; break;
        case 0x21F2u:
            vm->cpu.ip = 0x21F2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x21F8u; break;
        case 0x21F8u:
            vm->cpu.ip = 0x21F8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2204u : 0x21FAu; break;
        case 0x21FAu:
            vm->cpu.ip = 0x21FAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x21FEu; break;
        case 0x21FEu:
            vm->cpu.ip = 0x21FEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2204u : 0x2200u; break;
        case 0x2200u:
            vm->cpu.ip = 0x2200u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x04u));
            pc = 0x2204u; break;
        case 0x2204u:
            vm->cpu.ip = 0x2204u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2207u; break;
        case 0x2207u:
            vm->cpu.ip = 0x2207u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2209u; break;
        case 0x2209u:
            vm->cpu.ip = 0x2209u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x220Bu; break;
        case 0x220Bu:
            vm->cpu.ip = 0x220Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFFAu))));
            pc = 0x220Eu; break;
        case 0x220Eu:
            vm->cpu.ip = 0x220Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2212u; break;
        case 0x2212u:
            vm->cpu.ip = 0x2212u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC6u))));
            pc = 0x2216u; break;
        case 0x2216u:
            vm->cpu.ip = 0x2216u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x2218u; break;
        case 0x2218u:
            vm->cpu.ip = 0x2218u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2258u : 0x221Au; break;
        case 0x221Au:
            vm->cpu.ip = 0x221Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x221Eu; break;
        case 0x221Eu:
            vm->cpu.ip = 0x221Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x222Fu : 0x2220u; break;
        case 0x2220u:
            vm->cpu.ip = 0x2220u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x2224u; break;
        case 0x2224u:
            vm->cpu.ip = 0x2224u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x2227u; break;
        case 0x2227u:
            vm->cpu.ip = 0x2227u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2228u; break;
        case 0x2228u:
            vm->cpu.ip = 0x2228u;
            st = pr_vm_call_far(vm, 0x222Du, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x222Du:
            vm->cpu.ip = 0x222Du;
            pc = 0x2255u; break;
        case 0x222Fu:
            vm->cpu.ip = 0x222Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF5u))));
            pc = 0x2233u; break;
        case 0x2233u:
            vm->cpu.ip = 0x2233u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF9u)));
            pc = 0x2237u; break;
        case 0x2237u:
            vm->cpu.ip = 0x2237u;
            pc = pr_cc_b(&vm->cpu) ? 0x2248u : 0x2239u; break;
        case 0x2239u:
            vm->cpu.ip = 0x2239u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x223Du; break;
        case 0x223Du:
            vm->cpu.ip = 0x223Du;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x2240u; break;
        case 0x2240u:
            vm->cpu.ip = 0x2240u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2241u; break;
        case 0x2241u:
            vm->cpu.ip = 0x2241u;
            st = pr_vm_call_far(vm, 0x2246u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2246u:
            vm->cpu.ip = 0x2246u;
            pc = 0x2255u; break;
        case 0x2248u:
            vm->cpu.ip = 0x2248u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x224Cu; break;
        case 0x224Cu:
            vm->cpu.ip = 0x224Cu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x224Fu; break;
        case 0x224Fu:
            vm->cpu.ip = 0x224Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2250u; break;
        case 0x2250u:
            vm->cpu.ip = 0x2250u;
            st = pr_vm_call_far(vm, 0x2255u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2255u:
            vm->cpu.ip = 0x2255u;
            pc = 0x257Fu; break;
        case 0x2258u:
            vm->cpu.ip = 0x2258u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x225Au; break;
        case 0x225Au:
            vm->cpu.ip = 0x225Au;
            pc = pr_cc_e(&vm->cpu) ? 0x225Fu : 0x225Cu; break;
        case 0x225Cu:
            vm->cpu.ip = 0x225Cu;
            pc = 0x236Eu; break;
        case 0x225Fu:
            vm->cpu.ip = 0x225Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2262u; break;
        case 0x2262u:
            vm->cpu.ip = 0x2262u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x2264u; break;
        case 0x2264u:
            vm->cpu.ip = 0x2264u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2276u : 0x2266u; break;
        case 0x2266u:
            vm->cpu.ip = 0x2266u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x226Au; break;
        case 0x226Au:
            vm->cpu.ip = 0x226Au;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x226Du; break;
        case 0x226Du:
            vm->cpu.ip = 0x226Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x226Eu; break;
        case 0x226Eu:
            vm->cpu.ip = 0x226Eu;
            st = pr_vm_call_far(vm, 0x2273u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2273u:
            vm->cpu.ip = 0x2273u;
            pc = 0x236Bu; break;
        case 0x2276u:
            vm->cpu.ip = 0x2276u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x2278u; break;
        case 0x2278u:
            vm->cpu.ip = 0x2278u;
            pc = pr_cc_ne(&vm->cpu) ? 0x22A9u : 0x227Au; break;
        case 0x227Au:
            vm->cpu.ip = 0x227Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF4u), (uint8_t)(0x01u));
            pc = 0x227Fu; break;
        case 0x227Fu:
            vm->cpu.ip = 0x227Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2281u; break;
        case 0x2281u:
            vm->cpu.ip = 0x2281u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2282u; break;
        case 0x2282u:
            vm->cpu.ip = 0x2282u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x2284u; break;
        case 0x2284u:
            vm->cpu.ip = 0x2284u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2285u; break;
        case 0x2285u:
            vm->cpu.ip = 0x2285u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2287u; break;
        case 0x2287u:
            vm->cpu.ip = 0x2287u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2288u; break;
        case 0x2288u:
            vm->cpu.ip = 0x2288u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x228Au; break;
        case 0x228Au:
            vm->cpu.ip = 0x228Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x228Bu; break;
        case 0x228Bu:
            vm->cpu.ip = 0x228Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x228Du; break;
        case 0x228Du:
            vm->cpu.ip = 0x228Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x228Eu; break;
        case 0x228Eu:
            vm->cpu.ip = 0x228Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2290u; break;
        case 0x2290u:
            vm->cpu.ip = 0x2290u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2291u; break;
        case 0x2291u:
            vm->cpu.ip = 0x2291u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBB2u));
            pc = 0x2295u; break;
        case 0x2295u:
            vm->cpu.ip = 0x2295u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2296u; break;
        case 0x2296u:
            vm->cpu.ip = 0x2296u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2297u; break;
        case 0x2297u:
            vm->cpu.ip = 0x2297u;
            vm->cpu.di = (uint16_t)(0x1ED4u);
            pc = 0x229Au; break;
        case 0x229Au:
            vm->cpu.ip = 0x229Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x229Bu; break;
        case 0x229Bu:
            vm->cpu.ip = 0x229Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x229Cu; break;
        case 0x229Cu:
            vm->cpu.ip = 0x229Cu;
            st = pr_vm_call_far(vm, 0x22A1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22A1u:
            vm->cpu.ip = 0x22A1u;
            st = pr_vm_call_far(vm, 0x22A6u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22A6u:
            vm->cpu.ip = 0x22A6u;
            pc = 0x236Bu; break;
        case 0x22A9u:
            vm->cpu.ip = 0x22A9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x22ABu; break;
        case 0x22ABu:
            vm->cpu.ip = 0x22ABu;
            pc = pr_cc_ne(&vm->cpu) ? 0x22BDu : 0x22ADu; break;
        case 0x22ADu:
            vm->cpu.ip = 0x22ADu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x22B1u; break;
        case 0x22B1u:
            vm->cpu.ip = 0x22B1u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x22B4u; break;
        case 0x22B4u:
            vm->cpu.ip = 0x22B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22B5u; break;
        case 0x22B5u:
            vm->cpu.ip = 0x22B5u;
            st = pr_vm_call_far(vm, 0x22BAu, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22BAu:
            vm->cpu.ip = 0x22BAu;
            pc = 0x236Bu; break;
        case 0x22BDu:
            vm->cpu.ip = 0x22BDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x22BFu; break;
        case 0x22BFu:
            vm->cpu.ip = 0x22BFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2322u : 0x22C1u; break;
        case 0x22C1u:
            vm->cpu.ip = 0x22C1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x22C5u; break;
        case 0x22C5u:
            vm->cpu.ip = 0x22C5u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x22CBu; break;
        case 0x22CBu:
            vm->cpu.ip = 0x22CBu;
            pc = pr_cc_e(&vm->cpu) ? 0x22F4u : 0x22CDu; break;
        case 0x22CDu:
            vm->cpu.ip = 0x22CDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x22D1u; break;
        case 0x22D1u:
            vm->cpu.ip = 0x22D1u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x22D6u; break;
        case 0x22D6u:
            vm->cpu.ip = 0x22D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F81u))));
            pc = 0x22D9u; break;
        case 0x22D9u:
            vm->cpu.ip = 0x22D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22DAu; break;
        case 0x22DAu:
            vm->cpu.ip = 0x22DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F82u))));
            pc = 0x22DDu; break;
        case 0x22DDu:
            vm->cpu.ip = 0x22DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22DEu; break;
        case 0x22DEu:
            vm->cpu.ip = 0x22DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x22E2u; break;
        case 0x22E2u:
            vm->cpu.ip = 0x22E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u))));
            pc = 0x22E7u; break;
        case 0x22E7u:
            vm->cpu.ip = 0x22E7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22E8u; break;
        case 0x22E8u:
            vm->cpu.ip = 0x22E8u;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x22EBu; break;
        case 0x22EBu:
            vm->cpu.ip = 0x22EBu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x22ECu; break;
        case 0x22ECu:
            vm->cpu.ip = 0x22ECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22EDu; break;
        case 0x22EDu:
            vm->cpu.ip = 0x22EDu;
            st = pr_vm_call_far(vm, 0x22F2u, 0x002Bu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22F2u:
            vm->cpu.ip = 0x22F2u;
            pc = 0x231Bu; break;
        case 0x22F4u:
            vm->cpu.ip = 0x22F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x22F6u; break;
        case 0x22F6u:
            vm->cpu.ip = 0x22F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22F7u; break;
        case 0x22F7u:
            vm->cpu.ip = 0x22F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x22F9u; break;
        case 0x22F9u:
            vm->cpu.ip = 0x22F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22FAu; break;
        case 0x22FAu:
            vm->cpu.ip = 0x22FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x22FCu; break;
        case 0x22FCu:
            vm->cpu.ip = 0x22FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22FDu; break;
        case 0x22FDu:
            vm->cpu.ip = 0x22FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x22FFu; break;
        case 0x22FFu:
            vm->cpu.ip = 0x22FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2300u; break;
        case 0x2300u:
            vm->cpu.ip = 0x2300u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2302u; break;
        case 0x2302u:
            vm->cpu.ip = 0x2302u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2303u; break;
        case 0x2303u:
            vm->cpu.ip = 0x2303u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2305u; break;
        case 0x2305u:
            vm->cpu.ip = 0x2305u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2306u; break;
        case 0x2306u:
            vm->cpu.ip = 0x2306u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBB2u));
            pc = 0x230Au; break;
        case 0x230Au:
            vm->cpu.ip = 0x230Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x230Bu; break;
        case 0x230Bu:
            vm->cpu.ip = 0x230Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x230Cu; break;
        case 0x230Cu:
            vm->cpu.ip = 0x230Cu;
            vm->cpu.di = (uint16_t)(0x1ED4u);
            pc = 0x230Fu; break;
        case 0x230Fu:
            vm->cpu.ip = 0x230Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2310u; break;
        case 0x2310u:
            vm->cpu.ip = 0x2310u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2311u; break;
        case 0x2311u:
            vm->cpu.ip = 0x2311u;
            st = pr_vm_call_far(vm, 0x2316u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2316u:
            vm->cpu.ip = 0x2316u;
            st = pr_vm_call_far(vm, 0x231Bu, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x231Bu:
            vm->cpu.ip = 0x231Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF4u), (uint8_t)(0x01u));
            pc = 0x2320u; break;
        case 0x2320u:
            vm->cpu.ip = 0x2320u;
            pc = 0x236Bu; break;
        case 0x2322u:
            vm->cpu.ip = 0x2322u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x2324u; break;
        case 0x2324u:
            vm->cpu.ip = 0x2324u;
            pc = pr_cc_ne(&vm->cpu) ? 0x236Bu : 0x2326u; break;
        case 0x2326u:
            vm->cpu.ip = 0x2326u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x232Au; break;
        case 0x232Au:
            vm->cpu.ip = 0x232Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2330u; break;
        case 0x2330u:
            vm->cpu.ip = 0x2330u;
            pc = pr_cc_a(&vm->cpu) ? 0x2341u : 0x2332u; break;
        case 0x2332u:
            vm->cpu.ip = 0x2332u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x2336u; break;
        case 0x2336u:
            vm->cpu.ip = 0x2336u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x2339u; break;
        case 0x2339u:
            vm->cpu.ip = 0x2339u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x233Au; break;
        case 0x233Au:
            vm->cpu.ip = 0x233Au;
            st = pr_vm_call_far(vm, 0x233Fu, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x233Fu:
            vm->cpu.ip = 0x233Fu;
            pc = 0x236Bu; break;
        case 0x2341u:
            vm->cpu.ip = 0x2341u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2345u; break;
        case 0x2345u:
            vm->cpu.ip = 0x2345u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x234Au; break;
        case 0x234Au:
            vm->cpu.ip = 0x234Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F81u))));
            pc = 0x234Du; break;
        case 0x234Du:
            vm->cpu.ip = 0x234Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x234Eu; break;
        case 0x234Eu:
            vm->cpu.ip = 0x234Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F82u))));
            pc = 0x2351u; break;
        case 0x2351u:
            vm->cpu.ip = 0x2351u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2352u; break;
        case 0x2352u:
            vm->cpu.ip = 0x2352u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2356u; break;
        case 0x2356u:
            vm->cpu.ip = 0x2356u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u))));
            pc = 0x235Bu; break;
        case 0x235Bu:
            vm->cpu.ip = 0x235Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x235Cu; break;
        case 0x235Cu:
            vm->cpu.ip = 0x235Cu;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x235Fu; break;
        case 0x235Fu:
            vm->cpu.ip = 0x235Fu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2360u; break;
        case 0x2360u:
            vm->cpu.ip = 0x2360u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2361u; break;
        case 0x2361u:
            vm->cpu.ip = 0x2361u;
            st = pr_vm_call_far(vm, 0x2366u, 0x002Bu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2366u:
            vm->cpu.ip = 0x2366u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF4u), (uint8_t)(0x01u));
            pc = 0x236Bu; break;
        case 0x236Bu:
            vm->cpu.ip = 0x236Bu;
            pc = 0x257Fu; break;
        case 0x236Eu:
            vm->cpu.ip = 0x236Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x2370u; break;
        case 0x2370u:
            vm->cpu.ip = 0x2370u;
            pc = pr_cc_e(&vm->cpu) ? 0x2375u : 0x2372u; break;
        case 0x2372u:
            vm->cpu.ip = 0x2372u;
            pc = 0x241Cu; break;
        case 0x2375u:
            vm->cpu.ip = 0x2375u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2378u; break;
        case 0x2378u:
            vm->cpu.ip = 0x2378u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x237Au; break;
        case 0x237Au:
            vm->cpu.ip = 0x237Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x23D4u : 0x237Cu; break;
        case 0x237Cu:
            vm->cpu.ip = 0x237Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF8u))));
            pc = 0x2380u; break;
        case 0x2380u:
            vm->cpu.ip = 0x2380u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF6u)));
            pc = 0x2384u; break;
        case 0x2384u:
            vm->cpu.ip = 0x2384u;
            pc = pr_cc_be(&vm->cpu) ? 0x23C5u : 0x2386u; break;
        case 0x2386u:
            vm->cpu.ip = 0x2386u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x238Au; break;
        case 0x238Au:
            vm->cpu.ip = 0x238Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x238Cu; break;
        case 0x238Cu:
            vm->cpu.ip = 0x238Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x238Du; break;
        case 0x238Du:
            vm->cpu.ip = 0x238Du;
            st = pr_vm_call_far(vm, 0x2392u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2392u:
            vm->cpu.ip = 0x2392u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E24u), (uint8_t)(0x01u));
            pc = 0x2397u; break;
        case 0x2397u:
            vm->cpu.ip = 0x2397u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E25u), (uint8_t)(0x11u));
            pc = 0x239Cu; break;
        case 0x239Cu:
            vm->cpu.ip = 0x239Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x239Eu; break;
        case 0x239Eu:
            vm->cpu.ip = 0x239Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x239Fu; break;
        case 0x239Fu:
            vm->cpu.ip = 0x239Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x23A1u; break;
        case 0x23A1u:
            vm->cpu.ip = 0x23A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23A2u; break;
        case 0x23A2u:
            vm->cpu.ip = 0x23A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x23A4u; break;
        case 0x23A4u:
            vm->cpu.ip = 0x23A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23A5u; break;
        case 0x23A5u:
            vm->cpu.ip = 0x23A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x23A7u; break;
        case 0x23A7u:
            vm->cpu.ip = 0x23A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23A8u; break;
        case 0x23A8u:
            vm->cpu.ip = 0x23A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x23AAu; break;
        case 0x23AAu:
            vm->cpu.ip = 0x23AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23ABu; break;
        case 0x23ABu:
            vm->cpu.ip = 0x23ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x23ADu; break;
        case 0x23ADu:
            vm->cpu.ip = 0x23ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23AEu; break;
        case 0x23AEu:
            vm->cpu.ip = 0x23AEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBB0u));
            pc = 0x23B2u; break;
        case 0x23B2u:
            vm->cpu.ip = 0x23B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x23B3u; break;
        case 0x23B3u:
            vm->cpu.ip = 0x23B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x23B4u; break;
        case 0x23B4u:
            vm->cpu.ip = 0x23B4u;
            vm->cpu.di = (uint16_t)(0x1EE5u);
            pc = 0x23B7u; break;
        case 0x23B7u:
            vm->cpu.ip = 0x23B7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x23B8u; break;
        case 0x23B8u:
            vm->cpu.ip = 0x23B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x23B9u; break;
        case 0x23B9u:
            vm->cpu.ip = 0x23B9u;
            st = pr_vm_call_far(vm, 0x23BEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23BEu:
            vm->cpu.ip = 0x23BEu;
            st = pr_vm_call_far(vm, 0x23C3u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23C3u:
            vm->cpu.ip = 0x23C3u;
            pc = 0x23D2u; break;
        case 0x23C5u:
            vm->cpu.ip = 0x23C5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x23C9u; break;
        case 0x23C9u:
            vm->cpu.ip = 0x23C9u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x23CCu; break;
        case 0x23CCu:
            vm->cpu.ip = 0x23CCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23CDu; break;
        case 0x23CDu:
            vm->cpu.ip = 0x23CDu;
            st = pr_vm_call_far(vm, 0x23D2u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23D2u:
            vm->cpu.ip = 0x23D2u;
            pc = 0x2419u; break;
        case 0x23D4u:
            vm->cpu.ip = 0x23D4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x23D6u; break;
        case 0x23D6u:
            vm->cpu.ip = 0x23D6u;
            pc = pr_cc_b(&vm->cpu) ? 0x2419u : 0x23D8u; break;
        case 0x23D8u:
            vm->cpu.ip = 0x23D8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x23DAu; break;
        case 0x23DAu:
            vm->cpu.ip = 0x23DAu;
            pc = pr_cc_a(&vm->cpu) ? 0x2419u : 0x23DCu; break;
        case 0x23DCu:
            vm->cpu.ip = 0x23DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x23E0u; break;
        case 0x23E0u:
            vm->cpu.ip = 0x23E0u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x23E2u; break;
        case 0x23E2u:
            vm->cpu.ip = 0x23E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23E3u; break;
        case 0x23E3u:
            vm->cpu.ip = 0x23E3u;
            st = pr_vm_call_far(vm, 0x23E8u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23E8u:
            vm->cpu.ip = 0x23E8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E24u), (uint8_t)(0x01u));
            pc = 0x23EDu; break;
        case 0x23EDu:
            vm->cpu.ip = 0x23EDu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E25u), (uint8_t)(0x11u));
            pc = 0x23F2u; break;
        case 0x23F2u:
            vm->cpu.ip = 0x23F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x23F4u; break;
        case 0x23F4u:
            vm->cpu.ip = 0x23F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23F5u; break;
        case 0x23F5u:
            vm->cpu.ip = 0x23F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x23F7u; break;
        case 0x23F7u:
            vm->cpu.ip = 0x23F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23F8u; break;
        case 0x23F8u:
            vm->cpu.ip = 0x23F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x23FAu; break;
        case 0x23FAu:
            vm->cpu.ip = 0x23FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23FBu; break;
        case 0x23FBu:
            vm->cpu.ip = 0x23FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x23FDu; break;
        case 0x23FDu:
            vm->cpu.ip = 0x23FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x23FEu; break;
        case 0x23FEu:
            vm->cpu.ip = 0x23FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2400u; break;
        case 0x2400u:
            vm->cpu.ip = 0x2400u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2401u; break;
        case 0x2401u:
            vm->cpu.ip = 0x2401u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2403u; break;
        case 0x2403u:
            vm->cpu.ip = 0x2403u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2404u; break;
        case 0x2404u:
            vm->cpu.ip = 0x2404u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBB0u));
            pc = 0x2408u; break;
        case 0x2408u:
            vm->cpu.ip = 0x2408u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2409u; break;
        case 0x2409u:
            vm->cpu.ip = 0x2409u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x240Au; break;
        case 0x240Au:
            vm->cpu.ip = 0x240Au;
            vm->cpu.di = (uint16_t)(0x1EE5u);
            pc = 0x240Du; break;
        case 0x240Du:
            vm->cpu.ip = 0x240Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x240Eu; break;
        case 0x240Eu:
            vm->cpu.ip = 0x240Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x240Fu; break;
        case 0x240Fu:
            vm->cpu.ip = 0x240Fu;
            st = pr_vm_call_far(vm, 0x2414u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2414u:
            vm->cpu.ip = 0x2414u;
            st = pr_vm_call_far(vm, 0x2419u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2419u:
            vm->cpu.ip = 0x2419u;
            pc = 0x257Fu; break;
        case 0x241Cu:
            vm->cpu.ip = 0x241Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x241Eu; break;
        case 0x241Eu:
            vm->cpu.ip = 0x241Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x2423u : 0x2420u; break;
        case 0x2420u:
            vm->cpu.ip = 0x2420u;
            pc = 0x2501u; break;
        case 0x2423u:
            vm->cpu.ip = 0x2423u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2426u; break;
        case 0x2426u:
            vm->cpu.ip = 0x2426u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x2428u; break;
        case 0x2428u:
            vm->cpu.ip = 0x2428u;
            pc = pr_cc_ne(&vm->cpu) ? 0x243Au : 0x242Au; break;
        case 0x242Au:
            vm->cpu.ip = 0x242Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x242Eu; break;
        case 0x242Eu:
            vm->cpu.ip = 0x242Eu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x2431u; break;
        case 0x2431u:
            vm->cpu.ip = 0x2431u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2432u; break;
        case 0x2432u:
            vm->cpu.ip = 0x2432u;
            st = pr_vm_call_far(vm, 0x2437u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2437u:
            vm->cpu.ip = 0x2437u;
            pc = 0x24FFu; break;
        case 0x243Au:
            vm->cpu.ip = 0x243Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x243Cu; break;
        case 0x243Cu:
            vm->cpu.ip = 0x243Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x2442u : 0x243Eu; break;
        case 0x243Eu:
            vm->cpu.ip = 0x243Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x2440u; break;
        case 0x2440u:
            vm->cpu.ip = 0x2440u;
            pc = pr_cc_ne(&vm->cpu) ? 0x24A3u : 0x2442u; break;
        case 0x2442u:
            vm->cpu.ip = 0x2442u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2446u; break;
        case 0x2446u:
            vm->cpu.ip = 0x2446u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x244Cu; break;
        case 0x244Cu:
            vm->cpu.ip = 0x244Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x2475u : 0x244Eu; break;
        case 0x244Eu:
            vm->cpu.ip = 0x244Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2452u; break;
        case 0x2452u:
            vm->cpu.ip = 0x2452u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x2457u; break;
        case 0x2457u:
            vm->cpu.ip = 0x2457u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F81u))));
            pc = 0x245Au; break;
        case 0x245Au:
            vm->cpu.ip = 0x245Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x245Bu; break;
        case 0x245Bu:
            vm->cpu.ip = 0x245Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F82u))));
            pc = 0x245Eu; break;
        case 0x245Eu:
            vm->cpu.ip = 0x245Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x245Fu; break;
        case 0x245Fu:
            vm->cpu.ip = 0x245Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2463u; break;
        case 0x2463u:
            vm->cpu.ip = 0x2463u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u))));
            pc = 0x2468u; break;
        case 0x2468u:
            vm->cpu.ip = 0x2468u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2469u; break;
        case 0x2469u:
            vm->cpu.ip = 0x2469u;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x246Cu; break;
        case 0x246Cu:
            vm->cpu.ip = 0x246Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x246Du; break;
        case 0x246Du:
            vm->cpu.ip = 0x246Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x246Eu; break;
        case 0x246Eu:
            vm->cpu.ip = 0x246Eu;
            st = pr_vm_call_far(vm, 0x2473u, 0x002Bu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2473u:
            vm->cpu.ip = 0x2473u;
            pc = 0x249Cu; break;
        case 0x2475u:
            vm->cpu.ip = 0x2475u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2477u; break;
        case 0x2477u:
            vm->cpu.ip = 0x2477u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2478u; break;
        case 0x2478u:
            vm->cpu.ip = 0x2478u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x247Au; break;
        case 0x247Au:
            vm->cpu.ip = 0x247Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x247Bu; break;
        case 0x247Bu:
            vm->cpu.ip = 0x247Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x247Du; break;
        case 0x247Du:
            vm->cpu.ip = 0x247Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x247Eu; break;
        case 0x247Eu:
            vm->cpu.ip = 0x247Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x2480u; break;
        case 0x2480u:
            vm->cpu.ip = 0x2480u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2481u; break;
        case 0x2481u:
            vm->cpu.ip = 0x2481u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2483u; break;
        case 0x2483u:
            vm->cpu.ip = 0x2483u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2484u; break;
        case 0x2484u:
            vm->cpu.ip = 0x2484u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2486u; break;
        case 0x2486u:
            vm->cpu.ip = 0x2486u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2487u; break;
        case 0x2487u:
            vm->cpu.ip = 0x2487u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBB2u));
            pc = 0x248Bu; break;
        case 0x248Bu:
            vm->cpu.ip = 0x248Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x248Cu; break;
        case 0x248Cu:
            vm->cpu.ip = 0x248Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x248Du; break;
        case 0x248Du:
            vm->cpu.ip = 0x248Du;
            vm->cpu.di = (uint16_t)(0x1ED4u);
            pc = 0x2490u; break;
        case 0x2490u:
            vm->cpu.ip = 0x2490u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2491u; break;
        case 0x2491u:
            vm->cpu.ip = 0x2491u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2492u; break;
        case 0x2492u:
            vm->cpu.ip = 0x2492u;
            st = pr_vm_call_far(vm, 0x2497u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2497u:
            vm->cpu.ip = 0x2497u;
            st = pr_vm_call_far(vm, 0x249Cu, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x249Cu:
            vm->cpu.ip = 0x249Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF4u), (uint8_t)(0x01u));
            pc = 0x24A1u; break;
        case 0x24A1u:
            vm->cpu.ip = 0x24A1u;
            pc = 0x24FFu; break;
        case 0x24A3u:
            vm->cpu.ip = 0x24A3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x24A5u; break;
        case 0x24A5u:
            vm->cpu.ip = 0x24A5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x24B6u : 0x24A7u; break;
        case 0x24A7u:
            vm->cpu.ip = 0x24A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x24ABu; break;
        case 0x24ABu:
            vm->cpu.ip = 0x24ABu;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x24AEu; break;
        case 0x24AEu:
            vm->cpu.ip = 0x24AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24AFu; break;
        case 0x24AFu:
            vm->cpu.ip = 0x24AFu;
            st = pr_vm_call_far(vm, 0x24B4u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24B4u:
            vm->cpu.ip = 0x24B4u;
            pc = 0x24FFu; break;
        case 0x24B6u:
            vm->cpu.ip = 0x24B6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x24B8u; break;
        case 0x24B8u:
            vm->cpu.ip = 0x24B8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x24FFu : 0x24BAu; break;
        case 0x24BAu:
            vm->cpu.ip = 0x24BAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x24BEu; break;
        case 0x24BEu:
            vm->cpu.ip = 0x24BEu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x24C4u; break;
        case 0x24C4u:
            vm->cpu.ip = 0x24C4u;
            pc = pr_cc_a(&vm->cpu) ? 0x24D5u : 0x24C6u; break;
        case 0x24C6u:
            vm->cpu.ip = 0x24C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x24CAu; break;
        case 0x24CAu:
            vm->cpu.ip = 0x24CAu;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x24CDu; break;
        case 0x24CDu:
            vm->cpu.ip = 0x24CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24CEu; break;
        case 0x24CEu:
            vm->cpu.ip = 0x24CEu;
            st = pr_vm_call_far(vm, 0x24D3u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24D3u:
            vm->cpu.ip = 0x24D3u;
            pc = 0x24FFu; break;
        case 0x24D5u:
            vm->cpu.ip = 0x24D5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x24D9u; break;
        case 0x24D9u:
            vm->cpu.ip = 0x24D9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x24DEu; break;
        case 0x24DEu:
            vm->cpu.ip = 0x24DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F81u))));
            pc = 0x24E1u; break;
        case 0x24E1u:
            vm->cpu.ip = 0x24E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24E2u; break;
        case 0x24E2u:
            vm->cpu.ip = 0x24E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F82u))));
            pc = 0x24E5u; break;
        case 0x24E5u:
            vm->cpu.ip = 0x24E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24E6u; break;
        case 0x24E6u:
            vm->cpu.ip = 0x24E6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x24EAu; break;
        case 0x24EAu:
            vm->cpu.ip = 0x24EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u))));
            pc = 0x24EFu; break;
        case 0x24EFu:
            vm->cpu.ip = 0x24EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24F0u; break;
        case 0x24F0u:
            vm->cpu.ip = 0x24F0u;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x24F3u; break;
        case 0x24F3u:
            vm->cpu.ip = 0x24F3u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x24F4u; break;
        case 0x24F4u:
            vm->cpu.ip = 0x24F4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x24F5u; break;
        case 0x24F5u:
            vm->cpu.ip = 0x24F5u;
            st = pr_vm_call_far(vm, 0x24FAu, 0x002Bu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24FAu:
            vm->cpu.ip = 0x24FAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF4u), (uint8_t)(0x01u));
            pc = 0x24FFu; break;
        case 0x24FFu:
            vm->cpu.ip = 0x24FFu;
            pc = 0x257Fu; break;
        case 0x2501u:
            vm->cpu.ip = 0x2501u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x2503u; break;
        case 0x2503u:
            vm->cpu.ip = 0x2503u;
            pc = pr_cc_ne(&vm->cpu) ? 0x257Fu : 0x2505u; break;
        case 0x2505u:
            vm->cpu.ip = 0x2505u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2508u; break;
        case 0x2508u:
            vm->cpu.ip = 0x2508u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x250Au; break;
        case 0x250Au:
            vm->cpu.ip = 0x250Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x251Bu : 0x250Cu; break;
        case 0x250Cu:
            vm->cpu.ip = 0x250Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x2510u; break;
        case 0x2510u:
            vm->cpu.ip = 0x2510u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x2513u; break;
        case 0x2513u:
            vm->cpu.ip = 0x2513u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2514u; break;
        case 0x2514u:
            vm->cpu.ip = 0x2514u;
            st = pr_vm_call_far(vm, 0x2519u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2519u:
            vm->cpu.ip = 0x2519u;
            pc = 0x257Fu; break;
        case 0x251Bu:
            vm->cpu.ip = 0x251Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x251Du; break;
        case 0x251Du:
            vm->cpu.ip = 0x251Du;
            pc = pr_cc_e(&vm->cpu) ? 0x2527u : 0x251Fu; break;
        case 0x251Fu:
            vm->cpu.ip = 0x251Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x2521u; break;
        case 0x2521u:
            vm->cpu.ip = 0x2521u;
            pc = pr_cc_e(&vm->cpu) ? 0x2527u : 0x2523u; break;
        case 0x2523u:
            vm->cpu.ip = 0x2523u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x2525u; break;
        case 0x2525u:
            vm->cpu.ip = 0x2525u;
            pc = pr_cc_ne(&vm->cpu) ? 0x256Eu : 0x2527u; break;
        case 0x2527u:
            vm->cpu.ip = 0x2527u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x252Bu; break;
        case 0x252Bu:
            vm->cpu.ip = 0x252Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2531u; break;
        case 0x2531u:
            vm->cpu.ip = 0x2531u;
            pc = pr_cc_a(&vm->cpu) ? 0x2542u : 0x2533u; break;
        case 0x2533u:
            vm->cpu.ip = 0x2533u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x2537u; break;
        case 0x2537u:
            vm->cpu.ip = 0x2537u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x253Au; break;
        case 0x253Au:
            vm->cpu.ip = 0x253Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x253Bu; break;
        case 0x253Bu:
            vm->cpu.ip = 0x253Bu;
            st = pr_vm_call_far(vm, 0x2540u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2540u:
            vm->cpu.ip = 0x2540u;
            pc = 0x256Cu; break;
        case 0x2542u:
            vm->cpu.ip = 0x2542u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2546u; break;
        case 0x2546u:
            vm->cpu.ip = 0x2546u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x254Bu; break;
        case 0x254Bu:
            vm->cpu.ip = 0x254Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F81u))));
            pc = 0x254Eu; break;
        case 0x254Eu:
            vm->cpu.ip = 0x254Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x254Fu; break;
        case 0x254Fu:
            vm->cpu.ip = 0x254Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F82u))));
            pc = 0x2552u; break;
        case 0x2552u:
            vm->cpu.ip = 0x2552u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2553u; break;
        case 0x2553u:
            vm->cpu.ip = 0x2553u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x2557u; break;
        case 0x2557u:
            vm->cpu.ip = 0x2557u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u))));
            pc = 0x255Cu; break;
        case 0x255Cu:
            vm->cpu.ip = 0x255Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x255Du; break;
        case 0x255Du:
            vm->cpu.ip = 0x255Du;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x2560u; break;
        case 0x2560u:
            vm->cpu.ip = 0x2560u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2561u; break;
        case 0x2561u:
            vm->cpu.ip = 0x2561u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2562u; break;
        case 0x2562u:
            vm->cpu.ip = 0x2562u;
            st = pr_vm_call_far(vm, 0x2567u, 0x002Bu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2567u:
            vm->cpu.ip = 0x2567u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBF4u), (uint8_t)(0x01u));
            pc = 0x256Cu; break;
        case 0x256Cu:
            vm->cpu.ip = 0x256Cu;
            pc = 0x257Fu; break;
        case 0x256Eu:
            vm->cpu.ip = 0x256Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x2570u; break;
        case 0x2570u:
            vm->cpu.ip = 0x2570u;
            pc = pr_cc_ne(&vm->cpu) ? 0x257Fu : 0x2572u; break;
        case 0x2572u:
            vm->cpu.ip = 0x2572u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFBC3u)));
            pc = 0x2576u; break;
        case 0x2576u:
            vm->cpu.ip = 0x2576u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x2579u; break;
        case 0x2579u:
            vm->cpu.ip = 0x2579u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x257Au; break;
        case 0x257Au:
            vm->cpu.ip = 0x257Au;
            st = pr_vm_call_far(vm, 0x257Fu, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x257Fu:
            vm->cpu.ip = 0x257Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFBF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2584u; break;
        case 0x2584u:
            vm->cpu.ip = 0x2584u;
            pc = pr_cc_e(&vm->cpu) ? 0x2589u : 0x2586u; break;
        case 0x2586u:
            vm->cpu.ip = 0x2586u;
            pc = 0x2047u; break;
        case 0x2589u:
            vm->cpu.ip = 0x2589u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x258Bu; break;
        case 0x258Bu:
            vm->cpu.ip = 0x258Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x258Cu; break;
        case 0x258Cu:
            vm->cpu.ip = 0x258Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x258Eu; break;
        case 0x258Eu:
            vm->cpu.ip = 0x258Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x258Fu; break;
        case 0x258Fu:
            vm->cpu.ip = 0x258Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x2591u; break;
        case 0x2591u:
            vm->cpu.ip = 0x2591u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2592u; break;
        case 0x2592u:
            vm->cpu.ip = 0x2592u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x2594u; break;
        case 0x2594u:
            vm->cpu.ip = 0x2594u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2595u; break;
        case 0x2595u:
            vm->cpu.ip = 0x2595u;
            st = pr_vm_call_far(vm, 0x259Au, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x259Au:
            vm->cpu.ip = 0x259Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4A00u), (uint8_t)(0x00u));
            pc = 0x259Fu; break;
        case 0x259Fu:
            vm->cpu.ip = 0x259Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E9u), (uint8_t)(0x00u));
            pc = 0x25A4u; break;
        case 0x25A4u:
            vm->cpu.ip = 0x25A4u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x25A6u; break;
        case 0x25A6u:
            vm->cpu.ip = 0x25A6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x25A7u; break;
        case 0x25A7u:
            vm->cpu.ip = 0x25A7u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_1ef8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_1ef8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
