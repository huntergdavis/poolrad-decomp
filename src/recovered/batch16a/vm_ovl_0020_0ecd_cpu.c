#include "poolrad/batch16a_vm.h"

/* OVL_0020_0ECD: canonical_seg=0x0020 entry=0x0ECD reachable_end=0x11AC (735 code B, 735 bound B) */
pr_vm_status pr_vm_body_ovl_0020_0ecd(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0ECDu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0ECEu; break;
        case 0x0ECEu:
            vm->cpu.ip = 0x0ECEu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0ED0u; break;
        case 0x0ED0u:
            vm->cpu.ip = 0x0ED0u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x021Au));
            pc = 0x0ED4u; break;
        case 0x0ED4u:
            vm->cpu.ip = 0x0ED4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF8u), (uint8_t)(0x00u));
            pc = 0x0ED9u; break;
        case 0x0ED9u:
            vm->cpu.ip = 0x0ED9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(0x00u));
            pc = 0x0EDEu; break;
        case 0x0EDEu:
            vm->cpu.ip = 0x0EDEu;
            st = pr_vm_call_far(vm, 0x0EE3u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EE3u:
            vm->cpu.ip = 0x0EE3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0EE7u; break;
        case 0x0EE7u:
            vm->cpu.ip = 0x0EE7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x0EEAu; break;
        case 0x0EEAu:
            vm->cpu.ip = 0x0EEAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EEBu; break;
        case 0x0EEBu:
            vm->cpu.ip = 0x0EEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EECu; break;
        case 0x0EECu:
            vm->cpu.ip = 0x0EECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0EEFu; break;
        case 0x0EEFu:
            vm->cpu.ip = 0x0EEFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EF0u; break;
        case 0x0EF0u:
            vm->cpu.ip = 0x0EF0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EF1u; break;
        case 0x0EF1u:
            vm->cpu.ip = 0x0EF1u;
            st = pr_vm_call_far(vm, 0x0EF6u, 0x008Fu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EF6u:
            vm->cpu.ip = 0x0EF6u;
            vm->cpu.di = (uint16_t)(0x0E2Eu);
            pc = 0x0EF9u; break;
        case 0x0EF9u:
            vm->cpu.ip = 0x0EF9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EFAu; break;
        case 0x0EFAu:
            vm->cpu.ip = 0x0EFAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EFBu; break;
        case 0x0EFBu:
            vm->cpu.ip = 0x0EFBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFDu));
            pc = 0x0EFFu; break;
        case 0x0EFFu:
            vm->cpu.ip = 0x0EFFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F00u; break;
        case 0x0F00u:
            vm->cpu.ip = 0x0F00u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F01u; break;
        case 0x0F01u:
            vm->cpu.ip = 0x0F01u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0F04u; break;
        case 0x0F04u:
            vm->cpu.ip = 0x0F04u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F05u; break;
        case 0x0F05u:
            vm->cpu.ip = 0x0F05u;
            st = pr_vm_call_far(vm, 0x0F0Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F0Au:
            vm->cpu.ip = 0x0F0Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF6u), (uint8_t)(0x00u));
            pc = 0x0F0Fu; break;
        case 0x0F0Fu:
            vm->cpu.ip = 0x0F0Fu;
            vm->cpu.di = (uint16_t)(0x0E3Du);
            pc = 0x0F12u; break;
        case 0x0F12u:
            vm->cpu.ip = 0x0F12u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F13u; break;
        case 0x0F13u:
            vm->cpu.ip = 0x0F13u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F14u; break;
        case 0x0F14u:
            vm->cpu.ip = 0x0F14u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE6u));
            pc = 0x0F18u; break;
        case 0x0F18u:
            vm->cpu.ip = 0x0F18u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F19u; break;
        case 0x0F19u:
            vm->cpu.ip = 0x0F19u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F1Au; break;
        case 0x0F1Au:
            vm->cpu.ip = 0x0F1Au;
            vm->cpu.ax = (uint16_t)(0x000Du);
            pc = 0x0F1Du; break;
        case 0x0F1Du:
            vm->cpu.ip = 0x0F1Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F1Eu; break;
        case 0x0F1Eu:
            vm->cpu.ip = 0x0F1Eu;
            st = pr_vm_call_far(vm, 0x0F23u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F23u:
            vm->cpu.ip = 0x0F23u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF4u), (uint8_t)(0x00u));
            pc = 0x0F28u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F2Cu; break;
        case 0x0F2Cu:
            vm->cpu.ip = 0x0F2Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0F81u : 0x0F2Eu; break;
        case 0x0F2Eu:
            vm->cpu.ip = 0x0F2Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0F33u; break;
        case 0x0F33u:
            vm->cpu.ip = 0x0F33u;
            pc = pr_cc_a(&vm->cpu) ? 0x0F81u : 0x0F35u; break;
        case 0x0F35u:
            vm->cpu.ip = 0x0F35u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F3Au; break;
        case 0x0F3Au:
            vm->cpu.ip = 0x0F3Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F81u : 0x0F3Cu; break;
        case 0x0F3Cu:
            vm->cpu.ip = 0x0F3Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF6u))));
            pc = 0x0F40u; break;
        case 0x0F40u:
            vm->cpu.ip = 0x0F40u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F42u; break;
        case 0x0F42u:
            vm->cpu.ip = 0x0F42u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0F48u; break;
        case 0x0F48u:
            vm->cpu.ip = 0x0F48u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0017u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0F4Du; break;
        case 0x0F4Du:
            vm->cpu.ip = 0x0F4Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0F62u : 0x0F4Fu; break;
        case 0x0F4Fu:
            vm->cpu.ip = 0x0F4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF6u))));
            pc = 0x0F53u; break;
        case 0x0F53u:
            vm->cpu.ip = 0x0F53u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F55u; break;
        case 0x0F55u:
            vm->cpu.ip = 0x0F55u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0F59u; break;
        case 0x0F59u:
            vm->cpu.ip = 0x0F59u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0F5Bu; break;
        case 0x0F5Bu:
            vm->cpu.ip = 0x0F5Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0017u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Bu); }
            pc = 0x0F60u; break;
        case 0x0F60u:
            vm->cpu.ip = 0x0F60u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F7Bu : 0x0F62u; break;
        case 0x0F62u:
            vm->cpu.ip = 0x0F62u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF4u), (uint8_t)(0x01u));
            pc = 0x0F67u; break;
        case 0x0F67u:
            vm->cpu.ip = 0x0F67u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF6u))));
            pc = 0x0F6Bu; break;
        case 0x0F6Bu:
            vm->cpu.ip = 0x0F6Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F6Du; break;
        case 0x0F6Du:
            vm->cpu.ip = 0x0F6Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0F71u; break;
        case 0x0F71u:
            vm->cpu.ip = 0x0F71u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0F73u; break;
        case 0x0F73u:
            vm->cpu.ip = 0x0F73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x0F77u; break;
        case 0x0F77u:
            vm->cpu.ip = 0x0F77u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F7Bu; break;
        case 0x0F7Bu:
            vm->cpu.ip = 0x0F7Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0F7Fu; break;
        case 0x0F7Fu:
            vm->cpu.ip = 0x0F7Fu;
            pc = 0x0F2Eu; break;
        case 0x0F81u:
            vm->cpu.ip = 0x0F81u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F86u; break;
        case 0x0F86u:
            vm->cpu.ip = 0x0F86u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F9Cu : 0x0F88u; break;
        case 0x0F88u:
            vm->cpu.ip = 0x0F88u;
            vm->cpu.di = (uint16_t)(0x0E43u);
            pc = 0x0F8Bu; break;
        case 0x0F8Bu:
            vm->cpu.ip = 0x0F8Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F8Cu; break;
        case 0x0F8Cu:
            vm->cpu.ip = 0x0F8Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F8Du; break;
        case 0x0F8Du:
            vm->cpu.ip = 0x0F8Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE6u));
            pc = 0x0F91u; break;
        case 0x0F91u:
            vm->cpu.ip = 0x0F91u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F92u; break;
        case 0x0F92u:
            vm->cpu.ip = 0x0F92u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F93u; break;
        case 0x0F93u:
            vm->cpu.ip = 0x0F93u;
            vm->cpu.ax = (uint16_t)(0x000Du);
            pc = 0x0F96u; break;
        case 0x0F96u:
            vm->cpu.ip = 0x0F96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F97u; break;
        case 0x0F97u:
            vm->cpu.ip = 0x0F97u;
            st = pr_vm_call_far(vm, 0x0F9Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F9Cu:
            vm->cpu.ip = 0x0F9Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0FA0u; break;
        case 0x0FA0u:
            vm->cpu.ip = 0x0FA0u;
            pc = pr_cc_e(&vm->cpu) ? 0x0FCEu : 0x0FA2u; break;
        case 0x0FA2u:
            vm->cpu.ip = 0x0FA2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDE6u));
            pc = 0x0FA6u; break;
        case 0x0FA6u:
            vm->cpu.ip = 0x0FA6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FA7u; break;
        case 0x0FA7u:
            vm->cpu.ip = 0x0FA7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FA8u; break;
        case 0x0FA8u:
            vm->cpu.ip = 0x0FA8u;
            vm->cpu.di = (uint16_t)(0x0E50u);
            pc = 0x0FABu; break;
        case 0x0FABu:
            vm->cpu.ip = 0x0FABu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FACu; break;
        case 0x0FACu:
            vm->cpu.ip = 0x0FACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FADu; break;
        case 0x0FADu:
            vm->cpu.ip = 0x0FADu;
            st = pr_vm_call_far(vm, 0x0FB2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FB2u:
            vm->cpu.ip = 0x0FB2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE6u));
            pc = 0x0FB6u; break;
        case 0x0FB6u:
            vm->cpu.ip = 0x0FB6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FB7u; break;
        case 0x0FB7u:
            vm->cpu.ip = 0x0FB7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FB8u; break;
        case 0x0FB8u:
            vm->cpu.ip = 0x0FB8u;
            st = pr_vm_call_far(vm, 0x0FBDu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FBDu:
            vm->cpu.ip = 0x0FBDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFDu));
            pc = 0x0FC1u; break;
        case 0x0FC1u:
            vm->cpu.ip = 0x0FC1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FC3u; break;
        case 0x0FC3u:
            vm->cpu.ip = 0x0FC3u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0FC6u; break;
        case 0x0FC6u:
            vm->cpu.ip = 0x0FC6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FC7u; break;
        case 0x0FC7u:
            vm->cpu.ip = 0x0FC7u;
            st = pr_vm_call_far(vm, 0x0FCCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FCCu:
            vm->cpu.ip = 0x0FCCu;
            pc = 0x0FFEu; break;
        case 0x0FCEu:
            vm->cpu.ip = 0x0FCEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0FD2u; break;
        case 0x0FD2u:
            vm->cpu.ip = 0x0FD2u;
            pc = pr_cc_e(&vm->cpu) ? 0x0FFEu : 0x0FD4u; break;
        case 0x0FD4u:
            vm->cpu.ip = 0x0FD4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDE6u));
            pc = 0x0FD8u; break;
        case 0x0FD8u:
            vm->cpu.ip = 0x0FD8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FD9u; break;
        case 0x0FD9u:
            vm->cpu.ip = 0x0FD9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FDAu; break;
        case 0x0FDAu:
            vm->cpu.ip = 0x0FDAu;
            vm->cpu.di = (uint16_t)(0x0E65u);
            pc = 0x0FDDu; break;
        case 0x0FDDu:
            vm->cpu.ip = 0x0FDDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FDEu; break;
        case 0x0FDEu:
            vm->cpu.ip = 0x0FDEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FDFu; break;
        case 0x0FDFu:
            vm->cpu.ip = 0x0FDFu;
            st = pr_vm_call_far(vm, 0x0FE4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FE4u:
            vm->cpu.ip = 0x0FE4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE6u));
            pc = 0x0FE8u; break;
        case 0x0FE8u:
            vm->cpu.ip = 0x0FE8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FE9u; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FEAu; break;
        case 0x0FEAu:
            vm->cpu.ip = 0x0FEAu;
            st = pr_vm_call_far(vm, 0x0FEFu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FEFu:
            vm->cpu.ip = 0x0FEFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFDu));
            pc = 0x0FF3u; break;
        case 0x0FF3u:
            vm->cpu.ip = 0x0FF3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FF4u; break;
        case 0x0FF4u:
            vm->cpu.ip = 0x0FF4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FF5u; break;
        case 0x0FF5u:
            vm->cpu.ip = 0x0FF5u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0FF8u; break;
        case 0x0FF8u:
            vm->cpu.ip = 0x0FF8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FF9u; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            st = pr_vm_call_far(vm, 0x0FFEu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF8u));
            pc = 0x1002u; break;
        case 0x1002u:
            vm->cpu.ip = 0x1002u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1003u; break;
        case 0x1003u:
            vm->cpu.ip = 0x1003u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1004u; break;
        case 0x1004u:
            vm->cpu.ip = 0x1004u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFDu));
            pc = 0x1008u; break;
        case 0x1008u:
            vm->cpu.ip = 0x1008u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1009u; break;
        case 0x1009u:
            vm->cpu.ip = 0x1009u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x100Au; break;
        case 0x100Au:
            vm->cpu.ip = 0x100Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x100Cu; break;
        case 0x100Cu:
            vm->cpu.ip = 0x100Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x100Du; break;
        case 0x100Du:
            vm->cpu.ip = 0x100Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x100Fu; break;
        case 0x100Fu:
            vm->cpu.ip = 0x100Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1010u; break;
        case 0x1010u:
            vm->cpu.ip = 0x1010u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1012u; break;
        case 0x1012u:
            vm->cpu.ip = 0x1012u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1013u; break;
        case 0x1013u:
            vm->cpu.ip = 0x1013u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1015u; break;
        case 0x1015u:
            vm->cpu.ip = 0x1015u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1016u; break;
        case 0x1016u:
            vm->cpu.ip = 0x1016u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1018u; break;
        case 0x1018u:
            vm->cpu.ip = 0x1018u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1019u; break;
        case 0x1019u:
            vm->cpu.ip = 0x1019u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x101Du; break;
        case 0x101Du:
            vm->cpu.ip = 0x101Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x101Eu; break;
        case 0x101Eu:
            vm->cpu.ip = 0x101Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x101Fu; break;
        case 0x101Fu:
            vm->cpu.ip = 0x101Fu;
            st = pr_vm_call_far(vm, 0x1024u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1024u:
            vm->cpu.ip = 0x1024u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1028u; break;
        case 0x1028u:
            vm->cpu.ip = 0x1028u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu))));
            pc = 0x102Cu; break;
        case 0x102Cu:
            vm->cpu.ip = 0x102Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x102Eu; break;
        case 0x102Eu:
            vm->cpu.ip = 0x102Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x103Eu : 0x1030u; break;
        case 0x1030u:
            vm->cpu.ip = 0x1030u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x1034u; break;
        case 0x1034u:
            vm->cpu.ip = 0x1034u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1035u; break;
        case 0x1035u:
            vm->cpu.ip = 0x1035u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1036u; break;
        case 0x1036u:
            vm->cpu.ip = 0x1036u;
            st = pr_vm_call_far(vm, 0x103Bu, 0x0085u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x103Bu:
            vm->cpu.ip = 0x103Bu;
            pc = 0x119Eu; break;
        case 0x103Eu:
            vm->cpu.ip = 0x103Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x1040u; break;
        case 0x1040u:
            vm->cpu.ip = 0x1040u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1053u : 0x1042u; break;
        case 0x1042u:
            vm->cpu.ip = 0x1042u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x1045u; break;
        case 0x1045u:
            vm->cpu.ip = 0x1045u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1046u; break;
        case 0x1046u:
            vm->cpu.ip = 0x1046u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1047u; break;
        case 0x1047u:
            vm->cpu.ip = 0x1047u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x104Au; break;
        case 0x104Au:
            vm->cpu.ip = 0x104Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x104Bu; break;
        case 0x104Bu:
            vm->cpu.ip = 0x104Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x104Cu; break;
        case 0x104Cu:
            vm->cpu.ip = 0x104Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x104Du; break;
        case 0x104Du:
            vm->cpu.ip = 0x104Du;
            st = pr_vm_call_near(vm, 0x1050u, 0x0D38u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            pc = 0x119Eu; break;
        case 0x1053u:
            vm->cpu.ip = 0x1053u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x1055u; break;
        case 0x1055u:
            vm->cpu.ip = 0x1055u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1066u : 0x1057u; break;
        case 0x1057u:
            vm->cpu.ip = 0x1057u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x105Cu; break;
        case 0x105Cu:
            vm->cpu.ip = 0x105Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1063u : 0x105Eu; break;
        case 0x105Eu:
            vm->cpu.ip = 0x105Eu;
            st = pr_vm_call_far(vm, 0x1063u, 0x008Fu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1063u:
            vm->cpu.ip = 0x1063u;
            pc = 0x119Eu; break;
        case 0x1066u:
            vm->cpu.ip = 0x1066u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x1068u; break;
        case 0x1068u:
            vm->cpu.ip = 0x1068u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1072u : 0x106Au; break;
        case 0x106Au:
            vm->cpu.ip = 0x106Au;
            st = pr_vm_call_far(vm, 0x106Fu, 0x008Fu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x106Fu:
            vm->cpu.ip = 0x106Fu;
            pc = 0x119Eu; break;
        case 0x1072u:
            vm->cpu.ip = 0x1072u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x44u);
            pc = 0x1074u; break;
        case 0x1074u:
            vm->cpu.ip = 0x1074u;
            pc = pr_cc_ne(&vm->cpu) ? 0x108Fu : 0x1076u; break;
        case 0x1076u:
            vm->cpu.ip = 0x1076u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF5u))));
            pc = 0x107Au; break;
        case 0x107Au:
            vm->cpu.ip = 0x107Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x107Bu; break;
        case 0x107Bu:
            vm->cpu.ip = 0x107Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x107Du; break;
        case 0x107Du:
            vm->cpu.ip = 0x107Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x107Eu; break;
        case 0x107Eu:
            vm->cpu.ip = 0x107Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1080u; break;
        case 0x1080u:
            vm->cpu.ip = 0x1080u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1081u; break;
        case 0x1081u:
            vm->cpu.ip = 0x1081u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x1085u; break;
        case 0x1085u:
            vm->cpu.ip = 0x1085u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1086u; break;
        case 0x1086u:
            vm->cpu.ip = 0x1086u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1087u; break;
        case 0x1087u:
            vm->cpu.ip = 0x1087u;
            st = pr_vm_call_far(vm, 0x108Cu, 0x0096u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x108Cu:
            vm->cpu.ip = 0x108Cu;
            pc = 0x119Eu; break;
        case 0x108Fu:
            vm->cpu.ip = 0x108Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x1091u; break;
        case 0x1091u:
            vm->cpu.ip = 0x1091u;
            pc = pr_cc_e(&vm->cpu) ? 0x109Au : 0x1093u; break;
        case 0x1093u:
            vm->cpu.ip = 0x1093u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1095u; break;
        case 0x1095u:
            vm->cpu.ip = 0x1095u;
            pc = pr_cc_e(&vm->cpu) ? 0x109Au : 0x1097u; break;
        case 0x1097u:
            vm->cpu.ip = 0x1097u;
            pc = 0x1166u; break;
        case 0x109Au:
            vm->cpu.ip = 0x109Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x109Du; break;
        case 0x109Du:
            vm->cpu.ip = 0x109Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x109Eu; break;
        case 0x109Eu:
            vm->cpu.ip = 0x109Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x109Fu; break;
        case 0x109Fu:
            vm->cpu.ip = 0x109Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x10A2u; break;
        case 0x10A2u:
            vm->cpu.ip = 0x10A2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10A3u; break;
        case 0x10A3u:
            vm->cpu.ip = 0x10A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10A4u; break;
        case 0x10A4u:
            vm->cpu.ip = 0x10A4u;
            st = pr_vm_call_far(vm, 0x10A9u, 0x008Fu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10A9u:
            vm->cpu.ip = 0x10A9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x10ADu; break;
        case 0x10ADu:
            vm->cpu.ip = 0x10ADu;
            pc = pr_cc_ne(&vm->cpu) ? 0x10B8u : 0x10AFu; break;
        case 0x10AFu:
            vm->cpu.ip = 0x10AFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x10B3u; break;
        case 0x10B3u:
            vm->cpu.ip = 0x10B3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x10B8u : 0x10B5u; break;
        case 0x10B5u:
            vm->cpu.ip = 0x10B5u;
            pc = 0x115Fu; break;
        case 0x10B8u:
            vm->cpu.ip = 0x10B8u;
            vm->cpu.di = (uint16_t)(0x0E74u);
            pc = 0x10BBu; break;
        case 0x10BBu:
            vm->cpu.ip = 0x10BBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10BCu; break;
        case 0x10BCu:
            vm->cpu.ip = 0x10BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10BDu; break;
        case 0x10BDu:
            vm->cpu.ip = 0x10BDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFDu));
            pc = 0x10C1u; break;
        case 0x10C1u:
            vm->cpu.ip = 0x10C1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10C2u; break;
        case 0x10C2u:
            vm->cpu.ip = 0x10C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10C3u; break;
        case 0x10C3u:
            vm->cpu.ip = 0x10C3u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x10C6u; break;
        case 0x10C6u:
            vm->cpu.ip = 0x10C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10C7u; break;
        case 0x10C7u:
            vm->cpu.ip = 0x10C7u;
            st = pr_vm_call_far(vm, 0x10CCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10CCu:
            vm->cpu.ip = 0x10CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x10CEu; break;
        case 0x10CEu:
            vm->cpu.ip = 0x10CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10CFu; break;
        case 0x10CFu:
            vm->cpu.ip = 0x10CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x10D1u; break;
        case 0x10D1u:
            vm->cpu.ip = 0x10D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10D2u; break;
        case 0x10D2u:
            vm->cpu.ip = 0x10D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x10D4u; break;
        case 0x10D4u:
            vm->cpu.ip = 0x10D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10D5u; break;
        case 0x10D5u:
            vm->cpu.ip = 0x10D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x10D7u; break;
        case 0x10D7u:
            vm->cpu.ip = 0x10D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10D8u; break;
        case 0x10D8u:
            vm->cpu.ip = 0x10D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x10DAu; break;
        case 0x10DAu:
            vm->cpu.ip = 0x10DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10DBu; break;
        case 0x10DBu:
            vm->cpu.ip = 0x10DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x10DDu; break;
        case 0x10DDu:
            vm->cpu.ip = 0x10DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10DEu; break;
        case 0x10DEu:
            vm->cpu.ip = 0x10DEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEC6u));
            pc = 0x10E2u; break;
        case 0x10E2u:
            vm->cpu.ip = 0x10E2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10E3u; break;
        case 0x10E3u:
            vm->cpu.ip = 0x10E3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10E4u; break;
        case 0x10E4u:
            vm->cpu.ip = 0x10E4u;
            vm->cpu.di = (uint16_t)(0x0E7Du);
            pc = 0x10E7u; break;
        case 0x10E7u:
            vm->cpu.ip = 0x10E7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10E8u; break;
        case 0x10E8u:
            vm->cpu.ip = 0x10E8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10E9u; break;
        case 0x10E9u:
            vm->cpu.ip = 0x10E9u;
            st = pr_vm_call_far(vm, 0x10EEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10EEu:
            vm->cpu.ip = 0x10EEu;
            st = pr_vm_call_far(vm, 0x10F3u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10F3u:
            vm->cpu.ip = 0x10F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x10F5u; break;
        case 0x10F5u:
            vm->cpu.ip = 0x10F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10F6u; break;
        case 0x10F6u:
            vm->cpu.ip = 0x10F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10F9u; break;
        case 0x10F9u:
            vm->cpu.ip = 0x10F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x10FBu; break;
        case 0x10FBu:
            vm->cpu.ip = 0x10FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10FCu; break;
        case 0x10FCu:
            vm->cpu.ip = 0x10FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x10FEu; break;
        case 0x10FEu:
            vm->cpu.ip = 0x10FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10FFu; break;
        case 0x10FFu:
            vm->cpu.ip = 0x10FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1101u; break;
        case 0x1101u:
            vm->cpu.ip = 0x1101u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1102u; break;
        case 0x1102u:
            vm->cpu.ip = 0x1102u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1104u; break;
        case 0x1104u:
            vm->cpu.ip = 0x1104u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1105u; break;
        case 0x1105u:
            vm->cpu.ip = 0x1105u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEB6u));
            pc = 0x1109u; break;
        case 0x1109u:
            vm->cpu.ip = 0x1109u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x110Au; break;
        case 0x110Au:
            vm->cpu.ip = 0x110Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x110Bu; break;
        case 0x110Bu:
            vm->cpu.ip = 0x110Bu;
            vm->cpu.di = (uint16_t)(0x0E9Du);
            pc = 0x110Eu; break;
        case 0x110Eu:
            vm->cpu.ip = 0x110Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x110Fu; break;
        case 0x110Fu:
            vm->cpu.ip = 0x110Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1110u; break;
        case 0x1110u:
            vm->cpu.ip = 0x1110u;
            st = pr_vm_call_far(vm, 0x1115u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1115u:
            vm->cpu.ip = 0x1115u;
            st = pr_vm_call_far(vm, 0x111Au, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF8u));
            pc = 0x111Eu; break;
        case 0x111Eu:
            vm->cpu.ip = 0x111Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x111Fu; break;
        case 0x111Fu:
            vm->cpu.ip = 0x111Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1120u; break;
        case 0x1120u:
            vm->cpu.ip = 0x1120u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFDu));
            pc = 0x1124u; break;
        case 0x1124u:
            vm->cpu.ip = 0x1124u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1125u; break;
        case 0x1125u:
            vm->cpu.ip = 0x1125u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1126u; break;
        case 0x1126u:
            vm->cpu.ip = 0x1126u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1128u; break;
        case 0x1128u:
            vm->cpu.ip = 0x1128u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1129u; break;
        case 0x1129u:
            vm->cpu.ip = 0x1129u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x112Bu; break;
        case 0x112Bu:
            vm->cpu.ip = 0x112Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x112Cu; break;
        case 0x112Cu:
            vm->cpu.ip = 0x112Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x112Eu; break;
        case 0x112Eu:
            vm->cpu.ip = 0x112Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x112Fu; break;
        case 0x112Fu:
            vm->cpu.ip = 0x112Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1131u; break;
        case 0x1131u:
            vm->cpu.ip = 0x1131u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1132u; break;
        case 0x1132u:
            vm->cpu.ip = 0x1132u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1134u; break;
        case 0x1134u:
            vm->cpu.ip = 0x1134u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1135u; break;
        case 0x1135u:
            vm->cpu.ip = 0x1135u;
            st = pr_vm_call_far(vm, 0x113Au, 0x002Bu, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x113Au:
            vm->cpu.ip = 0x113Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x113Eu; break;
        case 0x113Eu:
            vm->cpu.ip = 0x113Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1143u; break;
        case 0x1143u:
            vm->cpu.ip = 0x1143u;
            pc = pr_cc_ne(&vm->cpu) ? 0x114Cu : 0x1145u; break;
        case 0x1145u:
            vm->cpu.ip = 0x1145u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(0x01u));
            pc = 0x114Au; break;
        case 0x114Au:
            vm->cpu.ip = 0x114Au;
            pc = 0x115Du; break;
        case 0x114Cu:
            vm->cpu.ip = 0x114Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x114Eu; break;
        case 0x114Eu:
            vm->cpu.ip = 0x114Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x114Fu; break;
        case 0x114Fu:
            vm->cpu.ip = 0x114Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x1151u; break;
        case 0x1151u:
            vm->cpu.ip = 0x1151u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1152u; break;
        case 0x1152u:
            vm->cpu.ip = 0x1152u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1154u; break;
        case 0x1154u:
            vm->cpu.ip = 0x1154u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1155u; break;
        case 0x1155u:
            vm->cpu.ip = 0x1155u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1157u; break;
        case 0x1157u:
            vm->cpu.ip = 0x1157u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1158u; break;
        case 0x1158u:
            vm->cpu.ip = 0x1158u;
            st = pr_vm_call_far(vm, 0x115Du, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x115Du:
            vm->cpu.ip = 0x115Du;
            pc = 0x1164u; break;
        case 0x115Fu:
            vm->cpu.ip = 0x115Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(0x01u));
            pc = 0x1164u; break;
        case 0x1164u:
            vm->cpu.ip = 0x1164u;
            pc = 0x119Eu; break;
        case 0x1166u:
            vm->cpu.ip = 0x1166u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x1168u; break;
        case 0x1168u:
            vm->cpu.ip = 0x1168u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1183u : 0x116Au; break;
        case 0x116Au:
            vm->cpu.ip = 0x116Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu))));
            pc = 0x116Eu; break;
        case 0x116Eu:
            vm->cpu.ip = 0x116Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x116Fu; break;
        case 0x116Fu:
            vm->cpu.ip = 0x116Fu;
            st = pr_vm_call_far(vm, 0x1174u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1174u:
            vm->cpu.ip = 0x1174u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1178u; break;
        case 0x1178u:
            vm->cpu.ip = 0x1178u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x117Cu; break;
        case 0x117Cu:
            vm->cpu.ip = 0x117Cu;
            st = pr_vm_call_far(vm, 0x1181u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1181u:
            vm->cpu.ip = 0x1181u;
            pc = 0x119Eu; break;
        case 0x1183u:
            vm->cpu.ip = 0x1183u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x1185u; break;
        case 0x1185u:
            vm->cpu.ip = 0x1185u;
            pc = pr_cc_ne(&vm->cpu) ? 0x119Eu : 0x1187u; break;
        case 0x1187u:
            vm->cpu.ip = 0x1187u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu))));
            pc = 0x118Bu; break;
        case 0x118Bu:
            vm->cpu.ip = 0x118Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x118Cu; break;
        case 0x118Cu:
            vm->cpu.ip = 0x118Cu;
            st = pr_vm_call_far(vm, 0x1191u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1191u:
            vm->cpu.ip = 0x1191u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1195u; break;
        case 0x1195u:
            vm->cpu.ip = 0x1195u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1199u; break;
        case 0x1199u:
            vm->cpu.ip = 0x1199u;
            st = pr_vm_call_far(vm, 0x119Eu, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x119Eu:
            vm->cpu.ip = 0x119Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x11A3u; break;
        case 0x11A3u:
            vm->cpu.ip = 0x11A3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x11A8u : 0x11A5u; break;
        case 0x11A5u:
            vm->cpu.ip = 0x11A5u;
            pc = 0x0EE7u; break;
        case 0x11A8u:
            vm->cpu.ip = 0x11A8u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x11AAu; break;
        case 0x11AAu:
            vm->cpu.ip = 0x11AAu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x11ABu; break;
        case 0x11ABu:
            vm->cpu.ip = 0x11ABu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0020_0ecd(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0020u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0020_0ecd(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
