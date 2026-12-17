#include "poolrad/batch16b_vm.h"

/* OVL_0068_0D6D: canonical_seg=0x0068 entry=0x0D6D reachable_end=0x10A7 (826 code B, 826 bound B) */
pr_vm_status pr_vm_body_ovl_0068_0d6d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0D6Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0D6Du:
            vm->cpu.ip = 0x0D6Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0D6Eu; break;
        case 0x0D6Eu:
            vm->cpu.ip = 0x0D6Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0D70u; break;
        case 0x0D70u:
            vm->cpu.ip = 0x0D70u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x012Cu));
            pc = 0x0D74u; break;
        case 0x0D74u:
            vm->cpu.ip = 0x0D74u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0D78u; break;
        case 0x0D78u:
            vm->cpu.ip = 0x0D78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49FAu))));
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0D82u : 0x0D7Fu; break;
        case 0x0D7Fu:
            vm->cpu.ip = 0x0D7Fu;
            pc = 0x1050u; break;
        case 0x0D82u:
            vm->cpu.ip = 0x0D82u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0D86u; break;
        case 0x0D86u:
            vm->cpu.ip = 0x0D86u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0592u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00FFu); }
            pc = 0x0D8Du; break;
        case 0x0D8Du:
            vm->cpu.ip = 0x0D8Du;
            pc = pr_cc_b(&vm->cpu) ? 0x0D92u : 0x0D8Fu; break;
        case 0x0D8Fu:
            vm->cpu.ip = 0x0D8Fu;
            pc = 0x1043u; break;
        case 0x0D92u:
            vm->cpu.ip = 0x0D92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0D95u; break;
        case 0x0D95u:
            vm->cpu.ip = 0x0D95u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D96u; break;
        case 0x0D96u:
            vm->cpu.ip = 0x0D96u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0D99u; break;
        case 0x0D99u:
            vm->cpu.ip = 0x0D99u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D9Au; break;
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0D9Du; break;
        case 0x0D9Du:
            vm->cpu.ip = 0x0D9Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D9Eu; break;
        case 0x0D9Eu:
            vm->cpu.ip = 0x0D9Eu;
            st = pr_vm_call_far(vm, 0x0DA3u, 0x03D5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DA3u:
            vm->cpu.ip = 0x0DA3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0DA5u; break;
        case 0x0DA5u:
            vm->cpu.ip = 0x0DA5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DAEu : 0x0DA7u; break;
        case 0x0DA7u:
            vm->cpu.ip = 0x0DA7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0DABu; break;
        case 0x0DABu:
            vm->cpu.ip = 0x0DABu;
            pc = 0x1027u; break;
        case 0x0DAEu:
            vm->cpu.ip = 0x0DAEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0DB0u; break;
        case 0x0DB0u:
            vm->cpu.ip = 0x0DB0u;
            pc = pr_cc_e(&vm->cpu) ? 0x0DB5u : 0x0DB2u; break;
        case 0x0DB2u:
            vm->cpu.ip = 0x0DB2u;
            pc = 0x0EEDu; break;
        case 0x0DB5u:
            vm->cpu.ip = 0x0DB5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(0x00u));
            pc = 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DDEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DBEu; break;
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            pc = pr_cc_e(&vm->cpu) ? 0x0DD3u : 0x0DC0u; break;
        case 0x0DC0u:
            vm->cpu.ip = 0x0DC0u;
            vm->cpu.di = (uint16_t)(0x0D4Cu);
            pc = 0x0DC3u; break;
        case 0x0DC3u:
            vm->cpu.ip = 0x0DC3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DC4u; break;
        case 0x0DC4u:
            vm->cpu.ip = 0x0DC4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DC5u; break;
        case 0x0DC5u:
            vm->cpu.ip = 0x0DC5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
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
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0DCDu; break;
        case 0x0DCDu:
            vm->cpu.ip = 0x0DCDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DCEu; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            st = pr_vm_call_far(vm, 0x0DD3u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DD3u:
            vm->cpu.ip = 0x0DD3u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DDFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DD8u; break;
        case 0x0DD8u:
            vm->cpu.ip = 0x0DD8u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E0Du : 0x0DDAu; break;
        case 0x0DDAu:
            vm->cpu.ip = 0x0DDAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x0DDCu; break;
        case 0x0DDCu:
            vm->cpu.ip = 0x0DDCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DDEu; break;
        case 0x0DDEu:
            vm->cpu.ip = 0x0DDEu;
            st = pr_vm_call_near(vm, 0x0DE1u, 0x0236u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DE1u:
            vm->cpu.ip = 0x0DE1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0DE3u; break;
        case 0x0DE3u:
            vm->cpu.ip = 0x0DE3u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E0Du : 0x0DE5u; break;
        case 0x0DE5u:
            vm->cpu.ip = 0x0DE5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED4u));
            pc = 0x0DE9u; break;
        case 0x0DE9u:
            vm->cpu.ip = 0x0DE9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DEAu; break;
        case 0x0DEAu:
            vm->cpu.ip = 0x0DEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DEBu; break;
        case 0x0DEBu:
            vm->cpu.ip = 0x0DEBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0DEEu; break;
        case 0x0DEEu:
            vm->cpu.ip = 0x0DEEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DEFu; break;
        case 0x0DEFu:
            vm->cpu.ip = 0x0DEFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DF0u; break;
        case 0x0DF0u:
            vm->cpu.ip = 0x0DF0u;
            st = pr_vm_call_far(vm, 0x0DF5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DF5u:
            vm->cpu.ip = 0x0DF5u;
            vm->cpu.di = (uint16_t)(0x0D51u);
            pc = 0x0DF8u; break;
        case 0x0DF8u:
            vm->cpu.ip = 0x0DF8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DF9u; break;
        case 0x0DF9u:
            vm->cpu.ip = 0x0DF9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DFAu; break;
        case 0x0DFAu:
            vm->cpu.ip = 0x0DFAu;
            st = pr_vm_call_far(vm, 0x0DFFu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DFFu:
            vm->cpu.ip = 0x0DFFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0E02u; break;
        case 0x0E02u:
            vm->cpu.ip = 0x0E02u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E03u; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E04u; break;
        case 0x0E04u:
            vm->cpu.ip = 0x0E04u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0E07u; break;
        case 0x0E07u:
            vm->cpu.ip = 0x0E07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E08u; break;
        case 0x0E08u:
            vm->cpu.ip = 0x0E08u;
            st = pr_vm_call_far(vm, 0x0E0Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E0Du:
            vm->cpu.ip = 0x0E0Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DE0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E12u; break;
        case 0x0E12u:
            vm->cpu.ip = 0x0E12u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E47u : 0x0E14u; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Fu));
            pc = 0x0E16u; break;
        case 0x0E16u:
            vm->cpu.ip = 0x0E16u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E17u; break;
        case 0x0E17u:
            vm->cpu.ip = 0x0E17u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E18u; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            st = pr_vm_call_near(vm, 0x0E1Bu, 0x05EEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E1Bu:
            vm->cpu.ip = 0x0E1Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0E1Du; break;
        case 0x0E1Du:
            vm->cpu.ip = 0x0E1Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0E47u : 0x0E1Fu; break;
        case 0x0E1Fu:
            vm->cpu.ip = 0x0E1Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED4u));
            pc = 0x0E23u; break;
        case 0x0E23u:
            vm->cpu.ip = 0x0E23u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E24u; break;
        case 0x0E24u:
            vm->cpu.ip = 0x0E24u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E25u; break;
        case 0x0E25u:
            vm->cpu.ip = 0x0E25u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0E28u; break;
        case 0x0E28u:
            vm->cpu.ip = 0x0E28u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E29u; break;
        case 0x0E29u:
            vm->cpu.ip = 0x0E29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E2Au; break;
        case 0x0E2Au:
            vm->cpu.ip = 0x0E2Au;
            st = pr_vm_call_far(vm, 0x0E2Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E2Fu:
            vm->cpu.ip = 0x0E2Fu;
            vm->cpu.di = (uint16_t)(0x0D57u);
            pc = 0x0E32u; break;
        case 0x0E32u:
            vm->cpu.ip = 0x0E32u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E33u; break;
        case 0x0E33u:
            vm->cpu.ip = 0x0E33u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E34u; break;
        case 0x0E34u:
            vm->cpu.ip = 0x0E34u;
            st = pr_vm_call_far(vm, 0x0E39u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E39u:
            vm->cpu.ip = 0x0E39u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0E3Cu; break;
        case 0x0E3Cu:
            vm->cpu.ip = 0x0E3Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E3Du; break;
        case 0x0E3Du:
            vm->cpu.ip = 0x0E3Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E3Eu; break;
        case 0x0E3Eu:
            vm->cpu.ip = 0x0E3Eu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0E41u; break;
        case 0x0E41u:
            vm->cpu.ip = 0x0E41u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E42u; break;
        case 0x0E42u:
            vm->cpu.ip = 0x0E42u;
            st = pr_vm_call_far(vm, 0x0E47u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E47u:
            vm->cpu.ip = 0x0E47u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED4u));
            pc = 0x0E4Bu; break;
        case 0x0E4Bu:
            vm->cpu.ip = 0x0E4Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E4Cu; break;
        case 0x0E4Cu:
            vm->cpu.ip = 0x0E4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E4Du; break;
        case 0x0E4Du:
            vm->cpu.ip = 0x0E4Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0E50u; break;
        case 0x0E50u:
            vm->cpu.ip = 0x0E50u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E51u; break;
        case 0x0E51u:
            vm->cpu.ip = 0x0E51u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E52u; break;
        case 0x0E52u:
            vm->cpu.ip = 0x0E52u;
            st = pr_vm_call_far(vm, 0x0E57u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E57u:
            vm->cpu.ip = 0x0E57u;
            vm->cpu.di = (uint16_t)(0x0D5Eu);
            pc = 0x0E5Au; break;
        case 0x0E5Au:
            vm->cpu.ip = 0x0E5Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E5Bu; break;
        case 0x0E5Bu:
            vm->cpu.ip = 0x0E5Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E5Cu; break;
        case 0x0E5Cu:
            vm->cpu.ip = 0x0E5Cu;
            st = pr_vm_call_far(vm, 0x0E61u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E61u:
            vm->cpu.ip = 0x0E61u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0E64u; break;
        case 0x0E64u:
            vm->cpu.ip = 0x0E64u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E65u; break;
        case 0x0E65u:
            vm->cpu.ip = 0x0E65u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E66u; break;
        case 0x0E66u:
            vm->cpu.ip = 0x0E66u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0E69u; break;
        case 0x0E69u:
            vm->cpu.ip = 0x0E69u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E6Au; break;
        case 0x0E6Au:
            vm->cpu.ip = 0x0E6Au;
            st = pr_vm_call_far(vm, 0x0E6Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E6Fu:
            vm->cpu.ip = 0x0E6Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0E72u; break;
        case 0x0E72u:
            vm->cpu.ip = 0x0E72u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E73u; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E74u; break;
        case 0x0E74u:
            vm->cpu.ip = 0x0E74u;
            vm->cpu.di = (uint16_t)(0x0D5Eu);
            pc = 0x0E77u; break;
        case 0x0E77u:
            vm->cpu.ip = 0x0E77u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E78u; break;
        case 0x0E78u:
            vm->cpu.ip = 0x0E78u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E79u; break;
        case 0x0E79u:
            vm->cpu.ip = 0x0E79u;
            st = pr_vm_call_far(vm, 0x0E7Eu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E7Eu:
            vm->cpu.ip = 0x0E7Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E92u : 0x0E80u; break;
        case 0x0E80u:
            vm->cpu.ip = 0x0E80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0E83u; break;
        case 0x0E83u:
            vm->cpu.ip = 0x0E83u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E84u; break;
        case 0x0E84u:
            vm->cpu.ip = 0x0E84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0E87u; break;
        case 0x0E87u:
            vm->cpu.ip = 0x0E87u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E88u; break;
        case 0x0E88u:
            vm->cpu.ip = 0x0E88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0E8Bu; break;
        case 0x0E8Bu:
            vm->cpu.ip = 0x0E8Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E8Cu; break;
        case 0x0E8Cu:
            vm->cpu.ip = 0x0E8Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E8Du; break;
        case 0x0E8Du:
            vm->cpu.ip = 0x0E8Du;
            st = pr_vm_call_near(vm, 0x0E90u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E90u:
            vm->cpu.ip = 0x0E90u;
            pc = 0x0EEAu; break;
        case 0x0E92u:
            vm->cpu.ip = 0x0E92u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCBu));
            pc = 0x0E95u; break;
        case 0x0E95u:
            vm->cpu.ip = 0x0E95u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E96u; break;
        case 0x0E96u:
            vm->cpu.ip = 0x0E96u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E97u; break;
        case 0x0E97u:
            vm->cpu.ip = 0x0E97u;
            vm->cpu.di = (uint16_t)(0x0D64u);
            pc = 0x0E9Au; break;
        case 0x0E9Au:
            vm->cpu.ip = 0x0E9Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E9Bu; break;
        case 0x0E9Bu:
            vm->cpu.ip = 0x0E9Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E9Cu; break;
        case 0x0E9Cu:
            vm->cpu.ip = 0x0E9Cu;
            st = pr_vm_call_far(vm, 0x0EA1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EA1u:
            vm->cpu.ip = 0x0EA1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0EA4u; break;
        case 0x0EA4u:
            vm->cpu.ip = 0x0EA4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EA5u; break;
        case 0x0EA5u:
            vm->cpu.ip = 0x0EA5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EA6u; break;
        case 0x0EA6u:
            vm->cpu.ip = 0x0EA6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0EA8u; break;
        case 0x0EA8u:
            vm->cpu.ip = 0x0EA8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EA9u; break;
        case 0x0EA9u:
            vm->cpu.ip = 0x0EA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0EABu; break;
        case 0x0EABu:
            vm->cpu.ip = 0x0EABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EACu; break;
        case 0x0EACu:
            vm->cpu.ip = 0x0EACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0EAEu; break;
        case 0x0EAEu:
            vm->cpu.ip = 0x0EAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EAFu; break;
        case 0x0EAFu:
            vm->cpu.ip = 0x0EAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0EB1u; break;
        case 0x0EB1u:
            vm->cpu.ip = 0x0EB1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EB2u; break;
        case 0x0EB2u:
            vm->cpu.ip = 0x0EB2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0EB4u; break;
        case 0x0EB4u:
            vm->cpu.ip = 0x0EB4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EB5u; break;
        case 0x0EB5u:
            vm->cpu.ip = 0x0EB5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0EB8u; break;
        case 0x0EB8u:
            vm->cpu.ip = 0x0EB8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EB9u; break;
        case 0x0EB9u:
            vm->cpu.ip = 0x0EB9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EBAu; break;
        case 0x0EBAu:
            vm->cpu.ip = 0x0EBAu;
            st = pr_vm_call_far(vm, 0x0EBFu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EBFu:
            vm->cpu.ip = 0x0EBFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EC2u; break;
        case 0x0EC2u:
            vm->cpu.ip = 0x0EC2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u))));
            pc = 0x0EC5u; break;
        case 0x0EC5u:
            vm->cpu.ip = 0x0EC5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x42u);
            pc = 0x0EC7u; break;
        case 0x0EC7u:
            vm->cpu.ip = 0x0EC7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0ED2u : 0x0EC9u; break;
        case 0x0EC9u:
            vm->cpu.ip = 0x0EC9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0ECAu; break;
        case 0x0ECAu:
            vm->cpu.ip = 0x0ECAu;
            st = pr_vm_call_near(vm, 0x0ECDu, 0x0294u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0ED0u; break;
        case 0x0ED0u:
            vm->cpu.ip = 0x0ED0u;
            pc = 0x0EEAu; break;
        case 0x0ED2u:
            vm->cpu.ip = 0x0ED2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x0ED4u; break;
        case 0x0ED4u:
            vm->cpu.ip = 0x0ED4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EDFu : 0x0ED6u; break;
        case 0x0ED6u:
            vm->cpu.ip = 0x0ED6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0ED7u; break;
        case 0x0ED7u:
            vm->cpu.ip = 0x0ED7u;
            st = pr_vm_call_near(vm, 0x0EDAu, 0x04DFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EDAu:
            vm->cpu.ip = 0x0EDAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EDDu; break;
        case 0x0EDDu:
            vm->cpu.ip = 0x0EDDu;
            pc = 0x0EEAu; break;
        case 0x0EDFu:
            vm->cpu.ip = 0x0EDFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x0EE1u; break;
        case 0x0EE1u:
            vm->cpu.ip = 0x0EE1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EEAu : 0x0EE3u; break;
        case 0x0EE3u:
            vm->cpu.ip = 0x0EE3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EE4u; break;
        case 0x0EE4u:
            vm->cpu.ip = 0x0EE4u;
            st = pr_vm_call_near(vm, 0x0EE7u, 0x0648u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EE7u:
            vm->cpu.ip = 0x0EE7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EEAu; break;
        case 0x0EEAu:
            vm->cpu.ip = 0x0EEAu;
            pc = 0x1027u; break;
        case 0x0EEDu:
            vm->cpu.ip = 0x0EEDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x0EEFu; break;
        case 0x0EEFu:
            vm->cpu.ip = 0x0EEFu;
            pc = pr_cc_e(&vm->cpu) ? 0x0EF4u : 0x0EF1u; break;
        case 0x0EF1u:
            vm->cpu.ip = 0x0EF1u;
            pc = 0x1027u; break;
        case 0x0EF4u:
            vm->cpu.ip = 0x0EF4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(0x00u));
            pc = 0x0EF8u; break;
        case 0x0EF8u:
            vm->cpu.ip = 0x0EF8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DDEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0EFDu; break;
        case 0x0EFDu:
            vm->cpu.ip = 0x0EFDu;
            pc = pr_cc_e(&vm->cpu) ? 0x0F12u : 0x0EFFu; break;
        case 0x0EFFu:
            vm->cpu.ip = 0x0EFFu;
            vm->cpu.di = (uint16_t)(0x0D4Cu);
            pc = 0x0F02u; break;
        case 0x0F02u:
            vm->cpu.ip = 0x0F02u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F03u; break;
        case 0x0F03u:
            vm->cpu.ip = 0x0F03u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F04u; break;
        case 0x0F04u:
            vm->cpu.ip = 0x0F04u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0F07u; break;
        case 0x0F07u:
            vm->cpu.ip = 0x0F07u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F08u; break;
        case 0x0F08u:
            vm->cpu.ip = 0x0F08u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F09u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F0Cu; break;
        case 0x0F0Cu:
            vm->cpu.ip = 0x0F0Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F0Du; break;
        case 0x0F0Du:
            vm->cpu.ip = 0x0F0Du;
            st = pr_vm_call_far(vm, 0x0F12u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F12u:
            vm->cpu.ip = 0x0F12u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DDFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F17u; break;
        case 0x0F17u:
            vm->cpu.ip = 0x0F17u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F4Cu : 0x0F19u; break;
        case 0x0F19u:
            vm->cpu.ip = 0x0F19u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x0F1Bu; break;
        case 0x0F1Bu:
            vm->cpu.ip = 0x0F1Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F1Cu; break;
        case 0x0F1Cu:
            vm->cpu.ip = 0x0F1Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F1Du; break;
        case 0x0F1Du:
            vm->cpu.ip = 0x0F1Du;
            st = pr_vm_call_near(vm, 0x0F20u, 0x0236u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0F22u; break;
        case 0x0F22u:
            vm->cpu.ip = 0x0F22u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F4Cu : 0x0F24u; break;
        case 0x0F24u:
            vm->cpu.ip = 0x0F24u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED4u));
            pc = 0x0F28u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F29u; break;
        case 0x0F29u:
            vm->cpu.ip = 0x0F29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F2Au; break;
        case 0x0F2Au:
            vm->cpu.ip = 0x0F2Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0F2Du; break;
        case 0x0F2Du:
            vm->cpu.ip = 0x0F2Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F2Eu; break;
        case 0x0F2Eu:
            vm->cpu.ip = 0x0F2Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F2Fu; break;
        case 0x0F2Fu:
            vm->cpu.ip = 0x0F2Fu;
            st = pr_vm_call_far(vm, 0x0F34u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F34u:
            vm->cpu.ip = 0x0F34u;
            vm->cpu.di = (uint16_t)(0x0D51u);
            pc = 0x0F37u; break;
        case 0x0F37u:
            vm->cpu.ip = 0x0F37u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F38u; break;
        case 0x0F38u:
            vm->cpu.ip = 0x0F38u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F39u; break;
        case 0x0F39u:
            vm->cpu.ip = 0x0F39u;
            st = pr_vm_call_far(vm, 0x0F3Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F3Eu:
            vm->cpu.ip = 0x0F3Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0F41u; break;
        case 0x0F41u:
            vm->cpu.ip = 0x0F41u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F42u; break;
        case 0x0F42u:
            vm->cpu.ip = 0x0F42u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F43u; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F47u; break;
        case 0x0F47u:
            vm->cpu.ip = 0x0F47u;
            st = pr_vm_call_far(vm, 0x0F4Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F4Cu:
            vm->cpu.ip = 0x0F4Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6DE0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F51u; break;
        case 0x0F51u:
            vm->cpu.ip = 0x0F51u;
            pc = pr_cc_e(&vm->cpu) ? 0x0F86u : 0x0F53u; break;
        case 0x0F53u:
            vm->cpu.ip = 0x0F53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0F55u; break;
        case 0x0F55u:
            vm->cpu.ip = 0x0F55u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F56u; break;
        case 0x0F56u:
            vm->cpu.ip = 0x0F56u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F57u; break;
        case 0x0F57u:
            vm->cpu.ip = 0x0F57u;
            st = pr_vm_call_near(vm, 0x0F5Au, 0x0236u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F5Au:
            vm->cpu.ip = 0x0F5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0F5Cu; break;
        case 0x0F5Cu:
            vm->cpu.ip = 0x0F5Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0F86u : 0x0F5Eu; break;
        case 0x0F5Eu:
            vm->cpu.ip = 0x0F5Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED4u));
            pc = 0x0F62u; break;
        case 0x0F62u:
            vm->cpu.ip = 0x0F62u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F63u; break;
        case 0x0F63u:
            vm->cpu.ip = 0x0F63u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F64u; break;
        case 0x0F64u:
            vm->cpu.ip = 0x0F64u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0F67u; break;
        case 0x0F67u:
            vm->cpu.ip = 0x0F67u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F68u; break;
        case 0x0F68u:
            vm->cpu.ip = 0x0F68u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F69u; break;
        case 0x0F69u:
            vm->cpu.ip = 0x0F69u;
            st = pr_vm_call_far(vm, 0x0F6Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F6Eu:
            vm->cpu.ip = 0x0F6Eu;
            vm->cpu.di = (uint16_t)(0x0D57u);
            pc = 0x0F71u; break;
        case 0x0F71u:
            vm->cpu.ip = 0x0F71u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F72u; break;
        case 0x0F72u:
            vm->cpu.ip = 0x0F72u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F73u; break;
        case 0x0F73u:
            vm->cpu.ip = 0x0F73u;
            st = pr_vm_call_far(vm, 0x0F78u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F78u:
            vm->cpu.ip = 0x0F78u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0F7Bu; break;
        case 0x0F7Bu:
            vm->cpu.ip = 0x0F7Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F7Cu; break;
        case 0x0F7Cu:
            vm->cpu.ip = 0x0F7Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F7Du; break;
        case 0x0F7Du:
            vm->cpu.ip = 0x0F7Du;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F80u; break;
        case 0x0F80u:
            vm->cpu.ip = 0x0F80u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F81u; break;
        case 0x0F81u:
            vm->cpu.ip = 0x0F81u;
            st = pr_vm_call_far(vm, 0x0F86u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F86u:
            vm->cpu.ip = 0x0F86u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED4u));
            pc = 0x0F8Au; break;
        case 0x0F8Au:
            vm->cpu.ip = 0x0F8Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F8Bu; break;
        case 0x0F8Bu:
            vm->cpu.ip = 0x0F8Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F8Cu; break;
        case 0x0F8Cu:
            vm->cpu.ip = 0x0F8Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0F8Fu; break;
        case 0x0F8Fu:
            vm->cpu.ip = 0x0F8Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F90u; break;
        case 0x0F90u:
            vm->cpu.ip = 0x0F90u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F91u; break;
        case 0x0F91u:
            vm->cpu.ip = 0x0F91u;
            st = pr_vm_call_far(vm, 0x0F96u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F96u:
            vm->cpu.ip = 0x0F96u;
            vm->cpu.di = (uint16_t)(0x0D5Eu);
            pc = 0x0F99u; break;
        case 0x0F99u:
            vm->cpu.ip = 0x0F99u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F9Au; break;
        case 0x0F9Au:
            vm->cpu.ip = 0x0F9Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F9Bu; break;
        case 0x0F9Bu:
            vm->cpu.ip = 0x0F9Bu;
            st = pr_vm_call_far(vm, 0x0FA0u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FA0u:
            vm->cpu.ip = 0x0FA0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0FA3u; break;
        case 0x0FA3u:
            vm->cpu.ip = 0x0FA3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FA4u; break;
        case 0x0FA4u:
            vm->cpu.ip = 0x0FA4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FA5u; break;
        case 0x0FA5u:
            vm->cpu.ip = 0x0FA5u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0FA8u; break;
        case 0x0FA8u:
            vm->cpu.ip = 0x0FA8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FA9u; break;
        case 0x0FA9u:
            vm->cpu.ip = 0x0FA9u;
            st = pr_vm_call_far(vm, 0x0FAEu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FAEu:
            vm->cpu.ip = 0x0FAEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0FB1u; break;
        case 0x0FB1u:
            vm->cpu.ip = 0x0FB1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FB2u; break;
        case 0x0FB2u:
            vm->cpu.ip = 0x0FB2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FB3u; break;
        case 0x0FB3u:
            vm->cpu.ip = 0x0FB3u;
            vm->cpu.di = (uint16_t)(0x0D5Eu);
            pc = 0x0FB6u; break;
        case 0x0FB6u:
            vm->cpu.ip = 0x0FB6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FB7u; break;
        case 0x0FB7u:
            vm->cpu.ip = 0x0FB7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FB8u; break;
        case 0x0FB8u:
            vm->cpu.ip = 0x0FB8u;
            st = pr_vm_call_far(vm, 0x0FBDu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FBDu:
            vm->cpu.ip = 0x0FBDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FD1u : 0x0FBFu; break;
        case 0x0FBFu:
            vm->cpu.ip = 0x0FBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FC3u; break;
        case 0x0FC3u:
            vm->cpu.ip = 0x0FC3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0FC6u; break;
        case 0x0FC6u:
            vm->cpu.ip = 0x0FC6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FC7u; break;
        case 0x0FC7u:
            vm->cpu.ip = 0x0FC7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0FCAu; break;
        case 0x0FCAu:
            vm->cpu.ip = 0x0FCAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FCBu; break;
        case 0x0FCBu:
            vm->cpu.ip = 0x0FCBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FCCu; break;
        case 0x0FCCu:
            vm->cpu.ip = 0x0FCCu;
            st = pr_vm_call_near(vm, 0x0FCFu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FCFu:
            vm->cpu.ip = 0x0FCFu;
            pc = 0x1027u; break;
        case 0x0FD1u:
            vm->cpu.ip = 0x0FD1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCBu));
            pc = 0x0FD4u; break;
        case 0x0FD4u:
            vm->cpu.ip = 0x0FD4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FD5u; break;
        case 0x0FD5u:
            vm->cpu.ip = 0x0FD5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FD6u; break;
        case 0x0FD6u:
            vm->cpu.ip = 0x0FD6u;
            vm->cpu.di = (uint16_t)(0x0D64u);
            pc = 0x0FD9u; break;
        case 0x0FD9u:
            vm->cpu.ip = 0x0FD9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FDAu; break;
        case 0x0FDAu:
            vm->cpu.ip = 0x0FDAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FDBu; break;
        case 0x0FDBu:
            vm->cpu.ip = 0x0FDBu;
            st = pr_vm_call_far(vm, 0x0FE0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FE0u:
            vm->cpu.ip = 0x0FE0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x0FE3u; break;
        case 0x0FE3u:
            vm->cpu.ip = 0x0FE3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FE4u; break;
        case 0x0FE4u:
            vm->cpu.ip = 0x0FE4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FE5u; break;
        case 0x0FE5u:
            vm->cpu.ip = 0x0FE5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0FE7u; break;
        case 0x0FE7u:
            vm->cpu.ip = 0x0FE7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FE8u; break;
        case 0x0FE8u:
            vm->cpu.ip = 0x0FE8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0FEAu; break;
        case 0x0FEAu:
            vm->cpu.ip = 0x0FEAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FEBu; break;
        case 0x0FEBu:
            vm->cpu.ip = 0x0FEBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0FEDu; break;
        case 0x0FEDu:
            vm->cpu.ip = 0x0FEDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FEEu; break;
        case 0x0FEEu:
            vm->cpu.ip = 0x0FEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0FF0u; break;
        case 0x0FF0u:
            vm->cpu.ip = 0x0FF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FF1u; break;
        case 0x0FF1u:
            vm->cpu.ip = 0x0FF1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0FF3u; break;
        case 0x0FF3u:
            vm->cpu.ip = 0x0FF3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FF4u; break;
        case 0x0FF4u:
            vm->cpu.ip = 0x0FF4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0FF7u; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FF8u; break;
        case 0x0FF8u:
            vm->cpu.ip = 0x0FF8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FF9u; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            st = pr_vm_call_far(vm, 0x0FFEu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1001u; break;
        case 0x1001u:
            vm->cpu.ip = 0x1001u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u))));
            pc = 0x1004u; break;
        case 0x1004u:
            vm->cpu.ip = 0x1004u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x42u);
            pc = 0x1006u; break;
        case 0x1006u:
            vm->cpu.ip = 0x1006u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1011u : 0x1008u; break;
        case 0x1008u:
            vm->cpu.ip = 0x1008u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1009u; break;
        case 0x1009u:
            vm->cpu.ip = 0x1009u;
            st = pr_vm_call_near(vm, 0x100Cu, 0x0294u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x100Cu:
            vm->cpu.ip = 0x100Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x100Fu; break;
        case 0x100Fu:
            vm->cpu.ip = 0x100Fu;
            pc = 0x1027u; break;
        case 0x1011u:
            vm->cpu.ip = 0x1011u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x1013u; break;
        case 0x1013u:
            vm->cpu.ip = 0x1013u;
            pc = pr_cc_ne(&vm->cpu) ? 0x101Cu : 0x1015u; break;
        case 0x1015u:
            vm->cpu.ip = 0x1015u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DDFu), (uint8_t)(0x00u));
            pc = 0x101Au; break;
        case 0x101Au:
            vm->cpu.ip = 0x101Au;
            pc = 0x1027u; break;
        case 0x101Cu:
            vm->cpu.ip = 0x101Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x101Eu; break;
        case 0x101Eu:
            vm->cpu.ip = 0x101Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1027u : 0x1020u; break;
        case 0x1020u:
            vm->cpu.ip = 0x1020u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1021u; break;
        case 0x1021u:
            vm->cpu.ip = 0x1021u;
            st = pr_vm_call_near(vm, 0x1024u, 0x0648u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1024u:
            vm->cpu.ip = 0x1024u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1027u; break;
        case 0x1027u:
            vm->cpu.ip = 0x1027u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x102Bu; break;
        case 0x102Bu:
            vm->cpu.ip = 0x102Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x1033u : 0x102Du; break;
        case 0x102Du:
            vm->cpu.ip = 0x102Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x102Eu; break;
        case 0x102Eu:
            vm->cpu.ip = 0x102Eu;
            st = pr_vm_call_near(vm, 0x1031u, 0x073Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1031u:
            vm->cpu.ip = 0x1031u;
            pc = 0x103Cu; break;
        case 0x1033u:
            vm->cpu.ip = 0x1033u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2622u)));
            pc = 0x1037u; break;
        case 0x1037u:
            vm->cpu.ip = 0x1037u;
            st = pr_vm_call_far(vm, 0x103Cu, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x103Cu:
            vm->cpu.ip = 0x103Cu;
            st = pr_vm_call_far(vm, 0x1041u, 0x00BAu, 0x290Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1041u:
            vm->cpu.ip = 0x1041u;
            pc = 0x104Eu; break;
        case 0x1043u:
            vm->cpu.ip = 0x1043u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1047u; break;
        case 0x1047u:
            vm->cpu.ip = 0x1047u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1049u; break;
        case 0x1049u:
            vm->cpu.ip = 0x1049u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0592u), (uint16_t)(vm->cpu.ax));
            pc = 0x104Eu; break;
        case 0x104Eu:
            vm->cpu.ip = 0x104Eu;
            pc = 0x107Bu; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1052u; break;
        case 0x1052u:
            vm->cpu.ip = 0x1052u;
            pc = pr_cc_b(&vm->cpu) ? 0x107Bu : 0x1054u; break;
        case 0x1054u:
            vm->cpu.ip = 0x1054u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1056u; break;
        case 0x1056u:
            vm->cpu.ip = 0x1056u;
            pc = pr_cc_a(&vm->cpu) ? 0x107Bu : 0x1058u; break;
        case 0x1058u:
            vm->cpu.ip = 0x1058u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x105Cu; break;
        case 0x105Cu:
            vm->cpu.ip = 0x105Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0592u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00FFu); }
            pc = 0x1063u; break;
        case 0x1063u:
            vm->cpu.ip = 0x1063u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1070u : 0x1065u; break;
        case 0x1065u:
            vm->cpu.ip = 0x1065u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1066u; break;
        case 0x1066u:
            vm->cpu.ip = 0x1066u;
            st = pr_vm_call_near(vm, 0x1069u, 0x0818u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1069u:
            vm->cpu.ip = 0x1069u;
            st = pr_vm_call_far(vm, 0x106Eu, 0x00BAu, 0x290Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x106Eu:
            vm->cpu.ip = 0x106Eu;
            pc = 0x107Bu; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1074u; break;
        case 0x1074u:
            vm->cpu.ip = 0x1074u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1076u; break;
        case 0x1076u:
            vm->cpu.ip = 0x1076u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0592u), (uint16_t)(vm->cpu.ax));
            pc = 0x107Bu; break;
        case 0x107Bu:
            vm->cpu.ip = 0x107Bu;
            vm->cpu.di = (uint16_t)(0x6ABEu);
            pc = 0x107Eu; break;
        case 0x107Eu:
            vm->cpu.ip = 0x107Eu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x107Fu; break;
        case 0x107Fu:
            vm->cpu.ip = 0x107Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1080u; break;
        case 0x1080u:
            vm->cpu.ip = 0x1080u;
            st = pr_vm_call_far(vm, 0x1085u, 0x03D0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1085u:
            vm->cpu.ip = 0x1085u;
            vm->cpu.di = (uint16_t)(0x6B01u);
            pc = 0x1088u; break;
        case 0x1088u:
            vm->cpu.ip = 0x1088u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1089u; break;
        case 0x1089u:
            vm->cpu.ip = 0x1089u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x108Au; break;
        case 0x108Au:
            vm->cpu.ip = 0x108Au;
            st = pr_vm_call_far(vm, 0x108Fu, 0x0464u, 0x2595u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x108Fu:
            vm->cpu.ip = 0x108Fu;
            vm->cpu.di = (uint16_t)(0x6B06u);
            pc = 0x1092u; break;
        case 0x1092u:
            vm->cpu.ip = 0x1092u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1093u; break;
        case 0x1093u:
            vm->cpu.ip = 0x1093u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1094u; break;
        case 0x1094u:
            vm->cpu.ip = 0x1094u;
            st = pr_vm_call_far(vm, 0x1099u, 0x0464u, 0x2595u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1099u:
            vm->cpu.ip = 0x1099u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B00u), (uint8_t)(0xFFu));
            pc = 0x109Eu; break;
        case 0x109Eu:
            vm->cpu.ip = 0x109Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B05u), (uint8_t)(0xFFu));
            pc = 0x10A3u; break;
        case 0x10A3u:
            vm->cpu.ip = 0x10A3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x10A5u; break;
        case 0x10A5u:
            vm->cpu.ip = 0x10A5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10A6u; break;
        case 0x10A6u:
            vm->cpu.ip = 0x10A6u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0068_0d6d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0068u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0068_0d6d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
