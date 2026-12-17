#include "poolrad/batch15a_vm.h"

/* OVL_009E_02FA: canonical_seg=0x009E entry=0x02FA reachable_end=0x0ABB (1985 code B, 2029 bound B) */
pr_vm_status pr_vm_body_ovl_009e_02fa(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x02FAu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x02FAu:
            vm->cpu.ip = 0x02FAu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x02FBu; break;
        case 0x02FBu:
            vm->cpu.ip = 0x02FBu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x02FDu; break;
        case 0x02FDu:
            vm->cpu.ip = 0x02FDu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x0300u; break;
        case 0x0300u:
            vm->cpu.ip = 0x0300u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0303u; break;
        case 0x0303u:
            vm->cpu.ip = 0x0303u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0305u; break;
        case 0x0305u:
            vm->cpu.ip = 0x0305u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0317u : 0x0307u; break;
        case 0x0307u:
            vm->cpu.ip = 0x0307u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x030Au; break;
        case 0x030Au:
            vm->cpu.ip = 0x030Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x030Du; break;
        case 0x030Du:
            vm->cpu.ip = 0x030Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Eu));
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0310u; break;
        case 0x0310u:
            vm->cpu.ip = 0x0310u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0311u; break;
        case 0x0311u:
            vm->cpu.ip = 0x0311u;
            st = pr_vm_call_near(vm, 0x0314u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            pc = 0x0AB5u; break;
        case 0x0317u:
            vm->cpu.ip = 0x0317u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0319u; break;
        case 0x0319u:
            vm->cpu.ip = 0x0319u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0352u : 0x031Bu; break;
        case 0x031Bu:
            vm->cpu.ip = 0x031Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x031Eu; break;
        case 0x031Eu:
            vm->cpu.ip = 0x031Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0321u; break;
        case 0x0321u:
            vm->cpu.ip = 0x0321u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Fu));
            pc = 0x0323u; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0324u; break;
        case 0x0324u:
            vm->cpu.ip = 0x0324u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            st = pr_vm_call_near(vm, 0x0328u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x032Eu; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x25u));
            pc = 0x0330u; break;
        case 0x0330u:
            vm->cpu.ip = 0x0330u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0331u; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0332u; break;
        case 0x0332u:
            vm->cpu.ip = 0x0332u;
            st = pr_vm_call_near(vm, 0x0335u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0335u:
            vm->cpu.ip = 0x0335u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0338u; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x033Bu; break;
        case 0x033Bu:
            vm->cpu.ip = 0x033Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x033Eu; break;
        case 0x033Eu:
            vm->cpu.ip = 0x033Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x033Fu; break;
        case 0x033Fu:
            vm->cpu.ip = 0x033Fu;
            st = pr_vm_call_near(vm, 0x0342u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0342u:
            vm->cpu.ip = 0x0342u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0345u; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0348u; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x47u));
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x034Bu; break;
        case 0x034Bu:
            vm->cpu.ip = 0x034Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x034Cu; break;
        case 0x034Cu:
            vm->cpu.ip = 0x034Cu;
            st = pr_vm_call_near(vm, 0x034Fu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x034Fu:
            vm->cpu.ip = 0x034Fu;
            pc = 0x0AB5u; break;
        case 0x0352u:
            vm->cpu.ip = 0x0352u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0354u; break;
        case 0x0354u:
            vm->cpu.ip = 0x0354u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03CEu : 0x0356u; break;
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0359u; break;
        case 0x0359u:
            vm->cpu.ip = 0x0359u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x035Cu; break;
        case 0x035Cu:
            vm->cpu.ip = 0x035Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x55u));
            pc = 0x035Eu; break;
        case 0x035Eu:
            vm->cpu.ip = 0x035Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x035Fu; break;
        case 0x035Fu:
            vm->cpu.ip = 0x035Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0360u; break;
        case 0x0360u:
            vm->cpu.ip = 0x0360u;
            st = pr_vm_call_near(vm, 0x0363u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0366u; break;
        case 0x0366u:
            vm->cpu.ip = 0x0366u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x56u));
            pc = 0x036Bu; break;
        case 0x036Bu:
            vm->cpu.ip = 0x036Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x036Cu; break;
        case 0x036Cu:
            vm->cpu.ip = 0x036Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            st = pr_vm_call_near(vm, 0x0370u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0370u:
            vm->cpu.ip = 0x0370u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0373u; break;
        case 0x0373u:
            vm->cpu.ip = 0x0373u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0376u; break;
        case 0x0376u:
            vm->cpu.ip = 0x0376u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x57u));
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0379u; break;
        case 0x0379u:
            vm->cpu.ip = 0x0379u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x037Au; break;
        case 0x037Au:
            vm->cpu.ip = 0x037Au;
            st = pr_vm_call_near(vm, 0x037Du, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x037Du:
            vm->cpu.ip = 0x037Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0380u; break;
        case 0x0380u:
            vm->cpu.ip = 0x0380u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0383u; break;
        case 0x0383u:
            vm->cpu.ip = 0x0383u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x44u));
            pc = 0x0385u; break;
        case 0x0385u:
            vm->cpu.ip = 0x0385u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0386u; break;
        case 0x0386u:
            vm->cpu.ip = 0x0386u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0387u; break;
        case 0x0387u:
            vm->cpu.ip = 0x0387u;
            st = pr_vm_call_near(vm, 0x038Au, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x038Au:
            vm->cpu.ip = 0x038Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0390u; break;
        case 0x0390u:
            vm->cpu.ip = 0x0390u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Fu));
            pc = 0x0392u; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0393u; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0394u; break;
        case 0x0394u:
            vm->cpu.ip = 0x0394u;
            st = pr_vm_call_near(vm, 0x0397u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0397u:
            vm->cpu.ip = 0x0397u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x039Au; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x50u));
            pc = 0x039Fu; break;
        case 0x039Fu:
            vm->cpu.ip = 0x039Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03A0u; break;
        case 0x03A0u:
            vm->cpu.ip = 0x03A0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03A1u; break;
        case 0x03A1u:
            vm->cpu.ip = 0x03A1u;
            st = pr_vm_call_near(vm, 0x03A4u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03A4u:
            vm->cpu.ip = 0x03A4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03A7u; break;
        case 0x03A7u:
            vm->cpu.ip = 0x03A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03AAu; break;
        case 0x03AAu:
            vm->cpu.ip = 0x03AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Cu));
            pc = 0x03ACu; break;
        case 0x03ACu:
            vm->cpu.ip = 0x03ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03ADu; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03AEu; break;
        case 0x03AEu:
            vm->cpu.ip = 0x03AEu;
            st = pr_vm_call_near(vm, 0x03B1u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03B1u:
            vm->cpu.ip = 0x03B1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03B4u; break;
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x49u));
            pc = 0x03B9u; break;
        case 0x03B9u:
            vm->cpu.ip = 0x03B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03BAu; break;
        case 0x03BAu:
            vm->cpu.ip = 0x03BAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03BBu; break;
        case 0x03BBu:
            vm->cpu.ip = 0x03BBu;
            st = pr_vm_call_near(vm, 0x03BEu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03C1u; break;
        case 0x03C1u:
            vm->cpu.ip = 0x03C1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03C4u; break;
        case 0x03C4u:
            vm->cpu.ip = 0x03C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Du));
            pc = 0x03C6u; break;
        case 0x03C6u:
            vm->cpu.ip = 0x03C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03C7u; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03C8u; break;
        case 0x03C8u:
            vm->cpu.ip = 0x03C8u;
            st = pr_vm_call_near(vm, 0x03CBu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03CBu:
            vm->cpu.ip = 0x03CBu;
            pc = 0x0AB5u; break;
        case 0x03CEu:
            vm->cpu.ip = 0x03CEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x03D0u; break;
        case 0x03D0u:
            vm->cpu.ip = 0x03D0u;
            pc = pr_cc_e(&vm->cpu) ? 0x03D5u : 0x03D2u; break;
        case 0x03D2u:
            vm->cpu.ip = 0x03D2u;
            pc = 0x0467u; break;
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03D8u; break;
        case 0x03D8u:
            vm->cpu.ip = 0x03D8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03DBu; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x40u));
            pc = 0x03DDu; break;
        case 0x03DDu:
            vm->cpu.ip = 0x03DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03DFu; break;
        case 0x03DFu:
            vm->cpu.ip = 0x03DFu;
            st = pr_vm_call_near(vm, 0x03E2u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03E2u:
            vm->cpu.ip = 0x03E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03E5u; break;
        case 0x03E5u:
            vm->cpu.ip = 0x03E5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03E8u; break;
        case 0x03E8u:
            vm->cpu.ip = 0x03E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x41u));
            pc = 0x03EAu; break;
        case 0x03EAu:
            vm->cpu.ip = 0x03EAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03EBu; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03ECu; break;
        case 0x03ECu:
            vm->cpu.ip = 0x03ECu;
            st = pr_vm_call_near(vm, 0x03EFu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03EFu:
            vm->cpu.ip = 0x03EFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03F2u; break;
        case 0x03F2u:
            vm->cpu.ip = 0x03F2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x03F5u; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x42u));
            pc = 0x03F7u; break;
        case 0x03F7u:
            vm->cpu.ip = 0x03F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F8u; break;
        case 0x03F8u:
            vm->cpu.ip = 0x03F8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03F9u; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            st = pr_vm_call_near(vm, 0x03FCu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x03FFu; break;
        case 0x03FFu:
            vm->cpu.ip = 0x03FFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0402u; break;
        case 0x0402u:
            vm->cpu.ip = 0x0402u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x43u));
            pc = 0x0404u; break;
        case 0x0404u:
            vm->cpu.ip = 0x0404u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0405u; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0406u; break;
        case 0x0406u:
            vm->cpu.ip = 0x0406u;
            st = pr_vm_call_near(vm, 0x0409u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0409u:
            vm->cpu.ip = 0x0409u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x040Cu; break;
        case 0x040Cu:
            vm->cpu.ip = 0x040Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x040Fu; break;
        case 0x040Fu:
            vm->cpu.ip = 0x040Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x44u));
            pc = 0x0411u; break;
        case 0x0411u:
            vm->cpu.ip = 0x0411u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0413u; break;
        case 0x0413u:
            vm->cpu.ip = 0x0413u;
            st = pr_vm_call_near(vm, 0x0416u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0416u:
            vm->cpu.ip = 0x0416u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x041Cu; break;
        case 0x041Cu:
            vm->cpu.ip = 0x041Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x45u));
            pc = 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0420u; break;
        case 0x0420u:
            vm->cpu.ip = 0x0420u;
            st = pr_vm_call_near(vm, 0x0423u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0423u:
            vm->cpu.ip = 0x0423u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0426u; break;
        case 0x0426u:
            vm->cpu.ip = 0x0426u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0429u; break;
        case 0x0429u:
            vm->cpu.ip = 0x0429u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x46u));
            pc = 0x042Bu; break;
        case 0x042Bu:
            vm->cpu.ip = 0x042Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x042Cu; break;
        case 0x042Cu:
            vm->cpu.ip = 0x042Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x042Du; break;
        case 0x042Du:
            vm->cpu.ip = 0x042Du;
            st = pr_vm_call_near(vm, 0x0430u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0433u; break;
        case 0x0433u:
            vm->cpu.ip = 0x0433u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0436u; break;
        case 0x0436u:
            vm->cpu.ip = 0x0436u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Fu));
            pc = 0x0438u; break;
        case 0x0438u:
            vm->cpu.ip = 0x0438u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0439u; break;
        case 0x0439u:
            vm->cpu.ip = 0x0439u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            st = pr_vm_call_near(vm, 0x043Du, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x043Du:
            vm->cpu.ip = 0x043Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0440u; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0443u; break;
        case 0x0443u:
            vm->cpu.ip = 0x0443u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x55u));
            pc = 0x0445u; break;
        case 0x0445u:
            vm->cpu.ip = 0x0445u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0446u; break;
        case 0x0446u:
            vm->cpu.ip = 0x0446u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            st = pr_vm_call_near(vm, 0x044Au, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x044Au:
            vm->cpu.ip = 0x044Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x044Du; break;
        case 0x044Du:
            vm->cpu.ip = 0x044Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0450u; break;
        case 0x0450u:
            vm->cpu.ip = 0x0450u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x56u));
            pc = 0x0452u; break;
        case 0x0452u:
            vm->cpu.ip = 0x0452u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0453u; break;
        case 0x0453u:
            vm->cpu.ip = 0x0453u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0454u; break;
        case 0x0454u:
            vm->cpu.ip = 0x0454u;
            st = pr_vm_call_near(vm, 0x0457u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x045Au; break;
        case 0x045Au:
            vm->cpu.ip = 0x045Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x57u));
            pc = 0x045Fu; break;
        case 0x045Fu:
            vm->cpu.ip = 0x045Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0460u; break;
        case 0x0460u:
            vm->cpu.ip = 0x0460u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0461u; break;
        case 0x0461u:
            vm->cpu.ip = 0x0461u;
            st = pr_vm_call_near(vm, 0x0464u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            pc = 0x0AB5u; break;
        case 0x0467u:
            vm->cpu.ip = 0x0467u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0495u : 0x046Bu; break;
        case 0x046Bu:
            vm->cpu.ip = 0x046Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x046Eu; break;
        case 0x046Eu:
            vm->cpu.ip = 0x046Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0471u; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Du));
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0474u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            st = pr_vm_call_near(vm, 0x0478u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0478u:
            vm->cpu.ip = 0x0478u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x047Bu; break;
        case 0x047Bu:
            vm->cpu.ip = 0x047Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x047Eu; break;
        case 0x047Eu:
            vm->cpu.ip = 0x047Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0480u; break;
        case 0x0480u:
            vm->cpu.ip = 0x0480u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0481u; break;
        case 0x0481u:
            vm->cpu.ip = 0x0481u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0482u; break;
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            st = pr_vm_call_near(vm, 0x0485u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0488u; break;
        case 0x0488u:
            vm->cpu.ip = 0x0488u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x048Bu; break;
        case 0x048Bu:
            vm->cpu.ip = 0x048Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x048Du; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x048Eu; break;
        case 0x048Eu:
            vm->cpu.ip = 0x048Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x048Fu; break;
        case 0x048Fu:
            vm->cpu.ip = 0x048Fu;
            st = pr_vm_call_near(vm, 0x0492u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0492u:
            vm->cpu.ip = 0x0492u;
            pc = 0x0AB5u; break;
        case 0x0495u:
            vm->cpu.ip = 0x0495u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x0497u; break;
        case 0x0497u:
            vm->cpu.ip = 0x0497u;
            pc = pr_cc_e(&vm->cpu) ? 0x049Cu : 0x0499u; break;
        case 0x0499u:
            vm->cpu.ip = 0x0499u;
            pc = 0x0555u; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04A2u; break;
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Cu));
            pc = 0x04A4u; break;
        case 0x04A4u:
            vm->cpu.ip = 0x04A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04A5u; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04A6u; break;
        case 0x04A6u:
            vm->cpu.ip = 0x04A6u;
            st = pr_vm_call_near(vm, 0x04A9u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04A9u:
            vm->cpu.ip = 0x04A9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x04ACu; break;
        case 0x04ACu:
            vm->cpu.ip = 0x04ACu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04AFu; break;
        case 0x04AFu:
            vm->cpu.ip = 0x04AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x29u));
            pc = 0x04B1u; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B2u; break;
        case 0x04B2u:
            vm->cpu.ip = 0x04B2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04B3u; break;
        case 0x04B3u:
            vm->cpu.ip = 0x04B3u;
            st = pr_vm_call_near(vm, 0x04B6u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04B6u:
            vm->cpu.ip = 0x04B6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04BCu; break;
        case 0x04BCu:
            vm->cpu.ip = 0x04BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x68u));
            pc = 0x04BEu; break;
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BFu; break;
        case 0x04BFu:
            vm->cpu.ip = 0x04BFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04C0u; break;
        case 0x04C0u:
            vm->cpu.ip = 0x04C0u;
            st = pr_vm_call_near(vm, 0x04C3u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04C3u:
            vm->cpu.ip = 0x04C3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x04C6u; break;
        case 0x04C6u:
            vm->cpu.ip = 0x04C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04C9u; break;
        case 0x04C9u:
            vm->cpu.ip = 0x04C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x78u));
            pc = 0x04CBu; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04CCu; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04CDu; break;
        case 0x04CDu:
            vm->cpu.ip = 0x04CDu;
            st = pr_vm_call_near(vm, 0x04D0u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04D0u:
            vm->cpu.ip = 0x04D0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x04D3u; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x65u));
            pc = 0x04D8u; break;
        case 0x04D8u:
            vm->cpu.ip = 0x04D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04DAu; break;
        case 0x04DAu:
            vm->cpu.ip = 0x04DAu;
            st = pr_vm_call_near(vm, 0x04DDu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04DDu:
            vm->cpu.ip = 0x04DDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x04E0u; break;
        case 0x04E0u:
            vm->cpu.ip = 0x04E0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04E3u; break;
        case 0x04E3u:
            vm->cpu.ip = 0x04E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x73u));
            pc = 0x04E5u; break;
        case 0x04E5u:
            vm->cpu.ip = 0x04E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04E6u; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04E7u; break;
        case 0x04E7u:
            vm->cpu.ip = 0x04E7u;
            st = pr_vm_call_near(vm, 0x04EAu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04EAu:
            vm->cpu.ip = 0x04EAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x04EDu; break;
        case 0x04EDu:
            vm->cpu.ip = 0x04EDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x74u));
            pc = 0x04F2u; break;
        case 0x04F2u:
            vm->cpu.ip = 0x04F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F3u; break;
        case 0x04F3u:
            vm->cpu.ip = 0x04F3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04F4u; break;
        case 0x04F4u:
            vm->cpu.ip = 0x04F4u;
            st = pr_vm_call_near(vm, 0x04F7u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04F7u:
            vm->cpu.ip = 0x04F7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x04FDu; break;
        case 0x04FDu:
            vm->cpu.ip = 0x04FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x77u));
            pc = 0x04FFu; break;
        case 0x04FFu:
            vm->cpu.ip = 0x04FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0500u; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0501u; break;
        case 0x0501u:
            vm->cpu.ip = 0x0501u;
            st = pr_vm_call_near(vm, 0x0504u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0507u; break;
        case 0x0507u:
            vm->cpu.ip = 0x0507u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x050Au; break;
        case 0x050Au:
            vm->cpu.ip = 0x050Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Bu));
            pc = 0x050Cu; break;
        case 0x050Cu:
            vm->cpu.ip = 0x050Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x050Du; break;
        case 0x050Du:
            vm->cpu.ip = 0x050Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x050Eu; break;
        case 0x050Eu:
            vm->cpu.ip = 0x050Eu;
            st = pr_vm_call_near(vm, 0x0511u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0514u; break;
        case 0x0514u:
            vm->cpu.ip = 0x0514u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x60u));
            pc = 0x0519u; break;
        case 0x0519u:
            vm->cpu.ip = 0x0519u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x051Au; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x051Bu; break;
        case 0x051Bu:
            vm->cpu.ip = 0x051Bu;
            st = pr_vm_call_near(vm, 0x051Eu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x051Eu:
            vm->cpu.ip = 0x051Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0521u; break;
        case 0x0521u:
            vm->cpu.ip = 0x0521u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0524u; break;
        case 0x0524u:
            vm->cpu.ip = 0x0524u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x5Eu));
            pc = 0x0526u; break;
        case 0x0526u:
            vm->cpu.ip = 0x0526u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0527u; break;
        case 0x0527u:
            vm->cpu.ip = 0x0527u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            st = pr_vm_call_near(vm, 0x052Bu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x052Bu:
            vm->cpu.ip = 0x052Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x052Eu; break;
        case 0x052Eu:
            vm->cpu.ip = 0x052Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0531u; break;
        case 0x0531u:
            vm->cpu.ip = 0x0531u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Cu));
            pc = 0x0533u; break;
        case 0x0533u:
            vm->cpu.ip = 0x0533u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0534u; break;
        case 0x0534u:
            vm->cpu.ip = 0x0534u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            st = pr_vm_call_near(vm, 0x0538u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0538u:
            vm->cpu.ip = 0x0538u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x053Bu; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x053Eu; break;
        case 0x053Eu:
            vm->cpu.ip = 0x053Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Au));
            pc = 0x0540u; break;
        case 0x0540u:
            vm->cpu.ip = 0x0540u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0541u; break;
        case 0x0541u:
            vm->cpu.ip = 0x0541u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0542u; break;
        case 0x0542u:
            vm->cpu.ip = 0x0542u;
            st = pr_vm_call_near(vm, 0x0545u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0548u; break;
        case 0x0548u:
            vm->cpu.ip = 0x0548u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x054Bu; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x75u));
            pc = 0x054Du; break;
        case 0x054Du:
            vm->cpu.ip = 0x054Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x054Eu; break;
        case 0x054Eu:
            vm->cpu.ip = 0x054Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x054Fu; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            st = pr_vm_call_near(vm, 0x0552u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0552u:
            vm->cpu.ip = 0x0552u;
            pc = 0x0AB5u; break;
        case 0x0555u:
            vm->cpu.ip = 0x0555u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x0557u; break;
        case 0x0557u:
            vm->cpu.ip = 0x0557u;
            pc = pr_cc_e(&vm->cpu) ? 0x055Cu : 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            pc = 0x062Fu; break;
        case 0x055Cu:
            vm->cpu.ip = 0x055Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x055Fu; break;
        case 0x055Fu:
            vm->cpu.ip = 0x055Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0562u; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x71u));
            pc = 0x0564u; break;
        case 0x0564u:
            vm->cpu.ip = 0x0564u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0565u; break;
        case 0x0565u:
            vm->cpu.ip = 0x0565u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0566u; break;
        case 0x0566u:
            vm->cpu.ip = 0x0566u;
            st = pr_vm_call_near(vm, 0x0569u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Du));
            pc = 0x0571u; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0572u; break;
        case 0x0572u:
            vm->cpu.ip = 0x0572u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0573u; break;
        case 0x0573u:
            vm->cpu.ip = 0x0573u;
            st = pr_vm_call_near(vm, 0x0576u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0576u:
            vm->cpu.ip = 0x0576u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0579u; break;
        case 0x0579u:
            vm->cpu.ip = 0x0579u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x057Cu; break;
        case 0x057Cu:
            vm->cpu.ip = 0x057Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Au));
            pc = 0x057Eu; break;
        case 0x057Eu:
            vm->cpu.ip = 0x057Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x057Fu; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0580u; break;
        case 0x0580u:
            vm->cpu.ip = 0x0580u;
            st = pr_vm_call_near(vm, 0x0583u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0583u:
            vm->cpu.ip = 0x0583u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0589u; break;
        case 0x0589u:
            vm->cpu.ip = 0x0589u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Cu));
            pc = 0x058Bu; break;
        case 0x058Bu:
            vm->cpu.ip = 0x058Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x058Cu; break;
        case 0x058Cu:
            vm->cpu.ip = 0x058Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            st = pr_vm_call_near(vm, 0x0590u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0590u:
            vm->cpu.ip = 0x0590u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0596u; break;
        case 0x0596u:
            vm->cpu.ip = 0x0596u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x5Bu));
            pc = 0x0598u; break;
        case 0x0598u:
            vm->cpu.ip = 0x0598u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x059Au; break;
        case 0x059Au:
            vm->cpu.ip = 0x059Au;
            st = pr_vm_call_near(vm, 0x059Du, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05A0u; break;
        case 0x05A0u:
            vm->cpu.ip = 0x05A0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x05A5u; break;
        case 0x05A5u:
            vm->cpu.ip = 0x05A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A6u; break;
        case 0x05A6u:
            vm->cpu.ip = 0x05A6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            st = pr_vm_call_near(vm, 0x05AAu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05AAu:
            vm->cpu.ip = 0x05AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05ADu; break;
        case 0x05ADu:
            vm->cpu.ip = 0x05ADu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05B0u; break;
        case 0x05B0u:
            vm->cpu.ip = 0x05B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05B4u; break;
        case 0x05B4u:
            vm->cpu.ip = 0x05B4u;
            st = pr_vm_call_near(vm, 0x05B7u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05BDu; break;
        case 0x05BDu:
            vm->cpu.ip = 0x05BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x69u));
            pc = 0x05BFu; break;
        case 0x05BFu:
            vm->cpu.ip = 0x05BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C0u; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05C1u; break;
        case 0x05C1u:
            vm->cpu.ip = 0x05C1u;
            st = pr_vm_call_near(vm, 0x05C4u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05CAu; break;
        case 0x05CAu:
            vm->cpu.ip = 0x05CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Au));
            pc = 0x05CCu; break;
        case 0x05CCu:
            vm->cpu.ip = 0x05CCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05CEu; break;
        case 0x05CEu:
            vm->cpu.ip = 0x05CEu;
            st = pr_vm_call_near(vm, 0x05D1u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05D7u; break;
        case 0x05D7u:
            vm->cpu.ip = 0x05D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x70u));
            pc = 0x05D9u; break;
        case 0x05D9u:
            vm->cpu.ip = 0x05D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05DAu; break;
        case 0x05DAu:
            vm->cpu.ip = 0x05DAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05DBu; break;
        case 0x05DBu:
            vm->cpu.ip = 0x05DBu;
            st = pr_vm_call_near(vm, 0x05DEu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05DEu:
            vm->cpu.ip = 0x05DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05E1u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05E4u; break;
        case 0x05E4u:
            vm->cpu.ip = 0x05E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x72u));
            pc = 0x05E6u; break;
        case 0x05E6u:
            vm->cpu.ip = 0x05E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E7u; break;
        case 0x05E7u:
            vm->cpu.ip = 0x05E7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05E8u; break;
        case 0x05E8u:
            vm->cpu.ip = 0x05E8u;
            st = pr_vm_call_near(vm, 0x05EBu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05EBu:
            vm->cpu.ip = 0x05EBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05EEu; break;
        case 0x05EEu:
            vm->cpu.ip = 0x05EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05F1u; break;
        case 0x05F1u:
            vm->cpu.ip = 0x05F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x76u));
            pc = 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05F4u; break;
        case 0x05F4u:
            vm->cpu.ip = 0x05F4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            st = pr_vm_call_near(vm, 0x05F8u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05F8u:
            vm->cpu.ip = 0x05F8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05FEu; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0601u; break;
        case 0x0601u:
            vm->cpu.ip = 0x0601u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0602u; break;
        case 0x0602u:
            vm->cpu.ip = 0x0602u;
            st = pr_vm_call_near(vm, 0x0605u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0605u:
            vm->cpu.ip = 0x0605u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0608u; break;
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x5Du));
            pc = 0x060Du; break;
        case 0x060Du:
            vm->cpu.ip = 0x060Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x060Eu; break;
        case 0x060Eu:
            vm->cpu.ip = 0x060Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x060Fu; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            st = pr_vm_call_near(vm, 0x0612u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0612u:
            vm->cpu.ip = 0x0612u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0615u; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0618u; break;
        case 0x0618u:
            vm->cpu.ip = 0x0618u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x65u));
            pc = 0x061Au; break;
        case 0x061Au:
            vm->cpu.ip = 0x061Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x061Bu; break;
        case 0x061Bu:
            vm->cpu.ip = 0x061Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x061Cu; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            st = pr_vm_call_near(vm, 0x061Fu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x061Fu:
            vm->cpu.ip = 0x061Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0622u; break;
        case 0x0622u:
            vm->cpu.ip = 0x0622u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0625u; break;
        case 0x0625u:
            vm->cpu.ip = 0x0625u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Cu));
            pc = 0x0627u; break;
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0628u; break;
        case 0x0628u:
            vm->cpu.ip = 0x0628u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0629u; break;
        case 0x0629u:
            vm->cpu.ip = 0x0629u;
            st = pr_vm_call_near(vm, 0x062Cu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x062Cu:
            vm->cpu.ip = 0x062Cu;
            pc = 0x0AB5u; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x0631u; break;
        case 0x0631u:
            vm->cpu.ip = 0x0631u;
            pc = pr_cc_ne(&vm->cpu) ? 0x066Au : 0x0633u; break;
        case 0x0633u:
            vm->cpu.ip = 0x0633u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0639u; break;
        case 0x0639u:
            vm->cpu.ip = 0x0639u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x33u));
            pc = 0x063Bu; break;
        case 0x063Bu:
            vm->cpu.ip = 0x063Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x063Cu; break;
        case 0x063Cu:
            vm->cpu.ip = 0x063Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x063Du; break;
        case 0x063Du:
            vm->cpu.ip = 0x063Du;
            st = pr_vm_call_near(vm, 0x0640u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0640u:
            vm->cpu.ip = 0x0640u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0643u; break;
        case 0x0643u:
            vm->cpu.ip = 0x0643u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0646u; break;
        case 0x0646u:
            vm->cpu.ip = 0x0646u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x34u));
            pc = 0x0648u; break;
        case 0x0648u:
            vm->cpu.ip = 0x0648u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0649u; break;
        case 0x0649u:
            vm->cpu.ip = 0x0649u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x064Au; break;
        case 0x064Au:
            vm->cpu.ip = 0x064Au;
            st = pr_vm_call_near(vm, 0x064Du, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x064Du:
            vm->cpu.ip = 0x064Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0650u; break;
        case 0x0650u:
            vm->cpu.ip = 0x0650u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0653u; break;
        case 0x0653u:
            vm->cpu.ip = 0x0653u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x35u));
            pc = 0x0655u; break;
        case 0x0655u:
            vm->cpu.ip = 0x0655u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0656u; break;
        case 0x0656u:
            vm->cpu.ip = 0x0656u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0657u; break;
        case 0x0657u:
            vm->cpu.ip = 0x0657u;
            st = pr_vm_call_near(vm, 0x065Au, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x065Du; break;
        case 0x065Du:
            vm->cpu.ip = 0x065Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0660u; break;
        case 0x0660u:
            vm->cpu.ip = 0x0660u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Fu));
            pc = 0x0662u; break;
        case 0x0662u:
            vm->cpu.ip = 0x0662u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0663u; break;
        case 0x0663u:
            vm->cpu.ip = 0x0663u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0664u; break;
        case 0x0664u:
            vm->cpu.ip = 0x0664u;
            st = pr_vm_call_near(vm, 0x0667u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            pc = 0x0AB5u; break;
        case 0x066Au:
            vm->cpu.ip = 0x066Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x066Cu; break;
        case 0x066Cu:
            vm->cpu.ip = 0x066Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x06BFu : 0x066Eu; break;
        case 0x066Eu:
            vm->cpu.ip = 0x066Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0671u; break;
        case 0x0671u:
            vm->cpu.ip = 0x0671u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0674u; break;
        case 0x0674u:
            vm->cpu.ip = 0x0674u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x63u));
            pc = 0x0676u; break;
        case 0x0676u:
            vm->cpu.ip = 0x0676u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0677u; break;
        case 0x0677u:
            vm->cpu.ip = 0x0677u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0678u; break;
        case 0x0678u:
            vm->cpu.ip = 0x0678u;
            st = pr_vm_call_near(vm, 0x067Bu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x067Bu:
            vm->cpu.ip = 0x067Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x067Eu; break;
        case 0x067Eu:
            vm->cpu.ip = 0x067Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0681u; break;
        case 0x0681u:
            vm->cpu.ip = 0x0681u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x51u));
            pc = 0x0683u; break;
        case 0x0683u:
            vm->cpu.ip = 0x0683u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0684u; break;
        case 0x0684u:
            vm->cpu.ip = 0x0684u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0685u; break;
        case 0x0685u:
            vm->cpu.ip = 0x0685u;
            st = pr_vm_call_near(vm, 0x0688u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x068Eu; break;
        case 0x068Eu:
            vm->cpu.ip = 0x068Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x52u));
            pc = 0x0690u; break;
        case 0x0690u:
            vm->cpu.ip = 0x0690u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0691u; break;
        case 0x0691u:
            vm->cpu.ip = 0x0691u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0692u; break;
        case 0x0692u:
            vm->cpu.ip = 0x0692u;
            st = pr_vm_call_near(vm, 0x0695u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0695u:
            vm->cpu.ip = 0x0695u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0698u; break;
        case 0x0698u:
            vm->cpu.ip = 0x0698u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x069Bu; break;
        case 0x069Bu:
            vm->cpu.ip = 0x069Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x59u));
            pc = 0x069Du; break;
        case 0x069Du:
            vm->cpu.ip = 0x069Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x069Eu; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x069Fu; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            st = pr_vm_call_near(vm, 0x06A2u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06A2u:
            vm->cpu.ip = 0x06A2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06A5u; break;
        case 0x06A5u:
            vm->cpu.ip = 0x06A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06A8u; break;
        case 0x06A8u:
            vm->cpu.ip = 0x06A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x48u));
            pc = 0x06AAu; break;
        case 0x06AAu:
            vm->cpu.ip = 0x06AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06ABu; break;
        case 0x06ABu:
            vm->cpu.ip = 0x06ABu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06ACu; break;
        case 0x06ACu:
            vm->cpu.ip = 0x06ACu;
            st = pr_vm_call_near(vm, 0x06AFu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06AFu:
            vm->cpu.ip = 0x06AFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06B2u; break;
        case 0x06B2u:
            vm->cpu.ip = 0x06B2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06B5u; break;
        case 0x06B5u:
            vm->cpu.ip = 0x06B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x38u));
            pc = 0x06B7u; break;
        case 0x06B7u:
            vm->cpu.ip = 0x06B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06B8u; break;
        case 0x06B8u:
            vm->cpu.ip = 0x06B8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06B9u; break;
        case 0x06B9u:
            vm->cpu.ip = 0x06B9u;
            st = pr_vm_call_near(vm, 0x06BCu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            pc = 0x0AB5u; break;
        case 0x06BFu:
            vm->cpu.ip = 0x06BFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x06C1u; break;
        case 0x06C1u:
            vm->cpu.ip = 0x06C1u;
            pc = pr_cc_e(&vm->cpu) ? 0x06C6u : 0x06C3u; break;
        case 0x06C3u:
            vm->cpu.ip = 0x06C3u;
            pc = 0x074Bu; break;
        case 0x06C6u:
            vm->cpu.ip = 0x06C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06C9u; break;
        case 0x06C9u:
            vm->cpu.ip = 0x06C9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06CCu; break;
        case 0x06CCu:
            vm->cpu.ip = 0x06CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x69u));
            pc = 0x06CEu; break;
        case 0x06CEu:
            vm->cpu.ip = 0x06CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06D0u; break;
        case 0x06D0u:
            vm->cpu.ip = 0x06D0u;
            st = pr_vm_call_near(vm, 0x06D3u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06D6u; break;
        case 0x06D6u:
            vm->cpu.ip = 0x06D6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06D9u; break;
        case 0x06D9u:
            vm->cpu.ip = 0x06D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Au));
            pc = 0x06DBu; break;
        case 0x06DBu:
            vm->cpu.ip = 0x06DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06DCu; break;
        case 0x06DCu:
            vm->cpu.ip = 0x06DCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06DDu; break;
        case 0x06DDu:
            vm->cpu.ip = 0x06DDu;
            st = pr_vm_call_near(vm, 0x06E0u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06E0u:
            vm->cpu.ip = 0x06E0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06E3u; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Bu));
            pc = 0x06E8u; break;
        case 0x06E8u:
            vm->cpu.ip = 0x06E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06EAu; break;
        case 0x06EAu:
            vm->cpu.ip = 0x06EAu;
            st = pr_vm_call_near(vm, 0x06EDu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06EDu:
            vm->cpu.ip = 0x06EDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06F0u; break;
        case 0x06F0u:
            vm->cpu.ip = 0x06F0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06F3u; break;
        case 0x06F3u:
            vm->cpu.ip = 0x06F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Cu));
            pc = 0x06F5u; break;
        case 0x06F5u:
            vm->cpu.ip = 0x06F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06F6u; break;
        case 0x06F6u:
            vm->cpu.ip = 0x06F6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06F7u; break;
        case 0x06F7u:
            vm->cpu.ip = 0x06F7u;
            st = pr_vm_call_near(vm, 0x06FAu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06FAu:
            vm->cpu.ip = 0x06FAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x06FDu; break;
        case 0x06FDu:
            vm->cpu.ip = 0x06FDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0700u; break;
        case 0x0700u:
            vm->cpu.ip = 0x0700u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Du));
            pc = 0x0702u; break;
        case 0x0702u:
            vm->cpu.ip = 0x0702u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0703u; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0704u; break;
        case 0x0704u:
            vm->cpu.ip = 0x0704u;
            st = pr_vm_call_near(vm, 0x0707u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x070Au; break;
        case 0x070Au:
            vm->cpu.ip = 0x070Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x070Du; break;
        case 0x070Du:
            vm->cpu.ip = 0x070Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Eu));
            pc = 0x070Fu; break;
        case 0x070Fu:
            vm->cpu.ip = 0x070Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0710u; break;
        case 0x0710u:
            vm->cpu.ip = 0x0710u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0711u; break;
        case 0x0711u:
            vm->cpu.ip = 0x0711u;
            st = pr_vm_call_near(vm, 0x0714u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0714u:
            vm->cpu.ip = 0x0714u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0717u; break;
        case 0x0717u:
            vm->cpu.ip = 0x0717u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x071Au; break;
        case 0x071Au:
            vm->cpu.ip = 0x071Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Fu));
            pc = 0x071Cu; break;
        case 0x071Cu:
            vm->cpu.ip = 0x071Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x071Du; break;
        case 0x071Du:
            vm->cpu.ip = 0x071Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x071Eu; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            st = pr_vm_call_near(vm, 0x0721u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0721u:
            vm->cpu.ip = 0x0721u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0724u; break;
        case 0x0724u:
            vm->cpu.ip = 0x0724u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0727u; break;
        case 0x0727u:
            vm->cpu.ip = 0x0727u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x70u));
            pc = 0x0729u; break;
        case 0x0729u:
            vm->cpu.ip = 0x0729u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x072Au; break;
        case 0x072Au:
            vm->cpu.ip = 0x072Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x072Bu; break;
        case 0x072Bu:
            vm->cpu.ip = 0x072Bu;
            st = pr_vm_call_near(vm, 0x072Eu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x072Eu:
            vm->cpu.ip = 0x072Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0731u; break;
        case 0x0731u:
            vm->cpu.ip = 0x0731u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0734u; break;
        case 0x0734u:
            vm->cpu.ip = 0x0734u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Cu));
            pc = 0x0736u; break;
        case 0x0736u:
            vm->cpu.ip = 0x0736u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0737u; break;
        case 0x0737u:
            vm->cpu.ip = 0x0737u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0738u; break;
        case 0x0738u:
            vm->cpu.ip = 0x0738u;
            st = pr_vm_call_near(vm, 0x073Bu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x073Eu; break;
        case 0x073Eu:
            vm->cpu.ip = 0x073Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0741u; break;
        case 0x0741u:
            vm->cpu.ip = 0x0741u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Du));
            pc = 0x0743u; break;
        case 0x0743u:
            vm->cpu.ip = 0x0743u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0744u; break;
        case 0x0744u:
            vm->cpu.ip = 0x0744u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0745u; break;
        case 0x0745u:
            vm->cpu.ip = 0x0745u;
            st = pr_vm_call_near(vm, 0x0748u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0748u:
            vm->cpu.ip = 0x0748u;
            pc = 0x0AB5u; break;
        case 0x074Bu:
            vm->cpu.ip = 0x074Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Au);
            pc = 0x074Du; break;
        case 0x074Du:
            vm->cpu.ip = 0x074Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x07C7u : 0x074Fu; break;
        case 0x074Fu:
            vm->cpu.ip = 0x074Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0755u; break;
        case 0x0755u:
            vm->cpu.ip = 0x0755u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0757u; break;
        case 0x0757u:
            vm->cpu.ip = 0x0757u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0758u; break;
        case 0x0758u:
            vm->cpu.ip = 0x0758u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0759u; break;
        case 0x0759u:
            vm->cpu.ip = 0x0759u;
            st = pr_vm_call_near(vm, 0x075Cu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x075Cu:
            vm->cpu.ip = 0x075Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x075Fu; break;
        case 0x075Fu:
            vm->cpu.ip = 0x075Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0762u; break;
        case 0x0762u:
            vm->cpu.ip = 0x0762u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0764u; break;
        case 0x0764u:
            vm->cpu.ip = 0x0764u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0765u; break;
        case 0x0765u:
            vm->cpu.ip = 0x0765u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0766u; break;
        case 0x0766u:
            vm->cpu.ip = 0x0766u;
            st = pr_vm_call_near(vm, 0x0769u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0769u:
            vm->cpu.ip = 0x0769u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x076Cu; break;
        case 0x076Cu:
            vm->cpu.ip = 0x076Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x076Fu; break;
        case 0x076Fu:
            vm->cpu.ip = 0x076Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x21u));
            pc = 0x0771u; break;
        case 0x0771u:
            vm->cpu.ip = 0x0771u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0772u; break;
        case 0x0772u:
            vm->cpu.ip = 0x0772u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0773u; break;
        case 0x0773u:
            vm->cpu.ip = 0x0773u;
            st = pr_vm_call_near(vm, 0x0776u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0776u:
            vm->cpu.ip = 0x0776u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0779u; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x077Cu; break;
        case 0x077Cu:
            vm->cpu.ip = 0x077Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x24u));
            pc = 0x077Eu; break;
        case 0x077Eu:
            vm->cpu.ip = 0x077Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x077Fu; break;
        case 0x077Fu:
            vm->cpu.ip = 0x077Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0780u; break;
        case 0x0780u:
            vm->cpu.ip = 0x0780u;
            st = pr_vm_call_near(vm, 0x0783u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0783u:
            vm->cpu.ip = 0x0783u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0786u; break;
        case 0x0786u:
            vm->cpu.ip = 0x0786u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0789u; break;
        case 0x0789u:
            vm->cpu.ip = 0x0789u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x31u));
            pc = 0x078Bu; break;
        case 0x078Bu:
            vm->cpu.ip = 0x078Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x078Cu; break;
        case 0x078Cu:
            vm->cpu.ip = 0x078Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x078Du; break;
        case 0x078Du:
            vm->cpu.ip = 0x078Du;
            st = pr_vm_call_near(vm, 0x0790u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0793u; break;
        case 0x0793u:
            vm->cpu.ip = 0x0793u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0796u; break;
        case 0x0796u:
            vm->cpu.ip = 0x0796u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0798u; break;
        case 0x0798u:
            vm->cpu.ip = 0x0798u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0799u; break;
        case 0x0799u:
            vm->cpu.ip = 0x0799u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x079Au; break;
        case 0x079Au:
            vm->cpu.ip = 0x079Au;
            st = pr_vm_call_near(vm, 0x079Du, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x079Du:
            vm->cpu.ip = 0x079Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x07A0u; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x07A3u; break;
        case 0x07A3u:
            vm->cpu.ip = 0x07A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x07A5u; break;
        case 0x07A5u:
            vm->cpu.ip = 0x07A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07A6u; break;
        case 0x07A6u:
            vm->cpu.ip = 0x07A6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            st = pr_vm_call_near(vm, 0x07AAu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07AAu:
            vm->cpu.ip = 0x07AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x07ADu; break;
        case 0x07ADu:
            vm->cpu.ip = 0x07ADu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x07B2u; break;
        case 0x07B2u:
            vm->cpu.ip = 0x07B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07B3u; break;
        case 0x07B3u:
            vm->cpu.ip = 0x07B3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            st = pr_vm_call_near(vm, 0x07B7u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07B7u:
            vm->cpu.ip = 0x07B7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x07BAu; break;
        case 0x07BAu:
            vm->cpu.ip = 0x07BAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x07BDu; break;
        case 0x07BDu:
            vm->cpu.ip = 0x07BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Au));
            pc = 0x07BFu; break;
        case 0x07BFu:
            vm->cpu.ip = 0x07BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07C0u; break;
        case 0x07C0u:
            vm->cpu.ip = 0x07C0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07C1u; break;
        case 0x07C1u:
            vm->cpu.ip = 0x07C1u;
            st = pr_vm_call_near(vm, 0x07C4u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07C4u:
            vm->cpu.ip = 0x07C4u;
            pc = 0x0AB5u; break;
        case 0x07C7u:
            vm->cpu.ip = 0x07C7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Bu);
            pc = 0x07C9u; break;
        case 0x07C9u:
            vm->cpu.ip = 0x07C9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0829u : 0x07CBu; break;
        case 0x07CBu:
            vm->cpu.ip = 0x07CBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x07CEu; break;
        case 0x07CEu:
            vm->cpu.ip = 0x07CEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x07D1u; break;
        case 0x07D1u:
            vm->cpu.ip = 0x07D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x21u));
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07D4u; break;
        case 0x07D4u:
            vm->cpu.ip = 0x07D4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07D5u; break;
        case 0x07D5u:
            vm->cpu.ip = 0x07D5u;
            st = pr_vm_call_near(vm, 0x07D8u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07D8u:
            vm->cpu.ip = 0x07D8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x07DBu; break;
        case 0x07DBu:
            vm->cpu.ip = 0x07DBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x07DEu; break;
        case 0x07DEu:
            vm->cpu.ip = 0x07DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x07E0u; break;
        case 0x07E0u:
            vm->cpu.ip = 0x07E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07E1u; break;
        case 0x07E1u:
            vm->cpu.ip = 0x07E1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07E2u; break;
        case 0x07E2u:
            vm->cpu.ip = 0x07E2u;
            st = pr_vm_call_near(vm, 0x07E5u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x07E8u; break;
        case 0x07E8u:
            vm->cpu.ip = 0x07E8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x07EBu; break;
        case 0x07EBu:
            vm->cpu.ip = 0x07EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07EEu; break;
        case 0x07EEu:
            vm->cpu.ip = 0x07EEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07EFu; break;
        case 0x07EFu:
            vm->cpu.ip = 0x07EFu;
            st = pr_vm_call_near(vm, 0x07F2u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07F2u:
            vm->cpu.ip = 0x07F2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x07F5u; break;
        case 0x07F5u:
            vm->cpu.ip = 0x07F5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x07F8u; break;
        case 0x07F8u:
            vm->cpu.ip = 0x07F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x07FAu; break;
        case 0x07FAu:
            vm->cpu.ip = 0x07FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07FBu; break;
        case 0x07FBu:
            vm->cpu.ip = 0x07FBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x07FCu; break;
        case 0x07FCu:
            vm->cpu.ip = 0x07FCu;
            st = pr_vm_call_near(vm, 0x07FFu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07FFu:
            vm->cpu.ip = 0x07FFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0802u; break;
        case 0x0802u:
            vm->cpu.ip = 0x0802u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0805u; break;
        case 0x0805u:
            vm->cpu.ip = 0x0805u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Du));
            pc = 0x0807u; break;
        case 0x0807u:
            vm->cpu.ip = 0x0807u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0808u; break;
        case 0x0808u:
            vm->cpu.ip = 0x0808u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0809u; break;
        case 0x0809u:
            vm->cpu.ip = 0x0809u;
            st = pr_vm_call_near(vm, 0x080Cu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x080Cu:
            vm->cpu.ip = 0x080Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x080Fu; break;
        case 0x080Fu:
            vm->cpu.ip = 0x080Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0812u; break;
        case 0x0812u:
            vm->cpu.ip = 0x0812u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Eu));
            pc = 0x0814u; break;
        case 0x0814u:
            vm->cpu.ip = 0x0814u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0815u; break;
        case 0x0815u:
            vm->cpu.ip = 0x0815u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0816u; break;
        case 0x0816u:
            vm->cpu.ip = 0x0816u;
            st = pr_vm_call_near(vm, 0x0819u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0819u:
            vm->cpu.ip = 0x0819u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x081Cu; break;
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x081Fu; break;
        case 0x081Fu:
            vm->cpu.ip = 0x081Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Eu));
            pc = 0x0821u; break;
        case 0x0821u:
            vm->cpu.ip = 0x0821u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0822u; break;
        case 0x0822u:
            vm->cpu.ip = 0x0822u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            st = pr_vm_call_near(vm, 0x0826u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0826u:
            vm->cpu.ip = 0x0826u;
            pc = 0x0AB5u; break;
        case 0x0829u:
            vm->cpu.ip = 0x0829u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Cu);
            pc = 0x082Bu; break;
        case 0x082Bu:
            vm->cpu.ip = 0x082Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0830u : 0x082Du; break;
        case 0x082Du:
            vm->cpu.ip = 0x082Du;
            pc = 0x08F6u; break;
        case 0x0830u:
            vm->cpu.ip = 0x0830u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0838u; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0839u; break;
        case 0x0839u:
            vm->cpu.ip = 0x0839u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x083Au; break;
        case 0x083Au:
            vm->cpu.ip = 0x083Au;
            st = pr_vm_call_near(vm, 0x083Du, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x083Du:
            vm->cpu.ip = 0x083Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0840u; break;
        case 0x0840u:
            vm->cpu.ip = 0x0840u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0843u; break;
        case 0x0843u:
            vm->cpu.ip = 0x0843u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x0845u; break;
        case 0x0845u:
            vm->cpu.ip = 0x0845u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0847u; break;
        case 0x0847u:
            vm->cpu.ip = 0x0847u;
            st = pr_vm_call_near(vm, 0x084Au, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x084Au:
            vm->cpu.ip = 0x084Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x084Du; break;
        case 0x084Du:
            vm->cpu.ip = 0x084Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0852u; break;
        case 0x0852u:
            vm->cpu.ip = 0x0852u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0853u; break;
        case 0x0853u:
            vm->cpu.ip = 0x0853u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0854u; break;
        case 0x0854u:
            vm->cpu.ip = 0x0854u;
            st = pr_vm_call_near(vm, 0x0857u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0857u:
            vm->cpu.ip = 0x0857u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x085Au; break;
        case 0x085Au:
            vm->cpu.ip = 0x085Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x085Du; break;
        case 0x085Du:
            vm->cpu.ip = 0x085Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x085Fu; break;
        case 0x085Fu:
            vm->cpu.ip = 0x085Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0860u; break;
        case 0x0860u:
            vm->cpu.ip = 0x0860u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0861u; break;
        case 0x0861u:
            vm->cpu.ip = 0x0861u;
            st = pr_vm_call_near(vm, 0x0864u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0864u:
            vm->cpu.ip = 0x0864u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0867u; break;
        case 0x0867u:
            vm->cpu.ip = 0x0867u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x086Au; break;
        case 0x086Au:
            vm->cpu.ip = 0x086Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x086Cu; break;
        case 0x086Cu:
            vm->cpu.ip = 0x086Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x086Du; break;
        case 0x086Du:
            vm->cpu.ip = 0x086Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x086Eu; break;
        case 0x086Eu:
            vm->cpu.ip = 0x086Eu;
            st = pr_vm_call_near(vm, 0x0871u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0871u:
            vm->cpu.ip = 0x0871u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0874u; break;
        case 0x0874u:
            vm->cpu.ip = 0x0874u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0877u; break;
        case 0x0877u:
            vm->cpu.ip = 0x0877u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x21u));
            pc = 0x0879u; break;
        case 0x0879u:
            vm->cpu.ip = 0x0879u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x087Au; break;
        case 0x087Au:
            vm->cpu.ip = 0x087Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            st = pr_vm_call_near(vm, 0x087Eu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x087Eu:
            vm->cpu.ip = 0x087Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0881u; break;
        case 0x0881u:
            vm->cpu.ip = 0x0881u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0884u; break;
        case 0x0884u:
            vm->cpu.ip = 0x0884u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x24u));
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0887u; break;
        case 0x0887u:
            vm->cpu.ip = 0x0887u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0888u; break;
        case 0x0888u:
            vm->cpu.ip = 0x0888u;
            st = pr_vm_call_near(vm, 0x088Bu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x088Eu; break;
        case 0x088Eu:
            vm->cpu.ip = 0x088Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0891u; break;
        case 0x0891u:
            vm->cpu.ip = 0x0891u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Du));
            pc = 0x0893u; break;
        case 0x0893u:
            vm->cpu.ip = 0x0893u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0894u; break;
        case 0x0894u:
            vm->cpu.ip = 0x0894u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0895u; break;
        case 0x0895u:
            vm->cpu.ip = 0x0895u;
            st = pr_vm_call_near(vm, 0x0898u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0898u:
            vm->cpu.ip = 0x0898u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x089Bu; break;
        case 0x089Bu:
            vm->cpu.ip = 0x089Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x089Eu; break;
        case 0x089Eu:
            vm->cpu.ip = 0x089Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Eu));
            pc = 0x08A0u; break;
        case 0x08A0u:
            vm->cpu.ip = 0x08A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08A1u; break;
        case 0x08A1u:
            vm->cpu.ip = 0x08A1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08A2u; break;
        case 0x08A2u:
            vm->cpu.ip = 0x08A2u;
            st = pr_vm_call_near(vm, 0x08A5u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08A5u:
            vm->cpu.ip = 0x08A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08A8u; break;
        case 0x08A8u:
            vm->cpu.ip = 0x08A8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08ABu; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x31u));
            pc = 0x08ADu; break;
        case 0x08ADu:
            vm->cpu.ip = 0x08ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08AEu; break;
        case 0x08AEu:
            vm->cpu.ip = 0x08AEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08AFu; break;
        case 0x08AFu:
            vm->cpu.ip = 0x08AFu;
            st = pr_vm_call_near(vm, 0x08B2u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08B2u:
            vm->cpu.ip = 0x08B2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08B8u; break;
        case 0x08B8u:
            vm->cpu.ip = 0x08B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Du));
            pc = 0x08BAu; break;
        case 0x08BAu:
            vm->cpu.ip = 0x08BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08BBu; break;
        case 0x08BBu:
            vm->cpu.ip = 0x08BBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08BCu; break;
        case 0x08BCu:
            vm->cpu.ip = 0x08BCu;
            st = pr_vm_call_near(vm, 0x08BFu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08BFu:
            vm->cpu.ip = 0x08BFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08C2u; break;
        case 0x08C2u:
            vm->cpu.ip = 0x08C2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08C5u; break;
        case 0x08C5u:
            vm->cpu.ip = 0x08C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x6Fu));
            pc = 0x08C7u; break;
        case 0x08C7u:
            vm->cpu.ip = 0x08C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08C8u; break;
        case 0x08C8u:
            vm->cpu.ip = 0x08C8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08C9u; break;
        case 0x08C9u:
            vm->cpu.ip = 0x08C9u;
            st = pr_vm_call_near(vm, 0x08CCu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08CCu:
            vm->cpu.ip = 0x08CCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08CFu; break;
        case 0x08CFu:
            vm->cpu.ip = 0x08CFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08D2u; break;
        case 0x08D2u:
            vm->cpu.ip = 0x08D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Du));
            pc = 0x08D4u; break;
        case 0x08D4u:
            vm->cpu.ip = 0x08D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08D5u; break;
        case 0x08D5u:
            vm->cpu.ip = 0x08D5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08D6u; break;
        case 0x08D6u:
            vm->cpu.ip = 0x08D6u;
            st = pr_vm_call_near(vm, 0x08D9u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08D9u:
            vm->cpu.ip = 0x08D9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08DCu; break;
        case 0x08DCu:
            vm->cpu.ip = 0x08DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x5Au));
            pc = 0x08E1u; break;
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08E2u; break;
        case 0x08E2u:
            vm->cpu.ip = 0x08E2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08E3u; break;
        case 0x08E3u:
            vm->cpu.ip = 0x08E3u;
            st = pr_vm_call_near(vm, 0x08E6u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E6u:
            vm->cpu.ip = 0x08E6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08E9u; break;
        case 0x08E9u:
            vm->cpu.ip = 0x08E9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x08ECu; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x61u));
            pc = 0x08EEu; break;
        case 0x08EEu:
            vm->cpu.ip = 0x08EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08EFu; break;
        case 0x08EFu:
            vm->cpu.ip = 0x08EFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08F0u; break;
        case 0x08F0u:
            vm->cpu.ip = 0x08F0u;
            st = pr_vm_call_near(vm, 0x08F3u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08F3u:
            vm->cpu.ip = 0x08F3u;
            pc = 0x0AB5u; break;
        case 0x08F6u:
            vm->cpu.ip = 0x08F6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x08F8u; break;
        case 0x08F8u:
            vm->cpu.ip = 0x08F8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x093Eu : 0x08FAu; break;
        case 0x08FAu:
            vm->cpu.ip = 0x08FAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08FDu; break;
        case 0x08FDu:
            vm->cpu.ip = 0x08FDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0900u; break;
        case 0x0900u:
            vm->cpu.ip = 0x0900u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x63u));
            pc = 0x0902u; break;
        case 0x0902u:
            vm->cpu.ip = 0x0902u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0904u; break;
        case 0x0904u:
            vm->cpu.ip = 0x0904u;
            st = pr_vm_call_near(vm, 0x0907u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0907u:
            vm->cpu.ip = 0x0907u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x090Au; break;
        case 0x090Au:
            vm->cpu.ip = 0x090Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x090Du; break;
        case 0x090Du:
            vm->cpu.ip = 0x090Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x090Fu; break;
        case 0x090Fu:
            vm->cpu.ip = 0x090Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0910u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0911u; break;
        case 0x0911u:
            vm->cpu.ip = 0x0911u;
            st = pr_vm_call_near(vm, 0x0914u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0914u:
            vm->cpu.ip = 0x0914u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0917u; break;
        case 0x0917u:
            vm->cpu.ip = 0x0917u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x091Au; break;
        case 0x091Au:
            vm->cpu.ip = 0x091Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x67u));
            pc = 0x091Cu; break;
        case 0x091Cu:
            vm->cpu.ip = 0x091Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x091Du; break;
        case 0x091Du:
            vm->cpu.ip = 0x091Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x091Eu; break;
        case 0x091Eu:
            vm->cpu.ip = 0x091Eu;
            st = pr_vm_call_near(vm, 0x0921u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0921u:
            vm->cpu.ip = 0x0921u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0924u; break;
        case 0x0924u:
            vm->cpu.ip = 0x0924u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0927u; break;
        case 0x0927u:
            vm->cpu.ip = 0x0927u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Bu));
            pc = 0x0929u; break;
        case 0x0929u:
            vm->cpu.ip = 0x0929u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x092Au; break;
        case 0x092Au:
            vm->cpu.ip = 0x092Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x092Bu; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            st = pr_vm_call_near(vm, 0x092Eu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x092Eu:
            vm->cpu.ip = 0x092Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0934u; break;
        case 0x0934u:
            vm->cpu.ip = 0x0934u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Au));
            pc = 0x0936u; break;
        case 0x0936u:
            vm->cpu.ip = 0x0936u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0938u; break;
        case 0x0938u:
            vm->cpu.ip = 0x0938u;
            st = pr_vm_call_near(vm, 0x093Bu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x093Bu:
            vm->cpu.ip = 0x093Bu;
            pc = 0x0AB5u; break;
        case 0x093Eu:
            vm->cpu.ip = 0x093Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Eu);
            pc = 0x0940u; break;
        case 0x0940u:
            vm->cpu.ip = 0x0940u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0979u : 0x0942u; break;
        case 0x0942u:
            vm->cpu.ip = 0x0942u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0945u; break;
        case 0x0945u:
            vm->cpu.ip = 0x0945u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x53u));
            pc = 0x094Au; break;
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x094Bu; break;
        case 0x094Bu:
            vm->cpu.ip = 0x094Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x094Cu; break;
        case 0x094Cu:
            vm->cpu.ip = 0x094Cu;
            st = pr_vm_call_near(vm, 0x094Fu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x094Fu:
            vm->cpu.ip = 0x094Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0952u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0955u; break;
        case 0x0955u:
            vm->cpu.ip = 0x0955u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x54u));
            pc = 0x0957u; break;
        case 0x0957u:
            vm->cpu.ip = 0x0957u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0958u; break;
        case 0x0958u:
            vm->cpu.ip = 0x0958u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0959u; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            st = pr_vm_call_near(vm, 0x095Cu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x095Cu:
            vm->cpu.ip = 0x095Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x095Fu; break;
        case 0x095Fu:
            vm->cpu.ip = 0x095Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0962u; break;
        case 0x0962u:
            vm->cpu.ip = 0x0962u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x58u));
            pc = 0x0964u; break;
        case 0x0964u:
            vm->cpu.ip = 0x0964u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0965u; break;
        case 0x0965u:
            vm->cpu.ip = 0x0965u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0966u; break;
        case 0x0966u:
            vm->cpu.ip = 0x0966u;
            st = pr_vm_call_near(vm, 0x0969u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0969u:
            vm->cpu.ip = 0x0969u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x096Cu; break;
        case 0x096Cu:
            vm->cpu.ip = 0x096Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x096Fu; break;
        case 0x096Fu:
            vm->cpu.ip = 0x096Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x79u));
            pc = 0x0971u; break;
        case 0x0971u:
            vm->cpu.ip = 0x0971u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0972u; break;
        case 0x0972u:
            vm->cpu.ip = 0x0972u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0973u; break;
        case 0x0973u:
            vm->cpu.ip = 0x0973u;
            st = pr_vm_call_near(vm, 0x0976u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            pc = 0x0AB5u; break;
        case 0x0979u:
            vm->cpu.ip = 0x0979u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Fu);
            pc = 0x097Bu; break;
        case 0x097Bu:
            vm->cpu.ip = 0x097Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x09C1u : 0x097Du; break;
        case 0x097Du:
            vm->cpu.ip = 0x097Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0980u; break;
        case 0x0980u:
            vm->cpu.ip = 0x0980u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0983u; break;
        case 0x0983u:
            vm->cpu.ip = 0x0983u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0986u; break;
        case 0x0986u:
            vm->cpu.ip = 0x0986u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0987u; break;
        case 0x0987u:
            vm->cpu.ip = 0x0987u;
            st = pr_vm_call_near(vm, 0x098Au, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x098Au:
            vm->cpu.ip = 0x098Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x098Du; break;
        case 0x098Du:
            vm->cpu.ip = 0x098Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0990u; break;
        case 0x0990u:
            vm->cpu.ip = 0x0990u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Eu));
            pc = 0x0992u; break;
        case 0x0992u:
            vm->cpu.ip = 0x0992u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0993u; break;
        case 0x0993u:
            vm->cpu.ip = 0x0993u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0994u; break;
        case 0x0994u:
            vm->cpu.ip = 0x0994u;
            st = pr_vm_call_near(vm, 0x0997u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0997u:
            vm->cpu.ip = 0x0997u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x099Au; break;
        case 0x099Au:
            vm->cpu.ip = 0x099Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x099Du; break;
        case 0x099Du:
            vm->cpu.ip = 0x099Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Au));
            pc = 0x099Fu; break;
        case 0x099Fu:
            vm->cpu.ip = 0x099Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09A0u; break;
        case 0x09A0u:
            vm->cpu.ip = 0x09A0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09A1u; break;
        case 0x09A1u:
            vm->cpu.ip = 0x09A1u;
            st = pr_vm_call_near(vm, 0x09A4u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09A4u:
            vm->cpu.ip = 0x09A4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x09A7u; break;
        case 0x09A7u:
            vm->cpu.ip = 0x09A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09AAu; break;
        case 0x09AAu:
            vm->cpu.ip = 0x09AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Bu));
            pc = 0x09ACu; break;
        case 0x09ACu:
            vm->cpu.ip = 0x09ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09ADu; break;
        case 0x09ADu:
            vm->cpu.ip = 0x09ADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09AEu; break;
        case 0x09AEu:
            vm->cpu.ip = 0x09AEu;
            st = pr_vm_call_near(vm, 0x09B1u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09B1u:
            vm->cpu.ip = 0x09B1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x09B4u; break;
        case 0x09B4u:
            vm->cpu.ip = 0x09B4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09B7u; break;
        case 0x09B7u:
            vm->cpu.ip = 0x09B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x09B9u; break;
        case 0x09B9u:
            vm->cpu.ip = 0x09B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09BAu; break;
        case 0x09BAu:
            vm->cpu.ip = 0x09BAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09BBu; break;
        case 0x09BBu:
            vm->cpu.ip = 0x09BBu;
            st = pr_vm_call_near(vm, 0x09BEu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09BEu:
            vm->cpu.ip = 0x09BEu;
            pc = 0x0AB5u; break;
        case 0x09C1u:
            vm->cpu.ip = 0x09C1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x09C3u; break;
        case 0x09C3u:
            vm->cpu.ip = 0x09C3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A16u : 0x09C5u; break;
        case 0x09C5u:
            vm->cpu.ip = 0x09C5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x09C8u; break;
        case 0x09C8u:
            vm->cpu.ip = 0x09C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09CBu; break;
        case 0x09CBu:
            vm->cpu.ip = 0x09CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x09CDu; break;
        case 0x09CDu:
            vm->cpu.ip = 0x09CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09CEu; break;
        case 0x09CEu:
            vm->cpu.ip = 0x09CEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09CFu; break;
        case 0x09CFu:
            vm->cpu.ip = 0x09CFu;
            st = pr_vm_call_near(vm, 0x09D2u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09D2u:
            vm->cpu.ip = 0x09D2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x09D5u; break;
        case 0x09D5u:
            vm->cpu.ip = 0x09D5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09D8u; break;
        case 0x09D8u:
            vm->cpu.ip = 0x09D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x47u));
            pc = 0x09DAu; break;
        case 0x09DAu:
            vm->cpu.ip = 0x09DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09DBu; break;
        case 0x09DBu:
            vm->cpu.ip = 0x09DBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09DCu; break;
        case 0x09DCu:
            vm->cpu.ip = 0x09DCu;
            st = pr_vm_call_near(vm, 0x09DFu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09DFu:
            vm->cpu.ip = 0x09DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x09E2u; break;
        case 0x09E2u:
            vm->cpu.ip = 0x09E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09E5u; break;
        case 0x09E5u:
            vm->cpu.ip = 0x09E5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x25u));
            pc = 0x09E7u; break;
        case 0x09E7u:
            vm->cpu.ip = 0x09E7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E8u; break;
        case 0x09E8u:
            vm->cpu.ip = 0x09E8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09E9u; break;
        case 0x09E9u:
            vm->cpu.ip = 0x09E9u;
            st = pr_vm_call_near(vm, 0x09ECu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09ECu:
            vm->cpu.ip = 0x09ECu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x09EFu; break;
        case 0x09EFu:
            vm->cpu.ip = 0x09EFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Fu));
            pc = 0x09F4u; break;
        case 0x09F4u:
            vm->cpu.ip = 0x09F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09F5u; break;
        case 0x09F5u:
            vm->cpu.ip = 0x09F5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09F6u; break;
        case 0x09F6u:
            vm->cpu.ip = 0x09F6u;
            st = pr_vm_call_near(vm, 0x09F9u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09F9u:
            vm->cpu.ip = 0x09F9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x09FCu; break;
        case 0x09FCu:
            vm->cpu.ip = 0x09FCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09FFu; break;
        case 0x09FFu:
            vm->cpu.ip = 0x09FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x30u));
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A02u; break;
        case 0x0A02u:
            vm->cpu.ip = 0x0A02u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A03u; break;
        case 0x0A03u:
            vm->cpu.ip = 0x0A03u;
            st = pr_vm_call_near(vm, 0x0A06u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A06u:
            vm->cpu.ip = 0x0A06u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A09u; break;
        case 0x0A09u:
            vm->cpu.ip = 0x0A09u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x59u));
            pc = 0x0A0Eu; break;
        case 0x0A0Eu:
            vm->cpu.ip = 0x0A0Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A0Fu; break;
        case 0x0A0Fu:
            vm->cpu.ip = 0x0A0Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A10u; break;
        case 0x0A10u:
            vm->cpu.ip = 0x0A10u;
            st = pr_vm_call_near(vm, 0x0A13u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A13u:
            vm->cpu.ip = 0x0A13u;
            pc = 0x0AB5u; break;
        case 0x0A16u:
            vm->cpu.ip = 0x0A16u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x11u);
            pc = 0x0A18u; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A43u : 0x0A1Au; break;
        case 0x0A1Au:
            vm->cpu.ip = 0x0A1Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A1Du; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A20u; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A22u; break;
        case 0x0A22u:
            vm->cpu.ip = 0x0A22u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A23u; break;
        case 0x0A23u:
            vm->cpu.ip = 0x0A23u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A24u; break;
        case 0x0A24u:
            vm->cpu.ip = 0x0A24u;
            st = pr_vm_call_near(vm, 0x0A27u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A27u:
            vm->cpu.ip = 0x0A27u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A2Au; break;
        case 0x0A2Au:
            vm->cpu.ip = 0x0A2Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A2Du; break;
        case 0x0A2Du:
            vm->cpu.ip = 0x0A2Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0A2Fu; break;
        case 0x0A2Fu:
            vm->cpu.ip = 0x0A2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A30u; break;
        case 0x0A30u:
            vm->cpu.ip = 0x0A30u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A31u; break;
        case 0x0A31u:
            vm->cpu.ip = 0x0A31u;
            st = pr_vm_call_near(vm, 0x0A34u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A34u:
            vm->cpu.ip = 0x0A34u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A37u; break;
        case 0x0A37u:
            vm->cpu.ip = 0x0A37u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A3Au; break;
        case 0x0A3Au:
            vm->cpu.ip = 0x0A3Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0A3Cu; break;
        case 0x0A3Cu:
            vm->cpu.ip = 0x0A3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A3Du; break;
        case 0x0A3Du:
            vm->cpu.ip = 0x0A3Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A3Eu; break;
        case 0x0A3Eu:
            vm->cpu.ip = 0x0A3Eu;
            st = pr_vm_call_near(vm, 0x0A41u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A41u:
            vm->cpu.ip = 0x0A41u;
            pc = 0x0AB5u; break;
        case 0x0A43u:
            vm->cpu.ip = 0x0A43u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x12u);
            pc = 0x0A45u; break;
        case 0x0A45u:
            vm->cpu.ip = 0x0A45u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A70u : 0x0A47u; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A4Au; break;
        case 0x0A4Au:
            vm->cpu.ip = 0x0A4Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A4Du; break;
        case 0x0A4Du:
            vm->cpu.ip = 0x0A4Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x0A4Fu; break;
        case 0x0A4Fu:
            vm->cpu.ip = 0x0A4Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A50u; break;
        case 0x0A50u:
            vm->cpu.ip = 0x0A50u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A51u; break;
        case 0x0A51u:
            vm->cpu.ip = 0x0A51u;
            st = pr_vm_call_near(vm, 0x0A54u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A54u:
            vm->cpu.ip = 0x0A54u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A57u; break;
        case 0x0A57u:
            vm->cpu.ip = 0x0A57u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A5Au; break;
        case 0x0A5Au:
            vm->cpu.ip = 0x0A5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Au));
            pc = 0x0A5Cu; break;
        case 0x0A5Cu:
            vm->cpu.ip = 0x0A5Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A5Du; break;
        case 0x0A5Du:
            vm->cpu.ip = 0x0A5Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A5Eu; break;
        case 0x0A5Eu:
            vm->cpu.ip = 0x0A5Eu;
            st = pr_vm_call_near(vm, 0x0A61u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A64u; break;
        case 0x0A64u:
            vm->cpu.ip = 0x0A64u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A67u; break;
        case 0x0A67u:
            vm->cpu.ip = 0x0A67u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Au));
            pc = 0x0A69u; break;
        case 0x0A69u:
            vm->cpu.ip = 0x0A69u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A6Au; break;
        case 0x0A6Au:
            vm->cpu.ip = 0x0A6Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A6Bu; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            st = pr_vm_call_near(vm, 0x0A6Eu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            pc = 0x0AB5u; break;
        case 0x0A70u:
            vm->cpu.ip = 0x0A70u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x13u);
            pc = 0x0A72u; break;
        case 0x0A72u:
            vm->cpu.ip = 0x0A72u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0AB5u : 0x0A74u; break;
        case 0x0A74u:
            vm->cpu.ip = 0x0A74u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A77u; break;
        case 0x0A77u:
            vm->cpu.ip = 0x0A77u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A7Au; break;
        case 0x0A7Au:
            vm->cpu.ip = 0x0A7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x62u));
            pc = 0x0A7Cu; break;
        case 0x0A7Cu:
            vm->cpu.ip = 0x0A7Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A7Du; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A7Eu; break;
        case 0x0A7Eu:
            vm->cpu.ip = 0x0A7Eu;
            st = pr_vm_call_near(vm, 0x0A81u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A81u:
            vm->cpu.ip = 0x0A81u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A84u; break;
        case 0x0A84u:
            vm->cpu.ip = 0x0A84u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A87u; break;
        case 0x0A87u:
            vm->cpu.ip = 0x0A87u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x0A89u; break;
        case 0x0A89u:
            vm->cpu.ip = 0x0A89u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A8Au; break;
        case 0x0A8Au:
            vm->cpu.ip = 0x0A8Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A8Bu; break;
        case 0x0A8Bu:
            vm->cpu.ip = 0x0A8Bu;
            st = pr_vm_call_near(vm, 0x0A8Eu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A8Eu:
            vm->cpu.ip = 0x0A8Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x48u));
            pc = 0x0A96u; break;
        case 0x0A96u:
            vm->cpu.ip = 0x0A96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A97u; break;
        case 0x0A97u:
            vm->cpu.ip = 0x0A97u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A98u; break;
        case 0x0A98u:
            vm->cpu.ip = 0x0A98u;
            st = pr_vm_call_near(vm, 0x0A9Bu, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A9Bu:
            vm->cpu.ip = 0x0A9Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A9Eu; break;
        case 0x0A9Eu:
            vm->cpu.ip = 0x0A9Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AA1u; break;
        case 0x0AA1u:
            vm->cpu.ip = 0x0AA1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x38u));
            pc = 0x0AA3u; break;
        case 0x0AA3u:
            vm->cpu.ip = 0x0AA3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AA4u; break;
        case 0x0AA4u:
            vm->cpu.ip = 0x0AA4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AA5u; break;
        case 0x0AA5u:
            vm->cpu.ip = 0x0AA5u;
            st = pr_vm_call_near(vm, 0x0AA8u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AA8u:
            vm->cpu.ip = 0x0AA8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0AABu; break;
        case 0x0AABu:
            vm->cpu.ip = 0x0AABu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AAEu; break;
        case 0x0AAEu:
            vm->cpu.ip = 0x0AAEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0AB0u; break;
        case 0x0AB0u:
            vm->cpu.ip = 0x0AB0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB1u; break;
        case 0x0AB1u:
            vm->cpu.ip = 0x0AB1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AB2u; break;
        case 0x0AB2u:
            vm->cpu.ip = 0x0AB2u;
            st = pr_vm_call_near(vm, 0x0AB5u, 0x0160u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AB5u:
            vm->cpu.ip = 0x0AB5u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0AB7u; break;
        case 0x0AB7u:
            vm->cpu.ip = 0x0AB7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0AB8u; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_02fa(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_02fa(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
