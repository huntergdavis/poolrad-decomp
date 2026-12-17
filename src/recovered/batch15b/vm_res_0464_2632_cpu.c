#include "poolrad/batch15b_vm.h"

/* RES_0464_2632: canonical_seg=0x0464 entry=0x2632 reachable_end=0x2A0D (987 code B, 987 bound B) */
pr_vm_status pr_vm_body_res_0464_2632(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2632u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2632u:
            vm->cpu.ip = 0x2632u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2633u; break;
        case 0x2633u:
            vm->cpu.ip = 0x2633u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2635u; break;
        case 0x2635u:
            vm->cpu.ip = 0x2635u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0024u));
            pc = 0x2638u; break;
        case 0x2638u:
            vm->cpu.ip = 0x2638u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x263Bu; break;
        case 0x263Bu:
            vm->cpu.ip = 0x263Bu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x263Cu; break;
        case 0x263Cu:
            vm->cpu.ip = 0x263Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x263Du; break;
        case 0x263Du:
            vm->cpu.ip = 0x263Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x2640u; break;
        case 0x2640u:
            vm->cpu.ip = 0x2640u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2641u; break;
        case 0x2641u:
            vm->cpu.ip = 0x2641u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2642u; break;
        case 0x2642u:
            vm->cpu.ip = 0x2642u;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x2645u; break;
        case 0x2645u:
            vm->cpu.ip = 0x2645u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2646u; break;
        case 0x2646u:
            vm->cpu.ip = 0x2646u;
            st = pr_vm_call_far(vm, 0x264Bu, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x264Bu:
            vm->cpu.ip = 0x264Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x264Eu; break;
        case 0x264Eu:
            vm->cpu.ip = 0x264Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x2651u; break;
        case 0x2651u:
            vm->cpu.ip = 0x2651u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2656u : 0x2653u; break;
        case 0x2653u:
            vm->cpu.ip = 0x2653u;
            pc = 0x2A07u; break;
        case 0x2656u:
            vm->cpu.ip = 0x2656u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0016u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x265Au; break;
        case 0x265Au:
            vm->cpu.ip = 0x265Au;
            pc = pr_cc_ge(&vm->cpu) ? 0x266Eu : 0x265Cu; break;
        case 0x265Cu:
            vm->cpu.ip = 0x265Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x265Fu; break;
        case 0x265Fu:
            vm->cpu.ip = 0x265Fu;
            pr_vm_cwd(vm);
            pc = 0x2660u; break;
        case 0x2660u:
            vm->cpu.ip = 0x2660u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2662u; break;
        case 0x2662u:
            vm->cpu.ip = 0x2662u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2664u; break;
        case 0x2664u:
            vm->cpu.ip = 0x2664u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x2667u; break;
        case 0x2667u:
            vm->cpu.ip = 0x2667u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2669u; break;
        case 0x2669u:
            vm->cpu.ip = 0x2669u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x266Cu; break;
        case 0x266Cu:
            vm->cpu.ip = 0x266Cu;
            pc = 0x2679u; break;
        case 0x266Eu:
            vm->cpu.ip = 0x266Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2670u; break;
        case 0x2670u:
            vm->cpu.ip = 0x2670u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x2673u; break;
        case 0x2673u:
            vm->cpu.ip = 0x2673u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2676u; break;
        case 0x2676u:
            vm->cpu.ip = 0x2676u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x2679u; break;
        case 0x2679u:
            vm->cpu.ip = 0x2679u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x267Cu; break;
        case 0x267Cu:
            vm->cpu.ip = 0x267Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x267Eu; break;
        case 0x267Eu:
            vm->cpu.ip = 0x267Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2680u; break;
        case 0x2680u:
            vm->cpu.ip = 0x2680u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x2682u; break;
        case 0x2682u:
            vm->cpu.ip = 0x2682u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x2685u; break;
        case 0x2685u:
            vm->cpu.ip = 0x2685u;
            pr_vm_cwd(vm);
            pc = 0x2686u; break;
        case 0x2686u:
            vm->cpu.ip = 0x2686u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x2688u; break;
        case 0x2688u:
            vm->cpu.ip = 0x2688u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x268Au; break;
        case 0x268Au:
            vm->cpu.ip = 0x268Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x268Cu; break;
        case 0x268Cu:
            vm->cpu.ip = 0x268Cu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x268Eu; break;
        case 0x268Eu:
            vm->cpu.ip = 0x268Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2691u; break;
        case 0x2691u:
            vm->cpu.ip = 0x2691u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x2695u; break;
        case 0x2695u:
            vm->cpu.ip = 0x2695u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2697u; break;
        case 0x2697u:
            vm->cpu.ip = 0x2697u;
            pr_vm_cmp16(vm, vm->cpu.dx, vm->cpu.bx);
            pc = 0x2699u; break;
        case 0x2699u:
            vm->cpu.ip = 0x2699u;
            pc = pr_cc_l(&vm->cpu) ? 0x26A1u : 0x269Bu; break;
        case 0x269Bu:
            vm->cpu.ip = 0x269Bu;
            pc = pr_cc_g(&vm->cpu) ? 0x26CDu : 0x269Du; break;
        case 0x269Du:
            vm->cpu.ip = 0x269Du;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x269Fu; break;
        case 0x269Fu:
            vm->cpu.ip = 0x269Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x26CDu : 0x26A1u; break;
        case 0x26A1u:
            vm->cpu.ip = 0x26A1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x26A4u; break;
        case 0x26A4u:
            vm->cpu.ip = 0x26A4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x26A8u; break;
        case 0x26A8u:
            vm->cpu.ip = 0x26A8u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x26AAu; break;
        case 0x26AAu:
            vm->cpu.ip = 0x26AAu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x26ABu; break;
        case 0x26ABu:
            vm->cpu.ip = 0x26ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x26ACu; break;
        case 0x26ACu:
            vm->cpu.ip = 0x26ACu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x26AFu; break;
        case 0x26AFu:
            vm->cpu.ip = 0x26AFu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x26B1u; break;
        case 0x26B1u:
            vm->cpu.ip = 0x26B1u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x26B3u; break;
        case 0x26B3u:
            vm->cpu.ip = 0x26B3u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x26B5u; break;
        case 0x26B5u:
            vm->cpu.ip = 0x26B5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x26B8u; break;
        case 0x26B8u:
            vm->cpu.ip = 0x26B8u;
            pr_vm_cwd(vm);
            pc = 0x26B9u; break;
        case 0x26B9u:
            vm->cpu.ip = 0x26B9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x26BBu; break;
        case 0x26BBu:
            vm->cpu.ip = 0x26BBu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x26BDu; break;
        case 0x26BDu:
            vm->cpu.ip = 0x26BDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.cx = (uint16_t)(_v); }
            pc = 0x26BEu; break;
        case 0x26BEu:
            vm->cpu.ip = 0x26BEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x26BFu; break;
        case 0x26BFu:
            vm->cpu.ip = 0x26BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x26C1u; break;
        case 0x26C1u:
            vm->cpu.ip = 0x26C1u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x26C3u; break;
        case 0x26C3u:
            vm->cpu.ip = 0x26C3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x26C6u; break;
        case 0x26C6u:
            vm->cpu.ip = 0x26C6u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x26C8u; break;
        case 0x26C8u:
            vm->cpu.ip = 0x26C8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x26CBu; break;
        case 0x26CBu:
            vm->cpu.ip = 0x26CBu;
            pc = 0x26F7u; break;
        case 0x26CDu:
            vm->cpu.ip = 0x26CDu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x26CFu; break;
        case 0x26CFu:
            vm->cpu.ip = 0x26CFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x26D2u; break;
        case 0x26D2u:
            vm->cpu.ip = 0x26D2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x26D5u; break;
        case 0x26D5u:
            vm->cpu.ip = 0x26D5u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x26D7u; break;
        case 0x26D7u:
            vm->cpu.ip = 0x26D7u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x26D9u; break;
        case 0x26D9u:
            vm->cpu.ip = 0x26D9u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x26DBu; break;
        case 0x26DBu:
            vm->cpu.ip = 0x26DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x26DEu; break;
        case 0x26DEu:
            vm->cpu.ip = 0x26DEu;
            pr_vm_cwd(vm);
            pc = 0x26DFu; break;
        case 0x26DFu:
            vm->cpu.ip = 0x26DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x26E1u; break;
        case 0x26E1u:
            vm->cpu.ip = 0x26E1u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x26E3u; break;
        case 0x26E3u:
            vm->cpu.ip = 0x26E3u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x26E5u; break;
        case 0x26E5u:
            vm->cpu.ip = 0x26E5u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x26E7u; break;
        case 0x26E7u:
            vm->cpu.ip = 0x26E7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x26EAu; break;
        case 0x26EAu:
            vm->cpu.ip = 0x26EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x26EEu; break;
        case 0x26EEu:
            vm->cpu.ip = 0x26EEu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x26F0u; break;
        case 0x26F0u:
            vm->cpu.ip = 0x26F0u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x26F2u; break;
        case 0x26F2u:
            vm->cpu.ip = 0x26F2u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x26F4u; break;
        case 0x26F4u:
            vm->cpu.ip = 0x26F4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x26F7u; break;
        case 0x26F7u:
            vm->cpu.ip = 0x26F7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0014u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x26FBu; break;
        case 0x26FBu:
            vm->cpu.ip = 0x26FBu;
            pc = pr_cc_ge(&vm->cpu) ? 0x2722u : 0x26FDu; break;
        case 0x26FDu:
            vm->cpu.ip = 0x26FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x26FFu; break;
        case 0x26FFu:
            vm->cpu.ip = 0x26FFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x2702u; break;
        case 0x2702u:
            vm->cpu.ip = 0x2702u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2704u; break;
        case 0x2704u:
            vm->cpu.ip = 0x2704u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u), (uint16_t)(vm->cpu.ax));
            pc = 0x2707u; break;
        case 0x2707u:
            vm->cpu.ip = 0x2707u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x270Au; break;
        case 0x270Au:
            vm->cpu.ip = 0x270Au;
            pr_vm_cwd(vm);
            pc = 0x270Bu; break;
        case 0x270Bu:
            vm->cpu.ip = 0x270Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x270Du; break;
        case 0x270Du:
            vm->cpu.ip = 0x270Du;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x270Fu; break;
        case 0x270Fu:
            vm->cpu.ip = 0x270Fu;
            pr_vm_cwd(vm);
            pc = 0x2710u; break;
        case 0x2710u:
            vm->cpu.ip = 0x2710u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2712u; break;
        case 0x2712u:
            vm->cpu.ip = 0x2712u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x2714u; break;
        case 0x2714u:
            vm->cpu.ip = 0x2714u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2717u; break;
        case 0x2717u:
            vm->cpu.ip = 0x2717u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2719u; break;
        case 0x2719u:
            vm->cpu.ip = 0x2719u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x271Bu; break;
        case 0x271Bu:
            vm->cpu.ip = 0x271Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x271Du; break;
        case 0x271Du:
            vm->cpu.ip = 0x271Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x2720u; break;
        case 0x2720u:
            vm->cpu.ip = 0x2720u;
            pc = 0x2784u; break;
        case 0x2722u:
            vm->cpu.ip = 0x2722u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2725u; break;
        case 0x2725u:
            vm->cpu.ip = 0x2725u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u), (uint16_t)(vm->cpu.ax));
            pc = 0x2728u; break;
        case 0x2728u:
            vm->cpu.ip = 0x2728u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x272Bu; break;
        case 0x272Bu:
            vm->cpu.ip = 0x272Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x272Eu; break;
        case 0x272Eu:
            vm->cpu.ip = 0x272Eu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x2732u; break;
        case 0x2732u:
            vm->cpu.ip = 0x2732u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x2735u; break;
        case 0x2735u:
            vm->cpu.ip = 0x2735u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2738u; break;
        case 0x2738u:
            vm->cpu.ip = 0x2738u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x2739u; break;
        case 0x2739u:
            vm->cpu.ip = 0x2739u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x273Cu; break;
        case 0x273Cu:
            vm->cpu.ip = 0x273Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x273Fu; break;
        case 0x273Fu:
            vm->cpu.ip = 0x273Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2741u; break;
        case 0x2741u:
            vm->cpu.ip = 0x2741u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2743u; break;
        case 0x2743u:
            vm->cpu.ip = 0x2743u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x2745u; break;
        case 0x2745u:
            vm->cpu.ip = 0x2745u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2748u; break;
        case 0x2748u:
            vm->cpu.ip = 0x2748u;
            pr_vm_cwd(vm);
            pc = 0x2749u; break;
        case 0x2749u:
            vm->cpu.ip = 0x2749u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x274Bu; break;
        case 0x274Bu:
            vm->cpu.ip = 0x274Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x274Du; break;
        case 0x274Du:
            vm->cpu.ip = 0x274Du;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x274Fu; break;
        case 0x274Fu:
            vm->cpu.ip = 0x274Fu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x2751u; break;
        case 0x2751u:
            vm->cpu.ip = 0x2751u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2754u; break;
        case 0x2754u:
            vm->cpu.ip = 0x2754u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x2757u; break;
        case 0x2757u:
            vm->cpu.ip = 0x2757u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2759u; break;
        case 0x2759u:
            vm->cpu.ip = 0x2759u;
            pr_vm_cmp16(vm, vm->cpu.dx, vm->cpu.bx);
            pc = 0x275Bu; break;
        case 0x275Bu:
            vm->cpu.ip = 0x275Bu;
            pc = pr_cc_l(&vm->cpu) ? 0x2763u : 0x275Du; break;
        case 0x275Du:
            vm->cpu.ip = 0x275Du;
            pc = pr_cc_g(&vm->cpu) ? 0x277Du : 0x275Fu; break;
        case 0x275Fu:
            vm->cpu.ip = 0x275Fu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x2761u; break;
        case 0x2761u:
            vm->cpu.ip = 0x2761u;
            pc = pr_cc_ae(&vm->cpu) ? 0x277Du : 0x2763u; break;
        case 0x2763u:
            vm->cpu.ip = 0x2763u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x2766u; break;
        case 0x2766u:
            vm->cpu.ip = 0x2766u;
            pr_vm_cwd(vm);
            pc = 0x2767u; break;
        case 0x2767u:
            vm->cpu.ip = 0x2767u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x2769u; break;
        case 0x2769u:
            vm->cpu.ip = 0x2769u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x276Bu; break;
        case 0x276Bu:
            vm->cpu.ip = 0x276Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x276Eu; break;
        case 0x276Eu:
            vm->cpu.ip = 0x276Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x2771u; break;
        case 0x2771u:
            vm->cpu.ip = 0x2771u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x2772u; break;
        case 0x2772u:
            vm->cpu.ip = 0x2772u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2774u; break;
        case 0x2774u:
            vm->cpu.ip = 0x2774u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x2776u; break;
        case 0x2776u:
            vm->cpu.ip = 0x2776u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x2778u; break;
        case 0x2778u:
            vm->cpu.ip = 0x2778u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x277Bu; break;
        case 0x277Bu:
            vm->cpu.ip = 0x277Bu;
            pc = 0x2784u; break;
        case 0x277Du:
            vm->cpu.ip = 0x277Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x2780u; break;
        case 0x2780u:
            vm->cpu.ip = 0x2780u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x2781u; break;
        case 0x2781u:
            vm->cpu.ip = 0x2781u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x2784u; break;
        case 0x2784u:
            vm->cpu.ip = 0x2784u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Eu))));
            pc = 0x2787u; break;
        case 0x2787u:
            vm->cpu.ip = 0x2787u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x2789u; break;
        case 0x2789u:
            vm->cpu.ip = 0x2789u;
            pc = pr_cc_e(&vm->cpu) ? 0x2792u : 0x278Bu; break;
        case 0x278Bu:
            vm->cpu.ip = 0x278Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x278Du; break;
        case 0x278Du:
            vm->cpu.ip = 0x278Du;
            pc = pr_cc_e(&vm->cpu) ? 0x2792u : 0x278Fu; break;
        case 0x278Fu:
            vm->cpu.ip = 0x278Fu;
            pc = 0x28D9u; break;
        case 0x2792u:
            vm->cpu.ip = 0x2792u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4A1Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2797u; break;
        case 0x2797u:
            vm->cpu.ip = 0x2797u;
            pc = pr_cc_ne(&vm->cpu) ? 0x27C9u : 0x2799u; break;
        case 0x2799u:
            vm->cpu.ip = 0x2799u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x279Cu; break;
        case 0x279Cu:
            vm->cpu.ip = 0x279Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x279Eu; break;
        case 0x279Eu:
            vm->cpu.ip = 0x279Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u), (uint16_t)(vm->cpu.ax));
            pc = 0x27A1u; break;
        case 0x27A1u:
            vm->cpu.ip = 0x27A1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x27A4u; break;
        case 0x27A4u:
            vm->cpu.ip = 0x27A4u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x27A7u; break;
        case 0x27A7u:
            vm->cpu.ip = 0x27A7u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x27AAu; break;
        case 0x27AAu:
            vm->cpu.ip = 0x27AAu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27ACu; break;
        case 0x27ACu:
            vm->cpu.ip = 0x27ACu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x27AFu; break;
        case 0x27AFu:
            vm->cpu.ip = 0x27AFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x27B2u; break;
        case 0x27B2u:
            vm->cpu.ip = 0x27B2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27B4u; break;
        case 0x27B4u:
            vm->cpu.ip = 0x27B4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x27B7u; break;
        case 0x27B7u:
            vm->cpu.ip = 0x27B7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x27BAu; break;
        case 0x27BAu:
            vm->cpu.ip = 0x27BAu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27BCu; break;
        case 0x27BCu:
            vm->cpu.ip = 0x27BCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x27BFu; break;
        case 0x27BFu:
            vm->cpu.ip = 0x27BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x27C2u; break;
        case 0x27C2u:
            vm->cpu.ip = 0x27C2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27C4u; break;
        case 0x27C4u:
            vm->cpu.ip = 0x27C4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x27C7u; break;
        case 0x27C7u:
            vm->cpu.ip = 0x27C7u;
            pc = 0x27FDu; break;
        case 0x27C9u:
            vm->cpu.ip = 0x27C9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x27CCu; break;
        case 0x27CCu:
            vm->cpu.ip = 0x27CCu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x27CFu; break;
        case 0x27CFu:
            vm->cpu.ip = 0x27CFu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x27D2u; break;
        case 0x27D2u:
            vm->cpu.ip = 0x27D2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27D4u; break;
        case 0x27D4u:
            vm->cpu.ip = 0x27D4u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27D6u; break;
        case 0x27D6u:
            vm->cpu.ip = 0x27D6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x27D9u; break;
        case 0x27D9u:
            vm->cpu.ip = 0x27D9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x27DCu; break;
        case 0x27DCu:
            vm->cpu.ip = 0x27DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27DEu; break;
        case 0x27DEu:
            vm->cpu.ip = 0x27DEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27E0u; break;
        case 0x27E0u:
            vm->cpu.ip = 0x27E0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x27E3u; break;
        case 0x27E3u:
            vm->cpu.ip = 0x27E3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x27E6u; break;
        case 0x27E6u:
            vm->cpu.ip = 0x27E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27E8u; break;
        case 0x27E8u:
            vm->cpu.ip = 0x27E8u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27EAu; break;
        case 0x27EAu:
            vm->cpu.ip = 0x27EAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x27EDu; break;
        case 0x27EDu:
            vm->cpu.ip = 0x27EDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x27F0u; break;
        case 0x27F0u:
            vm->cpu.ip = 0x27F0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27F2u; break;
        case 0x27F2u:
            vm->cpu.ip = 0x27F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x27F4u; break;
        case 0x27F4u:
            vm->cpu.ip = 0x27F4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x27F7u; break;
        case 0x27F7u:
            vm->cpu.ip = 0x27F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x27FAu; break;
        case 0x27FAu:
            vm->cpu.ip = 0x27FAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u), (uint16_t)(vm->cpu.ax));
            pc = 0x27FDu; break;
        case 0x27FDu:
            vm->cpu.ip = 0x27FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x2800u; break;
        case 0x2800u:
            vm->cpu.ip = 0x2800u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint16_t)(vm->cpu.ax));
            pc = 0x2803u; break;
        case 0x2803u:
            vm->cpu.ip = 0x2803u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2805u; break;
        case 0x2805u:
            vm->cpu.ip = 0x2805u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x2808u; break;
        case 0x2808u:
            vm->cpu.ip = 0x2808u;
            pc = pr_cc_be(&vm->cpu) ? 0x280Du : 0x280Au; break;
        case 0x280Au:
            vm->cpu.ip = 0x280Au;
            pc = 0x28D6u; break;
        case 0x280Du:
            vm->cpu.ip = 0x280Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x2810u; break;
        case 0x2810u:
            vm->cpu.ip = 0x2810u;
            pc = 0x2815u; break;
        case 0x2812u:
            vm->cpu.ip = 0x2812u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x2815u; break;
        case 0x2815u:
            vm->cpu.ip = 0x2815u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x2818u; break;
        case 0x2818u:
            vm->cpu.ip = 0x2818u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4A28u), (uint8_t)(0x01u));
            pc = 0x281Du; break;
        case 0x281Du:
            vm->cpu.ip = 0x281Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x2820u; break;
        case 0x2820u:
            vm->cpu.ip = 0x2820u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x2823u; break;
        case 0x2823u:
            vm->cpu.ip = 0x2823u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x2826u; break;
        case 0x2826u:
            vm->cpu.ip = 0x2826u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2828u; break;
        case 0x2828u:
            vm->cpu.ip = 0x2828u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x282Cu; break;
        case 0x282Cu:
            vm->cpu.ip = 0x282Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x282Fu; break;
        case 0x282Fu:
            vm->cpu.ip = 0x282Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x2849u : 0x2831u; break;
        case 0x2831u:
            vm->cpu.ip = 0x2831u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u)));
            pc = 0x2834u; break;
        case 0x2834u:
            vm->cpu.ip = 0x2834u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x2837u; break;
        case 0x2837u:
            vm->cpu.ip = 0x2837u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2839u; break;
        case 0x2839u:
            vm->cpu.ip = 0x2839u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u), (uint16_t)(vm->cpu.ax));
            pc = 0x283Du; break;
        case 0x283Du:
            vm->cpu.ip = 0x283Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x2840u; break;
        case 0x2840u:
            vm->cpu.ip = 0x2840u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x2843u; break;
        case 0x2843u:
            vm->cpu.ip = 0x2843u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2845u; break;
        case 0x2845u:
            vm->cpu.ip = 0x2845u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u), (uint16_t)(vm->cpu.ax));
            pc = 0x2849u; break;
        case 0x2849u:
            vm->cpu.ip = 0x2849u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4A1Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x284Eu; break;
        case 0x284Eu:
            vm->cpu.ip = 0x284Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x287Eu : 0x2850u; break;
        case 0x2850u:
            vm->cpu.ip = 0x2850u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x2853u; break;
        case 0x2853u:
            vm->cpu.ip = 0x2853u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2856u; break;
        case 0x2856u:
            vm->cpu.ip = 0x2856u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2858u; break;
        case 0x2858u:
            vm->cpu.ip = 0x2858u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x285Cu; break;
        case 0x285Cu:
            vm->cpu.ip = 0x285Cu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x285Du; break;
        case 0x285Du:
            vm->cpu.ip = 0x285Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x285Eu; break;
        case 0x285Eu:
            vm->cpu.ip = 0x285Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x2861u; break;
        case 0x2861u:
            vm->cpu.ip = 0x2861u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x2864u; break;
        case 0x2864u:
            vm->cpu.ip = 0x2864u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2865u; break;
        case 0x2865u:
            vm->cpu.ip = 0x2865u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x2868u; break;
        case 0x2868u:
            vm->cpu.ip = 0x2868u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2869u; break;
        case 0x2869u:
            vm->cpu.ip = 0x2869u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x286Au; break;
        case 0x286Au:
            vm->cpu.ip = 0x286Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x286Bu; break;
        case 0x286Bu:
            vm->cpu.ip = 0x286Bu;
            st = pr_vm_call_near(vm, 0x286Eu, 0x007Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x286Eu:
            vm->cpu.ip = 0x286Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2870u; break;
        case 0x2870u:
            vm->cpu.ip = 0x2870u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2872u; break;
        case 0x2872u:
            vm->cpu.ip = 0x2872u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D02u))));
            pc = 0x2876u; break;
        case 0x2876u:
            vm->cpu.ip = 0x2876u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2877u; break;
        case 0x2877u:
            vm->cpu.ip = 0x2877u;
            st = pr_vm_call_far(vm, 0x287Cu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x287Cu:
            vm->cpu.ip = 0x287Cu;
            pc = 0x28A0u; break;
        case 0x287Eu:
            vm->cpu.ip = 0x287Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x2881u; break;
        case 0x2881u:
            vm->cpu.ip = 0x2881u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2884u; break;
        case 0x2884u:
            vm->cpu.ip = 0x2884u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x2886u; break;
        case 0x2886u:
            vm->cpu.ip = 0x2886u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x288Au; break;
        case 0x288Au:
            vm->cpu.ip = 0x288Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x288Bu; break;
        case 0x288Bu:
            vm->cpu.ip = 0x288Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x288Cu; break;
        case 0x288Cu:
            vm->cpu.ip = 0x288Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x288Fu; break;
        case 0x288Fu:
            vm->cpu.ip = 0x288Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x2892u; break;
        case 0x2892u:
            vm->cpu.ip = 0x2892u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2894u; break;
        case 0x2894u:
            vm->cpu.ip = 0x2894u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2896u; break;
        case 0x2896u:
            vm->cpu.ip = 0x2896u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0D06u))));
            pc = 0x289Au; break;
        case 0x289Au:
            vm->cpu.ip = 0x289Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x289Bu; break;
        case 0x289Bu:
            vm->cpu.ip = 0x289Bu;
            st = pr_vm_call_far(vm, 0x28A0u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28A0u:
            vm->cpu.ip = 0x28A0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x28A3u; break;
        case 0x28A3u:
            vm->cpu.ip = 0x28A3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x28A6u; break;
        case 0x28A6u:
            vm->cpu.ip = 0x28A6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x28A9u; break;
        case 0x28A9u:
            vm->cpu.ip = 0x28A9u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x28AAu; break;
        case 0x28AAu:
            vm->cpu.ip = 0x28AAu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x28ADu; break;
        case 0x28ADu:
            vm->cpu.ip = 0x28ADu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x28AFu; break;
        case 0x28AFu:
            vm->cpu.ip = 0x28AFu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x28B3u; break;
        case 0x28B3u:
            vm->cpu.ip = 0x28B3u;
            pc = pr_cc_be(&vm->cpu) ? 0x28C2u : 0x28B5u; break;
        case 0x28B5u:
            vm->cpu.ip = 0x28B5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x28B8u; break;
        case 0x28B8u:
            vm->cpu.ip = 0x28B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x28B9u; break;
        case 0x28B9u:
            vm->cpu.ip = 0x28B9u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x28BCu; break;
        case 0x28BCu:
            vm->cpu.ip = 0x28BCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x28BEu; break;
        case 0x28BEu:
            vm->cpu.ip = 0x28BEu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u), (uint16_t)(vm->cpu.ax));
            pc = 0x28C2u; break;
        case 0x28C2u:
            vm->cpu.ip = 0x28C2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x28C5u; break;
        case 0x28C5u:
            vm->cpu.ip = 0x28C5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x28C8u; break;
        case 0x28C8u:
            vm->cpu.ip = 0x28C8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE2u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x28CBu; break;
        case 0x28CBu:
            vm->cpu.ip = 0x28CBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x28CEu; break;
        case 0x28CEu:
            vm->cpu.ip = 0x28CEu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x28D1u; break;
        case 0x28D1u:
            vm->cpu.ip = 0x28D1u;
            pc = pr_cc_e(&vm->cpu) ? 0x28D6u : 0x28D3u; break;
        case 0x28D3u:
            vm->cpu.ip = 0x28D3u;
            pc = 0x2812u; break;
        case 0x28D6u:
            vm->cpu.ip = 0x28D6u;
            pc = 0x2A07u; break;
        case 0x28D9u:
            vm->cpu.ip = 0x28D9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x28DBu; break;
        case 0x28DBu:
            vm->cpu.ip = 0x28DBu;
            pc = pr_cc_e(&vm->cpu) ? 0x28E0u : 0x28DDu; break;
        case 0x28DDu:
            vm->cpu.ip = 0x28DDu;
            pc = 0x2A07u; break;
        case 0x28E0u:
            vm->cpu.ip = 0x28E0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x28E3u; break;
        case 0x28E3u:
            vm->cpu.ip = 0x28E3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u), (uint16_t)(vm->cpu.ax));
            pc = 0x28E6u; break;
        case 0x28E6u:
            vm->cpu.ip = 0x28E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x28E9u; break;
        case 0x28E9u:
            vm->cpu.ip = 0x28E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x28ECu; break;
        case 0x28ECu:
            vm->cpu.ip = 0x28ECu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x28EFu; break;
        case 0x28EFu:
            vm->cpu.ip = 0x28EFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x28F2u; break;
        case 0x28F2u:
            vm->cpu.ip = 0x28F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x28F5u; break;
        case 0x28F5u:
            vm->cpu.ip = 0x28F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x28F7u; break;
        case 0x28F7u:
            vm->cpu.ip = 0x28F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x28F9u; break;
        case 0x28F9u:
            vm->cpu.ip = 0x28F9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x28FCu; break;
        case 0x28FCu:
            vm->cpu.ip = 0x28FCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x28FFu; break;
        case 0x28FFu:
            vm->cpu.ip = 0x28FFu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2901u; break;
        case 0x2901u:
            vm->cpu.ip = 0x2901u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2903u; break;
        case 0x2903u:
            vm->cpu.ip = 0x2903u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x2906u; break;
        case 0x2906u:
            vm->cpu.ip = 0x2906u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x2909u; break;
        case 0x2909u:
            vm->cpu.ip = 0x2909u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x290Bu; break;
        case 0x290Bu:
            vm->cpu.ip = 0x290Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x290Du; break;
        case 0x290Du:
            vm->cpu.ip = 0x290Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x2910u; break;
        case 0x2910u:
            vm->cpu.ip = 0x2910u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE4u));
            pc = 0x2913u; break;
        case 0x2913u:
            vm->cpu.ip = 0x2913u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2914u; break;
        case 0x2914u:
            vm->cpu.ip = 0x2914u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2915u; break;
        case 0x2915u:
            vm->cpu.ip = 0x2915u;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x2918u; break;
        case 0x2918u:
            vm->cpu.ip = 0x2918u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2919u; break;
        case 0x2919u:
            vm->cpu.ip = 0x2919u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x291Bu; break;
        case 0x291Bu:
            vm->cpu.ip = 0x291Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x291Cu; break;
        case 0x291Cu:
            vm->cpu.ip = 0x291Cu;
            st = pr_vm_call_far(vm, 0x2921u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2921u:
            vm->cpu.ip = 0x2921u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint8_t)(0x00u));
            pc = 0x2925u; break;
        case 0x2925u:
            vm->cpu.ip = 0x2925u;
            pc = 0x292Au; break;
        case 0x2927u:
            vm->cpu.ip = 0x2927u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x292Au; break;
        case 0x292Au:
            vm->cpu.ip = 0x292Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu))));
            pc = 0x292Du; break;
        case 0x292Du:
            vm->cpu.ip = 0x292Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x292Fu; break;
        case 0x292Fu:
            vm->cpu.ip = 0x292Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2931u; break;
        case 0x2931u:
            vm->cpu.ip = 0x2931u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25F6u))));
            pc = 0x2935u; break;
        case 0x2935u:
            vm->cpu.ip = 0x2935u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)))));
            pc = 0x2938u; break;
        case 0x2938u:
            vm->cpu.ip = 0x2938u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x293Au; break;
        case 0x293Au:
            vm->cpu.ip = 0x293Au;
            pc = pr_cc_be(&vm->cpu) ? 0x2947u : 0x293Cu; break;
        case 0x293Cu:
            vm->cpu.ip = 0x293Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu))));
            pc = 0x293Fu; break;
        case 0x293Fu:
            vm->cpu.ip = 0x293Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2941u; break;
        case 0x2941u:
            vm->cpu.ip = 0x2941u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2943u; break;
        case 0x2943u:
            vm->cpu.ip = 0x2943u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE4u), (uint8_t)(0xFFu));
            pc = 0x2947u; break;
        case 0x2947u:
            vm->cpu.ip = 0x2947u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x294Bu; break;
        case 0x294Bu:
            vm->cpu.ip = 0x294Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2927u : 0x294Du; break;
        case 0x294Du:
            vm->cpu.ip = 0x294Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x2950u; break;
        case 0x2950u:
            vm->cpu.ip = 0x2950u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint16_t)(vm->cpu.ax));
            pc = 0x2953u; break;
        case 0x2953u:
            vm->cpu.ip = 0x2953u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2955u; break;
        case 0x2955u:
            vm->cpu.ip = 0x2955u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x2958u; break;
        case 0x2958u:
            vm->cpu.ip = 0x2958u;
            pc = pr_cc_be(&vm->cpu) ? 0x295Du : 0x295Au; break;
        case 0x295Au:
            vm->cpu.ip = 0x295Au;
            pc = 0x2A07u; break;
        case 0x295Du:
            vm->cpu.ip = 0x295Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x2960u; break;
        case 0x2960u:
            vm->cpu.ip = 0x2960u;
            pc = 0x2965u; break;
        case 0x2962u:
            vm->cpu.ip = 0x2962u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x2965u; break;
        case 0x2965u:
            vm->cpu.ip = 0x2965u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x2968u; break;
        case 0x2968u:
            vm->cpu.ip = 0x2968u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4A28u), (uint8_t)(0x01u));
            pc = 0x296Du; break;
        case 0x296Du:
            vm->cpu.ip = 0x296Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x2970u; break;
        case 0x2970u:
            vm->cpu.ip = 0x2970u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x2973u; break;
        case 0x2973u:
            vm->cpu.ip = 0x2973u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x2976u; break;
        case 0x2976u:
            vm->cpu.ip = 0x2976u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2978u; break;
        case 0x2978u:
            vm->cpu.ip = 0x2978u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x297Cu; break;
        case 0x297Cu:
            vm->cpu.ip = 0x297Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x297Fu; break;
        case 0x297Fu:
            vm->cpu.ip = 0x297Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x2999u : 0x2981u; break;
        case 0x2981u:
            vm->cpu.ip = 0x2981u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u)));
            pc = 0x2984u; break;
        case 0x2984u:
            vm->cpu.ip = 0x2984u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x2987u; break;
        case 0x2987u:
            vm->cpu.ip = 0x2987u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2989u; break;
        case 0x2989u:
            vm->cpu.ip = 0x2989u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u), (uint16_t)(vm->cpu.ax));
            pc = 0x298Du; break;
        case 0x298Du:
            vm->cpu.ip = 0x298Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x2990u; break;
        case 0x2990u:
            vm->cpu.ip = 0x2990u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x2993u; break;
        case 0x2993u:
            vm->cpu.ip = 0x2993u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2995u; break;
        case 0x2995u:
            vm->cpu.ip = 0x2995u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u), (uint16_t)(vm->cpu.ax));
            pc = 0x2999u; break;
        case 0x2999u:
            vm->cpu.ip = 0x2999u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x299Cu; break;
        case 0x299Cu:
            vm->cpu.ip = 0x299Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x299Fu; break;
        case 0x299Fu:
            vm->cpu.ip = 0x299Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x29A1u; break;
        case 0x29A1u:
            vm->cpu.ip = 0x29A1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x29A4u; break;
        case 0x29A4u:
            vm->cpu.ip = 0x29A4u;
            pc = pr_cc_g(&vm->cpu) ? 0x29D7u : 0x29A6u; break;
        case 0x29A6u:
            vm->cpu.ip = 0x29A6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x70C7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x29A9u; break;
        case 0x29A9u:
            vm->cpu.ip = 0x29A9u;
            pc = 0x29AFu; break;
        case 0x29ABu:
            vm->cpu.ip = 0x29ABu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x70C7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x29AFu; break;
        case 0x29AFu:
            vm->cpu.ip = 0x29AFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE4u));
            pc = 0x29B2u; break;
        case 0x29B2u:
            vm->cpu.ip = 0x29B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x29B3u; break;
        case 0x29B3u:
            vm->cpu.ip = 0x29B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29B4u; break;
        case 0x29B4u:
            vm->cpu.ip = 0x29B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x29B7u; break;
        case 0x29B7u:
            vm->cpu.ip = 0x29B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x29BAu; break;
        case 0x29BAu:
            vm->cpu.ip = 0x29BAu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x29BCu; break;
        case 0x29BCu:
            vm->cpu.ip = 0x29BCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x29C0u; break;
        case 0x29C0u:
            vm->cpu.ip = 0x29C0u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x29C1u; break;
        case 0x29C1u:
            vm->cpu.ip = 0x29C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29C2u; break;
        case 0x29C2u:
            vm->cpu.ip = 0x29C2u;
            vm->cpu.ax = (uint16_t)(0x0004u);
            pc = 0x29C5u; break;
        case 0x29C5u:
            vm->cpu.ip = 0x29C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29C6u; break;
        case 0x29C6u:
            vm->cpu.ip = 0x29C6u;
            st = pr_vm_call_far(vm, 0x29CBu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29CBu:
            vm->cpu.ip = 0x29CBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0004u))); }
            pc = 0x29CFu; break;
        case 0x29CFu:
            vm->cpu.ip = 0x29CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x70C7u))));
            pc = 0x29D2u; break;
        case 0x29D2u:
            vm->cpu.ip = 0x29D2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x29D5u; break;
        case 0x29D5u:
            vm->cpu.ip = 0x29D5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x29ABu : 0x29D7u; break;
        case 0x29D7u:
            vm->cpu.ip = 0x29D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x29DAu; break;
        case 0x29DAu:
            vm->cpu.ip = 0x29DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x29DBu; break;
        case 0x29DBu:
            vm->cpu.ip = 0x29DBu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x29DEu; break;
        case 0x29DEu:
            vm->cpu.ip = 0x29DEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x29E0u; break;
        case 0x29E0u:
            vm->cpu.ip = 0x29E0u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x29E4u; break;
        case 0x29E4u:
            vm->cpu.ip = 0x29E4u;
            pc = pr_cc_be(&vm->cpu) ? 0x29F3u : 0x29E6u; break;
        case 0x29E6u:
            vm->cpu.ip = 0x29E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x29E9u; break;
        case 0x29E9u:
            vm->cpu.ip = 0x29E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x29EAu; break;
        case 0x29EAu:
            vm->cpu.ip = 0x29EAu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u)));
            pc = 0x29EDu; break;
        case 0x29EDu:
            vm->cpu.ip = 0x29EDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x29EFu; break;
        case 0x29EFu:
            vm->cpu.ip = 0x29EFu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u), (uint16_t)(vm->cpu.ax));
            pc = 0x29F3u; break;
        case 0x29F3u:
            vm->cpu.ip = 0x29F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x29F6u; break;
        case 0x29F6u:
            vm->cpu.ip = 0x29F6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x29F9u; break;
        case 0x29F9u:
            vm->cpu.ip = 0x29F9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE2u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x29FCu; break;
        case 0x29FCu:
            vm->cpu.ip = 0x29FCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x29FFu; break;
        case 0x29FFu:
            vm->cpu.ip = 0x29FFu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x2A02u; break;
        case 0x2A02u:
            vm->cpu.ip = 0x2A02u;
            pc = pr_cc_e(&vm->cpu) ? 0x2A07u : 0x2A04u; break;
        case 0x2A04u:
            vm->cpu.ip = 0x2A04u;
            pc = 0x2962u; break;
        case 0x2A07u:
            vm->cpu.ip = 0x2A07u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2A09u; break;
        case 0x2A09u:
            vm->cpu.ip = 0x2A09u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2A0Au; break;
        case 0x2A0Au:
            vm->cpu.ip = 0x2A0Au;
            pr_vm_retf(vm, 0x0012u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0464_2632(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0464u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0464_2632(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
