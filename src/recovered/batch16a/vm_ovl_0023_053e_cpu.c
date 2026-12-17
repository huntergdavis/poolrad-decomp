#include "poolrad/batch16a_vm.h"

/* OVL_0023_053E: canonical_seg=0x0023 entry=0x053E reachable_end=0x0798 (602 code B, 602 bound B) */
pr_vm_status pr_vm_body_ovl_0023_053e(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x053Eu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x053Eu:
            vm->cpu.ip = 0x053Eu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0541u; break;
        case 0x0541u:
            vm->cpu.ip = 0x0541u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x008Au));
            pc = 0x0545u; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x01u));
            pc = 0x054Au; break;
        case 0x054Au:
            vm->cpu.ip = 0x054Au;
            st = pr_vm_call_far(vm, 0x054Fu, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0557u; break;
        case 0x0557u:
            vm->cpu.ip = 0x0557u;
            st = pr_vm_call_far(vm, 0x055Cu, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x055Cu:
            vm->cpu.ip = 0x055Cu;
            vm->cpu.di = (uint16_t)(0x67F4u);
            pc = 0x055Fu; break;
        case 0x055Fu:
            vm->cpu.ip = 0x055Fu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0560u; break;
        case 0x0560u:
            vm->cpu.ip = 0x0560u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0561u; break;
        case 0x0561u:
            vm->cpu.ip = 0x0561u;
            vm->cpu.ax = (uint16_t)(0x001Cu);
            pc = 0x0564u; break;
        case 0x0564u:
            vm->cpu.ip = 0x0564u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0565u; break;
        case 0x0565u:
            vm->cpu.ip = 0x0565u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0568u; break;
        case 0x0568u:
            vm->cpu.ip = 0x0568u;
            st = pr_vm_call_far(vm, 0x056Du, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(0x00u));
            pc = 0x0571u; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DC0u), (uint8_t)(0x00u));
            pc = 0x0576u; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x00u));
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x057Du; break;
        case 0x057Du:
            vm->cpu.ip = 0x057Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x0581u; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0584u; break;
        case 0x0584u:
            vm->cpu.ip = 0x0584u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu), (uint16_t)(vm->cpu.dx));
            pc = 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu)));
            pc = 0x058Au; break;
        case 0x058Au:
            vm->cpu.ip = 0x058Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu))));
            pc = 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            pc = pr_cc_e(&vm->cpu) ? 0x05BFu : 0x058Fu; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0594u; break;
        case 0x0594u:
            vm->cpu.ip = 0x0594u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0595u; break;
        case 0x0595u:
            vm->cpu.ip = 0x0595u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu)));
            pc = 0x0598u; break;
        case 0x0598u:
            vm->cpu.ip = 0x0598u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu)));
            pc = 0x059Bu; break;
        case 0x059Bu:
            vm->cpu.ip = 0x059Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x059Eu; break;
        case 0x059Eu:
            vm->cpu.ip = 0x059Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x05A0u; break;
        case 0x05A0u:
            vm->cpu.ip = 0x05A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A1u; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A4u; break;
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x05A6u; break;
        case 0x05A6u:
            vm->cpu.ip = 0x05A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            st = pr_vm_call_far(vm, 0x05ACu, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu)));
            pc = 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x05B7u; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu), (uint16_t)(vm->cpu.ax));
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu), (uint16_t)(vm->cpu.dx));
            pc = 0x05BDu; break;
        case 0x05BDu:
            vm->cpu.ip = 0x05BDu;
            pc = 0x0587u; break;
        case 0x05BFu:
            vm->cpu.ip = 0x05BFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD1u));
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05C3u; break;
        case 0x05C3u:
            vm->cpu.ip = 0x05C3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05C4u; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05C8u; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05C9u; break;
        case 0x05C9u:
            vm->cpu.ip = 0x05C9u;
            st = pr_vm_call_far(vm, 0x05CEu, 0x008Fu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05CEu:
            vm->cpu.ip = 0x05CEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05D2u; break;
        case 0x05D2u:
            vm->cpu.ip = 0x05D2u;
            pc = pr_cc_e(&vm->cpu) ? 0x05E9u : 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            vm->cpu.di = (uint16_t)(0x0474u);
            pc = 0x05D7u; break;
        case 0x05D7u:
            vm->cpu.ip = 0x05D7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05D8u; break;
        case 0x05D8u:
            vm->cpu.ip = 0x05D8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05D9u; break;
        case 0x05D9u:
            vm->cpu.ip = 0x05D9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x05DCu; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05DDu; break;
        case 0x05DDu:
            vm->cpu.ip = 0x05DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05DEu; break;
        case 0x05DEu:
            vm->cpu.ip = 0x05DEu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x05E1u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E2u; break;
        case 0x05E2u:
            vm->cpu.ip = 0x05E2u;
            st = pr_vm_call_far(vm, 0x05E7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05E7u:
            vm->cpu.ip = 0x05E7u;
            pc = 0x05FCu; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            vm->cpu.di = (uint16_t)(0x049Bu);
            pc = 0x05ECu; break;
        case 0x05ECu:
            vm->cpu.ip = 0x05ECu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05EDu; break;
        case 0x05EDu:
            vm->cpu.ip = 0x05EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05EEu; break;
        case 0x05EEu:
            vm->cpu.ip = 0x05EEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x05F1u; break;
        case 0x05F1u:
            vm->cpu.ip = 0x05F1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05F2u; break;
        case 0x05F2u:
            vm->cpu.ip = 0x05F2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x05F6u; break;
        case 0x05F6u:
            vm->cpu.ip = 0x05F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05F7u; break;
        case 0x05F7u:
            vm->cpu.ip = 0x05F7u;
            st = pr_vm_call_far(vm, 0x05FCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05FCu:
            vm->cpu.ip = 0x05FCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x05FFu; break;
        case 0x05FFu:
            vm->cpu.ip = 0x05FFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0601u; break;
        case 0x0601u:
            vm->cpu.ip = 0x0601u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0604u; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0605u; break;
        case 0x0605u:
            vm->cpu.ip = 0x0605u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0606u; break;
        case 0x0606u:
            vm->cpu.ip = 0x0606u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0608u; break;
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0609u; break;
        case 0x0609u:
            vm->cpu.ip = 0x0609u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x060Cu; break;
        case 0x060Cu:
            vm->cpu.ip = 0x060Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x060Eu; break;
        case 0x060Eu:
            vm->cpu.ip = 0x060Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x060Fu; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0611u; break;
        case 0x0611u:
            vm->cpu.ip = 0x0611u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0612u; break;
        case 0x0612u:
            vm->cpu.ip = 0x0612u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0614u; break;
        case 0x0614u:
            vm->cpu.ip = 0x0614u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0615u; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x0618u; break;
        case 0x0618u:
            vm->cpu.ip = 0x0618u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0619u; break;
        case 0x0619u:
            vm->cpu.ip = 0x0619u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            st = pr_vm_call_far(vm, 0x061Fu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x061Fu:
            vm->cpu.ip = 0x061Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD2u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0622u; break;
        case 0x0622u:
            vm->cpu.ip = 0x0622u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD2u))));
            pc = 0x0625u; break;
        case 0x0625u:
            vm->cpu.ip = 0x0625u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x42u);
            pc = 0x0627u; break;
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0630u : 0x0629u; break;
        case 0x0629u:
            vm->cpu.ip = 0x0629u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            st = pr_vm_call_near(vm, 0x062Du, 0x0361u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x062Du:
            vm->cpu.ip = 0x062Du;
            pc = 0x075Du; break;
        case 0x0630u:
            vm->cpu.ip = 0x0630u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0641u : 0x0634u; break;
        case 0x0634u:
            vm->cpu.ip = 0x0634u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD4u));
            pc = 0x0637u; break;
        case 0x0637u:
            vm->cpu.ip = 0x0637u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0638u; break;
        case 0x0638u:
            vm->cpu.ip = 0x0638u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0639u; break;
        case 0x0639u:
            vm->cpu.ip = 0x0639u;
            st = pr_vm_call_far(vm, 0x063Eu, 0x0085u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x063Eu:
            vm->cpu.ip = 0x063Eu;
            pc = 0x075Du; break;
        case 0x0641u:
            vm->cpu.ip = 0x0641u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x0643u; break;
        case 0x0643u:
            vm->cpu.ip = 0x0643u;
            pc = pr_cc_ne(&vm->cpu) ? 0x064Du : 0x0645u; break;
        case 0x0645u:
            vm->cpu.ip = 0x0645u;
            st = pr_vm_call_far(vm, 0x064Au, 0x008Fu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x064Au:
            vm->cpu.ip = 0x064Au;
            pc = 0x075Du; break;
        case 0x064Du:
            vm->cpu.ip = 0x064Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x064Fu; break;
        case 0x064Fu:
            vm->cpu.ip = 0x064Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x065Fu : 0x0651u; break;
        case 0x0651u:
            vm->cpu.ip = 0x0651u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0655u; break;
        case 0x0655u:
            vm->cpu.ip = 0x0655u;
            pc = pr_cc_ne(&vm->cpu) ? 0x065Cu : 0x0657u; break;
        case 0x0657u:
            vm->cpu.ip = 0x0657u;
            st = pr_vm_call_far(vm, 0x065Cu, 0x008Fu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x065Cu:
            vm->cpu.ip = 0x065Cu;
            pc = 0x075Du; break;
        case 0x065Fu:
            vm->cpu.ip = 0x065Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x0661u; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            pc = pr_cc_ne(&vm->cpu) ? 0x066Bu : 0x0663u; break;
        case 0x0663u:
            vm->cpu.ip = 0x0663u;
            st = pr_vm_call_far(vm, 0x0668u, 0x008Fu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0668u:
            vm->cpu.ip = 0x0668u;
            pc = 0x075Du; break;
        case 0x066Bu:
            vm->cpu.ip = 0x066Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x41u);
            pc = 0x066Du; break;
        case 0x066Du:
            vm->cpu.ip = 0x066Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x067Cu : 0x066Fu; break;
        case 0x066Fu:
            vm->cpu.ip = 0x066Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCEu));
            pc = 0x0672u; break;
        case 0x0672u:
            vm->cpu.ip = 0x0672u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0673u; break;
        case 0x0673u:
            vm->cpu.ip = 0x0673u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0674u; break;
        case 0x0674u:
            vm->cpu.ip = 0x0674u;
            st = pr_vm_call_far(vm, 0x0679u, 0x008Fu, 0x0066u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0679u:
            vm->cpu.ip = 0x0679u;
            pc = 0x075Du; break;
        case 0x067Cu:
            vm->cpu.ip = 0x067Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x067Eu; break;
        case 0x067Eu:
            vm->cpu.ip = 0x067Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0683u : 0x0680u; break;
        case 0x0680u:
            vm->cpu.ip = 0x0680u;
            pc = 0x0741u; break;
        case 0x0683u:
            vm->cpu.ip = 0x0683u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD1u));
            pc = 0x0686u; break;
        case 0x0686u:
            vm->cpu.ip = 0x0686u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0687u; break;
        case 0x0687u:
            vm->cpu.ip = 0x0687u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0688u; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x068Cu; break;
        case 0x068Cu:
            vm->cpu.ip = 0x068Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x068Du; break;
        case 0x068Du:
            vm->cpu.ip = 0x068Du;
            st = pr_vm_call_far(vm, 0x0692u, 0x008Fu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0692u:
            vm->cpu.ip = 0x0692u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0696u; break;
        case 0x0696u:
            vm->cpu.ip = 0x0696u;
            pc = pr_cc_ne(&vm->cpu) ? 0x069Bu : 0x0698u; break;
        case 0x0698u:
            vm->cpu.ip = 0x0698u;
            pc = 0x073Bu; break;
        case 0x069Bu:
            vm->cpu.ip = 0x069Bu;
            vm->cpu.di = (uint16_t)(0x04B7u);
            pc = 0x069Eu; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x069Fu; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06A0u; break;
        case 0x06A0u:
            vm->cpu.ip = 0x06A0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06A4u; break;
        case 0x06A4u:
            vm->cpu.ip = 0x06A4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06A5u; break;
        case 0x06A5u:
            vm->cpu.ip = 0x06A5u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x06A8u; break;
        case 0x06A8u:
            vm->cpu.ip = 0x06A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06A9u; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            st = pr_vm_call_far(vm, 0x06AEu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06AEu:
            vm->cpu.ip = 0x06AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x06B0u; break;
        case 0x06B0u:
            vm->cpu.ip = 0x06B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06B1u; break;
        case 0x06B1u:
            vm->cpu.ip = 0x06B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x06B3u; break;
        case 0x06B3u:
            vm->cpu.ip = 0x06B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06B4u; break;
        case 0x06B4u:
            vm->cpu.ip = 0x06B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06B7u; break;
        case 0x06B7u:
            vm->cpu.ip = 0x06B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x06B9u; break;
        case 0x06B9u:
            vm->cpu.ip = 0x06B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06BAu; break;
        case 0x06BAu:
            vm->cpu.ip = 0x06BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x06BCu; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06BDu; break;
        case 0x06BDu:
            vm->cpu.ip = 0x06BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x06BFu; break;
        case 0x06BFu:
            vm->cpu.ip = 0x06BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06C0u; break;
        case 0x06C0u:
            vm->cpu.ip = 0x06C0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF77u));
            pc = 0x06C4u; break;
        case 0x06C4u:
            vm->cpu.ip = 0x06C4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06C5u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06C6u; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            vm->cpu.di = (uint16_t)(0x04C0u);
            pc = 0x06C9u; break;
        case 0x06C9u:
            vm->cpu.ip = 0x06C9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06CAu; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06CBu; break;
        case 0x06CBu:
            vm->cpu.ip = 0x06CBu;
            st = pr_vm_call_far(vm, 0x06D0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06D0u:
            vm->cpu.ip = 0x06D0u;
            st = pr_vm_call_far(vm, 0x06D5u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06D5u:
            vm->cpu.ip = 0x06D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x06D7u; break;
        case 0x06D7u:
            vm->cpu.ip = 0x06D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06D8u; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x06DAu; break;
        case 0x06DAu:
            vm->cpu.ip = 0x06DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06DBu; break;
        case 0x06DBu:
            vm->cpu.ip = 0x06DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x06DDu; break;
        case 0x06DDu:
            vm->cpu.ip = 0x06DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06DEu; break;
        case 0x06DEu:
            vm->cpu.ip = 0x06DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x06E0u; break;
        case 0x06E0u:
            vm->cpu.ip = 0x06E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06E1u; break;
        case 0x06E1u:
            vm->cpu.ip = 0x06E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x06E3u; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06E4u; break;
        case 0x06E4u:
            vm->cpu.ip = 0x06E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06E7u; break;
        case 0x06E7u:
            vm->cpu.ip = 0x06E7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF9Fu));
            pc = 0x06EAu; break;
        case 0x06EAu:
            vm->cpu.ip = 0x06EAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06EBu; break;
        case 0x06EBu:
            vm->cpu.ip = 0x06EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06ECu; break;
        case 0x06ECu:
            vm->cpu.ip = 0x06ECu;
            vm->cpu.di = (uint16_t)(0x0513u);
            pc = 0x06EFu; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06F0u; break;
        case 0x06F0u:
            vm->cpu.ip = 0x06F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06F1u; break;
        case 0x06F1u:
            vm->cpu.ip = 0x06F1u;
            st = pr_vm_call_far(vm, 0x06F6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06F6u:
            vm->cpu.ip = 0x06F6u;
            st = pr_vm_call_far(vm, 0x06FBu, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06FBu:
            vm->cpu.ip = 0x06FBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x06FEu; break;
        case 0x06FEu:
            vm->cpu.ip = 0x06FEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06FFu; break;
        case 0x06FFu:
            vm->cpu.ip = 0x06FFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0700u; break;
        case 0x0700u:
            vm->cpu.ip = 0x0700u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0703u; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0704u; break;
        case 0x0704u:
            vm->cpu.ip = 0x0704u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0705u; break;
        case 0x0705u:
            vm->cpu.ip = 0x0705u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0707u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0708u; break;
        case 0x0708u:
            vm->cpu.ip = 0x0708u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x070Au; break;
        case 0x070Au:
            vm->cpu.ip = 0x070Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x070Bu; break;
        case 0x070Bu:
            vm->cpu.ip = 0x070Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x070Du; break;
        case 0x070Du:
            vm->cpu.ip = 0x070Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x070Eu; break;
        case 0x070Eu:
            vm->cpu.ip = 0x070Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0710u; break;
        case 0x0710u:
            vm->cpu.ip = 0x0710u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0711u; break;
        case 0x0711u:
            vm->cpu.ip = 0x0711u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0713u; break;
        case 0x0713u:
            vm->cpu.ip = 0x0713u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0714u; break;
        case 0x0714u:
            vm->cpu.ip = 0x0714u;
            st = pr_vm_call_far(vm, 0x0719u, 0x002Bu, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0719u:
            vm->cpu.ip = 0x0719u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x071Cu; break;
        case 0x071Cu:
            vm->cpu.ip = 0x071Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0720u; break;
        case 0x0720u:
            vm->cpu.ip = 0x0720u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0728u : 0x0722u; break;
        case 0x0722u:
            vm->cpu.ip = 0x0722u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x01u));
            pc = 0x0726u; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            pc = 0x0739u; break;
        case 0x0728u:
            vm->cpu.ip = 0x0728u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x072Au; break;
        case 0x072Au:
            vm->cpu.ip = 0x072Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x072Bu; break;
        case 0x072Bu:
            vm->cpu.ip = 0x072Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x072Du; break;
        case 0x072Du:
            vm->cpu.ip = 0x072Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x072Eu; break;
        case 0x072Eu:
            vm->cpu.ip = 0x072Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0730u; break;
        case 0x0730u:
            vm->cpu.ip = 0x0730u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0731u; break;
        case 0x0731u:
            vm->cpu.ip = 0x0731u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0733u; break;
        case 0x0733u:
            vm->cpu.ip = 0x0733u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0734u; break;
        case 0x0734u:
            vm->cpu.ip = 0x0734u;
            st = pr_vm_call_far(vm, 0x0739u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0739u:
            vm->cpu.ip = 0x0739u;
            pc = 0x073Fu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint8_t)(0x01u));
            pc = 0x073Fu; break;
        case 0x073Fu:
            vm->cpu.ip = 0x073Fu;
            pc = 0x075Du; break;
        case 0x0741u:
            vm->cpu.ip = 0x0741u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x0743u; break;
        case 0x0743u:
            vm->cpu.ip = 0x0743u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0750u : 0x0745u; break;
        case 0x0745u:
            vm->cpu.ip = 0x0745u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD2u))));
            pc = 0x0748u; break;
        case 0x0748u:
            vm->cpu.ip = 0x0748u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0749u; break;
        case 0x0749u:
            vm->cpu.ip = 0x0749u;
            st = pr_vm_call_far(vm, 0x074Eu, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x074Eu:
            vm->cpu.ip = 0x074Eu;
            pc = 0x075Du; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            pc = pr_cc_ne(&vm->cpu) ? 0x075Du : 0x0754u; break;
        case 0x0754u:
            vm->cpu.ip = 0x0754u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD2u))));
            pc = 0x0757u; break;
        case 0x0757u:
            vm->cpu.ip = 0x0757u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            st = pr_vm_call_far(vm, 0x075Du, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x075Du:
            vm->cpu.ip = 0x075Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD2u))));
            pc = 0x0760u; break;
        case 0x0760u:
            vm->cpu.ip = 0x0760u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x42u);
            pc = 0x0762u; break;
        case 0x0762u:
            vm->cpu.ip = 0x0762u;
            pc = pr_cc_e(&vm->cpu) ? 0x0768u : 0x0764u; break;
        case 0x0764u:
            vm->cpu.ip = 0x0764u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x0766u; break;
        case 0x0766u:
            vm->cpu.ip = 0x0766u;
            pc = pr_cc_ne(&vm->cpu) ? 0x076Fu : 0x0768u; break;
        case 0x0768u:
            vm->cpu.ip = 0x0768u;
            st = pr_vm_call_far(vm, 0x076Du, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x076Du:
            vm->cpu.ip = 0x076Du;
            pc = 0x077Eu; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x41u);
            pc = 0x0771u; break;
        case 0x0771u:
            vm->cpu.ip = 0x0771u;
            pc = pr_cc_ne(&vm->cpu) ? 0x077Eu : 0x0773u; break;
        case 0x0773u:
            vm->cpu.ip = 0x0773u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFCEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0777u; break;
        case 0x0777u:
            vm->cpu.ip = 0x0777u;
            pc = pr_cc_e(&vm->cpu) ? 0x077Eu : 0x0779u; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            st = pr_vm_call_far(vm, 0x077Eu, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0782u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0786u; break;
        case 0x0786u:
            vm->cpu.ip = 0x0786u;
            st = pr_vm_call_far(vm, 0x078Bu, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x078Bu:
            vm->cpu.ip = 0x078Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x078Fu; break;
        case 0x078Fu:
            vm->cpu.ip = 0x078Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0794u : 0x0791u; break;
        case 0x0791u:
            vm->cpu.ip = 0x0791u;
            pc = 0x05BFu; break;
        case 0x0794u:
            vm->cpu.ip = 0x0794u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0796u; break;
        case 0x0796u:
            vm->cpu.ip = 0x0796u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0797u; break;
        case 0x0797u:
            vm->cpu.ip = 0x0797u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0023_053e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0023u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0023_053e(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
