#include "poolrad/batch16b_vm.h"

/* OVL_005E_02F9: canonical_seg=0x005E entry=0x02F9 reachable_end=0x0627 (814 code B, 814 bound B) */
pr_vm_status pr_vm_body_ovl_005e_02f9(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x02F9u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x02F9u:
            vm->cpu.ip = 0x02F9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x02FAu; break;
        case 0x02FAu:
            vm->cpu.ip = 0x02FAu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x02FCu; break;
        case 0x02FCu:
            vm->cpu.ip = 0x02FCu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0252u));
            pc = 0x0300u; break;
        case 0x0300u:
            vm->cpu.ip = 0x0300u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0303u; break;
        case 0x0303u:
            vm->cpu.ip = 0x0303u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0305u; break;
        case 0x0305u:
            vm->cpu.ip = 0x0305u;
            pc = pr_cc_ne(&vm->cpu) ? 0x031Cu : 0x0307u; break;
        case 0x0307u:
            vm->cpu.ip = 0x0307u;
            vm->cpu.di = (uint16_t)(0x0232u);
            pc = 0x030Au; break;
        case 0x030Au:
            vm->cpu.ip = 0x030Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x030Bu; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x030Cu; break;
        case 0x030Cu:
            vm->cpu.ip = 0x030Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0310u; break;
        case 0x0310u:
            vm->cpu.ip = 0x0310u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0311u; break;
        case 0x0311u:
            vm->cpu.ip = 0x0311u;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x0314u; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0315u; break;
        case 0x0315u:
            vm->cpu.ip = 0x0315u;
            st = pr_vm_call_far(vm, 0x031Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            pc = 0x0348u; break;
        case 0x031Cu:
            vm->cpu.ip = 0x031Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x031Eu; break;
        case 0x031Eu:
            vm->cpu.ip = 0x031Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0335u : 0x0320u; break;
        case 0x0320u:
            vm->cpu.ip = 0x0320u;
            vm->cpu.di = (uint16_t)(0x023Eu);
            pc = 0x0323u; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0324u; break;
        case 0x0324u:
            vm->cpu.ip = 0x0324u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0329u; break;
        case 0x0329u:
            vm->cpu.ip = 0x0329u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x032Au; break;
        case 0x032Au:
            vm->cpu.ip = 0x032Au;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x032Du; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x032Eu; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            st = pr_vm_call_far(vm, 0x0333u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0333u:
            vm->cpu.ip = 0x0333u;
            pc = 0x0348u; break;
        case 0x0335u:
            vm->cpu.ip = 0x0335u;
            vm->cpu.di = (uint16_t)(0x024Du);
            pc = 0x0338u; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0339u; break;
        case 0x0339u:
            vm->cpu.ip = 0x0339u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x033Au; break;
        case 0x033Au:
            vm->cpu.ip = 0x033Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x033Eu; break;
        case 0x033Eu:
            vm->cpu.ip = 0x033Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x033Fu; break;
        case 0x033Fu:
            vm->cpu.ip = 0x033Fu;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x0342u; break;
        case 0x0342u:
            vm->cpu.ip = 0x0342u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0343u; break;
        case 0x0343u:
            vm->cpu.ip = 0x0343u;
            st = pr_vm_call_far(vm, 0x0348u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x034Bu; break;
        case 0x034Bu:
            vm->cpu.ip = 0x034Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x034Eu; break;
        case 0x034Eu:
            vm->cpu.ip = 0x034Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x0351u; break;
        case 0x0351u:
            vm->cpu.ip = 0x0351u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0352u; break;
        case 0x0352u:
            vm->cpu.ip = 0x0352u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0353u; break;
        case 0x0353u:
            vm->cpu.ip = 0x0353u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0355u; break;
        case 0x0355u:
            vm->cpu.ip = 0x0355u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0356u; break;
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0359u; break;
        case 0x0359u:
            vm->cpu.ip = 0x0359u;
            st = pr_vm_call_far(vm, 0x035Eu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x035Eu:
            vm->cpu.ip = 0x035Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x0Cu));
            pc = 0x0362u; break;
        case 0x0362u:
            vm->cpu.ip = 0x0362u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x0365u; break;
        case 0x0365u:
            vm->cpu.ip = 0x0365u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0368u; break;
        case 0x0368u:
            vm->cpu.ip = 0x0368u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x036Au; break;
        case 0x036Au:
            vm->cpu.ip = 0x036Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x036Bu; break;
        case 0x036Bu:
            vm->cpu.ip = 0x036Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x036Eu; break;
        case 0x036Eu:
            vm->cpu.ip = 0x036Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x036Fu; break;
        case 0x036Fu:
            vm->cpu.ip = 0x036Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0371u; break;
        case 0x0371u:
            vm->cpu.ip = 0x0371u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0372u; break;
        case 0x0372u:
            vm->cpu.ip = 0x0372u;
            st = pr_vm_call_far(vm, 0x0377u, 0x00BAu, 0x1816u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0377u:
            vm->cpu.ip = 0x0377u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x037Au; break;
        case 0x037Au:
            vm->cpu.ip = 0x037Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x037Eu; break;
        case 0x037Eu:
            vm->cpu.ip = 0x037Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0395u : 0x0380u; break;
        case 0x0380u:
            vm->cpu.ip = 0x0380u;
            vm->cpu.di = (uint16_t)(0x0255u);
            pc = 0x0383u; break;
        case 0x0383u:
            vm->cpu.ip = 0x0383u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0384u; break;
        case 0x0384u:
            vm->cpu.ip = 0x0384u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0385u; break;
        case 0x0385u:
            vm->cpu.ip = 0x0385u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x0388u; break;
        case 0x0388u:
            vm->cpu.ip = 0x0388u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0389u; break;
        case 0x0389u:
            vm->cpu.ip = 0x0389u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x038Au; break;
        case 0x038Au:
            vm->cpu.ip = 0x038Au;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x038Eu; break;
        case 0x038Eu:
            vm->cpu.ip = 0x038Eu;
            st = pr_vm_call_far(vm, 0x0393u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            pc = 0x0399u; break;
        case 0x0395u:
            vm->cpu.ip = 0x0395u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFAEu), (uint8_t)(0x00u));
            pc = 0x0399u; break;
        case 0x0399u:
            vm->cpu.ip = 0x0399u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x03A2u : 0x039Fu; break;
        case 0x039Fu:
            vm->cpu.ip = 0x039Fu;
            pc = 0x048Bu; break;
        case 0x03A2u:
            vm->cpu.ip = 0x03A2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x03A6u; break;
        case 0x03A6u:
            vm->cpu.ip = 0x03A6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03BEu : 0x03A8u; break;
        case 0x03A8u:
            vm->cpu.ip = 0x03A8u;
            vm->cpu.di = (uint16_t)(0x0264u);
            pc = 0x03ABu; break;
        case 0x03ABu:
            vm->cpu.ip = 0x03ABu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03ACu; break;
        case 0x03ACu:
            vm->cpu.ip = 0x03ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03ADu; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x03B0u; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03B1u; break;
        case 0x03B1u:
            vm->cpu.ip = 0x03B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03B2u; break;
        case 0x03B2u:
            vm->cpu.ip = 0x03B2u;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x03B5u; break;
        case 0x03B5u:
            vm->cpu.ip = 0x03B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03B6u; break;
        case 0x03B6u:
            vm->cpu.ip = 0x03B6u;
            st = pr_vm_call_far(vm, 0x03BBu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03BBu:
            vm->cpu.ip = 0x03BBu;
            pc = 0x047Au; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEAEu));
            pc = 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03C3u; break;
        case 0x03C3u:
            vm->cpu.ip = 0x03C3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C4u; break;
        case 0x03C4u:
            vm->cpu.ip = 0x03C4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x03C7u; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03C8u; break;
        case 0x03C8u:
            vm->cpu.ip = 0x03C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C9u; break;
        case 0x03C9u:
            vm->cpu.ip = 0x03C9u;
            st = pr_vm_call_far(vm, 0x03CEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03CEu:
            vm->cpu.ip = 0x03CEu;
            vm->cpu.di = (uint16_t)(0x0278u);
            pc = 0x03D1u; break;
        case 0x03D1u:
            vm->cpu.ip = 0x03D1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03D2u; break;
        case 0x03D2u:
            vm->cpu.ip = 0x03D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03D3u; break;
        case 0x03D3u:
            vm->cpu.ip = 0x03D3u;
            st = pr_vm_call_far(vm, 0x03D8u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03D8u:
            vm->cpu.ip = 0x03D8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDAEu));
            pc = 0x03DCu; break;
        case 0x03DCu:
            vm->cpu.ip = 0x03DCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03DDu; break;
        case 0x03DDu:
            vm->cpu.ip = 0x03DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03E2u; break;
        case 0x03E2u:
            vm->cpu.ip = 0x03E2u;
            st = pr_vm_call_far(vm, 0x03E7u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03E7u:
            vm->cpu.ip = 0x03E7u;
            st = pr_vm_call_far(vm, 0x03ECu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03ECu:
            vm->cpu.ip = 0x03ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x03EFu; break;
        case 0x03EFu:
            vm->cpu.ip = 0x03EFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03F1u; break;
        case 0x03F1u:
            vm->cpu.ip = 0x03F1u;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x03F4u; break;
        case 0x03F4u:
            vm->cpu.ip = 0x03F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F5u; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            st = pr_vm_call_far(vm, 0x03FAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03FAu:
            vm->cpu.ip = 0x03FAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x03FEu; break;
        case 0x03FEu:
            vm->cpu.ip = 0x03FEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x042Au : 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEAEu));
            pc = 0x0404u; break;
        case 0x0404u:
            vm->cpu.ip = 0x0404u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0405u; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0406u; break;
        case 0x0406u:
            vm->cpu.ip = 0x0406u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x0409u; break;
        case 0x0409u:
            vm->cpu.ip = 0x0409u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x040Au; break;
        case 0x040Au:
            vm->cpu.ip = 0x040Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x040Bu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            st = pr_vm_call_far(vm, 0x0410u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0410u:
            vm->cpu.ip = 0x0410u;
            vm->cpu.di = (uint16_t)(0x0285u);
            pc = 0x0413u; break;
        case 0x0413u:
            vm->cpu.ip = 0x0413u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0414u; break;
        case 0x0414u:
            vm->cpu.ip = 0x0414u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            st = pr_vm_call_far(vm, 0x041Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x041Du; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x0422u; break;
        case 0x0422u:
            vm->cpu.ip = 0x0422u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0423u; break;
        case 0x0423u:
            vm->cpu.ip = 0x0423u;
            st = pr_vm_call_far(vm, 0x0428u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0428u:
            vm->cpu.ip = 0x0428u;
            pc = 0x0452u; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEAEu));
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x042Fu; break;
        case 0x042Fu:
            vm->cpu.ip = 0x042Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x0433u; break;
        case 0x0433u:
            vm->cpu.ip = 0x0433u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0434u; break;
        case 0x0434u:
            vm->cpu.ip = 0x0434u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0435u; break;
        case 0x0435u:
            vm->cpu.ip = 0x0435u;
            st = pr_vm_call_far(vm, 0x043Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            vm->cpu.di = (uint16_t)(0x028Du);
            pc = 0x043Du; break;
        case 0x043Du:
            vm->cpu.ip = 0x043Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x043Eu; break;
        case 0x043Eu:
            vm->cpu.ip = 0x043Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x043Fu; break;
        case 0x043Fu:
            vm->cpu.ip = 0x043Fu;
            st = pr_vm_call_far(vm, 0x0444u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0444u:
            vm->cpu.ip = 0x0444u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0448u; break;
        case 0x0448u:
            vm->cpu.ip = 0x0448u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Du; break;
        case 0x044Du:
            vm->cpu.ip = 0x044Du;
            st = pr_vm_call_far(vm, 0x0452u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0452u:
            vm->cpu.ip = 0x0452u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEAEu));
            pc = 0x0456u; break;
        case 0x0456u:
            vm->cpu.ip = 0x0456u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0458u; break;
        case 0x0458u:
            vm->cpu.ip = 0x0458u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x045Bu; break;
        case 0x045Bu:
            vm->cpu.ip = 0x045Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x045Cu; break;
        case 0x045Cu:
            vm->cpu.ip = 0x045Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            st = pr_vm_call_far(vm, 0x0462u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0462u:
            vm->cpu.ip = 0x0462u;
            vm->cpu.di = (uint16_t)(0x0296u);
            pc = 0x0465u; break;
        case 0x0465u:
            vm->cpu.ip = 0x0465u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0466u; break;
        case 0x0466u:
            vm->cpu.ip = 0x0466u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0467u; break;
        case 0x0467u:
            vm->cpu.ip = 0x0467u;
            st = pr_vm_call_far(vm, 0x046Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x046Fu; break;
        case 0x046Fu:
            vm->cpu.ip = 0x046Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0471u; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x0474u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            st = pr_vm_call_far(vm, 0x047Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x047Du; break;
        case 0x047Du:
            vm->cpu.ip = 0x047Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0480u; break;
        case 0x0480u:
            vm->cpu.ip = 0x0480u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0483u; break;
        case 0x0483u:
            vm->cpu.ip = 0x0483u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0484u; break;
        case 0x0484u:
            vm->cpu.ip = 0x0484u;
            st = pr_vm_call_far(vm, 0x0489u, 0x00BAu, 0x2228u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0489u:
            vm->cpu.ip = 0x0489u;
            pc = 0x04B3u; break;
        case 0x048Bu:
            vm->cpu.ip = 0x048Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEAEu));
            pc = 0x048Fu; break;
        case 0x048Fu:
            vm->cpu.ip = 0x048Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0490u; break;
        case 0x0490u:
            vm->cpu.ip = 0x0490u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0491u; break;
        case 0x0491u:
            vm->cpu.ip = 0x0491u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x0494u; break;
        case 0x0494u:
            vm->cpu.ip = 0x0494u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0495u; break;
        case 0x0495u:
            vm->cpu.ip = 0x0495u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0496u; break;
        case 0x0496u:
            vm->cpu.ip = 0x0496u;
            st = pr_vm_call_far(vm, 0x049Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x049Bu:
            vm->cpu.ip = 0x049Bu;
            vm->cpu.di = (uint16_t)(0x02A0u);
            pc = 0x049Eu; break;
        case 0x049Eu:
            vm->cpu.ip = 0x049Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04A0u; break;
        case 0x04A0u:
            vm->cpu.ip = 0x04A0u;
            st = pr_vm_call_far(vm, 0x04A5u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04A9u; break;
        case 0x04A9u:
            vm->cpu.ip = 0x04A9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04AAu; break;
        case 0x04AAu:
            vm->cpu.ip = 0x04AAu;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x04ADu; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04AEu; break;
        case 0x04AEu:
            vm->cpu.ip = 0x04AEu;
            st = pr_vm_call_far(vm, 0x04B3u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04B3u:
            vm->cpu.ip = 0x04B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x04B5u; break;
        case 0x04B5u:
            vm->cpu.ip = 0x04B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B6u; break;
        case 0x04B6u:
            vm->cpu.ip = 0x04B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BAu; break;
        case 0x04BAu:
            vm->cpu.ip = 0x04BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x04BCu; break;
        case 0x04BCu:
            vm->cpu.ip = 0x04BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BDu; break;
        case 0x04BDu:
            vm->cpu.ip = 0x04BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x04C0u; break;
        case 0x04C0u:
            vm->cpu.ip = 0x04C0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04C2u; break;
        case 0x04C2u:
            vm->cpu.ip = 0x04C2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x04C5u; break;
        case 0x04C5u:
            vm->cpu.ip = 0x04C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04C6u; break;
        case 0x04C6u:
            vm->cpu.ip = 0x04C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x04C8u; break;
        case 0x04C8u:
            vm->cpu.ip = 0x04C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04C9u; break;
        case 0x04C9u:
            vm->cpu.ip = 0x04C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04CBu; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04CCu; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04D0u; break;
        case 0x04D0u:
            vm->cpu.ip = 0x04D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04D1u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            st = pr_vm_call_far(vm, 0x04D6u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5E25u))));
            pc = 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04DBu; break;
        case 0x04DBu:
            vm->cpu.ip = 0x04DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x04DCu; break;
        case 0x04DCu:
            vm->cpu.ip = 0x04DCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04DFu; break;
        case 0x04DFu:
            vm->cpu.ip = 0x04DFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            pc = pr_cc_be(&vm->cpu) ? 0x054Bu : 0x04E5u; break;
        case 0x04E5u:
            vm->cpu.ip = 0x04E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x04E8u; break;
        case 0x04E8u:
            vm->cpu.ip = 0x04E8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x04EDu; break;
        case 0x04EDu:
            vm->cpu.ip = 0x04EDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u), (uint8_t)(0x00u));
            pc = 0x04F2u; break;
        case 0x04F2u:
            vm->cpu.ip = 0x04F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x04F5u; break;
        case 0x04F5u:
            vm->cpu.ip = 0x04F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04FEu; break;
        case 0x04FEu:
            vm->cpu.ip = 0x04FEu;
            pc = pr_cc_be(&vm->cpu) ? 0x0544u : 0x0500u; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            st = pr_vm_call_far(vm, 0x0505u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0505u:
            vm->cpu.ip = 0x0505u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x0508u; break;
        case 0x0508u:
            vm->cpu.ip = 0x0508u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x050Bu; break;
        case 0x050Bu:
            vm->cpu.ip = 0x050Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA1u));
            pc = 0x050Eu; break;
        case 0x050Eu:
            vm->cpu.ip = 0x050Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x050Fu; break;
        case 0x050Fu:
            vm->cpu.ip = 0x050Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0510u; break;
        case 0x0510u:
            vm->cpu.ip = 0x0510u;
            vm->cpu.di = (uint16_t)(0x02ABu);
            pc = 0x0513u; break;
        case 0x0513u:
            vm->cpu.ip = 0x0513u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0514u; break;
        case 0x0514u:
            vm->cpu.ip = 0x0514u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0515u; break;
        case 0x0515u:
            vm->cpu.ip = 0x0515u;
            st = pr_vm_call_far(vm, 0x051Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x051Cu; break;
        case 0x051Cu:
            vm->cpu.ip = 0x051Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x051Du; break;
        case 0x051Du:
            vm->cpu.ip = 0x051Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x051Fu; break;
        case 0x051Fu:
            vm->cpu.ip = 0x051Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0520u; break;
        case 0x0520u:
            vm->cpu.ip = 0x0520u;
            st = pr_vm_call_far(vm, 0x0525u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0525u:
            vm->cpu.ip = 0x0525u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x052Du; break;
        case 0x052Du:
            vm->cpu.ip = 0x052Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0530u; break;
        case 0x0530u:
            vm->cpu.ip = 0x0530u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0531u; break;
        case 0x0531u:
            vm->cpu.ip = 0x0531u;
            st = pr_vm_call_far(vm, 0x0536u, 0x00BAu, 0x148Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0536u:
            vm->cpu.ip = 0x0536u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0539u; break;
        case 0x0539u:
            vm->cpu.ip = 0x0539u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x053Eu; break;
        case 0x053Eu:
            vm->cpu.ip = 0x053Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0542u; break;
        case 0x0542u:
            vm->cpu.ip = 0x0542u;
            pc = 0x0549u; break;
        case 0x0544u:
            vm->cpu.ip = 0x0544u;
            st = pr_vm_call_far(vm, 0x0549u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0549u:
            vm->cpu.ip = 0x0549u;
            pc = 0x0550u; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            st = pr_vm_call_far(vm, 0x0550u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0550u:
            vm->cpu.ip = 0x0550u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            pc = pr_cc_e(&vm->cpu) ? 0x055Eu : 0x055Bu; break;
        case 0x055Bu:
            vm->cpu.ip = 0x055Bu;
            pc = 0x061Cu; break;
        case 0x055Eu:
            vm->cpu.ip = 0x055Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x0561u; break;
        case 0x0561u:
            vm->cpu.ip = 0x0561u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0564u; break;
        case 0x0564u:
            vm->cpu.ip = 0x0564u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA4u));
            pc = 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0568u; break;
        case 0x0568u:
            vm->cpu.ip = 0x0568u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0569u; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            vm->cpu.di = (uint16_t)(0x02B8u);
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x056Du; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x056Eu; break;
        case 0x056Eu:
            vm->cpu.ip = 0x056Eu;
            st = pr_vm_call_far(vm, 0x0573u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0573u:
            vm->cpu.ip = 0x0573u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0576u; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0577u; break;
        case 0x0577u:
            vm->cpu.ip = 0x0577u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0579u; break;
        case 0x0579u:
            vm->cpu.ip = 0x0579u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            st = pr_vm_call_far(vm, 0x057Fu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x0583u; break;
        case 0x0583u:
            vm->cpu.ip = 0x0583u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x058Cu; break;
        case 0x058Cu:
            vm->cpu.ip = 0x058Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x05ACu : 0x058Eu; break;
        case 0x058Eu:
            vm->cpu.ip = 0x058Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x0590u; break;
        case 0x0590u:
            vm->cpu.ip = 0x0590u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0594u; break;
        case 0x0594u:
            vm->cpu.ip = 0x0594u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0595u; break;
        case 0x0595u:
            vm->cpu.ip = 0x0595u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0598u; break;
        case 0x0598u:
            vm->cpu.ip = 0x0598u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA1u));
            pc = 0x059Bu; break;
        case 0x059Bu:
            vm->cpu.ip = 0x059Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x059Cu; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            vm->cpu.di = (uint16_t)(0x02C2u);
            pc = 0x05A0u; break;
        case 0x05A0u:
            vm->cpu.ip = 0x05A0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05A1u; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05A2u; break;
        case 0x05A2u:
            vm->cpu.ip = 0x05A2u;
            st = pr_vm_call_far(vm, 0x05A7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            st = pr_vm_call_far(vm, 0x05ACu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu))));
            pc = 0x05B4u; break;
        case 0x05B4u:
            vm->cpu.ip = 0x05B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05B5u; break;
        case 0x05B5u:
            vm->cpu.ip = 0x05B5u;
            vm->cpu.di = (uint16_t)(0x02CFu);
            pc = 0x05B8u; break;
        case 0x05B8u:
            vm->cpu.ip = 0x05B8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05B9u; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            st = pr_vm_call_far(vm, 0x05BFu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05BFu:
            vm->cpu.ip = 0x05BFu;
            pc = pr_cc_e(&vm->cpu) ? 0x05E2u : 0x05C1u; break;
        case 0x05C1u:
            vm->cpu.ip = 0x05C1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x05C4u; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA4u));
            pc = 0x05CAu; break;
        case 0x05CAu:
            vm->cpu.ip = 0x05CAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05CBu; break;
        case 0x05CBu:
            vm->cpu.ip = 0x05CBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            vm->cpu.di = (uint16_t)(0x02EFu);
            pc = 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05D0u; break;
        case 0x05D0u:
            vm->cpu.ip = 0x05D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            st = pr_vm_call_far(vm, 0x05D6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05D6u:
            vm->cpu.ip = 0x05D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x05D9u; break;
        case 0x05D9u:
            vm->cpu.ip = 0x05D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05DAu; break;
        case 0x05DAu:
            vm->cpu.ip = 0x05DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x05DCu; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05DDu; break;
        case 0x05DDu:
            vm->cpu.ip = 0x05DDu;
            st = pr_vm_call_far(vm, 0x05E2u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05E2u:
            vm->cpu.ip = 0x05E2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x05E6u; break;
        case 0x05E6u:
            vm->cpu.ip = 0x05E6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x05E9u; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x05ECu; break;
        case 0x05ECu:
            vm->cpu.ip = 0x05ECu;
            st = pr_vm_call_far(vm, 0x05F1u, 0x00B0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05F1u:
            vm->cpu.ip = 0x05F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05F4u; break;
        case 0x05F4u:
            vm->cpu.ip = 0x05F4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x05F7u; break;
        case 0x05F7u:
            vm->cpu.ip = 0x05F7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x05FAu; break;
        case 0x05FAu:
            vm->cpu.ip = 0x05FAu;
            st = pr_vm_call_far(vm, 0x05FFu, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05FFu:
            vm->cpu.ip = 0x05FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0602u; break;
        case 0x0602u:
            vm->cpu.ip = 0x0602u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0608u; break;
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0617u : 0x060Au; break;
        case 0x060Au:
            vm->cpu.ip = 0x060Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x060Du; break;
        case 0x060Du:
            vm->cpu.ip = 0x060Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0610u; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            st = pr_vm_call_far(vm, 0x0615u, 0x03E0u, 0x0075u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            pc = 0x061Cu; break;
        case 0x0617u:
            vm->cpu.ip = 0x0617u;
            st = pr_vm_call_far(vm, 0x061Cu, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            st = pr_vm_call_far(vm, 0x0621u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0621u:
            vm->cpu.ip = 0x0621u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0623u; break;
        case 0x0623u:
            vm->cpu.ip = 0x0623u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0624u; break;
        case 0x0624u:
            vm->cpu.ip = 0x0624u;
            pr_vm_retf(vm, 0x0010u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_02f9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_02f9(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
