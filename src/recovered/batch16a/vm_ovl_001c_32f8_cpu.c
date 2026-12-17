#include "poolrad/batch16a_vm.h"

/* OVL_001C_32F8: canonical_seg=0x001C entry=0x32F8 reachable_end=0x3508 (528 code B, 528 bound B) */
pr_vm_status pr_vm_body_ovl_001c_32f8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x32F8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x32F8u:
            vm->cpu.ip = 0x32F8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x32F9u; break;
        case 0x32F9u:
            vm->cpu.ip = 0x32F9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x32FBu; break;
        case 0x32FBu:
            vm->cpu.ip = 0x32FBu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x32FEu; break;
        case 0x32FEu:
            vm->cpu.ip = 0x32FEu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4433u), (uint8_t)(0x00u));
            pc = 0x3303u; break;
        case 0x3303u:
            vm->cpu.ip = 0x3303u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4434u), (uint8_t)(0x00u));
            pc = 0x3308u; break;
        case 0x3308u:
            vm->cpu.ip = 0x3308u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4430u), (uint8_t)(0x00u));
            pc = 0x330Du; break;
        case 0x330Du:
            vm->cpu.ip = 0x330Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4431u), (uint8_t)(0x00u));
            pc = 0x3312u; break;
        case 0x3312u:
            vm->cpu.ip = 0x3312u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4432u), (uint8_t)(0x01u));
            pc = 0x3317u; break;
        case 0x3317u:
            vm->cpu.ip = 0x3317u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x04u));
            pc = 0x331Cu; break;
        case 0x331Cu:
            vm->cpu.ip = 0x331Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x442Fu), (uint8_t)(0x00u));
            pc = 0x3321u; break;
        case 0x3321u:
            vm->cpu.ip = 0x3321u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x3325u; break;
        case 0x3325u:
            vm->cpu.ip = 0x3325u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01E4u))));
            pc = 0x332Au; break;
        case 0x332Au:
            vm->cpu.ip = 0x332Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x332Du; break;
        case 0x332Du:
            vm->cpu.ip = 0x332Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x84DCu))));
            pc = 0x3330u; break;
        case 0x3330u:
            vm->cpu.ip = 0x3330u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x3332u; break;
        case 0x3332u:
            vm->cpu.ip = 0x3332u;
            pc = pr_cc_e(&vm->cpu) ? 0x333Cu : 0x3334u; break;
        case 0x3334u:
            vm->cpu.ip = 0x3334u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Au);
            pc = 0x3336u; break;
        case 0x3336u:
            vm->cpu.ip = 0x3336u;
            pc = pr_cc_e(&vm->cpu) ? 0x333Cu : 0x3338u; break;
        case 0x3338u:
            vm->cpu.ip = 0x3338u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Bu);
            pc = 0x333Au; break;
        case 0x333Au:
            vm->cpu.ip = 0x333Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x334Du : 0x333Cu; break;
        case 0x333Cu:
            vm->cpu.ip = 0x333Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x3340u; break;
        case 0x3340u:
            vm->cpu.ip = 0x3340u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x3346u; break;
        case 0x3346u:
            vm->cpu.ip = 0x3346u;
            pc = pr_cc_ne(&vm->cpu) ? 0x334Du : 0x3348u; break;
        case 0x3348u:
            vm->cpu.ip = 0x3348u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x03u));
            pc = 0x334Du; break;
        case 0x334Du:
            vm->cpu.ip = 0x334Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3352u; break;
        case 0x3352u:
            vm->cpu.ip = 0x3352u;
            pc = pr_cc_ne(&vm->cpu) ? 0x335Du : 0x3354u; break;
        case 0x3354u:
            vm->cpu.ip = 0x3354u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x84DCu))));
            pc = 0x3357u; break;
        case 0x3357u:
            vm->cpu.ip = 0x3357u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3358u; break;
        case 0x3358u:
            vm->cpu.ip = 0x3358u;
            st = pr_vm_call_far(vm, 0x335Du, 0x002Bu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x335Du:
            vm->cpu.ip = 0x335Du;
            st = pr_vm_call_far(vm, 0x3362u, 0x002Bu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3362u:
            vm->cpu.ip = 0x3362u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49EBu)));
            pc = 0x3366u; break;
        case 0x3366u:
            vm->cpu.ip = 0x3366u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3367u; break;
        case 0x3367u:
            vm->cpu.ip = 0x3367u;
            st = pr_vm_call_near(vm, 0x336Au, 0x3171u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x336Au:
            vm->cpu.ip = 0x336Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x336Fu; break;
        case 0x336Fu:
            vm->cpu.ip = 0x336Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x3387u : 0x3371u; break;
        case 0x3371u:
            vm->cpu.ip = 0x3371u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4432u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x3376u; break;
        case 0x3376u:
            vm->cpu.ip = 0x3376u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3382u : 0x3378u; break;
        case 0x3378u:
            vm->cpu.ip = 0x3378u;
            st = pr_vm_call_far(vm, 0x337Du, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x337Du:
            vm->cpu.ip = 0x337Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4432u), (uint8_t)(0x00u));
            pc = 0x3382u; break;
        case 0x3382u:
            vm->cpu.ip = 0x3382u;
            st = pr_vm_call_far(vm, 0x3387u, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3387u:
            vm->cpu.ip = 0x3387u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x84DCu))));
            pc = 0x338Au; break;
        case 0x338Au:
            vm->cpu.ip = 0x338Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x338Cu; break;
        case 0x338Cu:
            vm->cpu.ip = 0x338Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x3390u; break;
        case 0x3390u:
            vm->cpu.ip = 0x3390u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01E4u), (uint16_t)(vm->cpu.ax));
            pc = 0x3395u; break;
        case 0x3395u:
            vm->cpu.ip = 0x3395u;
            st = pr_vm_call_far(vm, 0x339Au, 0x0072u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x339Au:
            vm->cpu.ip = 0x339Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x339Du; break;
        case 0x339Du:
            vm->cpu.ip = 0x339Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x33A0u; break;
        case 0x33A0u:
            vm->cpu.ip = 0x33A0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x33A4u; break;
        case 0x33A4u:
            vm->cpu.ip = 0x33A4u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4436u), (uint16_t)(vm->cpu.ax));
            pc = 0x33A7u; break;
        case 0x33A7u:
            vm->cpu.ip = 0x33A7u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4438u), (uint16_t)(vm->cpu.dx));
            pc = 0x33ABu; break;
        case 0x33ABu:
            vm->cpu.ip = 0x33ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x84DCu))));
            pc = 0x33AEu; break;
        case 0x33AEu:
            vm->cpu.ip = 0x33AEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x33B0u; break;
        case 0x33B0u:
            vm->cpu.ip = 0x33B0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x33B4u; break;
        case 0x33B4u:
            vm->cpu.ip = 0x33B4u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01E4u), (uint16_t)(vm->cpu.ax));
            pc = 0x33B9u; break;
        case 0x33B9u:
            vm->cpu.ip = 0x33B9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x33BDu; break;
        case 0x33BDu:
            vm->cpu.ip = 0x33BDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0594u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0001u); }
            pc = 0x33C3u; break;
        case 0x33C3u:
            vm->cpu.ip = 0x33C3u;
            pc = pr_cc_a(&vm->cpu) ? 0x33D2u : 0x33C5u; break;
        case 0x33C5u:
            vm->cpu.ip = 0x33C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x33C8u; break;
        case 0x33C8u:
            vm->cpu.ip = 0x33C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33C9u; break;
        case 0x33C9u:
            vm->cpu.ip = 0x33C9u;
            st = pr_vm_call_far(vm, 0x33CEu, 0x0AF8u, 0x182Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x33CEu:
            vm->cpu.ip = 0x33CEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x33D0u; break;
        case 0x33D0u:
            vm->cpu.ip = 0x33D0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x344Cu : 0x33D2u; break;
        case 0x33D2u:
            vm->cpu.ip = 0x33D2u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x33D7u; break;
        case 0x33D7u:
            vm->cpu.ip = 0x33D7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x344Cu : 0x33D9u; break;
        case 0x33D9u:
            vm->cpu.ip = 0x33D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x33DCu; break;
        case 0x33DCu:
            vm->cpu.ip = 0x33DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33DDu; break;
        case 0x33DDu:
            vm->cpu.ip = 0x33DDu;
            st = pr_vm_call_far(vm, 0x33E2u, 0x0AF8u, 0x182Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x33E2u:
            vm->cpu.ip = 0x33E2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x33E4u; break;
        case 0x33E4u:
            vm->cpu.ip = 0x33E4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x33ECu : 0x33E6u; break;
        case 0x33E6u:
            vm->cpu.ip = 0x33E6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x33E7u; break;
        case 0x33E7u:
            vm->cpu.ip = 0x33E7u;
            st = pr_vm_call_near(vm, 0x33EAu, 0x2DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x33EAu:
            vm->cpu.ip = 0x33EAu;
            pc = 0x342Cu; break;
        case 0x33ECu:
            vm->cpu.ip = 0x33ECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x33F0u; break;
        case 0x33F0u:
            vm->cpu.ip = 0x33F0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u)));
            pc = 0x33F5u; break;
        case 0x33F5u:
            vm->cpu.ip = 0x33F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x33F8u; break;
        case 0x33F8u:
            vm->cpu.ip = 0x33F8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x33FBu; break;
        case 0x33FBu:
            vm->cpu.ip = 0x33FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x33FFu; break;
        case 0x33FFu:
            vm->cpu.ip = 0x33FFu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u), (uint16_t)(0x0001u));
            pc = 0x3406u; break;
        case 0x3406u:
            vm->cpu.ip = 0x3406u;
            st = pr_vm_call_far(vm, 0x340Bu, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x340Bu:
            vm->cpu.ip = 0x340Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49E5u)));
            pc = 0x340Fu; break;
        case 0x340Fu:
            vm->cpu.ip = 0x340Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3410u; break;
        case 0x3410u:
            vm->cpu.ip = 0x3410u;
            st = pr_vm_call_near(vm, 0x3413u, 0x3171u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3413u:
            vm->cpu.ip = 0x3413u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x442Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3418u; break;
        case 0x3418u:
            vm->cpu.ip = 0x3418u;
            pc = pr_cc_e(&vm->cpu) ? 0x341Eu : 0x341Au; break;
        case 0x341Au:
            vm->cpu.ip = 0x341Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x341Bu; break;
        case 0x341Bu:
            vm->cpu.ip = 0x341Bu;
            st = pr_vm_call_near(vm, 0x341Eu, 0x31B4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x341Eu:
            vm->cpu.ip = 0x341Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x84DDu))));
            pc = 0x3421u; break;
        case 0x3421u:
            vm->cpu.ip = 0x3421u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3423u; break;
        case 0x3423u:
            vm->cpu.ip = 0x3423u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x3427u; break;
        case 0x3427u:
            vm->cpu.ip = 0x3427u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u), (uint16_t)(vm->cpu.ax));
            pc = 0x342Cu; break;
        case 0x342Cu:
            vm->cpu.ip = 0x342Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3431u; break;
        case 0x3431u:
            vm->cpu.ip = 0x3431u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3449u : 0x3433u; break;
        case 0x3433u:
            vm->cpu.ip = 0x3433u;
            st = pr_vm_call_far(vm, 0x3438u, 0x0072u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3438u:
            vm->cpu.ip = 0x3438u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x343Bu; break;
        case 0x343Bu:
            vm->cpu.ip = 0x343Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x343Eu; break;
        case 0x343Eu:
            vm->cpu.ip = 0x343Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x3442u; break;
        case 0x3442u:
            vm->cpu.ip = 0x3442u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4436u), (uint16_t)(vm->cpu.ax));
            pc = 0x3445u; break;
        case 0x3445u:
            vm->cpu.ip = 0x3445u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4438u), (uint16_t)(vm->cpu.dx));
            pc = 0x3449u; break;
        case 0x3449u:
            vm->cpu.ip = 0x3449u;
            pc = 0x33B9u; break;
        case 0x344Cu:
            vm->cpu.ip = 0x344Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3451u; break;
        case 0x3451u:
            vm->cpu.ip = 0x3451u;
            pc = pr_cc_ne(&vm->cpu) ? 0x345Bu : 0x3453u; break;
        case 0x3453u:
            vm->cpu.ip = 0x3453u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49E3u)));
            pc = 0x3457u; break;
        case 0x3457u:
            vm->cpu.ip = 0x3457u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3458u; break;
        case 0x3458u:
            vm->cpu.ip = 0x3458u;
            st = pr_vm_call_near(vm, 0x345Bu, 0x3171u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x345Bu:
            vm->cpu.ip = 0x345Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x442Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3460u; break;
        case 0x3460u:
            vm->cpu.ip = 0x3460u;
            pc = pr_cc_e(&vm->cpu) ? 0x3469u : 0x3462u; break;
        case 0x3462u:
            vm->cpu.ip = 0x3462u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3463u; break;
        case 0x3463u:
            vm->cpu.ip = 0x3463u;
            st = pr_vm_call_near(vm, 0x3466u, 0x31B4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3466u:
            vm->cpu.ip = 0x3466u;
            pc = 0x34F5u; break;
        case 0x3469u:
            vm->cpu.ip = 0x3469u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x346Eu; break;
        case 0x346Eu:
            vm->cpu.ip = 0x346Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x3473u : 0x3470u; break;
        case 0x3470u:
            vm->cpu.ip = 0x3470u;
            pc = 0x34F5u; break;
        case 0x3473u:
            vm->cpu.ip = 0x3473u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x3476u; break;
        case 0x3476u:
            vm->cpu.ip = 0x3476u;
            pr_vm_cbw(vm);
            pc = 0x3477u; break;
        case 0x3477u:
            vm->cpu.ip = 0x3477u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x347Bu; break;
        case 0x347Bu:
            vm->cpu.ip = 0x347Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01E0u), (uint16_t)(vm->cpu.ax));
            pc = 0x3480u; break;
        case 0x3480u:
            vm->cpu.ip = 0x3480u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x3483u; break;
        case 0x3483u:
            vm->cpu.ip = 0x3483u;
            pr_vm_cbw(vm);
            pc = 0x3484u; break;
        case 0x3484u:
            vm->cpu.ip = 0x3484u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x3488u; break;
        case 0x3488u:
            vm->cpu.ip = 0x3488u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01E2u), (uint16_t)(vm->cpu.ax));
            pc = 0x348Du; break;
        case 0x348Du:
            vm->cpu.ip = 0x348Du;
            st = pr_vm_call_far(vm, 0x3492u, 0x0072u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3492u:
            vm->cpu.ip = 0x3492u;
            st = pr_vm_call_far(vm, 0x3497u, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3497u:
            vm->cpu.ip = 0x3497u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x349Bu; break;
        case 0x349Bu:
            vm->cpu.ip = 0x349Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01E0u)));
            pc = 0x34A0u; break;
        case 0x34A0u:
            vm->cpu.ip = 0x34A0u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x34A2u; break;
        case 0x34A2u:
            vm->cpu.ip = 0x34A2u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x34A4u; break;
        case 0x34A4u:
            vm->cpu.ip = 0x34A4u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x34A6u; break;
        case 0x34A6u:
            vm->cpu.ip = 0x34A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x34A9u; break;
        case 0x34A9u:
            vm->cpu.ip = 0x34A9u;
            pr_vm_cbw(vm);
            pc = 0x34AAu; break;
        case 0x34AAu:
            vm->cpu.ip = 0x34AAu;
            pr_vm_cwd(vm);
            pc = 0x34ABu; break;
        case 0x34ABu:
            vm->cpu.ip = 0x34ABu;
            pr_vm_cmp16(vm, vm->cpu.dx, vm->cpu.bx);
            pc = 0x34ADu; break;
        case 0x34ADu:
            vm->cpu.ip = 0x34ADu;
            pc = pr_cc_ne(&vm->cpu) ? 0x34CFu : 0x34AFu; break;
        case 0x34AFu:
            vm->cpu.ip = 0x34AFu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x34B1u; break;
        case 0x34B1u:
            vm->cpu.ip = 0x34B1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x34CFu : 0x34B3u; break;
        case 0x34B3u:
            vm->cpu.ip = 0x34B3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x34B7u; break;
        case 0x34B7u:
            vm->cpu.ip = 0x34B7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01E2u)));
            pc = 0x34BCu; break;
        case 0x34BCu:
            vm->cpu.ip = 0x34BCu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x34BEu; break;
        case 0x34BEu:
            vm->cpu.ip = 0x34BEu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x34C0u; break;
        case 0x34C0u:
            vm->cpu.ip = 0x34C0u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x34C2u; break;
        case 0x34C2u:
            vm->cpu.ip = 0x34C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x34C5u; break;
        case 0x34C5u:
            vm->cpu.ip = 0x34C5u;
            pr_vm_cbw(vm);
            pc = 0x34C6u; break;
        case 0x34C6u:
            vm->cpu.ip = 0x34C6u;
            pr_vm_cwd(vm);
            pc = 0x34C7u; break;
        case 0x34C7u:
            vm->cpu.ip = 0x34C7u;
            pr_vm_cmp16(vm, vm->cpu.dx, vm->cpu.bx);
            pc = 0x34C9u; break;
        case 0x34C9u:
            vm->cpu.ip = 0x34C9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x34CFu : 0x34CBu; break;
        case 0x34CBu:
            vm->cpu.ip = 0x34CBu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x34CDu; break;
        case 0x34CDu:
            vm->cpu.ip = 0x34CDu;
            pc = pr_cc_e(&vm->cpu) ? 0x34D8u : 0x34CFu; break;
        case 0x34CFu:
            vm->cpu.ip = 0x34CFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2628u)));
            pc = 0x34D3u; break;
        case 0x34D3u:
            vm->cpu.ip = 0x34D3u;
            st = pr_vm_call_far(vm, 0x34D8u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x34D8u:
            vm->cpu.ip = 0x34D8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E0u), (uint8_t)(0x00u));
            pc = 0x34DDu; break;
        case 0x34DDu:
            vm->cpu.ip = 0x34DDu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E1u), (uint8_t)(0x01u));
            pc = 0x34E2u; break;
        case 0x34E2u:
            vm->cpu.ip = 0x34E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49E5u)));
            pc = 0x34E6u; break;
        case 0x34E6u:
            vm->cpu.ip = 0x34E6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x34E7u; break;
        case 0x34E7u:
            vm->cpu.ip = 0x34E7u;
            st = pr_vm_call_near(vm, 0x34EAu, 0x3171u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x34EAu:
            vm->cpu.ip = 0x34EAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x442Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x34EFu; break;
        case 0x34EFu:
            vm->cpu.ip = 0x34EFu;
            pc = pr_cc_e(&vm->cpu) ? 0x34F5u : 0x34F1u; break;
        case 0x34F1u:
            vm->cpu.ip = 0x34F1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x34F2u; break;
        case 0x34F2u:
            vm->cpu.ip = 0x34F2u;
            st = pr_vm_call_near(vm, 0x34F5u, 0x31B4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x34F5u:
            vm->cpu.ip = 0x34F5u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x34FAu; break;
        case 0x34FAu:
            vm->cpu.ip = 0x34FAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x34FFu : 0x34FCu; break;
        case 0x34FCu:
            vm->cpu.ip = 0x34FCu;
            pc = 0x3395u; break;
        case 0x34FFu:
            vm->cpu.ip = 0x34FFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FFu), (uint8_t)(0x00u));
            pc = 0x3504u; break;
        case 0x3504u:
            vm->cpu.ip = 0x3504u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3506u; break;
        case 0x3506u:
            vm->cpu.ip = 0x3506u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3507u; break;
        case 0x3507u:
            vm->cpu.ip = 0x3507u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_32f8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_32f8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
