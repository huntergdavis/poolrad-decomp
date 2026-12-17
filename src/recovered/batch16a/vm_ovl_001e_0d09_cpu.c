#include "poolrad/batch16a_vm.h"

/* OVL_001E_0D09: canonical_seg=0x001E entry=0x0D09 reachable_end=0x0F32 (553 code B, 553 bound B) */
pr_vm_status pr_vm_body_ovl_001e_0d09(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0D09u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0D09u:
            vm->cpu.ip = 0x0D09u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0D0Au; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0D0Cu; break;
        case 0x0D0Cu:
            vm->cpu.ip = 0x0D0Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x007Cu));
            pc = 0x0D0Fu; break;
        case 0x0D0Fu:
            vm->cpu.ip = 0x0D0Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x01u));
            pc = 0x0D14u; break;
        case 0x0D14u:
            vm->cpu.ip = 0x0D14u;
            st = pr_vm_call_far(vm, 0x0D19u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D19u:
            vm->cpu.ip = 0x0D19u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0D1Du; break;
        case 0x0D1Du:
            vm->cpu.ip = 0x0D1Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0D21u; break;
        case 0x0D21u:
            vm->cpu.ip = 0x0D21u;
            st = pr_vm_call_far(vm, 0x0D26u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D26u:
            vm->cpu.ip = 0x0D26u;
            vm->cpu.di = (uint16_t)(0x67F4u);
            pc = 0x0D29u; break;
        case 0x0D29u:
            vm->cpu.ip = 0x0D29u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0D2Au; break;
        case 0x0D2Au:
            vm->cpu.ip = 0x0D2Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D2Bu; break;
        case 0x0D2Bu:
            vm->cpu.ip = 0x0D2Bu;
            vm->cpu.ax = (uint16_t)(0x001Cu);
            pc = 0x0D2Eu; break;
        case 0x0D2Eu:
            vm->cpu.ip = 0x0D2Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D2Fu; break;
        case 0x0D2Fu:
            vm->cpu.ip = 0x0D2Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D31u; break;
        case 0x0D31u:
            vm->cpu.ip = 0x0D31u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D32u; break;
        case 0x0D32u:
            vm->cpu.ip = 0x0D32u;
            st = pr_vm_call_far(vm, 0x0D37u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D37u:
            vm->cpu.ip = 0x0D37u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DC0u), (uint8_t)(0x00u));
            pc = 0x0D3Cu; break;
        case 0x0D3Cu:
            vm->cpu.ip = 0x0D3Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0D40u; break;
        case 0x0D40u:
            vm->cpu.ip = 0x0D40u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x0D43u; break;
        case 0x0D43u:
            vm->cpu.ip = 0x0D43u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D44u; break;
        case 0x0D44u:
            vm->cpu.ip = 0x0D44u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D45u; break;
        case 0x0D45u:
            vm->cpu.ip = 0x0D45u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD2u));
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D49u; break;
        case 0x0D49u:
            vm->cpu.ip = 0x0D49u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D4Au; break;
        case 0x0D4Au:
            vm->cpu.ip = 0x0D4Au;
            st = pr_vm_call_far(vm, 0x0D4Fu, 0x008Fu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D4Fu:
            vm->cpu.ip = 0x0D4Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D53u; break;
        case 0x0D53u:
            vm->cpu.ip = 0x0D53u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D6Au : 0x0D55u; break;
        case 0x0D55u:
            vm->cpu.ip = 0x0D55u;
            vm->cpu.di = (uint16_t)(0x0C3Fu);
            pc = 0x0D58u; break;
        case 0x0D58u:
            vm->cpu.ip = 0x0D58u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D59u; break;
        case 0x0D59u:
            vm->cpu.ip = 0x0D59u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D5Au; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x0D5Du; break;
        case 0x0D5Du:
            vm->cpu.ip = 0x0D5Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D5Eu; break;
        case 0x0D5Eu:
            vm->cpu.ip = 0x0D5Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D5Fu; break;
        case 0x0D5Fu:
            vm->cpu.ip = 0x0D5Fu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0D62u; break;
        case 0x0D62u:
            vm->cpu.ip = 0x0D62u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D63u; break;
        case 0x0D63u:
            vm->cpu.ip = 0x0D63u;
            st = pr_vm_call_far(vm, 0x0D68u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D68u:
            vm->cpu.ip = 0x0D68u;
            pc = 0x0D7Du; break;
        case 0x0D6Au:
            vm->cpu.ip = 0x0D6Au;
            vm->cpu.di = (uint16_t)(0x0C67u);
            pc = 0x0D6Du; break;
        case 0x0D6Du:
            vm->cpu.ip = 0x0D6Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D6Eu; break;
        case 0x0D6Eu:
            vm->cpu.ip = 0x0D6Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D6Fu; break;
        case 0x0D6Fu:
            vm->cpu.ip = 0x0D6Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x0D72u; break;
        case 0x0D72u:
            vm->cpu.ip = 0x0D72u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D73u; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D74u; break;
        case 0x0D74u:
            vm->cpu.ip = 0x0D74u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0D77u; break;
        case 0x0D77u:
            vm->cpu.ip = 0x0D77u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D78u; break;
        case 0x0D78u:
            vm->cpu.ip = 0x0D78u;
            st = pr_vm_call_far(vm, 0x0D7Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCFu));
            pc = 0x0D80u; break;
        case 0x0D80u:
            vm->cpu.ip = 0x0D80u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D81u; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D82u; break;
        case 0x0D82u:
            vm->cpu.ip = 0x0D82u;
            vm->cpu.di = (uint16_t)(0x0C84u);
            pc = 0x0D85u; break;
        case 0x0D85u:
            vm->cpu.ip = 0x0D85u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D86u; break;
        case 0x0D86u:
            vm->cpu.ip = 0x0D86u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D87u; break;
        case 0x0D87u:
            vm->cpu.ip = 0x0D87u;
            st = pr_vm_call_far(vm, 0x0D8Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D8Cu:
            vm->cpu.ip = 0x0D8Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x0D8Fu; break;
        case 0x0D8Fu:
            vm->cpu.ip = 0x0D8Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D90u; break;
        case 0x0D90u:
            vm->cpu.ip = 0x0D90u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D91u; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D94u; break;
        case 0x0D94u:
            vm->cpu.ip = 0x0D94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0D96u; break;
        case 0x0D96u:
            vm->cpu.ip = 0x0D96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D97u; break;
        case 0x0D97u:
            vm->cpu.ip = 0x0D97u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0D99u; break;
        case 0x0D99u:
            vm->cpu.ip = 0x0D99u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D9Au; break;
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D9Cu; break;
        case 0x0D9Cu:
            vm->cpu.ip = 0x0D9Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D9Du; break;
        case 0x0D9Du:
            vm->cpu.ip = 0x0D9Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D9Fu; break;
        case 0x0D9Fu:
            vm->cpu.ip = 0x0D9Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DA0u; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x0DA3u; break;
        case 0x0DA3u:
            vm->cpu.ip = 0x0DA3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DA4u; break;
        case 0x0DA4u:
            vm->cpu.ip = 0x0DA4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DA5u; break;
        case 0x0DA5u:
            vm->cpu.ip = 0x0DA5u;
            st = pr_vm_call_far(vm, 0x0DAAu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DAAu:
            vm->cpu.ip = 0x0DAAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DADu; break;
        case 0x0DADu:
            vm->cpu.ip = 0x0DADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DB0u; break;
        case 0x0DB0u:
            vm->cpu.ip = 0x0DB0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x0DB2u; break;
        case 0x0DB2u:
            vm->cpu.ip = 0x0DB2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DC1u : 0x0DB4u; break;
        case 0x0DB4u:
            vm->cpu.ip = 0x0DB4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DB8u; break;
        case 0x0DB8u:
            vm->cpu.ip = 0x0DB8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DBEu : 0x0DBAu; break;
        case 0x0DBAu:
            vm->cpu.ip = 0x0DBAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DBBu; break;
        case 0x0DBBu:
            vm->cpu.ip = 0x0DBBu;
            st = pr_vm_call_near(vm, 0x0DBEu, 0x09D7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            pc = 0x0EF7u; break;
        case 0x0DC1u:
            vm->cpu.ip = 0x0DC1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x0DC3u; break;
        case 0x0DC3u:
            vm->cpu.ip = 0x0DC3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DD2u : 0x0DC5u; break;
        case 0x0DC5u:
            vm->cpu.ip = 0x0DC5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x0DC8u; break;
        case 0x0DC8u:
            vm->cpu.ip = 0x0DC8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DC9u; break;
        case 0x0DC9u:
            vm->cpu.ip = 0x0DC9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DCAu; break;
        case 0x0DCAu:
            vm->cpu.ip = 0x0DCAu;
            st = pr_vm_call_far(vm, 0x0DCFu, 0x0085u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DCFu:
            vm->cpu.ip = 0x0DCFu;
            pc = 0x0EF7u; break;
        case 0x0DD2u:
            vm->cpu.ip = 0x0DD2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x0DD4u; break;
        case 0x0DD4u:
            vm->cpu.ip = 0x0DD4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DDEu : 0x0DD6u; break;
        case 0x0DD6u:
            vm->cpu.ip = 0x0DD6u;
            st = pr_vm_call_far(vm, 0x0DDBu, 0x008Fu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DDBu:
            vm->cpu.ip = 0x0DDBu;
            pc = 0x0EF7u; break;
        case 0x0DDEu:
            vm->cpu.ip = 0x0DDEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x0DE0u; break;
        case 0x0DE0u:
            vm->cpu.ip = 0x0DE0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DF0u : 0x0DE2u; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DE6u; break;
        case 0x0DE6u:
            vm->cpu.ip = 0x0DE6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DEDu : 0x0DE8u; break;
        case 0x0DE8u:
            vm->cpu.ip = 0x0DE8u;
            st = pr_vm_call_far(vm, 0x0DEDu, 0x008Fu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DEDu:
            vm->cpu.ip = 0x0DEDu;
            pc = 0x0EF7u; break;
        case 0x0DF0u:
            vm->cpu.ip = 0x0DF0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x0DF2u; break;
        case 0x0DF2u:
            vm->cpu.ip = 0x0DF2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DFCu : 0x0DF4u; break;
        case 0x0DF4u:
            vm->cpu.ip = 0x0DF4u;
            st = pr_vm_call_far(vm, 0x0DF9u, 0x008Fu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DF9u:
            vm->cpu.ip = 0x0DF9u;
            pc = 0x0EF7u; break;
        case 0x0DFCu:
            vm->cpu.ip = 0x0DFCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x41u);
            pc = 0x0DFEu; break;
        case 0x0DFEu:
            vm->cpu.ip = 0x0DFEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E0Du : 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x0E03u; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E04u; break;
        case 0x0E04u:
            vm->cpu.ip = 0x0E04u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E05u; break;
        case 0x0E05u:
            vm->cpu.ip = 0x0E05u;
            st = pr_vm_call_far(vm, 0x0E0Au, 0x008Fu, 0x0066u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E0Au:
            vm->cpu.ip = 0x0E0Au;
            pc = 0x0EF7u; break;
        case 0x0E0Du:
            vm->cpu.ip = 0x0E0Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x0E0Fu; break;
        case 0x0E0Fu:
            vm->cpu.ip = 0x0E0Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0E14u : 0x0E11u; break;
        case 0x0E11u:
            vm->cpu.ip = 0x0E11u;
            pc = 0x0EDBu; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x0E17u; break;
        case 0x0E17u:
            vm->cpu.ip = 0x0E17u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E18u; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E19u; break;
        case 0x0E19u:
            vm->cpu.ip = 0x0E19u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD2u));
            pc = 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E1Du; break;
        case 0x0E1Du:
            vm->cpu.ip = 0x0E1Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E1Eu; break;
        case 0x0E1Eu:
            vm->cpu.ip = 0x0E1Eu;
            st = pr_vm_call_far(vm, 0x0E23u, 0x008Fu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E23u:
            vm->cpu.ip = 0x0E23u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E27u; break;
        case 0x0E27u:
            vm->cpu.ip = 0x0E27u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E2Cu : 0x0E29u; break;
        case 0x0E29u:
            vm->cpu.ip = 0x0E29u;
            pc = 0x0ED5u; break;
        case 0x0E2Cu:
            vm->cpu.ip = 0x0E2Cu;
            vm->cpu.di = (uint16_t)(0x0C85u);
            pc = 0x0E2Fu; break;
        case 0x0E2Fu:
            vm->cpu.ip = 0x0E2Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E30u; break;
        case 0x0E30u:
            vm->cpu.ip = 0x0E30u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E31u; break;
        case 0x0E31u:
            vm->cpu.ip = 0x0E31u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x0E34u; break;
        case 0x0E34u:
            vm->cpu.ip = 0x0E34u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E35u; break;
        case 0x0E35u:
            vm->cpu.ip = 0x0E35u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E36u; break;
        case 0x0E36u:
            vm->cpu.ip = 0x0E36u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0E39u; break;
        case 0x0E39u:
            vm->cpu.ip = 0x0E39u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E3Au; break;
        case 0x0E3Au:
            vm->cpu.ip = 0x0E3Au;
            st = pr_vm_call_far(vm, 0x0E3Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E3Fu:
            vm->cpu.ip = 0x0E3Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E41u; break;
        case 0x0E41u:
            vm->cpu.ip = 0x0E41u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E42u; break;
        case 0x0E42u:
            vm->cpu.ip = 0x0E42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0E44u; break;
        case 0x0E44u:
            vm->cpu.ip = 0x0E44u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E45u; break;
        case 0x0E45u:
            vm->cpu.ip = 0x0E45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0E47u; break;
        case 0x0E47u:
            vm->cpu.ip = 0x0E47u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E48u; break;
        case 0x0E48u:
            vm->cpu.ip = 0x0E48u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0E4Au; break;
        case 0x0E4Au:
            vm->cpu.ip = 0x0E4Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E4Bu; break;
        case 0x0E4Bu:
            vm->cpu.ip = 0x0E4Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0E4Du; break;
        case 0x0E4Du:
            vm->cpu.ip = 0x0E4Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E4Eu; break;
        case 0x0E4Eu:
            vm->cpu.ip = 0x0E4Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E50u; break;
        case 0x0E50u:
            vm->cpu.ip = 0x0E50u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E51u; break;
        case 0x0E51u:
            vm->cpu.ip = 0x0E51u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF85u));
            pc = 0x0E54u; break;
        case 0x0E54u:
            vm->cpu.ip = 0x0E54u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E55u; break;
        case 0x0E55u:
            vm->cpu.ip = 0x0E55u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E56u; break;
        case 0x0E56u:
            vm->cpu.ip = 0x0E56u;
            vm->cpu.di = (uint16_t)(0x0C8Eu);
            pc = 0x0E59u; break;
        case 0x0E59u:
            vm->cpu.ip = 0x0E59u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E5Au; break;
        case 0x0E5Au:
            vm->cpu.ip = 0x0E5Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E5Bu; break;
        case 0x0E5Bu:
            vm->cpu.ip = 0x0E5Bu;
            st = pr_vm_call_far(vm, 0x0E60u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E60u:
            vm->cpu.ip = 0x0E60u;
            st = pr_vm_call_far(vm, 0x0E65u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E65u:
            vm->cpu.ip = 0x0E65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E67u; break;
        case 0x0E67u:
            vm->cpu.ip = 0x0E67u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E68u; break;
        case 0x0E68u:
            vm->cpu.ip = 0x0E68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0E6Au; break;
        case 0x0E6Au:
            vm->cpu.ip = 0x0E6Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E6Bu; break;
        case 0x0E6Bu:
            vm->cpu.ip = 0x0E6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0E6Du; break;
        case 0x0E6Du:
            vm->cpu.ip = 0x0E6Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E6Eu; break;
        case 0x0E6Eu:
            vm->cpu.ip = 0x0E6Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0E70u; break;
        case 0x0E70u:
            vm->cpu.ip = 0x0E70u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E71u; break;
        case 0x0E71u:
            vm->cpu.ip = 0x0E71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0E73u; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E74u; break;
        case 0x0E74u:
            vm->cpu.ip = 0x0E74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E76u; break;
        case 0x0E76u:
            vm->cpu.ip = 0x0E76u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E77u; break;
        case 0x0E77u:
            vm->cpu.ip = 0x0E77u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA0u));
            pc = 0x0E7Au; break;
        case 0x0E7Au:
            vm->cpu.ip = 0x0E7Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E7Bu; break;
        case 0x0E7Bu:
            vm->cpu.ip = 0x0E7Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E7Cu; break;
        case 0x0E7Cu:
            vm->cpu.ip = 0x0E7Cu;
            vm->cpu.di = (uint16_t)(0x0CD9u);
            pc = 0x0E7Fu; break;
        case 0x0E7Fu:
            vm->cpu.ip = 0x0E7Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E80u; break;
        case 0x0E80u:
            vm->cpu.ip = 0x0E80u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E81u; break;
        case 0x0E81u:
            vm->cpu.ip = 0x0E81u;
            st = pr_vm_call_far(vm, 0x0E86u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E86u:
            vm->cpu.ip = 0x0E86u;
            st = pr_vm_call_far(vm, 0x0E8Bu, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E8Bu:
            vm->cpu.ip = 0x0E8Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCFu));
            pc = 0x0E8Eu; break;
        case 0x0E8Eu:
            vm->cpu.ip = 0x0E8Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E8Fu; break;
        case 0x0E8Fu:
            vm->cpu.ip = 0x0E8Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E90u; break;
        case 0x0E90u:
            vm->cpu.ip = 0x0E90u;
            vm->cpu.di = (uint16_t)(0x0C84u);
            pc = 0x0E93u; break;
        case 0x0E93u:
            vm->cpu.ip = 0x0E93u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E94u; break;
        case 0x0E94u:
            vm->cpu.ip = 0x0E94u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E95u; break;
        case 0x0E95u:
            vm->cpu.ip = 0x0E95u;
            st = pr_vm_call_far(vm, 0x0E9Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E9Au:
            vm->cpu.ip = 0x0E9Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x0E9Du; break;
        case 0x0E9Du:
            vm->cpu.ip = 0x0E9Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E9Eu; break;
        case 0x0E9Eu:
            vm->cpu.ip = 0x0E9Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E9Fu; break;
        case 0x0E9Fu:
            vm->cpu.ip = 0x0E9Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0EA1u; break;
        case 0x0EA1u:
            vm->cpu.ip = 0x0EA1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EA2u; break;
        case 0x0EA2u:
            vm->cpu.ip = 0x0EA2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0EA4u; break;
        case 0x0EA4u:
            vm->cpu.ip = 0x0EA4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EA5u; break;
        case 0x0EA5u:
            vm->cpu.ip = 0x0EA5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0EA7u; break;
        case 0x0EA7u:
            vm->cpu.ip = 0x0EA7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EA8u; break;
        case 0x0EA8u:
            vm->cpu.ip = 0x0EA8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0EAAu; break;
        case 0x0EAAu:
            vm->cpu.ip = 0x0EAAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EABu; break;
        case 0x0EABu:
            vm->cpu.ip = 0x0EABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0EADu; break;
        case 0x0EADu:
            vm->cpu.ip = 0x0EADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EAEu; break;
        case 0x0EAEu:
            vm->cpu.ip = 0x0EAEu;
            st = pr_vm_call_far(vm, 0x0EB3u, 0x002Bu, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EB3u:
            vm->cpu.ip = 0x0EB3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EB6u; break;
        case 0x0EB6u:
            vm->cpu.ip = 0x0EB6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0EBAu; break;
        case 0x0EBAu:
            vm->cpu.ip = 0x0EBAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EC2u : 0x0EBCu; break;
        case 0x0EBCu:
            vm->cpu.ip = 0x0EBCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0EC0u; break;
        case 0x0EC0u:
            vm->cpu.ip = 0x0EC0u;
            pc = 0x0ED3u; break;
        case 0x0EC2u:
            vm->cpu.ip = 0x0EC2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0EC4u; break;
        case 0x0EC4u:
            vm->cpu.ip = 0x0EC4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EC5u; break;
        case 0x0EC5u:
            vm->cpu.ip = 0x0EC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0EC7u; break;
        case 0x0EC7u:
            vm->cpu.ip = 0x0EC7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EC8u; break;
        case 0x0EC8u:
            vm->cpu.ip = 0x0EC8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0ECAu; break;
        case 0x0ECAu:
            vm->cpu.ip = 0x0ECAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ECBu; break;
        case 0x0ECBu:
            vm->cpu.ip = 0x0ECBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0ECDu; break;
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ECEu; break;
        case 0x0ECEu:
            vm->cpu.ip = 0x0ECEu;
            st = pr_vm_call_far(vm, 0x0ED3u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ED3u:
            vm->cpu.ip = 0x0ED3u;
            pc = 0x0ED9u; break;
        case 0x0ED5u:
            vm->cpu.ip = 0x0ED5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0ED9u; break;
        case 0x0ED9u:
            vm->cpu.ip = 0x0ED9u;
            pc = 0x0EF7u; break;
        case 0x0EDBu:
            vm->cpu.ip = 0x0EDBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x0EDDu; break;
        case 0x0EDDu:
            vm->cpu.ip = 0x0EDDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EEAu : 0x0EDFu; break;
        case 0x0EDFu:
            vm->cpu.ip = 0x0EDFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0EE2u; break;
        case 0x0EE2u:
            vm->cpu.ip = 0x0EE2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EE3u; break;
        case 0x0EE3u:
            vm->cpu.ip = 0x0EE3u;
            st = pr_vm_call_far(vm, 0x0EE8u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EE8u:
            vm->cpu.ip = 0x0EE8u;
            pc = 0x0EF7u; break;
        case 0x0EEAu:
            vm->cpu.ip = 0x0EEAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x0EECu; break;
        case 0x0EECu:
            vm->cpu.ip = 0x0EECu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EF7u : 0x0EEEu; break;
        case 0x0EEEu:
            vm->cpu.ip = 0x0EEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0EF1u; break;
        case 0x0EF1u:
            vm->cpu.ip = 0x0EF1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EF2u; break;
        case 0x0EF2u:
            vm->cpu.ip = 0x0EF2u;
            st = pr_vm_call_far(vm, 0x0EF7u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EF7u:
            vm->cpu.ip = 0x0EF7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0EFAu; break;
        case 0x0EFAu:
            vm->cpu.ip = 0x0EFAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x42u);
            pc = 0x0EFCu; break;
        case 0x0EFCu:
            vm->cpu.ip = 0x0EFCu;
            pc = pr_cc_e(&vm->cpu) ? 0x0F02u : 0x0EFEu; break;
        case 0x0EFEu:
            vm->cpu.ip = 0x0EFEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x0F00u; break;
        case 0x0F00u:
            vm->cpu.ip = 0x0F00u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F09u : 0x0F02u; break;
        case 0x0F02u:
            vm->cpu.ip = 0x0F02u;
            st = pr_vm_call_far(vm, 0x0F07u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F07u:
            vm->cpu.ip = 0x0F07u;
            pc = 0x0F18u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x41u);
            pc = 0x0F0Bu; break;
        case 0x0F0Bu:
            vm->cpu.ip = 0x0F0Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F18u : 0x0F0Du; break;
        case 0x0F0Du:
            vm->cpu.ip = 0x0F0Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F11u; break;
        case 0x0F11u:
            vm->cpu.ip = 0x0F11u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F18u : 0x0F13u; break;
        case 0x0F13u:
            vm->cpu.ip = 0x0F13u;
            st = pr_vm_call_far(vm, 0x0F18u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F18u:
            vm->cpu.ip = 0x0F18u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0F1Cu; break;
        case 0x0F1Cu:
            vm->cpu.ip = 0x0F1Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0F20u; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            st = pr_vm_call_far(vm, 0x0F25u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F25u:
            vm->cpu.ip = 0x0F25u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F29u; break;
        case 0x0F29u:
            vm->cpu.ip = 0x0F29u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F2Eu : 0x0F2Bu; break;
        case 0x0F2Bu:
            vm->cpu.ip = 0x0F2Bu;
            pc = 0x0D40u; break;
        case 0x0F2Eu:
            vm->cpu.ip = 0x0F2Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0F30u; break;
        case 0x0F30u:
            vm->cpu.ip = 0x0F30u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0F31u; break;
        case 0x0F31u:
            vm->cpu.ip = 0x0F31u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_0d09(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_0d09(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
