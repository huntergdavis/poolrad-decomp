#include "poolrad/batch16d_vm.h"

/* OVL_0086_2764: canonical_seg=0x0086 entry=0x2764 reachable_end=0x2888 (292 code B, 302 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2764(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2764u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2764u:
            vm->cpu.ip = 0x2764u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2765u; break;
        case 0x2765u:
            vm->cpu.ip = 0x2765u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2767u; break;
        case 0x2767u:
            vm->cpu.ip = 0x2767u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x002Cu));
            pc = 0x276Au; break;
        case 0x276Au:
            vm->cpu.ip = 0x276Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x276Du; break;
        case 0x276Du:
            vm->cpu.ip = 0x276Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x276Eu; break;
        case 0x276Eu:
            vm->cpu.ip = 0x276Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x276Fu; break;
        case 0x276Fu:
            vm->cpu.ip = 0x276Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x2772u; break;
        case 0x2772u:
            vm->cpu.ip = 0x2772u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2773u; break;
        case 0x2773u:
            vm->cpu.ip = 0x2773u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2774u; break;
        case 0x2774u:
            vm->cpu.ip = 0x2774u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2777u; break;
        case 0x2777u:
            vm->cpu.ip = 0x2777u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2778u; break;
        case 0x2778u:
            vm->cpu.ip = 0x2778u;
            st = pr_vm_call_far(vm, 0x277Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x277Du:
            vm->cpu.ip = 0x277Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x2782u; break;
        case 0x2782u:
            vm->cpu.ip = 0x2782u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2785u; break;
        case 0x2785u:
            vm->cpu.ip = 0x2785u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2786u; break;
        case 0x2786u:
            vm->cpu.ip = 0x2786u;
            st = pr_vm_call_far(vm, 0x278Bu, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x278Bu:
            vm->cpu.ip = 0x278Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x278Eu; break;
        case 0x278Eu:
            vm->cpu.ip = 0x278Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x2791u; break;
        case 0x2791u:
            vm->cpu.ip = 0x2791u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2794u; break;
        case 0x2794u:
            vm->cpu.ip = 0x2794u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2796u; break;
        case 0x2796u:
            vm->cpu.ip = 0x2796u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u)));
            pc = 0x2799u; break;
        case 0x2799u:
            vm->cpu.ip = 0x2799u;
            pc = pr_cc_be(&vm->cpu) ? 0x279Eu : 0x279Bu; break;
        case 0x279Bu:
            vm->cpu.ip = 0x279Bu;
            pc = 0x281Cu; break;
        case 0x279Eu:
            vm->cpu.ip = 0x279Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x27A1u; break;
        case 0x27A1u:
            vm->cpu.ip = 0x27A1u;
            pc = 0x27A6u; break;
        case 0x27A3u:
            vm->cpu.ip = 0x27A3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x27A6u; break;
        case 0x27A6u:
            vm->cpu.ip = 0x27A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x27A9u; break;
        case 0x27A9u:
            vm->cpu.ip = 0x27A9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x27ABu; break;
        case 0x27ABu:
            vm->cpu.ip = 0x27ABu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x27ADu; break;
        case 0x27ADu:
            vm->cpu.ip = 0x27ADu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x27AFu; break;
        case 0x27AFu:
            vm->cpu.ip = 0x27AFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x27B1u; break;
        case 0x27B1u:
            vm->cpu.ip = 0x27B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x27B5u; break;
        case 0x27B5u:
            vm->cpu.ip = 0x27B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x27BAu; break;
        case 0x27BAu:
            vm->cpu.ip = 0x27BAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x27BDu; break;
        case 0x27BDu:
            vm->cpu.ip = 0x27BDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x27FFu : 0x27BFu; break;
        case 0x27BFu:
            vm->cpu.ip = 0x27BFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x27C3u; break;
        case 0x27C3u:
            vm->cpu.ip = 0x27C3u;
            pc = pr_cc_be(&vm->cpu) ? 0x27FFu : 0x27C5u; break;
        case 0x27C5u:
            vm->cpu.ip = 0x27C5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x27C8u; break;
        case 0x27C8u:
            vm->cpu.ip = 0x27C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x27CBu; break;
        case 0x27CBu:
            vm->cpu.ip = 0x27CBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x27CDu; break;
        case 0x27CDu:
            vm->cpu.ip = 0x27CDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x27CFu; break;
        case 0x27CFu:
            vm->cpu.ip = 0x27CFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x27D1u; break;
        case 0x27D1u:
            vm->cpu.ip = 0x27D1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x27D3u; break;
        case 0x27D3u:
            vm->cpu.ip = 0x27D3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u)));
            pc = 0x27D7u; break;
        case 0x27D7u:
            vm->cpu.ip = 0x27D7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x27DBu; break;
        case 0x27DBu:
            vm->cpu.ip = 0x27DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x27DEu; break;
        case 0x27DEu:
            vm->cpu.ip = 0x27DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27DFu; break;
        case 0x27DFu:
            vm->cpu.ip = 0x27DFu;
            st = pr_vm_call_far(vm, 0x27E4u, 0x00B0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27E4u:
            vm->cpu.ip = 0x27E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x27E6u; break;
        case 0x27E6u:
            vm->cpu.ip = 0x27E6u;
            pc = pr_cc_e(&vm->cpu) ? 0x27FDu : 0x27E8u; break;
        case 0x27E8u:
            vm->cpu.ip = 0x27E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x27EBu; break;
        case 0x27EBu:
            vm->cpu.ip = 0x27EBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x27EDu; break;
        case 0x27EDu:
            vm->cpu.ip = 0x27EDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x27EFu; break;
        case 0x27EFu:
            vm->cpu.ip = 0x27EFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x27F1u; break;
        case 0x27F1u:
            vm->cpu.ip = 0x27F1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x27F3u; break;
        case 0x27F3u:
            vm->cpu.ip = 0x27F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x27F5u; break;
        case 0x27F5u:
            vm->cpu.ip = 0x27F5u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.ax));
            pc = 0x27F9u; break;
        case 0x27F9u:
            vm->cpu.ip = 0x27F9u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.ax));
            pc = 0x27FDu; break;
        case 0x27FDu:
            vm->cpu.ip = 0x27FDu;
            pc = 0x2814u; break;
        case 0x27FFu:
            vm->cpu.ip = 0x27FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x2802u; break;
        case 0x2802u:
            vm->cpu.ip = 0x2802u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2804u; break;
        case 0x2804u:
            vm->cpu.ip = 0x2804u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2806u; break;
        case 0x2806u:
            vm->cpu.ip = 0x2806u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2808u; break;
        case 0x2808u:
            vm->cpu.ip = 0x2808u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x280Au; break;
        case 0x280Au:
            vm->cpu.ip = 0x280Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x280Cu; break;
        case 0x280Cu:
            vm->cpu.ip = 0x280Cu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.ax));
            pc = 0x2810u; break;
        case 0x2810u:
            vm->cpu.ip = 0x2810u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.ax));
            pc = 0x2814u; break;
        case 0x2814u:
            vm->cpu.ip = 0x2814u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x2817u; break;
        case 0x2817u:
            vm->cpu.ip = 0x2817u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u)));
            pc = 0x281Au; break;
        case 0x281Au:
            vm->cpu.ip = 0x281Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x27A3u : 0x281Cu; break;
        case 0x281Cu:
            vm->cpu.ip = 0x281Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x281Fu; break;
        case 0x281Fu:
            vm->cpu.ip = 0x281Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2820u; break;
        case 0x2820u:
            vm->cpu.ip = 0x2820u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2822u; break;
        case 0x2822u:
            vm->cpu.ip = 0x2822u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2823u; break;
        case 0x2823u:
            vm->cpu.ip = 0x2823u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2825u; break;
        case 0x2825u:
            vm->cpu.ip = 0x2825u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2826u; break;
        case 0x2826u:
            vm->cpu.ip = 0x2826u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2828u; break;
        case 0x2828u:
            vm->cpu.ip = 0x2828u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2829u; break;
        case 0x2829u:
            vm->cpu.ip = 0x2829u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x282Bu; break;
        case 0x282Bu:
            vm->cpu.ip = 0x282Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x282Cu; break;
        case 0x282Cu:
            vm->cpu.ip = 0x282Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x282Fu; break;
        case 0x282Fu:
            vm->cpu.ip = 0x282Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2830u; break;
        case 0x2830u:
            vm->cpu.ip = 0x2830u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2831u; break;
        case 0x2831u:
            vm->cpu.ip = 0x2831u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2832u; break;
        case 0x2832u:
            vm->cpu.ip = 0x2832u;
            st = pr_vm_call_near(vm, 0x2835u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2835u:
            vm->cpu.ip = 0x2835u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x2838u; break;
        case 0x2838u:
            vm->cpu.ip = 0x2838u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x283Bu; break;
        case 0x283Bu:
            vm->cpu.ip = 0x283Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x283Du; break;
        case 0x283Du:
            vm->cpu.ip = 0x283Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u)));
            pc = 0x2840u; break;
        case 0x2840u:
            vm->cpu.ip = 0x2840u;
            pc = pr_cc_a(&vm->cpu) ? 0x2882u : 0x2842u; break;
        case 0x2842u:
            vm->cpu.ip = 0x2842u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2845u; break;
        case 0x2845u:
            vm->cpu.ip = 0x2845u;
            pc = 0x284Au; break;
        case 0x2847u:
            vm->cpu.ip = 0x2847u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x284Au; break;
        case 0x284Au:
            vm->cpu.ip = 0x284Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x284Du; break;
        case 0x284Du:
            vm->cpu.ip = 0x284Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x284Fu; break;
        case 0x284Fu:
            vm->cpu.ip = 0x284Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2851u; break;
        case 0x2851u:
            vm->cpu.ip = 0x2851u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2853u; break;
        case 0x2853u:
            vm->cpu.ip = 0x2853u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2855u; break;
        case 0x2855u:
            vm->cpu.ip = 0x2855u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x2859u; break;
        case 0x2859u:
            vm->cpu.ip = 0x2859u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u))));
            pc = 0x285Du; break;
        case 0x285Du:
            vm->cpu.ip = 0x285Du;
            pc = pr_cc_e(&vm->cpu) ? 0x287Au : 0x285Fu; break;
        case 0x285Fu:
            vm->cpu.ip = 0x285Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x2861u; break;
        case 0x2861u:
            vm->cpu.ip = 0x2861u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2862u; break;
        case 0x2862u:
            vm->cpu.ip = 0x2862u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x2865u; break;
        case 0x2865u:
            vm->cpu.ip = 0x2865u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2867u; break;
        case 0x2867u:
            vm->cpu.ip = 0x2867u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2869u; break;
        case 0x2869u:
            vm->cpu.ip = 0x2869u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x286Bu; break;
        case 0x286Bu:
            vm->cpu.ip = 0x286Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x286Du; break;
        case 0x286Du:
            vm->cpu.ip = 0x286Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u)));
            pc = 0x2871u; break;
        case 0x2871u:
            vm->cpu.ip = 0x2871u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x2875u; break;
        case 0x2875u:
            vm->cpu.ip = 0x2875u;
            st = pr_vm_call_far(vm, 0x287Au, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x287Au:
            vm->cpu.ip = 0x287Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u))));
            pc = 0x287Du; break;
        case 0x287Du:
            vm->cpu.ip = 0x287Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u)));
            pc = 0x2880u; break;
        case 0x2880u:
            vm->cpu.ip = 0x2880u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2847u : 0x2882u; break;
        case 0x2882u:
            vm->cpu.ip = 0x2882u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2884u; break;
        case 0x2884u:
            vm->cpu.ip = 0x2884u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2885u; break;
        case 0x2885u:
            vm->cpu.ip = 0x2885u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2764(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_2764(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
