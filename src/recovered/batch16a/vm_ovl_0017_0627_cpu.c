#include "poolrad/batch16a_vm.h"

/* OVL_0017_0627: canonical_seg=0x0017 entry=0x0627 reachable_end=0x0809 (482 code B, 482 bound B) */
pr_vm_status pr_vm_body_ovl_0017_0627(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0627u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0628u; break;
        case 0x0628u:
            vm->cpu.ip = 0x0628u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x003Cu));
            pc = 0x062Du; break;
        case 0x062Du:
            vm->cpu.ip = 0x062Du;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x062Fu; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0635u; break;
        case 0x0635u:
            vm->cpu.ip = 0x0635u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0637u; break;
        case 0x0637u:
            vm->cpu.ip = 0x0637u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x063Au; break;
        case 0x063Au:
            vm->cpu.ip = 0x063Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x063Du; break;
        case 0x063Du:
            vm->cpu.ip = 0x063Du;
            vm->cpu.di = (uint16_t)(0x547Cu);
            pc = 0x0640u; break;
        case 0x0640u:
            vm->cpu.ip = 0x0640u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0641u; break;
        case 0x0641u:
            vm->cpu.ip = 0x0641u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0642u; break;
        case 0x0642u:
            vm->cpu.ip = 0x0642u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCEu));
            pc = 0x0645u; break;
        case 0x0645u:
            vm->cpu.ip = 0x0645u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0646u; break;
        case 0x0646u:
            vm->cpu.ip = 0x0646u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0647u; break;
        case 0x0647u:
            vm->cpu.ip = 0x0647u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x064Au; break;
        case 0x064Au:
            vm->cpu.ip = 0x064Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x064Bu; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            st = pr_vm_call_far(vm, 0x0650u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0650u:
            vm->cpu.ip = 0x0650u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x547Cu), (uint8_t)(0x00u));
            pc = 0x0655u; break;
        case 0x0655u:
            vm->cpu.ip = 0x0655u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC4u));
            pc = 0x0658u; break;
        case 0x0658u:
            vm->cpu.ip = 0x0658u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0659u; break;
        case 0x0659u:
            vm->cpu.ip = 0x0659u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x065Au; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            vm->cpu.di = (uint16_t)(0x0621u);
            pc = 0x065Du; break;
        case 0x065Du:
            vm->cpu.ip = 0x065Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x065Eu; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x065Fu; break;
        case 0x065Fu:
            vm->cpu.ip = 0x065Fu;
            st = pr_vm_call_far(vm, 0x0664u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0664u:
            vm->cpu.ip = 0x0664u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0666u; break;
        case 0x0666u:
            vm->cpu.ip = 0x0666u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0669u; break;
        case 0x0669u:
            vm->cpu.ip = 0x0669u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x066Au; break;
        case 0x066Au:
            vm->cpu.ip = 0x066Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x066Cu; break;
        case 0x066Cu:
            vm->cpu.ip = 0x066Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x066Du; break;
        case 0x066Du:
            vm->cpu.ip = 0x066Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0671u; break;
        case 0x0671u:
            vm->cpu.ip = 0x0671u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0672u; break;
        case 0x0672u:
            vm->cpu.ip = 0x0672u;
            st = pr_vm_call_far(vm, 0x0677u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0677u:
            vm->cpu.ip = 0x0677u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0679u; break;
        case 0x0679u:
            vm->cpu.ip = 0x0679u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x067Au; break;
        case 0x067Au:
            vm->cpu.ip = 0x067Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x067Cu; break;
        case 0x067Cu:
            vm->cpu.ip = 0x067Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x067Du; break;
        case 0x067Du:
            vm->cpu.ip = 0x067Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0680u; break;
        case 0x0680u:
            vm->cpu.ip = 0x0680u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0683u; break;
        case 0x0683u:
            vm->cpu.ip = 0x0683u;
            st = pr_vm_call_far(vm, 0x0688u, 0x0464u, 0x1951u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            vm->cpu.ax = (uint16_t)(0x0005u);
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x068Cu; break;
        case 0x068Cu:
            vm->cpu.ip = 0x068Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x068Du; break;
        case 0x068Du:
            vm->cpu.ip = 0x068Du;
            st = pr_vm_call_near(vm, 0x0690u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0690u:
            vm->cpu.ip = 0x0690u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49D1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0695u; break;
        case 0x0695u:
            vm->cpu.ip = 0x0695u;
            pc = pr_cc_ne(&vm->cpu) ? 0x06ADu : 0x0697u; break;
        case 0x0697u:
            vm->cpu.ip = 0x0697u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCEu));
            pc = 0x069Au; break;
        case 0x069Au:
            vm->cpu.ip = 0x069Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x069Bu; break;
        case 0x069Bu:
            vm->cpu.ip = 0x069Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x069Cu; break;
        case 0x069Cu:
            vm->cpu.ip = 0x069Cu;
            vm->cpu.di = (uint16_t)(0x547Cu);
            pc = 0x069Fu; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x06A0u; break;
        case 0x06A0u:
            vm->cpu.ip = 0x06A0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06A1u; break;
        case 0x06A1u:
            vm->cpu.ip = 0x06A1u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x06A4u; break;
        case 0x06A4u:
            vm->cpu.ip = 0x06A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06A5u; break;
        case 0x06A5u:
            vm->cpu.ip = 0x06A5u;
            st = pr_vm_call_far(vm, 0x06AAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06AAu:
            vm->cpu.ip = 0x06AAu;
            pc = 0x0805u; break;
        case 0x06ADu:
            vm->cpu.ip = 0x06ADu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC4u));
            pc = 0x06B0u; break;
        case 0x06B0u:
            vm->cpu.ip = 0x06B0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06B1u; break;
        case 0x06B1u:
            vm->cpu.ip = 0x06B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            vm->cpu.di = (uint16_t)(0x0621u);
            pc = 0x06B5u; break;
        case 0x06B5u:
            vm->cpu.ip = 0x06B5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06B7u; break;
        case 0x06B7u:
            vm->cpu.ip = 0x06B7u;
            st = pr_vm_call_far(vm, 0x06BCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x06BEu; break;
        case 0x06BEu:
            vm->cpu.ip = 0x06BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06BFu; break;
        case 0x06BFu:
            vm->cpu.ip = 0x06BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x06C1u; break;
        case 0x06C1u:
            vm->cpu.ip = 0x06C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06C2u; break;
        case 0x06C2u:
            vm->cpu.ip = 0x06C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x06C4u; break;
        case 0x06C4u:
            vm->cpu.ip = 0x06C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06C5u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x06C8u; break;
        case 0x06C8u:
            vm->cpu.ip = 0x06C8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06C9u; break;
        case 0x06C9u:
            vm->cpu.ip = 0x06C9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06CAu; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            st = pr_vm_call_far(vm, 0x06CFu, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCEu));
            pc = 0x06D2u; break;
        case 0x06D2u:
            vm->cpu.ip = 0x06D2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06D3u; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06D4u; break;
        case 0x06D4u:
            vm->cpu.ip = 0x06D4u;
            vm->cpu.di = (uint16_t)(0x547Cu);
            pc = 0x06D7u; break;
        case 0x06D7u:
            vm->cpu.ip = 0x06D7u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x06D8u; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06D9u; break;
        case 0x06D9u:
            vm->cpu.ip = 0x06D9u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x06DCu; break;
        case 0x06DCu:
            vm->cpu.ip = 0x06DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06DDu; break;
        case 0x06DDu:
            vm->cpu.ip = 0x06DDu;
            st = pr_vm_call_far(vm, 0x06E2u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06E2u:
            vm->cpu.ip = 0x06E2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x06E4u; break;
        case 0x06E4u:
            vm->cpu.ip = 0x06E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06E5u; break;
        case 0x06E5u:
            vm->cpu.ip = 0x06E5u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x06E7u; break;
        case 0x06E7u:
            vm->cpu.ip = 0x06E7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06E8u; break;
        case 0x06E8u:
            vm->cpu.ip = 0x06E8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x06EBu; break;
        case 0x06EBu:
            vm->cpu.ip = 0x06EBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06EEu; break;
        case 0x06EEu:
            vm->cpu.ip = 0x06EEu;
            st = pr_vm_call_far(vm, 0x06F3u, 0x0464u, 0x1951u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06F3u:
            vm->cpu.ip = 0x06F3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x06F6u; break;
        case 0x06F6u:
            vm->cpu.ip = 0x06F6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06F7u; break;
        case 0x06F7u:
            vm->cpu.ip = 0x06F7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06F8u; break;
        case 0x06F8u:
            vm->cpu.ip = 0x06F8u;
            st = pr_vm_call_far(vm, 0x06FDu, 0x0464u, 0x2595u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06FDu:
            vm->cpu.ip = 0x06FDu;
            st = pr_vm_call_far(vm, 0x0702u, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0702u:
            vm->cpu.ip = 0x0702u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x01F4u));
            pc = 0x0705u; break;
        case 0x0705u:
            vm->cpu.ip = 0x0705u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x0708u; break;
        case 0x0708u:
            vm->cpu.ip = 0x0708u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu), (uint16_t)(vm->cpu.ax));
            pc = 0x070Bu; break;
        case 0x070Bu:
            vm->cpu.ip = 0x070Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu), (uint16_t)(vm->cpu.dx));
            pc = 0x070Eu; break;
        case 0x070Eu:
            vm->cpu.ip = 0x070Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4A1Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0713u; break;
        case 0x0713u:
            vm->cpu.ip = 0x0713u;
            pc = pr_cc_e(&vm->cpu) ? 0x0718u : 0x0715u; break;
        case 0x0715u:
            vm->cpu.ip = 0x0715u;
            pc = 0x07DCu; break;
        case 0x0718u:
            vm->cpu.ip = 0x0718u;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x071Bu; break;
        case 0x071Bu:
            vm->cpu.ip = 0x071Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x071Cu; break;
        case 0x071Cu:
            vm->cpu.ip = 0x071Cu;
            st = pr_vm_call_far(vm, 0x0721u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0721u:
            vm->cpu.ip = 0x0721u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0723u; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x0726u; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x0729u; break;
        case 0x0729u:
            vm->cpu.ip = 0x0729u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x072Du; break;
        case 0x072Du:
            vm->cpu.ip = 0x072Du;
            pc = pr_cc_g(&vm->cpu) ? 0x073Eu : 0x072Fu; break;
        case 0x072Fu:
            vm->cpu.ip = 0x072Fu;
            pc = pr_cc_ge(&vm->cpu) ? 0x0734u : 0x0731u; break;
        case 0x0731u:
            vm->cpu.ip = 0x0731u;
            pc = 0x07DCu; break;
        case 0x0734u:
            vm->cpu.ip = 0x0734u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0xC350u); }
            pc = 0x0739u; break;
        case 0x0739u:
            vm->cpu.ip = 0x0739u;
            pc = pr_cc_a(&vm->cpu) ? 0x073Eu : 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pc = 0x07DCu; break;
        case 0x073Eu:
            vm->cpu.ip = 0x073Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0740u; break;
        case 0x0740u:
            vm->cpu.ip = 0x0740u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0743u; break;
        case 0x0743u:
            vm->cpu.ip = 0x0743u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0746u; break;
        case 0x0746u:
            vm->cpu.ip = 0x0746u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x0749u; break;
        case 0x0749u:
            vm->cpu.ip = 0x0749u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x074Au; break;
        case 0x074Au:
            vm->cpu.ip = 0x074Au;
            st = pr_vm_call_far(vm, 0x074Fu, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x074Fu:
            vm->cpu.ip = 0x074Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0753u; break;
        case 0x0753u:
            vm->cpu.ip = 0x0753u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0755u; break;
        case 0x0755u:
            vm->cpu.ip = 0x0755u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u)));
            pc = 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            pc = pr_cc_be(&vm->cpu) ? 0x075Du : 0x075Au; break;
        case 0x075Au:
            vm->cpu.ip = 0x075Au;
            pc = 0x07DCu; break;
        case 0x075Du:
            vm->cpu.ip = 0x075Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0760u; break;
        case 0x0760u:
            vm->cpu.ip = 0x0760u;
            pc = 0x0765u; break;
        case 0x0762u:
            vm->cpu.ip = 0x0762u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0765u; break;
        case 0x0765u:
            vm->cpu.ip = 0x0765u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0767u; break;
        case 0x0767u:
            vm->cpu.ip = 0x0767u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0768u; break;
        case 0x0768u:
            vm->cpu.ip = 0x0768u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x076Au; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x076Bu; break;
        case 0x076Bu:
            vm->cpu.ip = 0x076Bu;
            st = pr_vm_call_far(vm, 0x0770u, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0770u:
            vm->cpu.ip = 0x0770u;
            vm->cpu.ax = (uint16_t)(0x0096u);
            pc = 0x0773u; break;
        case 0x0773u:
            vm->cpu.ip = 0x0773u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0774u; break;
        case 0x0774u:
            vm->cpu.ip = 0x0774u;
            st = pr_vm_call_far(vm, 0x0779u, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x077Bu; break;
        case 0x077Bu:
            vm->cpu.ip = 0x077Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x077Cu; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x077Fu; break;
        case 0x077Fu:
            vm->cpu.ip = 0x077Fu;
            st = pr_vm_call_far(vm, 0x0784u, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0784u:
            vm->cpu.ip = 0x0784u;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x0787u; break;
        case 0x0787u:
            vm->cpu.ip = 0x0787u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0788u; break;
        case 0x0788u:
            vm->cpu.ip = 0x0788u;
            st = pr_vm_call_far(vm, 0x078Du, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x078Du:
            vm->cpu.ip = 0x078Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x078Fu; break;
        case 0x078Fu:
            vm->cpu.ip = 0x078Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0793u; break;
        case 0x0793u:
            vm->cpu.ip = 0x0793u;
            st = pr_vm_call_far(vm, 0x0798u, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0798u:
            vm->cpu.ip = 0x0798u;
            vm->cpu.ax = (uint16_t)(0x0032u);
            pc = 0x079Bu; break;
        case 0x079Bu:
            vm->cpu.ip = 0x079Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x079Cu; break;
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            st = pr_vm_call_far(vm, 0x07A1u, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07A1u:
            vm->cpu.ip = 0x07A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07A3u; break;
        case 0x07A3u:
            vm->cpu.ip = 0x07A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07A4u; break;
        case 0x07A4u:
            vm->cpu.ip = 0x07A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x07A6u; break;
        case 0x07A6u:
            vm->cpu.ip = 0x07A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            st = pr_vm_call_far(vm, 0x07ACu, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07ACu:
            vm->cpu.ip = 0x07ACu;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x07AFu; break;
        case 0x07AFu:
            vm->cpu.ip = 0x07AFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            st = pr_vm_call_far(vm, 0x07B5u, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07B5u:
            vm->cpu.ip = 0x07B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07B7u; break;
        case 0x07B7u:
            vm->cpu.ip = 0x07B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07B8u; break;
        case 0x07B8u:
            vm->cpu.ip = 0x07B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x07BAu; break;
        case 0x07BAu:
            vm->cpu.ip = 0x07BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07BBu; break;
        case 0x07BBu:
            vm->cpu.ip = 0x07BBu;
            st = pr_vm_call_far(vm, 0x07C0u, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07C0u:
            vm->cpu.ip = 0x07C0u;
            vm->cpu.ax = (uint16_t)(0x0096u);
            pc = 0x07C3u; break;
        case 0x07C3u:
            vm->cpu.ip = 0x07C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07C4u; break;
        case 0x07C4u:
            vm->cpu.ip = 0x07C4u;
            st = pr_vm_call_far(vm, 0x07C9u, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07C9u:
            vm->cpu.ip = 0x07C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07CBu; break;
        case 0x07CBu:
            vm->cpu.ip = 0x07CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07CCu; break;
        case 0x07CCu:
            vm->cpu.ip = 0x07CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07CEu; break;
        case 0x07CEu:
            vm->cpu.ip = 0x07CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07CFu; break;
        case 0x07CFu:
            vm->cpu.ip = 0x07CFu;
            st = pr_vm_call_far(vm, 0x07D4u, 0x0464u, 0x2A0Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07D4u:
            vm->cpu.ip = 0x07D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x07D7u; break;
        case 0x07D7u:
            vm->cpu.ip = 0x07D7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC9u)));
            pc = 0x07DAu; break;
        case 0x07DAu:
            vm->cpu.ip = 0x07DAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0762u : 0x07DCu; break;
        case 0x07DCu:
            vm->cpu.ip = 0x07DCu;
            st = pr_vm_call_far(vm, 0x07E1u, 0x0A40u, 0x02FDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07E1u:
            vm->cpu.ip = 0x07E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x07E3u; break;
        case 0x07E3u:
            vm->cpu.ip = 0x07E3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07FCu : 0x07E5u; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            st = pr_vm_call_far(vm, 0x07EAu, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07EAu:
            vm->cpu.ip = 0x07EAu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCCu)));
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            pc = pr_cc_g(&vm->cpu) ? 0x07FCu : 0x07EFu; break;
        case 0x07EFu:
            vm->cpu.ip = 0x07EFu;
            pc = pr_cc_ge(&vm->cpu) ? 0x07F4u : 0x07F1u; break;
        case 0x07F1u:
            vm->cpu.ip = 0x07F1u;
            pc = 0x070Eu; break;
        case 0x07F4u:
            vm->cpu.ip = 0x07F4u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFCAu)));
            pc = 0x07F7u; break;
        case 0x07F7u:
            vm->cpu.ip = 0x07F7u;
            pc = pr_cc_ae(&vm->cpu) ? 0x07FCu : 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pc = 0x070Eu; break;
        case 0x07FCu:
            vm->cpu.ip = 0x07FCu;
            st = pr_vm_call_far(vm, 0x0801u, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0801u:
            vm->cpu.ip = 0x0801u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0802u; break;
        case 0x0802u:
            vm->cpu.ip = 0x0802u;
            st = pr_vm_call_near(vm, 0x0805u, 0x0206u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0805u:
            vm->cpu.ip = 0x0805u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0807u; break;
        case 0x0807u:
            vm->cpu.ip = 0x0807u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0017_0627(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0017u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0017_0627(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
