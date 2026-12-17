#include "poolrad/batch16b_vm.h"

/* OVL_006A_1C59: canonical_seg=0x006A entry=0x1C59 reachable_end=0x1E23 (458 code B, 534 bound B) */
pr_vm_status pr_vm_body_ovl_006a_1c59(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1C59u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1C59u:
            vm->cpu.ip = 0x1C59u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1C5Au; break;
        case 0x1C5Au:
            vm->cpu.ip = 0x1C5Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1C5Cu; break;
        case 0x1C5Cu:
            vm->cpu.ip = 0x1C5Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x012Cu));
            pc = 0x1C60u; break;
        case 0x1C60u:
            vm->cpu.ip = 0x1C60u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x20u));
            pc = 0x1C64u; break;
        case 0x1C64u:
            vm->cpu.ip = 0x1C64u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1C67u; break;
        case 0x1C67u:
            vm->cpu.ip = 0x1C67u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C68u; break;
        case 0x1C68u:
            vm->cpu.ip = 0x1C68u;
            vm->cpu.di = (uint16_t)(0x1BF0u);
            pc = 0x1C6Bu; break;
        case 0x1C6Bu:
            vm->cpu.ip = 0x1C6Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1C6Cu; break;
        case 0x1C6Cu:
            vm->cpu.ip = 0x1C6Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C6Du; break;
        case 0x1C6Du:
            vm->cpu.ip = 0x1C6Du;
            st = pr_vm_call_far(vm, 0x1C72u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C72u:
            vm->cpu.ip = 0x1C72u;
            pc = pr_cc_e(&vm->cpu) ? 0x1C77u : 0x1C74u; break;
        case 0x1C74u:
            vm->cpu.ip = 0x1C74u;
            pc = 0x1E1Fu; break;
        case 0x1C77u:
            vm->cpu.ip = 0x1C77u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCCu));
            pc = 0x1C7Au; break;
        case 0x1C7Au:
            vm->cpu.ip = 0x1C7Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1C7Bu; break;
        case 0x1C7Bu:
            vm->cpu.ip = 0x1C7Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C7Cu; break;
        case 0x1C7Cu:
            vm->cpu.ip = 0x1C7Cu;
            vm->cpu.di = (uint16_t)(0x1C10u);
            pc = 0x1C7Fu; break;
        case 0x1C7Fu:
            vm->cpu.ip = 0x1C7Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1C80u; break;
        case 0x1C80u:
            vm->cpu.ip = 0x1C80u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C81u; break;
        case 0x1C81u:
            vm->cpu.ip = 0x1C81u;
            st = pr_vm_call_far(vm, 0x1C86u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C86u:
            vm->cpu.ip = 0x1C86u;
            vm->cpu.di = (uint16_t)(0x055Au);
            pc = 0x1C89u; break;
        case 0x1C89u:
            vm->cpu.ip = 0x1C89u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1C8Au; break;
        case 0x1C8Au:
            vm->cpu.ip = 0x1C8Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C8Bu; break;
        case 0x1C8Bu:
            vm->cpu.ip = 0x1C8Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1C8Du; break;
        case 0x1C8Du:
            vm->cpu.ip = 0x1C8Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C8Eu; break;
        case 0x1C8Eu:
            vm->cpu.ip = 0x1C8Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1C90u; break;
        case 0x1C90u:
            vm->cpu.ip = 0x1C90u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C91u; break;
        case 0x1C91u:
            vm->cpu.ip = 0x1C91u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1C93u; break;
        case 0x1C93u:
            vm->cpu.ip = 0x1C93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C94u; break;
        case 0x1C94u:
            vm->cpu.ip = 0x1C94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1C96u; break;
        case 0x1C96u:
            vm->cpu.ip = 0x1C96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C97u; break;
        case 0x1C97u:
            vm->cpu.ip = 0x1C97u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1C99u; break;
        case 0x1C99u:
            vm->cpu.ip = 0x1C99u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C9Au; break;
        case 0x1C9Au:
            vm->cpu.ip = 0x1C9Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x1C9Du; break;
        case 0x1C9Du:
            vm->cpu.ip = 0x1C9Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1C9Eu; break;
        case 0x1C9Eu:
            vm->cpu.ip = 0x1C9Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C9Fu; break;
        case 0x1C9Fu:
            vm->cpu.ip = 0x1C9Fu;
            st = pr_vm_call_far(vm, 0x1CA4u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CA4u:
            vm->cpu.ip = 0x1CA4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1CA7u; break;
        case 0x1CA7u:
            vm->cpu.ip = 0x1CA7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1CABu; break;
        case 0x1CABu:
            vm->cpu.ip = 0x1CABu;
            pc = pr_cc_e(&vm->cpu) ? 0x1CC6u : 0x1CADu; break;
        case 0x1CADu:
            vm->cpu.ip = 0x1CADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1CB0u; break;
        case 0x1CB0u:
            vm->cpu.ip = 0x1CB0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CB1u; break;
        case 0x1CB1u:
            vm->cpu.ip = 0x1CB1u;
            st = pr_vm_call_far(vm, 0x1CB6u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CB6u:
            vm->cpu.ip = 0x1CB6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1CBAu; break;
        case 0x1CBAu:
            vm->cpu.ip = 0x1CBAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1CBEu; break;
        case 0x1CBEu:
            vm->cpu.ip = 0x1CBEu;
            st = pr_vm_call_far(vm, 0x1CC3u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CC3u:
            vm->cpu.ip = 0x1CC3u;
            pc = 0x1E1Cu; break;
        case 0x1CC6u:
            vm->cpu.ip = 0x1CC6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1CC9u; break;
        case 0x1CC9u:
            vm->cpu.ip = 0x1CC9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x1CCBu; break;
        case 0x1CCBu:
            vm->cpu.ip = 0x1CCBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CD4u : 0x1CCDu; break;
        case 0x1CCDu:
            vm->cpu.ip = 0x1CCDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1CCEu; break;
        case 0x1CCEu:
            vm->cpu.ip = 0x1CCEu;
            st = pr_vm_call_near(vm, 0x1CD1u, 0x1780u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CD1u:
            vm->cpu.ip = 0x1CD1u;
            pc = 0x1E1Cu; break;
        case 0x1CD4u:
            vm->cpu.ip = 0x1CD4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x44u);
            pc = 0x1CD6u; break;
        case 0x1CD6u:
            vm->cpu.ip = 0x1CD6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CDFu : 0x1CD8u; break;
        case 0x1CD8u:
            vm->cpu.ip = 0x1CD8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1CD9u; break;
        case 0x1CD9u:
            vm->cpu.ip = 0x1CD9u;
            st = pr_vm_call_near(vm, 0x1CDCu, 0x18E5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CDCu:
            vm->cpu.ip = 0x1CDCu;
            pc = 0x1E1Cu; break;
        case 0x1CDFu:
            vm->cpu.ip = 0x1CDFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x1CE1u; break;
        case 0x1CE1u:
            vm->cpu.ip = 0x1CE1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CEAu : 0x1CE3u; break;
        case 0x1CE3u:
            vm->cpu.ip = 0x1CE3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1CE4u; break;
        case 0x1CE4u:
            vm->cpu.ip = 0x1CE4u;
            st = pr_vm_call_near(vm, 0x1CE7u, 0x1A97u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CE7u:
            vm->cpu.ip = 0x1CE7u;
            pc = 0x1E1Cu; break;
        case 0x1CEAu:
            vm->cpu.ip = 0x1CEAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x49u);
            pc = 0x1CECu; break;
        case 0x1CECu:
            vm->cpu.ip = 0x1CECu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CFBu : 0x1CEEu; break;
        case 0x1CEEu:
            vm->cpu.ip = 0x1CEEu;
            st = pr_vm_call_far(vm, 0x1CF3u, 0x0078u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CF3u:
            vm->cpu.ip = 0x1CF3u;
            st = pr_vm_call_far(vm, 0x1CF8u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CF8u:
            vm->cpu.ip = 0x1CF8u;
            pc = 0x1E1Cu; break;
        case 0x1CFBu:
            vm->cpu.ip = 0x1CFBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x1CFDu; break;
        case 0x1CFDu:
            vm->cpu.ip = 0x1CFDu;
            pc = pr_cc_e(&vm->cpu) ? 0x1D02u : 0x1CFFu; break;
        case 0x1CFFu:
            vm->cpu.ip = 0x1CFFu;
            pc = 0x1E1Cu; break;
        case 0x1D02u:
            vm->cpu.ip = 0x1D02u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1D07u; break;
        case 0x1D07u:
            vm->cpu.ip = 0x1D07u;
            pc = pr_cc_e(&vm->cpu) ? 0x1D1Eu : 0x1D09u; break;
        case 0x1D09u:
            vm->cpu.ip = 0x1D09u;
            vm->cpu.di = (uint16_t)(0x1C18u);
            pc = 0x1D0Cu; break;
        case 0x1D0Cu:
            vm->cpu.ip = 0x1D0Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D0Du; break;
        case 0x1D0Du:
            vm->cpu.ip = 0x1D0Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D0Eu; break;
        case 0x1D0Eu:
            vm->cpu.ip = 0x1D0Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1D11u; break;
        case 0x1D11u:
            vm->cpu.ip = 0x1D11u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D12u; break;
        case 0x1D12u:
            vm->cpu.ip = 0x1D12u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D13u; break;
        case 0x1D13u:
            vm->cpu.ip = 0x1D13u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1D16u; break;
        case 0x1D16u:
            vm->cpu.ip = 0x1D16u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D17u; break;
        case 0x1D17u:
            vm->cpu.ip = 0x1D17u;
            st = pr_vm_call_far(vm, 0x1D1Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D1Cu:
            vm->cpu.ip = 0x1D1Cu;
            pc = 0x1D31u; break;
        case 0x1D1Eu:
            vm->cpu.ip = 0x1D1Eu;
            vm->cpu.di = (uint16_t)(0x1C26u);
            pc = 0x1D21u; break;
        case 0x1D21u:
            vm->cpu.ip = 0x1D21u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D22u; break;
        case 0x1D22u:
            vm->cpu.ip = 0x1D22u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D23u; break;
        case 0x1D23u:
            vm->cpu.ip = 0x1D23u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1D26u; break;
        case 0x1D26u:
            vm->cpu.ip = 0x1D26u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D27u; break;
        case 0x1D27u:
            vm->cpu.ip = 0x1D27u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D28u; break;
        case 0x1D28u:
            vm->cpu.ip = 0x1D28u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1D2Bu; break;
        case 0x1D2Bu:
            vm->cpu.ip = 0x1D2Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D2Cu; break;
        case 0x1D2Cu:
            vm->cpu.ip = 0x1D2Cu;
            st = pr_vm_call_far(vm, 0x1D31u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D31u:
            vm->cpu.ip = 0x1D31u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1D36u; break;
        case 0x1D36u:
            vm->cpu.ip = 0x1D36u;
            pc = pr_cc_e(&vm->cpu) ? 0x1D62u : 0x1D38u; break;
        case 0x1D38u:
            vm->cpu.ip = 0x1D38u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED4u));
            pc = 0x1D3Cu; break;
        case 0x1D3Cu:
            vm->cpu.ip = 0x1D3Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D3Du; break;
        case 0x1D3Du:
            vm->cpu.ip = 0x1D3Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D3Eu; break;
        case 0x1D3Eu:
            vm->cpu.ip = 0x1D3Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1D41u; break;
        case 0x1D41u:
            vm->cpu.ip = 0x1D41u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D42u; break;
        case 0x1D42u:
            vm->cpu.ip = 0x1D42u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D43u; break;
        case 0x1D43u:
            vm->cpu.ip = 0x1D43u;
            st = pr_vm_call_far(vm, 0x1D48u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D48u:
            vm->cpu.ip = 0x1D48u;
            vm->cpu.di = (uint16_t)(0x1C35u);
            pc = 0x1D4Bu; break;
        case 0x1D4Bu:
            vm->cpu.ip = 0x1D4Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D4Cu; break;
        case 0x1D4Cu:
            vm->cpu.ip = 0x1D4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D4Du; break;
        case 0x1D4Du:
            vm->cpu.ip = 0x1D4Du;
            st = pr_vm_call_far(vm, 0x1D52u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D52u:
            vm->cpu.ip = 0x1D52u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1D55u; break;
        case 0x1D55u:
            vm->cpu.ip = 0x1D55u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D56u; break;
        case 0x1D56u:
            vm->cpu.ip = 0x1D56u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D57u; break;
        case 0x1D57u:
            vm->cpu.ip = 0x1D57u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1D5Au; break;
        case 0x1D5Au:
            vm->cpu.ip = 0x1D5Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D5Bu; break;
        case 0x1D5Bu:
            vm->cpu.ip = 0x1D5Bu;
            st = pr_vm_call_far(vm, 0x1D60u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D60u:
            vm->cpu.ip = 0x1D60u;
            pc = 0x1D8Au; break;
        case 0x1D62u:
            vm->cpu.ip = 0x1D62u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED4u));
            pc = 0x1D66u; break;
        case 0x1D66u:
            vm->cpu.ip = 0x1D66u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D67u; break;
        case 0x1D67u:
            vm->cpu.ip = 0x1D67u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D68u; break;
        case 0x1D68u:
            vm->cpu.ip = 0x1D68u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1D6Bu; break;
        case 0x1D6Bu:
            vm->cpu.ip = 0x1D6Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D6Cu; break;
        case 0x1D6Cu:
            vm->cpu.ip = 0x1D6Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D6Du; break;
        case 0x1D6Du:
            vm->cpu.ip = 0x1D6Du;
            st = pr_vm_call_far(vm, 0x1D72u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D72u:
            vm->cpu.ip = 0x1D72u;
            vm->cpu.di = (uint16_t)(0x1C44u);
            pc = 0x1D75u; break;
        case 0x1D75u:
            vm->cpu.ip = 0x1D75u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D76u; break;
        case 0x1D76u:
            vm->cpu.ip = 0x1D76u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D77u; break;
        case 0x1D77u:
            vm->cpu.ip = 0x1D77u;
            st = pr_vm_call_far(vm, 0x1D7Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D7Cu:
            vm->cpu.ip = 0x1D7Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1D7Fu; break;
        case 0x1D7Fu:
            vm->cpu.ip = 0x1D7Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D80u; break;
        case 0x1D80u:
            vm->cpu.ip = 0x1D80u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D81u; break;
        case 0x1D81u:
            vm->cpu.ip = 0x1D81u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1D84u; break;
        case 0x1D84u:
            vm->cpu.ip = 0x1D84u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D85u; break;
        case 0x1D85u:
            vm->cpu.ip = 0x1D85u;
            st = pr_vm_call_far(vm, 0x1D8Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D8Au:
            vm->cpu.ip = 0x1D8Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED4u));
            pc = 0x1D8Eu; break;
        case 0x1D8Eu:
            vm->cpu.ip = 0x1D8Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D8Fu; break;
        case 0x1D8Fu:
            vm->cpu.ip = 0x1D8Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D90u; break;
        case 0x1D90u:
            vm->cpu.ip = 0x1D90u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1D93u; break;
        case 0x1D93u:
            vm->cpu.ip = 0x1D93u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D94u; break;
        case 0x1D94u:
            vm->cpu.ip = 0x1D94u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D95u; break;
        case 0x1D95u:
            vm->cpu.ip = 0x1D95u;
            st = pr_vm_call_far(vm, 0x1D9Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D9Au:
            vm->cpu.ip = 0x1D9Au;
            vm->cpu.di = (uint16_t)(0x1C54u);
            pc = 0x1D9Du; break;
        case 0x1D9Du:
            vm->cpu.ip = 0x1D9Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D9Eu; break;
        case 0x1D9Eu:
            vm->cpu.ip = 0x1D9Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D9Fu; break;
        case 0x1D9Fu:
            vm->cpu.ip = 0x1D9Fu;
            st = pr_vm_call_far(vm, 0x1DA4u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DA4u:
            vm->cpu.ip = 0x1DA4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1DA7u; break;
        case 0x1DA7u:
            vm->cpu.ip = 0x1DA7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DA8u; break;
        case 0x1DA8u:
            vm->cpu.ip = 0x1DA8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DA9u; break;
        case 0x1DA9u:
            vm->cpu.ip = 0x1DA9u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1DACu; break;
        case 0x1DACu:
            vm->cpu.ip = 0x1DACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DADu; break;
        case 0x1DADu:
            vm->cpu.ip = 0x1DADu;
            st = pr_vm_call_far(vm, 0x1DB2u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DB2u:
            vm->cpu.ip = 0x1DB2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x1DB5u; break;
        case 0x1DB5u:
            vm->cpu.ip = 0x1DB5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DB6u; break;
        case 0x1DB6u:
            vm->cpu.ip = 0x1DB6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DB7u; break;
        case 0x1DB7u:
            vm->cpu.ip = 0x1DB7u;
            vm->cpu.di = (uint16_t)(0x1BF1u);
            pc = 0x1DBAu; break;
        case 0x1DBAu:
            vm->cpu.ip = 0x1DBAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1DBBu; break;
        case 0x1DBBu:
            vm->cpu.ip = 0x1DBBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DBCu; break;
        case 0x1DBCu:
            vm->cpu.ip = 0x1DBCu;
            st = pr_vm_call_far(vm, 0x1DC1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DC1u:
            vm->cpu.ip = 0x1DC1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x1DC4u; break;
        case 0x1DC4u:
            vm->cpu.ip = 0x1DC4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DC5u; break;
        case 0x1DC5u:
            vm->cpu.ip = 0x1DC5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DC6u; break;
        case 0x1DC6u:
            vm->cpu.ip = 0x1DC6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1DC8u; break;
        case 0x1DC8u:
            vm->cpu.ip = 0x1DC8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DC9u; break;
        case 0x1DC9u:
            vm->cpu.ip = 0x1DC9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1DCBu; break;
        case 0x1DCBu:
            vm->cpu.ip = 0x1DCBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DCCu; break;
        case 0x1DCCu:
            vm->cpu.ip = 0x1DCCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1DCEu; break;
        case 0x1DCEu:
            vm->cpu.ip = 0x1DCEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DCFu; break;
        case 0x1DCFu:
            vm->cpu.ip = 0x1DCFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1DD1u; break;
        case 0x1DD1u:
            vm->cpu.ip = 0x1DD1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DD2u; break;
        case 0x1DD2u:
            vm->cpu.ip = 0x1DD2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1DD4u; break;
        case 0x1DD4u:
            vm->cpu.ip = 0x1DD4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DD5u; break;
        case 0x1DD5u:
            vm->cpu.ip = 0x1DD5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x1DD8u; break;
        case 0x1DD8u:
            vm->cpu.ip = 0x1DD8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DD9u; break;
        case 0x1DD9u:
            vm->cpu.ip = 0x1DD9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DDAu; break;
        case 0x1DDAu:
            vm->cpu.ip = 0x1DDAu;
            st = pr_vm_call_far(vm, 0x1DDFu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DDFu:
            vm->cpu.ip = 0x1DDFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DE2u; break;
        case 0x1DE2u:
            vm->cpu.ip = 0x1DE2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1DE5u; break;
        case 0x1DE5u:
            vm->cpu.ip = 0x1DE5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x1DE7u; break;
        case 0x1DE7u:
            vm->cpu.ip = 0x1DE7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1DF8u : 0x1DE9u; break;
        case 0x1DE9u:
            vm->cpu.ip = 0x1DE9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1DEEu; break;
        case 0x1DEEu:
            vm->cpu.ip = 0x1DEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1DF0u; break;
        case 0x1DF0u:
            vm->cpu.ip = 0x1DF0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1DF3u : 0x1DF2u; break;
        case 0x1DF2u:
            vm->cpu.ip = 0x1DF2u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1DF3u; break;
        case 0x1DF3u:
            vm->cpu.ip = 0x1DF3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DF6u; break;
        case 0x1DF6u:
            vm->cpu.ip = 0x1DF6u;
            pc = 0x1E09u; break;
        case 0x1DF8u:
            vm->cpu.ip = 0x1DF8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x1DFAu; break;
        case 0x1DFAu:
            vm->cpu.ip = 0x1DFAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E09u : 0x1DFCu; break;
        case 0x1DFCu:
            vm->cpu.ip = 0x1DFCu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1E01u; break;
        case 0x1E01u:
            vm->cpu.ip = 0x1E01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1E03u; break;
        case 0x1E03u:
            vm->cpu.ip = 0x1E03u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E06u : 0x1E05u; break;
        case 0x1E05u:
            vm->cpu.ip = 0x1E05u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1E06u; break;
        case 0x1E06u:
            vm->cpu.ip = 0x1E06u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1E09u; break;
        case 0x1E09u:
            vm->cpu.ip = 0x1E09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1E0Cu; break;
        case 0x1E0Cu:
            vm->cpu.ip = 0x1E0Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E0Du; break;
        case 0x1E0Du:
            vm->cpu.ip = 0x1E0Du;
            vm->cpu.di = (uint16_t)(0x1BF0u);
            pc = 0x1E10u; break;
        case 0x1E10u:
            vm->cpu.ip = 0x1E10u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E11u; break;
        case 0x1E11u:
            vm->cpu.ip = 0x1E11u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E12u; break;
        case 0x1E12u:
            vm->cpu.ip = 0x1E12u;
            st = pr_vm_call_far(vm, 0x1E17u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E17u:
            vm->cpu.ip = 0x1E17u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E1Cu : 0x1E19u; break;
        case 0x1E19u:
            vm->cpu.ip = 0x1E19u;
            pc = 0x1D02u; break;
        case 0x1E1Cu:
            vm->cpu.ip = 0x1E1Cu;
            pc = 0x1C64u; break;
        case 0x1E1Fu:
            vm->cpu.ip = 0x1E1Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1E21u; break;
        case 0x1E21u:
            vm->cpu.ip = 0x1E21u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1E22u; break;
        case 0x1E22u:
            vm->cpu.ip = 0x1E22u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_1c59(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_006a_1c59(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
