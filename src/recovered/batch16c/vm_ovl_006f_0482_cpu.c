#include "poolrad/batch16c_vm.h"

/* OVL_006F_0482: canonical_seg=0x006F entry=0x0482 reachable_end=0x0674 (498 code B, 540 bound B) */
pr_vm_status pr_vm_body_ovl_006f_0482(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0482u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0483u; break;
        case 0x0483u:
            vm->cpu.ip = 0x0483u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0485u; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x022Au));
            pc = 0x0489u; break;
        case 0x0489u:
            vm->cpu.ip = 0x0489u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x048Bu; break;
        case 0x048Bu:
            vm->cpu.ip = 0x048Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x048Cu; break;
        case 0x048Cu:
            vm->cpu.ip = 0x048Cu;
            st = pr_vm_call_far(vm, 0x0491u, 0x0802u, 0x094Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0491u:
            vm->cpu.ip = 0x0491u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0495u; break;
        case 0x0495u:
            vm->cpu.ip = 0x0495u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u), (uint16_t)(vm->cpu.di));
            pc = 0x0498u; break;
        case 0x0498u:
            vm->cpu.ip = 0x0498u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD9u), (uint16_t)(vm->cpu.es));
            pc = 0x049Bu; break;
        case 0x049Bu:
            vm->cpu.ip = 0x049Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDD7u));
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04A0u; break;
        case 0x04A0u:
            vm->cpu.ip = 0x04A0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04A1u; break;
        case 0x04A1u:
            vm->cpu.ip = 0x04A1u;
            vm->cpu.di = (uint16_t)(0x0476u);
            pc = 0x04A4u; break;
        case 0x04A4u:
            vm->cpu.ip = 0x04A4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04A5u; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04A6u; break;
        case 0x04A6u:
            vm->cpu.ip = 0x04A6u;
            st = pr_vm_call_far(vm, 0x04ABu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04ABu:
            vm->cpu.ip = 0x04ABu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED7u));
            pc = 0x04AFu; break;
        case 0x04AFu:
            vm->cpu.ip = 0x04AFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04B0u; break;
        case 0x04B0u:
            vm->cpu.ip = 0x04B0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04B1u; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x04B4u; break;
        case 0x04B4u:
            vm->cpu.ip = 0x04B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u))));
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x04BDu; break;
        case 0x04BDu:
            vm->cpu.ip = 0x04BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x08C5u))));
            pc = 0x04C1u; break;
        case 0x04C1u:
            vm->cpu.ip = 0x04C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04C2u; break;
        case 0x04C2u:
            vm->cpu.ip = 0x04C2u;
            st = pr_vm_call_far(vm, 0x04C7u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04C7u:
            vm->cpu.ip = 0x04C7u;
            st = pr_vm_call_far(vm, 0x04CCu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BDu))));
            pc = 0x04D4u; break;
        case 0x04D4u:
            vm->cpu.ip = 0x04D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D5u; break;
        case 0x04D5u:
            vm->cpu.ip = 0x04D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x04D7u; break;
        case 0x04D7u:
            vm->cpu.ip = 0x04D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D8u; break;
        case 0x04D8u:
            vm->cpu.ip = 0x04D8u;
            st = pr_vm_call_far(vm, 0x04DDu, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04DDu:
            vm->cpu.ip = 0x04DDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDD7u));
            pc = 0x04E1u; break;
        case 0x04E1u:
            vm->cpu.ip = 0x04E1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04E2u; break;
        case 0x04E2u:
            vm->cpu.ip = 0x04E2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            vm->cpu.di = (uint16_t)(0x047Cu);
            pc = 0x04E6u; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04E7u; break;
        case 0x04E7u:
            vm->cpu.ip = 0x04E7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04E8u; break;
        case 0x04E8u:
            vm->cpu.ip = 0x04E8u;
            st = pr_vm_call_far(vm, 0x04EDu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04EDu:
            vm->cpu.ip = 0x04EDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED7u));
            pc = 0x04F1u; break;
        case 0x04F1u:
            vm->cpu.ip = 0x04F1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04F2u; break;
        case 0x04F2u:
            vm->cpu.ip = 0x04F2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04F3u; break;
        case 0x04F3u:
            vm->cpu.ip = 0x04F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x04F6u; break;
        case 0x04F6u:
            vm->cpu.ip = 0x04F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u))));
            pc = 0x04FBu; break;
        case 0x04FBu:
            vm->cpu.ip = 0x04FBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04FDu; break;
        case 0x04FDu:
            vm->cpu.ip = 0x04FDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x04FFu; break;
        case 0x04FFu:
            vm->cpu.ip = 0x04FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x08C5u))));
            pc = 0x0503u; break;
        case 0x0503u:
            vm->cpu.ip = 0x0503u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            st = pr_vm_call_far(vm, 0x0509u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0509u:
            vm->cpu.ip = 0x0509u;
            st = pr_vm_call_far(vm, 0x050Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x050Eu:
            vm->cpu.ip = 0x050Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x0511u; break;
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BEu))));
            pc = 0x0516u; break;
        case 0x0516u:
            vm->cpu.ip = 0x0516u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x051Au; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x051Fu; break;
        case 0x051Fu:
            vm->cpu.ip = 0x051Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0520u; break;
        case 0x0520u:
            vm->cpu.ip = 0x0520u;
            st = pr_vm_call_far(vm, 0x0525u, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0525u:
            vm->cpu.ip = 0x0525u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5EB4u)));
            pc = 0x0529u; break;
        case 0x0529u:
            vm->cpu.ip = 0x0529u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5EB2u)));
            pc = 0x052Du; break;
        case 0x052Du:
            vm->cpu.ip = 0x052Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x0530u; break;
        case 0x0530u:
            vm->cpu.ip = 0x0530u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0537u; break;
        case 0x0537u:
            vm->cpu.ip = 0x0537u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0539u; break;
        case 0x0539u:
            vm->cpu.ip = 0x0539u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x053Bu; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x053Du; break;
        case 0x053Du:
            vm->cpu.ip = 0x053Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Cu)));
            pc = 0x0541u; break;
        case 0x0541u:
            vm->cpu.ip = 0x0541u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Au)));
            pc = 0x0545u; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0546u; break;
        case 0x0546u:
            vm->cpu.ip = 0x0546u;
            st = pr_vm_call_near(vm, 0x0549u, 0x032Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0549u:
            vm->cpu.ip = 0x0549u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5EB8u)));
            pc = 0x054Du; break;
        case 0x054Du:
            vm->cpu.ip = 0x054Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5EB6u)));
            pc = 0x0551u; break;
        case 0x0551u:
            vm->cpu.ip = 0x0551u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x0554u; break;
        case 0x0554u:
            vm->cpu.ip = 0x0554u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x055Bu; break;
        case 0x055Bu:
            vm->cpu.ip = 0x055Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x055Du; break;
        case 0x055Du:
            vm->cpu.ip = 0x055Du;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x055Fu; break;
        case 0x055Fu:
            vm->cpu.ip = 0x055Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0561u; break;
        case 0x0561u:
            vm->cpu.ip = 0x0561u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E60u)));
            pc = 0x0565u; break;
        case 0x0565u:
            vm->cpu.ip = 0x0565u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Eu)));
            pc = 0x0569u; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x056Au; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            st = pr_vm_call_near(vm, 0x056Du, 0x032Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0571u; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0576u : 0x0573u; break;
        case 0x0573u:
            vm->cpu.ip = 0x0573u;
            pc = 0x065Cu; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(0x00u));
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            pc = 0x057Fu; break;
        case 0x057Cu:
            vm->cpu.ip = 0x057Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x057Fu; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu))));
            pc = 0x0582u; break;
        case 0x0582u:
            vm->cpu.ip = 0x0582u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu))));
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0589u; break;
        case 0x0589u:
            vm->cpu.ip = 0x0589u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFEDu), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x058Cu; break;
        case 0x058Cu:
            vm->cpu.ip = 0x058Cu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu))));
            pc = 0x058Fu; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu))));
            pc = 0x0592u; break;
        case 0x0592u:
            vm->cpu.ip = 0x0592u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0594u; break;
        case 0x0594u:
            vm->cpu.ip = 0x0594u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0596u; break;
        case 0x0596u:
            vm->cpu.ip = 0x0596u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFDDu), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Fu); }
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x057Cu : 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(0x01u));
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pc = 0x05A8u; break;
        case 0x05A5u:
            vm->cpu.ip = 0x05A5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05A8u; break;
        case 0x05A8u:
            vm->cpu.ip = 0x05A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu))));
            pc = 0x05ABu; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05ADu; break;
        case 0x05ADu:
            vm->cpu.ip = 0x05ADu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x05B0u; break;
        case 0x05B0u:
            vm->cpu.ip = 0x05B0u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u))));
            pc = 0x05B7u; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x05B9u; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05BBu; break;
        case 0x05BBu:
            vm->cpu.ip = 0x05BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu))));
            pc = 0x05BEu; break;
        case 0x05BEu:
            vm->cpu.ip = 0x05BEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05C0u; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3CF5u))));
            pc = 0x05C6u; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05C8u; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05CAu; break;
        case 0x05CAu:
            vm->cpu.ip = 0x05CAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFDDu), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu))));
            pc = 0x05D0u; break;
        case 0x05D0u:
            vm->cpu.ip = 0x05D0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05D2u; break;
        case 0x05D2u:
            vm->cpu.ip = 0x05D2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x05D5u; break;
        case 0x05D5u:
            vm->cpu.ip = 0x05D5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x05D7u; break;
        case 0x05D7u:
            vm->cpu.ip = 0x05D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C0u))));
            pc = 0x05DCu; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0xF0u)));
            pc = 0x05DEu; break;
        case 0x05DEu:
            vm->cpu.ip = 0x05DEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05E0u; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x05E3u; break;
        case 0x05E3u:
            vm->cpu.ip = 0x05E3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x05E5u; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05E7u; break;
        case 0x05E7u:
            vm->cpu.ip = 0x05E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu))));
            pc = 0x05EAu; break;
        case 0x05EAu:
            vm->cpu.ip = 0x05EAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05ECu; break;
        case 0x05ECu:
            vm->cpu.ip = 0x05ECu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05EEu; break;
        case 0x05EEu:
            vm->cpu.ip = 0x05EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3CF5u))));
            pc = 0x05F2u; break;
        case 0x05F2u:
            vm->cpu.ip = 0x05F2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05F4u; break;
        case 0x05F4u:
            vm->cpu.ip = 0x05F4u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0008u));
            pc = 0x05F7u; break;
        case 0x05F7u:
            vm->cpu.ip = 0x05F7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05F9u; break;
        case 0x05F9u:
            vm->cpu.ip = 0x05F9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFDDu), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x05FCu; break;
        case 0x05FCu:
            vm->cpu.ip = 0x05FCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05A5u : 0x0602u; break;
        case 0x0602u:
            vm->cpu.ip = 0x0602u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x0605u; break;
        case 0x0605u:
            vm->cpu.ip = 0x0605u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0606u; break;
        case 0x0606u:
            vm->cpu.ip = 0x0606u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0607u; break;
        case 0x0607u:
            vm->cpu.ip = 0x0607u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x060Au; break;
        case 0x060Au:
            vm->cpu.ip = 0x060Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x060Cu; break;
        case 0x060Cu:
            vm->cpu.ip = 0x060Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x060Eu; break;
        case 0x060Eu:
            vm->cpu.ip = 0x060Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x060Fu; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0611u; break;
        case 0x0611u:
            vm->cpu.ip = 0x0611u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0612u; break;
        case 0x0612u:
            vm->cpu.ip = 0x0612u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x0615u; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x061Cu; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x061Eu; break;
        case 0x061Eu:
            vm->cpu.ip = 0x061Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0620u; break;
        case 0x0620u:
            vm->cpu.ip = 0x0620u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0622u; break;
        case 0x0622u:
            vm->cpu.ip = 0x0622u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Cu)));
            pc = 0x0626u; break;
        case 0x0626u:
            vm->cpu.ip = 0x0626u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Au)));
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            st = pr_vm_call_far(vm, 0x062Fu, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0633u; break;
        case 0x0633u:
            vm->cpu.ip = 0x0633u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0634u; break;
        case 0x0634u:
            vm->cpu.ip = 0x0634u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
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
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x063Bu; break;
        case 0x063Bu:
            vm->cpu.ip = 0x063Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x063Cu; break;
        case 0x063Cu:
            vm->cpu.ip = 0x063Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x063Eu; break;
        case 0x063Eu:
            vm->cpu.ip = 0x063Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x063Fu; break;
        case 0x063Fu:
            vm->cpu.ip = 0x063Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u)));
            pc = 0x0642u; break;
        case 0x0642u:
            vm->cpu.ip = 0x0642u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x0647u; break;
        case 0x0647u:
            vm->cpu.ip = 0x0647u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0649u; break;
        case 0x0649u:
            vm->cpu.ip = 0x0649u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x064Bu; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x064Du; break;
        case 0x064Du:
            vm->cpu.ip = 0x064Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x064Fu; break;
        case 0x064Fu:
            vm->cpu.ip = 0x064Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E60u)));
            pc = 0x0653u; break;
        case 0x0653u:
            vm->cpu.ip = 0x0653u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Eu)));
            pc = 0x0657u; break;
        case 0x0657u:
            vm->cpu.ip = 0x0657u;
            st = pr_vm_call_far(vm, 0x065Cu, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x065Cu:
            vm->cpu.ip = 0x065Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x065Eu; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x065Fu; break;
        case 0x065Fu:
            vm->cpu.ip = 0x065Fu;
            st = pr_vm_call_far(vm, 0x0664u, 0x03E9u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0664u:
            vm->cpu.ip = 0x0664u;
            st = pr_vm_call_far(vm, 0x0669u, 0x0802u, 0x095Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0669u:
            vm->cpu.ip = 0x0669u;
            st = pr_vm_call_far(vm, 0x066Eu, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x066Eu:
            vm->cpu.ip = 0x066Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0671u; break;
        case 0x0671u:
            vm->cpu.ip = 0x0671u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_0482(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006f_0482(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
