#include "poolrad/batch16a_vm.h"

/* OVL_001C_2775: canonical_seg=0x001C entry=0x2775 reachable_end=0x2AA2 (813 code B, 813 bound B) */
pr_vm_status pr_vm_body_ovl_001c_2775(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2775u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2775u:
            vm->cpu.ip = 0x2775u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2776u; break;
        case 0x2776u:
            vm->cpu.ip = 0x2776u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2778u; break;
        case 0x2778u:
            vm->cpu.ip = 0x2778u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x003Eu));
            pc = 0x277Bu; break;
        case 0x277Bu:
            vm->cpu.ip = 0x277Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x277Eu; break;
        case 0x277Eu:
            vm->cpu.ip = 0x277Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2782u; break;
        case 0x2782u:
            vm->cpu.ip = 0x2782u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x2785u; break;
        case 0x2785u:
            vm->cpu.ip = 0x2785u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.dx));
            pc = 0x2788u; break;
        case 0x2788u:
            vm->cpu.ip = 0x2788u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(0x00u));
            pc = 0x278Cu; break;
        case 0x278Cu:
            vm->cpu.ip = 0x278Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(0x00u));
            pc = 0x2790u; break;
        case 0x2790u:
            vm->cpu.ip = 0x2790u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x2793u; break;
        case 0x2793u:
            vm->cpu.ip = 0x2793u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x2797u; break;
        case 0x2797u:
            vm->cpu.ip = 0x2797u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x279Au; break;
        case 0x279Au:
            vm->cpu.ip = 0x279Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x279Du; break;
        case 0x279Du:
            vm->cpu.ip = 0x279Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x279Fu; break;
        case 0x279Fu:
            vm->cpu.ip = 0x279Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27A0u; break;
        case 0x27A0u:
            vm->cpu.ip = 0x27A0u;
            st = pr_vm_call_far(vm, 0x27A5u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27A5u:
            vm->cpu.ip = 0x27A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x27A7u; break;
        case 0x27A7u:
            vm->cpu.ip = 0x27A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27A8u; break;
        case 0x27A8u:
            vm->cpu.ip = 0x27A8u;
            st = pr_vm_call_far(vm, 0x27ADu, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27ADu:
            vm->cpu.ip = 0x27ADu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x27B0u; break;
        case 0x27B0u:
            vm->cpu.ip = 0x27B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x27B2u; break;
        case 0x27B2u:
            vm->cpu.ip = 0x27B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27B3u; break;
        case 0x27B3u:
            vm->cpu.ip = 0x27B3u;
            st = pr_vm_call_far(vm, 0x27B8u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27B8u:
            vm->cpu.ip = 0x27B8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x27BBu; break;
        case 0x27BBu:
            vm->cpu.ip = 0x27BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x27BDu; break;
        case 0x27BDu:
            vm->cpu.ip = 0x27BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27BEu; break;
        case 0x27BEu:
            vm->cpu.ip = 0x27BEu;
            st = pr_vm_call_far(vm, 0x27C3u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27C3u:
            vm->cpu.ip = 0x27C3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x27C6u; break;
        case 0x27C6u:
            vm->cpu.ip = 0x27C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x27C8u; break;
        case 0x27C8u:
            vm->cpu.ip = 0x27C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27C9u; break;
        case 0x27C9u:
            vm->cpu.ip = 0x27C9u;
            st = pr_vm_call_far(vm, 0x27CEu, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27CEu:
            vm->cpu.ip = 0x27CEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x27D1u; break;
        case 0x27D1u:
            vm->cpu.ip = 0x27D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x27D3u; break;
        case 0x27D3u:
            vm->cpu.ip = 0x27D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27D4u; break;
        case 0x27D4u:
            vm->cpu.ip = 0x27D4u;
            st = pr_vm_call_far(vm, 0x27D9u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27D9u:
            vm->cpu.ip = 0x27D9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x27DCu; break;
        case 0x27DCu:
            vm->cpu.ip = 0x27DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x27DFu; break;
        case 0x27DFu:
            vm->cpu.ip = 0x27DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27E0u; break;
        case 0x27E0u:
            vm->cpu.ip = 0x27E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x27E3u; break;
        case 0x27E3u:
            vm->cpu.ip = 0x27E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27E4u; break;
        case 0x27E4u:
            vm->cpu.ip = 0x27E4u;
            st = pr_vm_call_far(vm, 0x27E9u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27E9u:
            vm->cpu.ip = 0x27E9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x27EBu; break;
        case 0x27EBu:
            vm->cpu.ip = 0x27EBu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x27EDu; break;
        case 0x27EDu:
            vm->cpu.ip = 0x27EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x27F0u; break;
        case 0x27F0u:
            vm->cpu.ip = 0x27F0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x27F2u; break;
        case 0x27F2u:
            vm->cpu.ip = 0x27F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x27F4u; break;
        case 0x27F4u:
            vm->cpu.ip = 0x27F4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x27F7u; break;
        case 0x27F7u:
            vm->cpu.ip = 0x27F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x27FAu; break;
        case 0x27FAu:
            vm->cpu.ip = 0x27FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x40u)));
            pc = 0x27FCu; break;
        case 0x27FCu:
            vm->cpu.ip = 0x27FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x27FEu; break;
        case 0x27FEu:
            vm->cpu.ip = 0x27FEu;
            pc = pr_cc_e(&vm->cpu) ? 0x2806u : 0x2800u; break;
        case 0x2800u:
            vm->cpu.ip = 0x2800u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(0x01u));
            pc = 0x2804u; break;
        case 0x2804u:
            vm->cpu.ip = 0x2804u;
            pc = 0x281Bu; break;
        case 0x2806u:
            vm->cpu.ip = 0x2806u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2808u; break;
        case 0x2808u:
            vm->cpu.ip = 0x2808u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2809u; break;
        case 0x2809u:
            vm->cpu.ip = 0x2809u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x280Du; break;
        case 0x280Du:
            vm->cpu.ip = 0x280Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x067Cu))));
            pc = 0x2812u; break;
        case 0x2812u:
            vm->cpu.ip = 0x2812u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2813u; break;
        case 0x2813u:
            vm->cpu.ip = 0x2813u;
            st = pr_vm_call_far(vm, 0x2818u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2818u:
            vm->cpu.ip = 0x2818u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x281Bu; break;
        case 0x281Bu:
            vm->cpu.ip = 0x281Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x281Eu; break;
        case 0x281Eu:
            vm->cpu.ip = 0x281Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x80u)));
            pc = 0x2820u; break;
        case 0x2820u:
            vm->cpu.ip = 0x2820u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2822u; break;
        case 0x2822u:
            vm->cpu.ip = 0x2822u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2827u : 0x2824u; break;
        case 0x2824u:
            vm->cpu.ip = 0x2824u;
            pc = 0x2930u; break;
        case 0x2827u:
            vm->cpu.ip = 0x2827u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x282Au; break;
        case 0x282Au:
            vm->cpu.ip = 0x282Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x1Fu)));
            pc = 0x282Cu; break;
        case 0x282Cu:
            vm->cpu.ip = 0x282Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x282Fu; break;
        case 0x282Fu:
            vm->cpu.ip = 0x282Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2832u; break;
        case 0x2832u:
            vm->cpu.ip = 0x2832u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x07u)));
            pc = 0x2834u; break;
        case 0x2834u:
            vm->cpu.ip = 0x2834u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2837u; break;
        case 0x2837u:
            vm->cpu.ip = 0x2837u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x283Bu; break;
        case 0x283Bu:
            vm->cpu.ip = 0x283Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x289Bu : 0x283Du; break;
        case 0x283Du:
            vm->cpu.ip = 0x283Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2840u; break;
        case 0x2840u:
            vm->cpu.ip = 0x2840u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x2843u; break;
        case 0x2843u:
            vm->cpu.ip = 0x2843u;
            pc = pr_cc_e(&vm->cpu) ? 0x2898u : 0x2845u; break;
        case 0x2845u:
            vm->cpu.ip = 0x2845u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2848u; break;
        case 0x2848u:
            vm->cpu.ip = 0x2848u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x20u)));
            pc = 0x284Au; break;
        case 0x284Au:
            vm->cpu.ip = 0x284Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x284Cu; break;
        case 0x284Cu:
            vm->cpu.ip = 0x284Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x285Eu : 0x284Eu; break;
        case 0x284Eu:
            vm->cpu.ip = 0x284Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2851u; break;
        case 0x2851u:
            vm->cpu.ip = 0x2851u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x2854u; break;
        case 0x2854u:
            vm->cpu.ip = 0x2854u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2857u; break;
        case 0x2857u:
            vm->cpu.ip = 0x2857u;
            st = pr_vm_call_far(vm, 0x285Cu, 0x002Bu, 0x0098u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x285Cu:
            vm->cpu.ip = 0x285Cu;
            pc = 0x2883u; break;
        case 0x285Eu:
            vm->cpu.ip = 0x285Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x2861u; break;
        case 0x2861u:
            vm->cpu.ip = 0x2861u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2864u; break;
        case 0x2864u:
            vm->cpu.ip = 0x2864u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x2867u; break;
        case 0x2867u:
            vm->cpu.ip = 0x2867u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2868u; break;
        case 0x2868u:
            vm->cpu.ip = 0x2868u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x286Bu; break;
        case 0x286Bu:
            vm->cpu.ip = 0x286Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x286Cu; break;
        case 0x286Cu:
            vm->cpu.ip = 0x286Cu;
            st = pr_vm_call_far(vm, 0x2871u, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2871u:
            vm->cpu.ip = 0x2871u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2873u; break;
        case 0x2873u:
            vm->cpu.ip = 0x2873u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2883u : 0x2875u; break;
        case 0x2875u:
            vm->cpu.ip = 0x2875u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2878u; break;
        case 0x2878u:
            vm->cpu.ip = 0x2878u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x287Bu; break;
        case 0x287Bu:
            vm->cpu.ip = 0x287Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x287Eu; break;
        case 0x287Eu:
            vm->cpu.ip = 0x287Eu;
            st = pr_vm_call_far(vm, 0x2883u, 0x002Bu, 0x0098u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2883u:
            vm->cpu.ip = 0x2883u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2886u; break;
        case 0x2886u:
            vm->cpu.ip = 0x2886u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x288Bu; break;
        case 0x288Bu:
            vm->cpu.ip = 0x288Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x2890u; break;
        case 0x2890u:
            vm->cpu.ip = 0x2890u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x2893u; break;
        case 0x2893u:
            vm->cpu.ip = 0x2893u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x2896u; break;
        case 0x2896u:
            vm->cpu.ip = 0x2896u;
            pc = 0x283Du; break;
        case 0x2898u:
            vm->cpu.ip = 0x2898u;
            pc = 0x292Du; break;
        case 0x289Bu:
            vm->cpu.ip = 0x289Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x289Eu; break;
        case 0x289Eu:
            vm->cpu.ip = 0x289Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x80u)));
            pc = 0x28A0u; break;
        case 0x28A0u:
            vm->cpu.ip = 0x28A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x28A2u; break;
        case 0x28A2u:
            vm->cpu.ip = 0x28A2u;
            pc = pr_cc_e(&vm->cpu) ? 0x28D8u : 0x28A4u; break;
        case 0x28A4u:
            vm->cpu.ip = 0x28A4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x28A8u; break;
        case 0x28A8u:
            vm->cpu.ip = 0x28A8u;
            pc = pr_cc_e(&vm->cpu) ? 0x28C6u : 0x28AAu; break;
        case 0x28AAu:
            vm->cpu.ip = 0x28AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x28AEu; break;
        case 0x28AEu:
            vm->cpu.ip = 0x28AEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x28B2u; break;
        case 0x28B2u:
            vm->cpu.ip = 0x28B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x28B5u; break;
        case 0x28B5u:
            vm->cpu.ip = 0x28B5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x28B7u; break;
        case 0x28B7u:
            vm->cpu.ip = 0x28B7u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x28B8u; break;
        case 0x28B8u:
            vm->cpu.ip = 0x28B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x28B9u; break;
        case 0x28B9u:
            vm->cpu.ip = 0x28B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x28BCu; break;
        case 0x28BCu:
            vm->cpu.ip = 0x28BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x28BDu; break;
        case 0x28BDu:
            vm->cpu.ip = 0x28BDu;
            st = pr_vm_call_far(vm, 0x28C2u, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28C2u:
            vm->cpu.ip = 0x28C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x28C4u; break;
        case 0x28C4u:
            vm->cpu.ip = 0x28C4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x28D6u : 0x28C6u; break;
        case 0x28C6u:
            vm->cpu.ip = 0x28C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x28C9u; break;
        case 0x28C9u:
            vm->cpu.ip = 0x28C9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x28CDu; break;
        case 0x28CDu:
            vm->cpu.ip = 0x28CDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x28D1u; break;
        case 0x28D1u:
            vm->cpu.ip = 0x28D1u;
            st = pr_vm_call_far(vm, 0x28D6u, 0x002Bu, 0x0098u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28D6u:
            vm->cpu.ip = 0x28D6u;
            pc = 0x292Du; break;
        case 0x28D8u:
            vm->cpu.ip = 0x28D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x28DBu; break;
        case 0x28DBu:
            vm->cpu.ip = 0x28DBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x28DEu; break;
        case 0x28DEu:
            vm->cpu.ip = 0x28DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x28E0u; break;
        case 0x28E0u:
            vm->cpu.ip = 0x28E0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x28E3u; break;
        case 0x28E3u:
            vm->cpu.ip = 0x28E3u;
            pc = pr_cc_a(&vm->cpu) ? 0x2908u : 0x28E5u; break;
        case 0x28E5u:
            vm->cpu.ip = 0x28E5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x28E8u; break;
        case 0x28E8u:
            vm->cpu.ip = 0x28E8u;
            pc = 0x28EDu; break;
        case 0x28EAu:
            vm->cpu.ip = 0x28EAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x28EDu; break;
        case 0x28EDu:
            vm->cpu.ip = 0x28EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x28F0u; break;
        case 0x28F0u:
            vm->cpu.ip = 0x28F0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x28F5u; break;
        case 0x28F5u:
            vm->cpu.ip = 0x28F5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x28FAu; break;
        case 0x28FAu:
            vm->cpu.ip = 0x28FAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x28FDu; break;
        case 0x28FDu:
            vm->cpu.ip = 0x28FDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x2900u; break;
        case 0x2900u:
            vm->cpu.ip = 0x2900u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x2903u; break;
        case 0x2903u:
            vm->cpu.ip = 0x2903u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x2906u; break;
        case 0x2906u:
            vm->cpu.ip = 0x2906u;
            pc = pr_cc_ne(&vm->cpu) ? 0x28EAu : 0x2908u; break;
        case 0x2908u:
            vm->cpu.ip = 0x2908u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x290Bu; break;
        case 0x290Bu:
            vm->cpu.ip = 0x290Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x290Eu; break;
        case 0x290Eu:
            vm->cpu.ip = 0x290Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x2911u; break;
        case 0x2911u:
            vm->cpu.ip = 0x2911u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2912u; break;
        case 0x2912u:
            vm->cpu.ip = 0x2912u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2915u; break;
        case 0x2915u:
            vm->cpu.ip = 0x2915u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2916u; break;
        case 0x2916u:
            vm->cpu.ip = 0x2916u;
            st = pr_vm_call_far(vm, 0x291Bu, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x291Bu:
            vm->cpu.ip = 0x291Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x291Du; break;
        case 0x291Du:
            vm->cpu.ip = 0x291Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x292Du : 0x291Fu; break;
        case 0x291Fu:
            vm->cpu.ip = 0x291Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x2922u; break;
        case 0x2922u:
            vm->cpu.ip = 0x2922u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x2925u; break;
        case 0x2925u:
            vm->cpu.ip = 0x2925u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2928u; break;
        case 0x2928u:
            vm->cpu.ip = 0x2928u;
            st = pr_vm_call_far(vm, 0x292Du, 0x002Bu, 0x0098u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x292Du:
            vm->cpu.ip = 0x292Du;
            pc = 0x29D5u; break;
        case 0x2930u:
            vm->cpu.ip = 0x2930u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2933u; break;
        case 0x2933u:
            vm->cpu.ip = 0x2933u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2936u; break;
        case 0x2936u:
            vm->cpu.ip = 0x2936u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2938u; break;
        case 0x2938u:
            vm->cpu.ip = 0x2938u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x293Bu; break;
        case 0x293Bu:
            vm->cpu.ip = 0x293Bu;
            pc = pr_cc_be(&vm->cpu) ? 0x2940u : 0x293Du; break;
        case 0x293Du:
            vm->cpu.ip = 0x293Du;
            pc = 0x29D5u; break;
        case 0x2940u:
            vm->cpu.ip = 0x2940u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2943u; break;
        case 0x2943u:
            vm->cpu.ip = 0x2943u;
            pc = 0x2948u; break;
        case 0x2945u:
            vm->cpu.ip = 0x2945u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x2948u; break;
        case 0x2948u:
            vm->cpu.ip = 0x2948u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x294Bu; break;
        case 0x294Bu:
            vm->cpu.ip = 0x294Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x294Fu; break;
        case 0x294Fu:
            vm->cpu.ip = 0x294Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x2952u; break;
        case 0x2952u:
            vm->cpu.ip = 0x2952u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x2955u; break;
        case 0x2955u:
            vm->cpu.ip = 0x2955u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2957u; break;
        case 0x2957u:
            vm->cpu.ip = 0x2957u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2958u; break;
        case 0x2958u:
            vm->cpu.ip = 0x2958u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x295Cu; break;
        case 0x295Cu:
            vm->cpu.ip = 0x295Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x067Cu))));
            pc = 0x2961u; break;
        case 0x2961u:
            vm->cpu.ip = 0x2961u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2962u; break;
        case 0x2962u:
            vm->cpu.ip = 0x2962u;
            st = pr_vm_call_far(vm, 0x2967u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2967u:
            vm->cpu.ip = 0x2967u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x296Au; break;
        case 0x296Au:
            vm->cpu.ip = 0x296Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(0x01u));
            pc = 0x296Eu; break;
        case 0x296Eu:
            vm->cpu.ip = 0x296Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x2971u; break;
        case 0x2971u:
            vm->cpu.ip = 0x2971u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x2974u; break;
        case 0x2974u:
            vm->cpu.ip = 0x2974u;
            pc = pr_cc_ae(&vm->cpu) ? 0x298Eu : 0x2976u; break;
        case 0x2976u:
            vm->cpu.ip = 0x2976u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2979u; break;
        case 0x2979u:
            vm->cpu.ip = 0x2979u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x297Eu; break;
        case 0x297Eu:
            vm->cpu.ip = 0x297Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x2983u; break;
        case 0x2983u:
            vm->cpu.ip = 0x2983u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x2986u; break;
        case 0x2986u:
            vm->cpu.ip = 0x2986u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x2989u; break;
        case 0x2989u:
            vm->cpu.ip = 0x2989u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x298Cu; break;
        case 0x298Cu:
            vm->cpu.ip = 0x298Cu;
            pc = 0x296Eu; break;
        case 0x298Eu:
            vm->cpu.ip = 0x298Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x2991u; break;
        case 0x2991u:
            vm->cpu.ip = 0x2991u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x2994u; break;
        case 0x2994u:
            vm->cpu.ip = 0x2994u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2997u; break;
        case 0x2997u:
            vm->cpu.ip = 0x2997u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2998u; break;
        case 0x2998u:
            vm->cpu.ip = 0x2998u;
            st = pr_vm_call_far(vm, 0x299Du, 0x00B0u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x299Du:
            vm->cpu.ip = 0x299Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x299Fu; break;
        case 0x299Fu:
            vm->cpu.ip = 0x299Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x29AFu : 0x29A1u; break;
        case 0x29A1u:
            vm->cpu.ip = 0x29A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x29A4u; break;
        case 0x29A4u:
            vm->cpu.ip = 0x29A4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x29A7u; break;
        case 0x29A7u:
            vm->cpu.ip = 0x29A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x29AAu; break;
        case 0x29AAu:
            vm->cpu.ip = 0x29AAu;
            st = pr_vm_call_far(vm, 0x29AFu, 0x002Bu, 0x0098u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29AFu:
            vm->cpu.ip = 0x29AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x29B2u; break;
        case 0x29B2u:
            vm->cpu.ip = 0x29B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29B3u; break;
        case 0x29B3u:
            vm->cpu.ip = 0x29B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x29B6u; break;
        case 0x29B6u:
            vm->cpu.ip = 0x29B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29B7u; break;
        case 0x29B7u:
            vm->cpu.ip = 0x29B7u;
            st = pr_vm_call_far(vm, 0x29BCu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29BCu:
            vm->cpu.ip = 0x29BCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x29BEu; break;
        case 0x29BEu:
            vm->cpu.ip = 0x29BEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x29C0u; break;
        case 0x29C0u:
            vm->cpu.ip = 0x29C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x29C3u; break;
        case 0x29C3u:
            vm->cpu.ip = 0x29C3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x29C5u; break;
        case 0x29C5u:
            vm->cpu.ip = 0x29C5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x29C7u; break;
        case 0x29C7u:
            vm->cpu.ip = 0x29C7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x29CAu; break;
        case 0x29CAu:
            vm->cpu.ip = 0x29CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x29CDu; break;
        case 0x29CDu:
            vm->cpu.ip = 0x29CDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u)));
            pc = 0x29D0u; break;
        case 0x29D0u:
            vm->cpu.ip = 0x29D0u;
            pc = pr_cc_e(&vm->cpu) ? 0x29D5u : 0x29D2u; break;
        case 0x29D2u:
            vm->cpu.ip = 0x29D2u;
            pc = 0x2945u; break;
        case 0x29D5u:
            vm->cpu.ip = 0x29D5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x29D8u; break;
        case 0x29D8u:
            vm->cpu.ip = 0x29D8u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x29DCu; break;
        case 0x29DCu:
            vm->cpu.ip = 0x29DCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x29DFu; break;
        case 0x29DFu:
            vm->cpu.ip = 0x29DFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x29E2u; break;
        case 0x29E2u:
            vm->cpu.ip = 0x29E2u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FFu), (uint8_t)(0x01u));
            pc = 0x29E7u; break;
        case 0x29E7u:
            vm->cpu.ip = 0x29E7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x29EAu; break;
        case 0x29EAu:
            vm->cpu.ip = 0x29EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x29EDu; break;
        case 0x29EDu:
            vm->cpu.ip = 0x29EDu;
            pc = pr_cc_e(&vm->cpu) ? 0x2A14u : 0x29EFu; break;
        case 0x29EFu:
            vm->cpu.ip = 0x29EFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x29F2u; break;
        case 0x29F2u:
            vm->cpu.ip = 0x29F2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x29F8u; break;
        case 0x29F8u:
            vm->cpu.ip = 0x29F8u;
            pc = pr_cc_e(&vm->cpu) ? 0x29FFu : 0x29FAu; break;
        case 0x29FAu:
            vm->cpu.ip = 0x29FAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FFu), (uint8_t)(0x00u));
            pc = 0x29FFu; break;
        case 0x29FFu:
            vm->cpu.ip = 0x29FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x2A02u; break;
        case 0x2A02u:
            vm->cpu.ip = 0x2A02u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x2A07u; break;
        case 0x2A07u:
            vm->cpu.ip = 0x2A07u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x2A0Cu; break;
        case 0x2A0Cu:
            vm->cpu.ip = 0x2A0Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x2A0Fu; break;
        case 0x2A0Fu:
            vm->cpu.ip = 0x2A0Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x2A12u; break;
        case 0x2A12u:
            vm->cpu.ip = 0x2A12u;
            pc = 0x29E7u; break;
        case 0x2A14u:
            vm->cpu.ip = 0x2A14u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2A19u; break;
        case 0x2A19u:
            vm->cpu.ip = 0x2A19u;
            pc = pr_cc_e(&vm->cpu) ? 0x2A7Au : 0x2A1Bu; break;
        case 0x2A1Bu:
            vm->cpu.ip = 0x2A1Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2A1Du; break;
        case 0x2A1Du:
            vm->cpu.ip = 0x2A1Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A1Eu; break;
        case 0x2A1Eu:
            vm->cpu.ip = 0x2A1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2A20u; break;
        case 0x2A20u:
            vm->cpu.ip = 0x2A20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A21u; break;
        case 0x2A21u:
            vm->cpu.ip = 0x2A21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2A23u; break;
        case 0x2A23u:
            vm->cpu.ip = 0x2A23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A24u; break;
        case 0x2A24u:
            vm->cpu.ip = 0x2A24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x2A26u; break;
        case 0x2A26u:
            vm->cpu.ip = 0x2A26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A27u; break;
        case 0x2A27u:
            vm->cpu.ip = 0x2A27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2A29u; break;
        case 0x2A29u:
            vm->cpu.ip = 0x2A29u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A2Au; break;
        case 0x2A2Au:
            vm->cpu.ip = 0x2A2Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x2A2Cu; break;
        case 0x2A2Cu:
            vm->cpu.ip = 0x2A2Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A2Du; break;
        case 0x2A2Du:
            vm->cpu.ip = 0x2A2Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x2A30u; break;
        case 0x2A30u:
            vm->cpu.ip = 0x2A30u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A31u; break;
        case 0x2A31u:
            vm->cpu.ip = 0x2A31u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A32u; break;
        case 0x2A32u:
            vm->cpu.ip = 0x2A32u;
            vm->cpu.di = (uint16_t)(0x272Du);
            pc = 0x2A35u; break;
        case 0x2A35u:
            vm->cpu.ip = 0x2A35u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2A36u; break;
        case 0x2A36u:
            vm->cpu.ip = 0x2A36u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A37u; break;
        case 0x2A37u:
            vm->cpu.ip = 0x2A37u;
            st = pr_vm_call_far(vm, 0x2A3Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A3Cu:
            vm->cpu.ip = 0x2A3Cu;
            st = pr_vm_call_far(vm, 0x2A41u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A41u:
            vm->cpu.ip = 0x2A41u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E24u), (uint8_t)(0x02u));
            pc = 0x2A46u; break;
        case 0x2A46u:
            vm->cpu.ip = 0x2A46u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E25u), (uint8_t)(0x02u));
            pc = 0x2A4Bu; break;
        case 0x2A4Bu:
            vm->cpu.ip = 0x2A4Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2A4Du; break;
        case 0x2A4Du:
            vm->cpu.ip = 0x2A4Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A4Eu; break;
        case 0x2A4Eu:
            vm->cpu.ip = 0x2A4Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2A50u; break;
        case 0x2A50u:
            vm->cpu.ip = 0x2A50u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A51u; break;
        case 0x2A51u:
            vm->cpu.ip = 0x2A51u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2A53u; break;
        case 0x2A53u:
            vm->cpu.ip = 0x2A53u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A54u; break;
        case 0x2A54u:
            vm->cpu.ip = 0x2A54u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x2A56u; break;
        case 0x2A56u:
            vm->cpu.ip = 0x2A56u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A57u; break;
        case 0x2A57u:
            vm->cpu.ip = 0x2A57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2A59u; break;
        case 0x2A59u:
            vm->cpu.ip = 0x2A59u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A5Au; break;
        case 0x2A5Au:
            vm->cpu.ip = 0x2A5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2A5Cu; break;
        case 0x2A5Cu:
            vm->cpu.ip = 0x2A5Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A5Du; break;
        case 0x2A5Du:
            vm->cpu.ip = 0x2A5Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCAu));
            pc = 0x2A60u; break;
        case 0x2A60u:
            vm->cpu.ip = 0x2A60u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A61u; break;
        case 0x2A61u:
            vm->cpu.ip = 0x2A61u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A62u; break;
        case 0x2A62u:
            vm->cpu.ip = 0x2A62u;
            vm->cpu.di = (uint16_t)(0x2736u);
            pc = 0x2A65u; break;
        case 0x2A65u:
            vm->cpu.ip = 0x2A65u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2A66u; break;
        case 0x2A66u:
            vm->cpu.ip = 0x2A66u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A67u; break;
        case 0x2A67u:
            vm->cpu.ip = 0x2A67u;
            st = pr_vm_call_far(vm, 0x2A6Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A6Cu:
            vm->cpu.ip = 0x2A6Cu;
            st = pr_vm_call_far(vm, 0x2A71u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A71u:
            vm->cpu.ip = 0x2A71u;
            vm->cpu.ax = (uint16_t)(0x0BB8u);
            pc = 0x2A74u; break;
        case 0x2A74u:
            vm->cpu.ip = 0x2A74u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A75u; break;
        case 0x2A75u:
            vm->cpu.ip = 0x2A75u;
            st = pr_vm_call_far(vm, 0x2A7Au, 0x0A40u, 0x029Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A7Au:
            vm->cpu.ip = 0x2A7Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x2A7Du; break;
        case 0x2A7Du:
            vm->cpu.ip = 0x2A7Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x2A80u; break;
        case 0x2A80u:
            vm->cpu.ip = 0x2A80u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x2A83u; break;
        case 0x2A83u:
            vm->cpu.ip = 0x2A83u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x2A87u; break;
        case 0x2A87u:
            vm->cpu.ip = 0x2A87u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x2A89u; break;
        case 0x2A89u:
            vm->cpu.ip = 0x2A89u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A8Au; break;
        case 0x2A8Au:
            vm->cpu.ip = 0x2A8Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC3u));
            pc = 0x2A8Du; break;
        case 0x2A8Du:
            vm->cpu.ip = 0x2A8Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A8Eu; break;
        case 0x2A8Eu:
            vm->cpu.ip = 0x2A8Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A8Fu; break;
        case 0x2A8Fu:
            vm->cpu.ip = 0x2A8Fu;
            vm->cpu.di = (uint16_t)(0x2752u);
            pc = 0x2A92u; break;
        case 0x2A92u:
            vm->cpu.ip = 0x2A92u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2A93u; break;
        case 0x2A93u:
            vm->cpu.ip = 0x2A93u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A94u; break;
        case 0x2A94u:
            vm->cpu.ip = 0x2A94u;
            st = pr_vm_call_far(vm, 0x2A99u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A99u:
            vm->cpu.ip = 0x2A99u;
            st = pr_vm_call_far(vm, 0x2A9Eu, 0x0709u, 0x0BF5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A9Eu:
            vm->cpu.ip = 0x2A9Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2AA0u; break;
        case 0x2AA0u:
            vm->cpu.ip = 0x2AA0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2AA1u; break;
        case 0x2AA1u:
            vm->cpu.ip = 0x2AA1u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_2775(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_2775(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
