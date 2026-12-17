#include "poolrad/batch16b_vm.h"

/* OVL_005E_26B0: canonical_seg=0x005E entry=0x26B0 reachable_end=0x2879 (457 code B, 457 bound B) */
pr_vm_status pr_vm_body_ovl_005e_26b0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x26B0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x26B0u:
            vm->cpu.ip = 0x26B0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x26B1u; break;
        case 0x26B1u:
            vm->cpu.ip = 0x26B1u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x26B3u; break;
        case 0x26B3u:
            vm->cpu.ip = 0x26B3u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x26B6u; break;
        case 0x26B6u:
            vm->cpu.ip = 0x26B6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x26B9u; break;
        case 0x26B9u:
            vm->cpu.ip = 0x26B9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x26BCu; break;
        case 0x26BCu:
            vm->cpu.ip = 0x26BCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x26BFu; break;
        case 0x26BFu:
            vm->cpu.ip = 0x26BFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x26C2u; break;
        case 0x26C2u:
            vm->cpu.ip = 0x26C2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x26C3u; break;
        case 0x26C3u:
            vm->cpu.ip = 0x26C3u;
            st = pr_vm_call_near(vm, 0x26C6u, 0x263Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x26C6u:
            vm->cpu.ip = 0x26C6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x26C9u; break;
        case 0x26C9u:
            vm->cpu.ip = 0x26C9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x26CDu; break;
        case 0x26CDu:
            vm->cpu.ip = 0x26CDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x0Au));
            pc = 0x26D1u; break;
        case 0x26D1u:
            vm->cpu.ip = 0x26D1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x0Du));
            pc = 0x26D5u; break;
        case 0x26D5u:
            vm->cpu.ip = 0x26D5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6E36u)));
            pc = 0x26D9u; break;
        case 0x26D9u:
            vm->cpu.ip = 0x26D9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x26DDu; break;
        case 0x26DDu:
            vm->cpu.ip = 0x26DDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x26E0u; break;
        case 0x26E0u:
            vm->cpu.ip = 0x26E0u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4A1Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x26E5u; break;
        case 0x26E5u:
            vm->cpu.ip = 0x26E5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x26F1u : 0x26E7u; break;
        case 0x26E7u:
            vm->cpu.ip = 0x26E7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x26EAu; break;
        case 0x26EAu:
            vm->cpu.ip = 0x26EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x26ECu; break;
        case 0x26ECu:
            vm->cpu.ip = 0x26ECu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x26EEu; break;
        case 0x26EEu:
            vm->cpu.ip = 0x26EEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x26F1u; break;
        case 0x26F1u:
            vm->cpu.ip = 0x26F1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x26F4u; break;
        case 0x26F4u:
            vm->cpu.ip = 0x26F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x26F8u; break;
        case 0x26F8u:
            vm->cpu.ip = 0x26F8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x26FAu; break;
        case 0x26FAu:
            vm->cpu.ip = 0x26FAu;
            pc = pr_cc_e(&vm->cpu) ? 0x270Fu : 0x26FCu; break;
        case 0x26FCu:
            vm->cpu.ip = 0x26FCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x15u);
            pc = 0x26FEu; break;
        case 0x26FEu:
            vm->cpu.ip = 0x26FEu;
            pc = pr_cc_e(&vm->cpu) ? 0x270Fu : 0x2700u; break;
        case 0x2700u:
            vm->cpu.ip = 0x2700u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Cu);
            pc = 0x2702u; break;
        case 0x2702u:
            vm->cpu.ip = 0x2702u;
            pc = pr_cc_e(&vm->cpu) ? 0x270Fu : 0x2704u; break;
        case 0x2704u:
            vm->cpu.ip = 0x2704u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Fu);
            pc = 0x2706u; break;
        case 0x2706u:
            vm->cpu.ip = 0x2706u;
            pc = pr_cc_e(&vm->cpu) ? 0x270Fu : 0x2708u; break;
        case 0x2708u:
            vm->cpu.ip = 0x2708u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x49u);
            pc = 0x270Au; break;
        case 0x270Au:
            vm->cpu.ip = 0x270Au;
            pc = pr_cc_e(&vm->cpu) ? 0x270Fu : 0x270Cu; break;
        case 0x270Cu:
            vm->cpu.ip = 0x270Cu;
            pc = 0x278Cu; break;
        case 0x270Fu:
            vm->cpu.ip = 0x270Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2712u; break;
        case 0x2712u:
            vm->cpu.ip = 0x2712u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_shr8(vm, pr_cpu_al(&vm->cpu), 0x01u)));
            pc = 0x2714u; break;
        case 0x2714u:
            vm->cpu.ip = 0x2714u;
            pc = pr_cc_ae(&vm->cpu) ? 0x275Eu : 0x2716u; break;
        case 0x2716u:
            vm->cpu.ip = 0x2716u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x271Au; break;
        case 0x271Au:
            vm->cpu.ip = 0x271Au;
            pc = pr_cc_e(&vm->cpu) ? 0x2722u : 0x271Cu; break;
        case 0x271Cu:
            vm->cpu.ip = 0x271Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x2720u; break;
        case 0x2720u:
            vm->cpu.ip = 0x2720u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2740u : 0x2722u; break;
        case 0x2722u:
            vm->cpu.ip = 0x2722u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2725u; break;
        case 0x2725u:
            vm->cpu.ip = 0x2725u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2727u; break;
        case 0x2727u:
            vm->cpu.ip = 0x2727u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x2728u; break;
        case 0x2728u:
            vm->cpu.ip = 0x2728u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2729u; break;
        case 0x2729u:
            vm->cpu.ip = 0x2729u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x272Bu; break;
        case 0x272Bu:
            vm->cpu.ip = 0x272Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x272Cu; break;
        case 0x272Cu:
            vm->cpu.ip = 0x272Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x272Eu; break;
        case 0x272Eu:
            vm->cpu.ip = 0x272Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x272Fu; break;
        case 0x272Fu:
            vm->cpu.ip = 0x272Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x2733u; break;
        case 0x2733u:
            vm->cpu.ip = 0x2733u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2735u; break;
        case 0x2735u:
            vm->cpu.ip = 0x2735u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2738u : 0x2737u; break;
        case 0x2737u:
            vm->cpu.ip = 0x2737u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x2738u; break;
        case 0x2738u:
            vm->cpu.ip = 0x2738u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2739u; break;
        case 0x2739u:
            vm->cpu.ip = 0x2739u;
            st = pr_vm_call_far(vm, 0x273Eu, 0x00BAu, 0x1892u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x273Eu:
            vm->cpu.ip = 0x273Eu;
            pc = 0x275Cu; break;
        case 0x2740u:
            vm->cpu.ip = 0x2740u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2743u; break;
        case 0x2743u:
            vm->cpu.ip = 0x2743u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2745u; break;
        case 0x2745u:
            vm->cpu.ip = 0x2745u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x2746u; break;
        case 0x2746u:
            vm->cpu.ip = 0x2746u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2747u; break;
        case 0x2747u:
            vm->cpu.ip = 0x2747u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2749u; break;
        case 0x2749u:
            vm->cpu.ip = 0x2749u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x274Au; break;
        case 0x274Au:
            vm->cpu.ip = 0x274Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x274Cu; break;
        case 0x274Cu:
            vm->cpu.ip = 0x274Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x274Du; break;
        case 0x274Du:
            vm->cpu.ip = 0x274Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x2751u; break;
        case 0x2751u:
            vm->cpu.ip = 0x2751u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2753u; break;
        case 0x2753u:
            vm->cpu.ip = 0x2753u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2756u : 0x2755u; break;
        case 0x2755u:
            vm->cpu.ip = 0x2755u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x2756u; break;
        case 0x2756u:
            vm->cpu.ip = 0x2756u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2757u; break;
        case 0x2757u:
            vm->cpu.ip = 0x2757u;
            st = pr_vm_call_far(vm, 0x275Cu, 0x00BAu, 0x1892u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x275Cu:
            vm->cpu.ip = 0x275Cu;
            pc = 0x2789u; break;
        case 0x275Eu:
            vm->cpu.ip = 0x275Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2761u; break;
        case 0x2761u:
            vm->cpu.ip = 0x2761u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2763u; break;
        case 0x2763u:
            vm->cpu.ip = 0x2763u;
            pr_vm_cwd(vm);
            pc = 0x2764u; break;
        case 0x2764u:
            vm->cpu.ip = 0x2764u;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x2767u; break;
        case 0x2767u:
            vm->cpu.ip = 0x2767u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x2769u; break;
        case 0x2769u:
            vm->cpu.ip = 0x2769u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x276Au; break;
        case 0x276Au:
            vm->cpu.ip = 0x276Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x276Cu; break;
        case 0x276Cu:
            vm->cpu.ip = 0x276Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x276Fu; break;
        case 0x276Fu:
            vm->cpu.ip = 0x276Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2771u; break;
        case 0x2771u:
            vm->cpu.ip = 0x2771u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2773u; break;
        case 0x2773u:
            vm->cpu.ip = 0x2773u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2774u; break;
        case 0x2774u:
            vm->cpu.ip = 0x2774u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2777u; break;
        case 0x2777u:
            vm->cpu.ip = 0x2777u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2779u; break;
        case 0x2779u:
            vm->cpu.ip = 0x2779u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x277Bu; break;
        case 0x277Bu:
            vm->cpu.ip = 0x277Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x277Du; break;
        case 0x277Du:
            vm->cpu.ip = 0x277Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x277Eu; break;
        case 0x277Eu:
            vm->cpu.ip = 0x277Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2780u; break;
        case 0x2780u:
            vm->cpu.ip = 0x2780u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2781u; break;
        case 0x2781u:
            vm->cpu.ip = 0x2781u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2783u; break;
        case 0x2783u:
            vm->cpu.ip = 0x2783u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2784u; break;
        case 0x2784u:
            vm->cpu.ip = 0x2784u;
            st = pr_vm_call_far(vm, 0x2789u, 0x00BAu, 0x1892u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2789u:
            vm->cpu.ip = 0x2789u;
            pc = 0x2813u; break;
        case 0x278Cu:
            vm->cpu.ip = 0x278Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x278Eu; break;
        case 0x278Eu:
            vm->cpu.ip = 0x278Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x2798u : 0x2790u; break;
        case 0x2790u:
            vm->cpu.ip = 0x2790u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x2792u; break;
        case 0x2792u:
            vm->cpu.ip = 0x2792u;
            pc = pr_cc_e(&vm->cpu) ? 0x2798u : 0x2794u; break;
        case 0x2794u:
            vm->cpu.ip = 0x2794u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x14u);
            pc = 0x2796u; break;
        case 0x2796u:
            vm->cpu.ip = 0x2796u;
            pc = pr_cc_ne(&vm->cpu) ? 0x27B0u : 0x2798u; break;
        case 0x2798u:
            vm->cpu.ip = 0x2798u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x279Bu; break;
        case 0x279Bu:
            vm->cpu.ip = 0x279Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x279Du; break;
        case 0x279Du:
            vm->cpu.ip = 0x279Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x27A0u; break;
        case 0x27A0u:
            vm->cpu.ip = 0x27A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27A1u; break;
        case 0x27A1u:
            vm->cpu.ip = 0x27A1u;
            st = pr_vm_call_far(vm, 0x27A6u, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27A6u:
            vm->cpu.ip = 0x27A6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x04u));
            pc = 0x27AAu; break;
        case 0x27AAu:
            vm->cpu.ip = 0x27AAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x32u));
            pc = 0x27AEu; break;
        case 0x27AEu:
            vm->cpu.ip = 0x27AEu;
            pc = 0x2813u; break;
        case 0x27B0u:
            vm->cpu.ip = 0x27B0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x55u);
            pc = 0x27B2u; break;
        case 0x27B2u:
            vm->cpu.ip = 0x27B2u;
            pc = pr_cc_e(&vm->cpu) ? 0x27B8u : 0x27B4u; break;
        case 0x27B4u:
            vm->cpu.ip = 0x27B4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x27B6u; break;
        case 0x27B6u:
            vm->cpu.ip = 0x27B6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x27D0u : 0x27B8u; break;
        case 0x27B8u:
            vm->cpu.ip = 0x27B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x27BBu; break;
        case 0x27BBu:
            vm->cpu.ip = 0x27BBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x27BDu; break;
        case 0x27BDu:
            vm->cpu.ip = 0x27BDu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x27C0u; break;
        case 0x27C0u:
            vm->cpu.ip = 0x27C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27C1u; break;
        case 0x27C1u:
            vm->cpu.ip = 0x27C1u;
            st = pr_vm_call_far(vm, 0x27C6u, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27C6u:
            vm->cpu.ip = 0x27C6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x04u));
            pc = 0x27CAu; break;
        case 0x27CAu:
            vm->cpu.ip = 0x27CAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x32u));
            pc = 0x27CEu; break;
        case 0x27CEu:
            vm->cpu.ip = 0x27CEu;
            pc = 0x2813u; break;
        case 0x27D0u:
            vm->cpu.ip = 0x27D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x27D3u; break;
        case 0x27D3u:
            vm->cpu.ip = 0x27D3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x2Fu); }
            pc = 0x27D8u; break;
        case 0x27D8u:
            vm->cpu.ip = 0x27D8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x27DDu : 0x27DAu; break;
        case 0x27DAu:
            vm->cpu.ip = 0x27DAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x27DDu; break;
        case 0x27DDu:
            vm->cpu.ip = 0x27DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x27E0u; break;
        case 0x27E0u:
            vm->cpu.ip = 0x27E0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x27E2u; break;
        case 0x27E2u:
            vm->cpu.ip = 0x27E2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0007u));
            pc = 0x27E5u; break;
        case 0x27E5u:
            vm->cpu.ip = 0x27E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27E6u; break;
        case 0x27E6u:
            vm->cpu.ip = 0x27E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x27E8u; break;
        case 0x27E8u:
            vm->cpu.ip = 0x27E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27E9u; break;
        case 0x27E9u:
            vm->cpu.ip = 0x27E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x27EBu; break;
        case 0x27EBu:
            vm->cpu.ip = 0x27EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27ECu; break;
        case 0x27ECu:
            vm->cpu.ip = 0x27ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x27EEu; break;
        case 0x27EEu:
            vm->cpu.ip = 0x27EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27EFu; break;
        case 0x27EFu:
            vm->cpu.ip = 0x27EFu;
            st = pr_vm_call_far(vm, 0x27F4u, 0x00BAu, 0x1892u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27F4u:
            vm->cpu.ip = 0x27F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x27F7u; break;
        case 0x27F7u:
            vm->cpu.ip = 0x27F7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x27F9u; break;
        case 0x27F9u:
            vm->cpu.ip = 0x27F9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0007u));
            pc = 0x27FCu; break;
        case 0x27FCu:
            vm->cpu.ip = 0x27FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27FDu; break;
        case 0x27FDu:
            vm->cpu.ip = 0x27FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x27FFu; break;
        case 0x27FFu:
            vm->cpu.ip = 0x27FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2800u; break;
        case 0x2800u:
            vm->cpu.ip = 0x2800u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2802u; break;
        case 0x2802u:
            vm->cpu.ip = 0x2802u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2803u; break;
        case 0x2803u:
            vm->cpu.ip = 0x2803u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2805u; break;
        case 0x2805u:
            vm->cpu.ip = 0x2805u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2806u; break;
        case 0x2806u:
            vm->cpu.ip = 0x2806u;
            st = pr_vm_call_far(vm, 0x280Bu, 0x00BAu, 0x1892u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x280Bu:
            vm->cpu.ip = 0x280Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x02u));
            pc = 0x280Fu; break;
        case 0x280Fu:
            vm->cpu.ip = 0x280Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x14u));
            pc = 0x2813u; break;
        case 0x2813u:
            vm->cpu.ip = 0x2813u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2815u; break;
        case 0x2815u:
            vm->cpu.ip = 0x2815u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2816u; break;
        case 0x2816u:
            vm->cpu.ip = 0x2816u;
            st = pr_vm_call_far(vm, 0x281Bu, 0x08AEu, 0x01A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x281Bu:
            vm->cpu.ip = 0x281Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2620u)));
            pc = 0x281Fu; break;
        case 0x281Fu:
            vm->cpu.ip = 0x281Fu;
            st = pr_vm_call_far(vm, 0x2824u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2824u:
            vm->cpu.ip = 0x2824u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2827u; break;
        case 0x2827u:
            vm->cpu.ip = 0x2827u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x282Au; break;
        case 0x282Au:
            vm->cpu.ip = 0x282Au;
            st = pr_vm_call_far(vm, 0x282Fu, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x282Fu:
            vm->cpu.ip = 0x282Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2830u; break;
        case 0x2830u:
            vm->cpu.ip = 0x2830u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2833u; break;
        case 0x2833u:
            vm->cpu.ip = 0x2833u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2836u; break;
        case 0x2836u:
            vm->cpu.ip = 0x2836u;
            st = pr_vm_call_far(vm, 0x283Bu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x283Bu:
            vm->cpu.ip = 0x283Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x283Cu; break;
        case 0x283Cu:
            vm->cpu.ip = 0x283Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x283Fu; break;
        case 0x283Fu:
            vm->cpu.ip = 0x283Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2842u; break;
        case 0x2842u:
            vm->cpu.ip = 0x2842u;
            st = pr_vm_call_far(vm, 0x2847u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2847u:
            vm->cpu.ip = 0x2847u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2848u; break;
        case 0x2848u:
            vm->cpu.ip = 0x2848u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x284Bu; break;
        case 0x284Bu:
            vm->cpu.ip = 0x284Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x284Eu; break;
        case 0x284Eu:
            vm->cpu.ip = 0x284Eu;
            st = pr_vm_call_far(vm, 0x2853u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2853u:
            vm->cpu.ip = 0x2853u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2854u; break;
        case 0x2854u:
            vm->cpu.ip = 0x2854u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2857u; break;
        case 0x2857u:
            vm->cpu.ip = 0x2857u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2858u; break;
        case 0x2858u:
            vm->cpu.ip = 0x2858u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x285Bu; break;
        case 0x285Bu:
            vm->cpu.ip = 0x285Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x285Cu; break;
        case 0x285Cu:
            vm->cpu.ip = 0x285Cu;
            st = pr_vm_call_far(vm, 0x2861u, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2861u:
            vm->cpu.ip = 0x2861u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x262Cu)));
            pc = 0x2865u; break;
        case 0x2865u:
            vm->cpu.ip = 0x2865u;
            st = pr_vm_call_far(vm, 0x286Au, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x286Au:
            vm->cpu.ip = 0x286Au;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x286Du; break;
        case 0x286Du:
            vm->cpu.ip = 0x286Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x286Eu; break;
        case 0x286Eu:
            vm->cpu.ip = 0x286Eu;
            st = pr_vm_call_far(vm, 0x2873u, 0x08AEu, 0x01A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2873u:
            vm->cpu.ip = 0x2873u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2875u; break;
        case 0x2875u:
            vm->cpu.ip = 0x2875u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2876u; break;
        case 0x2876u:
            vm->cpu.ip = 0x2876u;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_26b0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_26b0(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
