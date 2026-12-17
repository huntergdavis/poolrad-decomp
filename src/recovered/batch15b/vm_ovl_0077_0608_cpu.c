#include "poolrad/batch15b_vm.h"

/* OVL_0077_0608: canonical_seg=0x0077 entry=0x0608 reachable_end=0x08F8 (752 code B, 761 bound B) */
pr_vm_status pr_vm_body_ovl_0077_0608(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0608u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0609u; break;
        case 0x0609u:
            vm->cpu.ip = 0x0609u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0234u));
            pc = 0x060Fu; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0612u; break;
        case 0x0612u:
            vm->cpu.ip = 0x0612u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0616u; break;
        case 0x0616u:
            vm->cpu.ip = 0x0616u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0619u; break;
        case 0x0619u:
            vm->cpu.ip = 0x0619u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x061Cu; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x061Fu; break;
        case 0x061Fu:
            vm->cpu.ip = 0x061Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0622u; break;
        case 0x0622u:
            vm->cpu.ip = 0x0622u;
            st = pr_vm_call_far(vm, 0x0627u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x11u));
            pc = 0x062Bu; break;
        case 0x062Bu:
            vm->cpu.ip = 0x062Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x062Du; break;
        case 0x062Du:
            vm->cpu.ip = 0x062Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x062Eu; break;
        case 0x062Eu:
            vm->cpu.ip = 0x062Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0631u; break;
        case 0x0631u:
            vm->cpu.ip = 0x0631u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0634u; break;
        case 0x0634u:
            vm->cpu.ip = 0x0634u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0635u; break;
        case 0x0635u:
            vm->cpu.ip = 0x0635u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC5u));
            pc = 0x0638u; break;
        case 0x0638u:
            vm->cpu.ip = 0x0638u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0639u; break;
        case 0x0639u:
            vm->cpu.ip = 0x0639u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x063Au; break;
        case 0x063Au:
            vm->cpu.ip = 0x063Au;
            vm->cpu.di = (uint16_t)(0x05BEu);
            pc = 0x063Du; break;
        case 0x063Du:
            vm->cpu.ip = 0x063Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x063Eu; break;
        case 0x063Eu:
            vm->cpu.ip = 0x063Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            st = pr_vm_call_far(vm, 0x0644u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0644u:
            vm->cpu.ip = 0x0644u;
            st = pr_vm_call_far(vm, 0x0649u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0649u:
            vm->cpu.ip = 0x0649u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x064Cu; break;
        case 0x064Cu:
            vm->cpu.ip = 0x064Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x064Fu; break;
        case 0x064Fu:
            vm->cpu.ip = 0x064Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0651u; break;
        case 0x0651u:
            vm->cpu.ip = 0x0651u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0655u; break;
        case 0x0655u:
            vm->cpu.ip = 0x0655u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0656u; break;
        case 0x0656u:
            vm->cpu.ip = 0x0656u;
            st = pr_vm_call_far(vm, 0x065Bu, 0x00BAu, 0x08EFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x065Bu:
            vm->cpu.ip = 0x065Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x065Du; break;
        case 0x065Du:
            vm->cpu.ip = 0x065Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x065Eu; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0661u; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0663u; break;
        case 0x0663u:
            vm->cpu.ip = 0x0663u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0664u; break;
        case 0x0664u:
            vm->cpu.ip = 0x0664u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0665u; break;
        case 0x0665u:
            vm->cpu.ip = 0x0665u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0668u; break;
        case 0x0668u:
            vm->cpu.ip = 0x0668u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC5u));
            pc = 0x066Bu; break;
        case 0x066Bu:
            vm->cpu.ip = 0x066Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x066Cu; break;
        case 0x066Cu:
            vm->cpu.ip = 0x066Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x066Du; break;
        case 0x066Du:
            vm->cpu.ip = 0x066Du;
            vm->cpu.di = (uint16_t)(0x05C5u);
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0671u; break;
        case 0x0671u:
            vm->cpu.ip = 0x0671u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0672u; break;
        case 0x0672u:
            vm->cpu.ip = 0x0672u;
            st = pr_vm_call_far(vm, 0x0677u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0677u:
            vm->cpu.ip = 0x0677u;
            st = pr_vm_call_far(vm, 0x067Cu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x067Cu:
            vm->cpu.ip = 0x067Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0684u; break;
        case 0x0684u:
            vm->cpu.ip = 0x0684u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0685u; break;
        case 0x0685u:
            vm->cpu.ip = 0x0685u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0688u; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x068Au; break;
        case 0x068Au:
            vm->cpu.ip = 0x068Au;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x068Cu; break;
        case 0x068Cu:
            vm->cpu.ip = 0x068Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x068Eu; break;
        case 0x068Eu:
            vm->cpu.ip = 0x068Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x068Fu; break;
        case 0x068Fu:
            vm->cpu.ip = 0x068Fu;
            st = pr_vm_call_far(vm, 0x0694u, 0x00BAu, 0x0973u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x08u));
            pc = 0x0698u; break;
        case 0x0698u:
            vm->cpu.ip = 0x0698u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x069Bu; break;
        case 0x069Bu:
            vm->cpu.ip = 0x069Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x069Du; break;
        case 0x069Du:
            vm->cpu.ip = 0x069Du;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x069Eu; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x069Fu; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x06A2u; break;
        case 0x06A2u:
            vm->cpu.ip = 0x06A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x06A5u; break;
        case 0x06A5u:
            vm->cpu.ip = 0x06A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06A6u; break;
        case 0x06A6u:
            vm->cpu.ip = 0x06A6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC3u));
            pc = 0x06A9u; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06AAu; break;
        case 0x06AAu:
            vm->cpu.ip = 0x06AAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06ABu; break;
        case 0x06ABu:
            vm->cpu.ip = 0x06ABu;
            vm->cpu.di = (uint16_t)(0x05CCu);
            pc = 0x06AEu; break;
        case 0x06AEu:
            vm->cpu.ip = 0x06AEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06AFu; break;
        case 0x06AFu:
            vm->cpu.ip = 0x06AFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06B0u; break;
        case 0x06B0u:
            vm->cpu.ip = 0x06B0u;
            st = pr_vm_call_far(vm, 0x06B5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06B5u:
            vm->cpu.ip = 0x06B5u;
            st = pr_vm_call_far(vm, 0x06BAu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06BAu:
            vm->cpu.ip = 0x06BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x06BDu; break;
        case 0x06BDu:
            vm->cpu.ip = 0x06BDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x06BFu; break;
        case 0x06BFu:
            vm->cpu.ip = 0x06BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0007u));
            pc = 0x06C2u; break;
        case 0x06C2u:
            vm->cpu.ip = 0x06C2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06C3u; break;
        case 0x06C3u:
            vm->cpu.ip = 0x06C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x06C6u; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06C7u; break;
        case 0x06C7u:
            vm->cpu.ip = 0x06C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x06C9u; break;
        case 0x06C9u:
            vm->cpu.ip = 0x06C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06CAu; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECCu));
            pc = 0x06CEu; break;
        case 0x06CEu:
            vm->cpu.ip = 0x06CEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06D0u; break;
        case 0x06D0u:
            vm->cpu.ip = 0x06D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06D3u; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0110u))));
            pc = 0x06D8u; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x06DAu; break;
        case 0x06DAu:
            vm->cpu.ip = 0x06DAu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x06DCu; break;
        case 0x06DCu:
            vm->cpu.ip = 0x06DCu;
            vm->cpu.ax = (uint16_t)(0x003Cu);
            pc = 0x06DFu; break;
        case 0x06DFu:
            vm->cpu.ip = 0x06DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x06E1u; break;
        case 0x06E1u:
            vm->cpu.ip = 0x06E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06E2u; break;
        case 0x06E2u:
            vm->cpu.ip = 0x06E2u;
            st = pr_vm_call_far(vm, 0x06E7u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06E7u:
            vm->cpu.ip = 0x06E7u;
            st = pr_vm_call_far(vm, 0x06ECu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06ECu:
            vm->cpu.ip = 0x06ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECCu));
            pc = 0x06F0u; break;
        case 0x06F0u:
            vm->cpu.ip = 0x06F0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06F1u; break;
        case 0x06F1u:
            vm->cpu.ip = 0x06F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x06F5u; break;
        case 0x06F5u:
            vm->cpu.ip = 0x06F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0115u))));
            pc = 0x06FAu; break;
        case 0x06FAu:
            vm->cpu.ip = 0x06FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06FBu; break;
        case 0x06FBu:
            vm->cpu.ip = 0x06FBu;
            st = pr_vm_call_far(vm, 0x0700u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0700u:
            vm->cpu.ip = 0x0700u;
            vm->cpu.di = (uint16_t)(0x05D5u);
            pc = 0x0703u; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0704u; break;
        case 0x0704u:
            vm->cpu.ip = 0x0704u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0705u; break;
        case 0x0705u:
            vm->cpu.ip = 0x0705u;
            st = pr_vm_call_far(vm, 0x070Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x070Au:
            vm->cpu.ip = 0x070Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDCCu));
            pc = 0x070Eu; break;
        case 0x070Eu:
            vm->cpu.ip = 0x070Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x070Fu; break;
        case 0x070Fu:
            vm->cpu.ip = 0x070Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0710u; break;
        case 0x0710u:
            vm->cpu.ip = 0x0710u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0713u; break;
        case 0x0713u:
            vm->cpu.ip = 0x0713u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0117u))));
            pc = 0x0718u; break;
        case 0x0718u:
            vm->cpu.ip = 0x0718u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0719u; break;
        case 0x0719u:
            vm->cpu.ip = 0x0719u;
            st = pr_vm_call_far(vm, 0x071Eu, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            st = pr_vm_call_far(vm, 0x0723u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x0726u; break;
        case 0x0726u:
            vm->cpu.ip = 0x0726u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0727u; break;
        case 0x0727u:
            vm->cpu.ip = 0x0727u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0728u; break;
        case 0x0728u:
            vm->cpu.ip = 0x0728u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x072Bu; break;
        case 0x072Bu:
            vm->cpu.ip = 0x072Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x072Cu; break;
        case 0x072Cu:
            vm->cpu.ip = 0x072Cu;
            st = pr_vm_call_far(vm, 0x0731u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0731u:
            vm->cpu.ip = 0x0731u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0734u; break;
        case 0x0734u:
            vm->cpu.ip = 0x0734u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0119u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x073Au; break;
        case 0x073Au:
            vm->cpu.ip = 0x073Au;
            pc = pr_cc_le(&vm->cpu) ? 0x077Du : 0x073Cu; break;
        case 0x073Cu:
            vm->cpu.ip = 0x073Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECCu));
            pc = 0x0740u; break;
        case 0x0740u:
            vm->cpu.ip = 0x0740u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0741u; break;
        case 0x0741u:
            vm->cpu.ip = 0x0741u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0742u; break;
        case 0x0742u:
            vm->cpu.ip = 0x0742u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x0745u; break;
        case 0x0745u:
            vm->cpu.ip = 0x0745u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0746u; break;
        case 0x0746u:
            vm->cpu.ip = 0x0746u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0747u; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            st = pr_vm_call_far(vm, 0x074Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x074Cu:
            vm->cpu.ip = 0x074Cu;
            vm->cpu.di = (uint16_t)(0x05D7u);
            pc = 0x074Fu; break;
        case 0x074Fu:
            vm->cpu.ip = 0x074Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0751u; break;
        case 0x0751u:
            vm->cpu.ip = 0x0751u;
            st = pr_vm_call_far(vm, 0x0756u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0756u:
            vm->cpu.ip = 0x0756u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDCCu));
            pc = 0x075Au; break;
        case 0x075Au:
            vm->cpu.ip = 0x075Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x075Bu; break;
        case 0x075Bu:
            vm->cpu.ip = 0x075Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x075Cu; break;
        case 0x075Cu:
            vm->cpu.ip = 0x075Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x075Fu; break;
        case 0x075Fu:
            vm->cpu.ip = 0x075Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0119u))));
            pc = 0x0764u; break;
        case 0x0764u:
            vm->cpu.ip = 0x0764u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0765u; break;
        case 0x0765u:
            vm->cpu.ip = 0x0765u;
            st = pr_vm_call_far(vm, 0x076Au, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            st = pr_vm_call_far(vm, 0x076Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x0772u; break;
        case 0x0772u:
            vm->cpu.ip = 0x0772u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0773u; break;
        case 0x0773u:
            vm->cpu.ip = 0x0773u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0774u; break;
        case 0x0774u:
            vm->cpu.ip = 0x0774u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0777u; break;
        case 0x0777u:
            vm->cpu.ip = 0x0777u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0778u; break;
        case 0x0778u:
            vm->cpu.ip = 0x0778u;
            st = pr_vm_call_far(vm, 0x077Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x077Du:
            vm->cpu.ip = 0x077Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0780u; break;
        case 0x0780u:
            vm->cpu.ip = 0x0780u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0119u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0786u; break;
        case 0x0786u:
            vm->cpu.ip = 0x0786u;
            pc = pr_cc_ge(&vm->cpu) ? 0x07CFu : 0x0788u; break;
        case 0x0788u:
            vm->cpu.ip = 0x0788u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECCu));
            pc = 0x078Cu; break;
        case 0x078Cu:
            vm->cpu.ip = 0x078Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x078Du; break;
        case 0x078Du:
            vm->cpu.ip = 0x078Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x078Eu; break;
        case 0x078Eu:
            vm->cpu.ip = 0x078Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x0791u; break;
        case 0x0791u:
            vm->cpu.ip = 0x0791u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0792u; break;
        case 0x0792u:
            vm->cpu.ip = 0x0792u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0793u; break;
        case 0x0793u:
            vm->cpu.ip = 0x0793u;
            st = pr_vm_call_far(vm, 0x0798u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0798u:
            vm->cpu.ip = 0x0798u;
            vm->cpu.di = (uint16_t)(0x05D9u);
            pc = 0x079Bu; break;
        case 0x079Bu:
            vm->cpu.ip = 0x079Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x079Cu; break;
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x079Du; break;
        case 0x079Du:
            vm->cpu.ip = 0x079Du;
            st = pr_vm_call_far(vm, 0x07A2u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07A2u:
            vm->cpu.ip = 0x07A2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDCCu));
            pc = 0x07A6u; break;
        case 0x07A6u:
            vm->cpu.ip = 0x07A6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07A8u; break;
        case 0x07A8u:
            vm->cpu.ip = 0x07A8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x07ABu; break;
        case 0x07ABu:
            vm->cpu.ip = 0x07ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0119u))));
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pr_vm_cbw(vm);
            pc = 0x07B1u; break;
        case 0x07B1u:
            vm->cpu.ip = 0x07B1u;
            pr_vm_cwd(vm);
            pc = 0x07B2u; break;
        case 0x07B2u:
            vm->cpu.ip = 0x07B2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x07B6u; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07B7u; break;
        case 0x07B7u:
            vm->cpu.ip = 0x07B7u;
            st = pr_vm_call_far(vm, 0x07BCu, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07BCu:
            vm->cpu.ip = 0x07BCu;
            st = pr_vm_call_far(vm, 0x07C1u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07C1u:
            vm->cpu.ip = 0x07C1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x07C4u; break;
        case 0x07C4u:
            vm->cpu.ip = 0x07C4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07C5u; break;
        case 0x07C5u:
            vm->cpu.ip = 0x07C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07C6u; break;
        case 0x07C6u:
            vm->cpu.ip = 0x07C6u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x07C9u; break;
        case 0x07C9u:
            vm->cpu.ip = 0x07C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07CAu; break;
        case 0x07CAu:
            vm->cpu.ip = 0x07CAu;
            st = pr_vm_call_far(vm, 0x07CFu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07CFu:
            vm->cpu.ip = 0x07CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x07D2u; break;
        case 0x07D2u:
            vm->cpu.ip = 0x07D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x07D6u; break;
        case 0x07D6u:
            vm->cpu.ip = 0x07D6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07D8u; break;
        case 0x07D8u:
            vm->cpu.ip = 0x07D8u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x07D9u; break;
        case 0x07D9u:
            vm->cpu.ip = 0x07D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07DAu; break;
        case 0x07DAu:
            vm->cpu.ip = 0x07DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x07DCu; break;
        case 0x07DCu:
            vm->cpu.ip = 0x07DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07DDu; break;
        case 0x07DDu:
            vm->cpu.ip = 0x07DDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBDu));
            pc = 0x07E0u; break;
        case 0x07E0u:
            vm->cpu.ip = 0x07E0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x07E1u; break;
        case 0x07E1u:
            vm->cpu.ip = 0x07E1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07E2u; break;
        case 0x07E2u:
            vm->cpu.ip = 0x07E2u;
            vm->cpu.di = (uint16_t)(0x05DBu);
            pc = 0x07E5u; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07E6u; break;
        case 0x07E6u:
            vm->cpu.ip = 0x07E6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07E7u; break;
        case 0x07E7u:
            vm->cpu.ip = 0x07E7u;
            st = pr_vm_call_far(vm, 0x07ECu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07ECu:
            vm->cpu.ip = 0x07ECu;
            st = pr_vm_call_far(vm, 0x07F1u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07F1u:
            vm->cpu.ip = 0x07F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x07F4u; break;
        case 0x07F4u:
            vm->cpu.ip = 0x07F4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07F6u; break;
        case 0x07F6u:
            vm->cpu.ip = 0x07F6u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0007u));
            pc = 0x07F9u; break;
        case 0x07F9u:
            vm->cpu.ip = 0x07F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07FAu; break;
        case 0x07FAu:
            vm->cpu.ip = 0x07FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x07FDu; break;
        case 0x07FDu:
            vm->cpu.ip = 0x07FDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x07FFu; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0800u; break;
        case 0x0800u:
            vm->cpu.ip = 0x0800u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0801u; break;
        case 0x0801u:
            vm->cpu.ip = 0x0801u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0803u; break;
        case 0x0803u:
            vm->cpu.ip = 0x0803u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0804u; break;
        case 0x0804u:
            vm->cpu.ip = 0x0804u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD0u));
            pc = 0x0807u; break;
        case 0x0807u:
            vm->cpu.ip = 0x0807u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            st = pr_vm_call_far(vm, 0x080Eu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x080Eu:
            vm->cpu.ip = 0x080Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x16u));
            pc = 0x0812u; break;
        case 0x0812u:
            vm->cpu.ip = 0x0812u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0815u; break;
        case 0x0815u:
            vm->cpu.ip = 0x0815u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0816u; break;
        case 0x0816u:
            vm->cpu.ip = 0x0816u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0819u; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x081Au; break;
        case 0x081Au:
            vm->cpu.ip = 0x081Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x081Du; break;
        case 0x081Du:
            vm->cpu.ip = 0x081Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBAu));
            pc = 0x0820u; break;
        case 0x0820u:
            vm->cpu.ip = 0x0820u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0821u; break;
        case 0x0821u:
            vm->cpu.ip = 0x0821u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0822u; break;
        case 0x0822u:
            vm->cpu.ip = 0x0822u;
            vm->cpu.di = (uint16_t)(0x05EAu);
            pc = 0x0825u; break;
        case 0x0825u:
            vm->cpu.ip = 0x0825u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0826u; break;
        case 0x0826u:
            vm->cpu.ip = 0x0826u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0827u; break;
        case 0x0827u:
            vm->cpu.ip = 0x0827u;
            st = pr_vm_call_far(vm, 0x082Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x082Cu:
            vm->cpu.ip = 0x082Cu;
            st = pr_vm_call_far(vm, 0x0831u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0831u:
            vm->cpu.ip = 0x0831u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0834u; break;
        case 0x0834u:
            vm->cpu.ip = 0x0834u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x000Cu));
            pc = 0x0839u; break;
        case 0x0839u:
            vm->cpu.ip = 0x0839u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x083Au; break;
        case 0x083Au:
            vm->cpu.ip = 0x083Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x083Du; break;
        case 0x083Du:
            vm->cpu.ip = 0x083Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x083Eu; break;
        case 0x083Eu:
            vm->cpu.ip = 0x083Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0840u; break;
        case 0x0840u:
            vm->cpu.ip = 0x0840u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0841u; break;
        case 0x0841u:
            vm->cpu.ip = 0x0841u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECCu));
            pc = 0x0845u; break;
        case 0x0845u:
            vm->cpu.ip = 0x0845u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0847u; break;
        case 0x0847u:
            vm->cpu.ip = 0x0847u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x084Au; break;
        case 0x084Au:
            vm->cpu.ip = 0x084Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0102u)));
            pc = 0x084Fu; break;
        case 0x084Fu:
            vm->cpu.ip = 0x084Fu;
            st = pr_vm_call_far(vm, 0x0854u, 0x00BAu, 0x1073u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0854u:
            vm->cpu.ip = 0x0854u;
            st = pr_vm_call_far(vm, 0x0859u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0859u:
            vm->cpu.ip = 0x0859u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x085Cu; break;
        case 0x085Cu:
            vm->cpu.ip = 0x085Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu))));
            pc = 0x0861u; break;
        case 0x0861u:
            vm->cpu.ip = 0x0861u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0864u; break;
        case 0x0864u:
            vm->cpu.ip = 0x0864u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0867u; break;
        case 0x0867u:
            vm->cpu.ip = 0x0867u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x086Au; break;
        case 0x086Au:
            vm->cpu.ip = 0x086Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Au));
            pc = 0x086Cu; break;
        case 0x086Cu:
            vm->cpu.ip = 0x086Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x086Du; break;
        case 0x086Du:
            vm->cpu.ip = 0x086Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCCu));
            pc = 0x0870u; break;
        case 0x0870u:
            vm->cpu.ip = 0x0870u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0871u; break;
        case 0x0871u:
            vm->cpu.ip = 0x0871u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0872u; break;
        case 0x0872u:
            vm->cpu.ip = 0x0872u;
            st = pr_vm_call_far(vm, 0x0877u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0877u:
            vm->cpu.ip = 0x0877u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0879u; break;
        case 0x0879u:
            vm->cpu.ip = 0x0879u;
            pc = pr_cc_e(&vm->cpu) ? 0x0885u : 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x087Eu; break;
        case 0x087Eu:
            vm->cpu.ip = 0x087Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0880u; break;
        case 0x0880u:
            vm->cpu.ip = 0x0880u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0882u; break;
        case 0x0882u:
            vm->cpu.ip = 0x0882u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0885u; break;
        case 0x0885u:
            vm->cpu.ip = 0x0885u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0888u; break;
        case 0x0888u:
            vm->cpu.ip = 0x0888u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x088Du; break;
        case 0x088Du:
            vm->cpu.ip = 0x088Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x088Eu; break;
        case 0x088Eu:
            vm->cpu.ip = 0x088Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCCu));
            pc = 0x0891u; break;
        case 0x0891u:
            vm->cpu.ip = 0x0891u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0892u; break;
        case 0x0892u:
            vm->cpu.ip = 0x0892u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0893u; break;
        case 0x0893u:
            vm->cpu.ip = 0x0893u;
            st = pr_vm_call_far(vm, 0x0898u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0898u:
            vm->cpu.ip = 0x0898u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x089Au; break;
        case 0x089Au:
            vm->cpu.ip = 0x089Au;
            pc = pr_cc_e(&vm->cpu) ? 0x08A6u : 0x089Cu; break;
        case 0x089Cu:
            vm->cpu.ip = 0x089Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x089Fu; break;
        case 0x089Fu:
            vm->cpu.ip = 0x089Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08A1u; break;
        case 0x08A1u:
            vm->cpu.ip = 0x08A1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x08A3u; break;
        case 0x08A3u:
            vm->cpu.ip = 0x08A3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08A6u; break;
        case 0x08A6u:
            vm->cpu.ip = 0x08A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x08A9u; break;
        case 0x08A9u:
            vm->cpu.ip = 0x08A9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08ABu; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x08AEu; break;
        case 0x08AEu:
            vm->cpu.ip = 0x08AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08AFu; break;
        case 0x08AFu:
            vm->cpu.ip = 0x08AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x08B2u; break;
        case 0x08B2u:
            vm->cpu.ip = 0x08B2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08B4u; break;
        case 0x08B4u:
            vm->cpu.ip = 0x08B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08B6u; break;
        case 0x08B6u:
            vm->cpu.ip = 0x08B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x08B8u; break;
        case 0x08B8u:
            vm->cpu.ip = 0x08B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08B9u; break;
        case 0x08B9u:
            vm->cpu.ip = 0x08B9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x08BCu; break;
        case 0x08BCu:
            vm->cpu.ip = 0x08BCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08BDu; break;
        case 0x08BDu:
            vm->cpu.ip = 0x08BDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08BEu; break;
        case 0x08BEu:
            vm->cpu.ip = 0x08BEu;
            vm->cpu.di = (uint16_t)(0x05FCu);
            pc = 0x08C1u; break;
        case 0x08C1u:
            vm->cpu.ip = 0x08C1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08C2u; break;
        case 0x08C2u:
            vm->cpu.ip = 0x08C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08C3u; break;
        case 0x08C3u:
            vm->cpu.ip = 0x08C3u;
            st = pr_vm_call_far(vm, 0x08C8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08C8u:
            vm->cpu.ip = 0x08C8u;
            st = pr_vm_call_far(vm, 0x08CDu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x08D0u; break;
        case 0x08D0u:
            vm->cpu.ip = 0x08D0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08D2u; break;
        case 0x08D2u:
            vm->cpu.ip = 0x08D2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x000Cu));
            pc = 0x08D5u; break;
        case 0x08D5u:
            vm->cpu.ip = 0x08D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08D6u; break;
        case 0x08D6u:
            vm->cpu.ip = 0x08D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x08D9u; break;
        case 0x08D9u:
            vm->cpu.ip = 0x08D9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x08DBu; break;
        case 0x08DBu:
            vm->cpu.ip = 0x08DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x08DCu; break;
        case 0x08DCu:
            vm->cpu.ip = 0x08DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08DDu; break;
        case 0x08DDu:
            vm->cpu.ip = 0x08DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08E0u; break;
        case 0x08E0u:
            vm->cpu.ip = 0x08E0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECCu));
            pc = 0x08E4u; break;
        case 0x08E4u:
            vm->cpu.ip = 0x08E4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08E5u; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08E6u; break;
        case 0x08E6u:
            vm->cpu.ip = 0x08E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x08E9u; break;
        case 0x08E9u:
            vm->cpu.ip = 0x08E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08EAu; break;
        case 0x08EAu:
            vm->cpu.ip = 0x08EAu;
            st = pr_vm_call_far(vm, 0x08EFu, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08EFu:
            vm->cpu.ip = 0x08EFu;
            st = pr_vm_call_far(vm, 0x08F4u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08F4u:
            vm->cpu.ip = 0x08F4u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x08F6u; break;
        case 0x08F6u:
            vm->cpu.ip = 0x08F6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x08F7u; break;
        case 0x08F7u:
            vm->cpu.ip = 0x08F7u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_0608(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0077u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0077_0608(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
