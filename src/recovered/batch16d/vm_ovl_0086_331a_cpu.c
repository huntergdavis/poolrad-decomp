#include "poolrad/batch16d_vm.h"

/* OVL_0086_331A: canonical_seg=0x0086 entry=0x331A reachable_end=0x3413 (249 code B, 249 bound B) */
pr_vm_status pr_vm_body_ovl_0086_331a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x331Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x331Au:
            vm->cpu.ip = 0x331Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x331Bu; break;
        case 0x331Bu:
            vm->cpu.ip = 0x331Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x331Du; break;
        case 0x331Du:
            vm->cpu.ip = 0x331Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x012Au));
            pc = 0x3321u; break;
        case 0x3321u:
            vm->cpu.ip = 0x3321u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x3324u; break;
        case 0x3324u:
            vm->cpu.ip = 0x3324u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3325u; break;
        case 0x3325u:
            vm->cpu.ip = 0x3325u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3326u; break;
        case 0x3326u:
            vm->cpu.ip = 0x3326u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x3329u; break;
        case 0x3329u:
            vm->cpu.ip = 0x3329u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x332Au; break;
        case 0x332Au:
            vm->cpu.ip = 0x332Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x332Bu; break;
        case 0x332Bu:
            vm->cpu.ip = 0x332Bu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x332Eu; break;
        case 0x332Eu:
            vm->cpu.ip = 0x332Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x332Fu; break;
        case 0x332Fu:
            vm->cpu.ip = 0x332Fu;
            st = pr_vm_call_far(vm, 0x3334u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3334u:
            vm->cpu.ip = 0x3334u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x3339u; break;
        case 0x3339u:
            vm->cpu.ip = 0x3339u;
            pc = pr_cc_ne(&vm->cpu) ? 0x33A3u : 0x333Bu; break;
        case 0x333Bu:
            vm->cpu.ip = 0x333Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x333Eu; break;
        case 0x333Eu:
            vm->cpu.ip = 0x333Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3341u; break;
        case 0x3341u:
            vm->cpu.ip = 0x3341u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC9u));
            pc = 0x3344u; break;
        case 0x3344u:
            vm->cpu.ip = 0x3344u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3345u; break;
        case 0x3345u:
            vm->cpu.ip = 0x3345u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3346u; break;
        case 0x3346u:
            vm->cpu.ip = 0x3346u;
            vm->cpu.di = (uint16_t)(0x3305u);
            pc = 0x3349u; break;
        case 0x3349u:
            vm->cpu.ip = 0x3349u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x334Au; break;
        case 0x334Au:
            vm->cpu.ip = 0x334Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x334Bu; break;
        case 0x334Bu:
            vm->cpu.ip = 0x334Bu;
            st = pr_vm_call_far(vm, 0x3350u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3350u:
            vm->cpu.ip = 0x3350u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3352u; break;
        case 0x3352u:
            vm->cpu.ip = 0x3352u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3353u; break;
        case 0x3353u:
            vm->cpu.ip = 0x3353u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3355u; break;
        case 0x3355u:
            vm->cpu.ip = 0x3355u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3356u; break;
        case 0x3356u:
            vm->cpu.ip = 0x3356u;
            st = pr_vm_call_far(vm, 0x335Bu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x335Bu:
            vm->cpu.ip = 0x335Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x335Du; break;
        case 0x335Du:
            vm->cpu.ip = 0x335Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x335Eu; break;
        case 0x335Eu:
            vm->cpu.ip = 0x335Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x3360u; break;
        case 0x3360u:
            vm->cpu.ip = 0x3360u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3361u; break;
        case 0x3361u:
            vm->cpu.ip = 0x3361u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x3363u; break;
        case 0x3363u:
            vm->cpu.ip = 0x3363u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3364u; break;
        case 0x3364u:
            vm->cpu.ip = 0x3364u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x3366u; break;
        case 0x3366u:
            vm->cpu.ip = 0x3366u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3367u; break;
        case 0x3367u:
            vm->cpu.ip = 0x3367u;
            st = pr_vm_call_far(vm, 0x336Cu, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x336Cu:
            vm->cpu.ip = 0x336Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x336Eu; break;
        case 0x336Eu:
            vm->cpu.ip = 0x336Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x336Fu; break;
        case 0x336Fu:
            vm->cpu.ip = 0x336Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x3371u; break;
        case 0x3371u:
            vm->cpu.ip = 0x3371u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3372u; break;
        case 0x3372u:
            vm->cpu.ip = 0x3372u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3374u; break;
        case 0x3374u:
            vm->cpu.ip = 0x3374u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3375u; break;
        case 0x3375u:
            vm->cpu.ip = 0x3375u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED7u));
            pc = 0x3379u; break;
        case 0x3379u:
            vm->cpu.ip = 0x3379u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x337Au; break;
        case 0x337Au:
            vm->cpu.ip = 0x337Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x337Bu; break;
        case 0x337Bu:
            vm->cpu.ip = 0x337Bu;
            vm->cpu.di = (uint16_t)(0x3313u);
            pc = 0x337Eu; break;
        case 0x337Eu:
            vm->cpu.ip = 0x337Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x337Fu; break;
        case 0x337Fu:
            vm->cpu.ip = 0x337Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3380u; break;
        case 0x3380u:
            vm->cpu.ip = 0x3380u;
            st = pr_vm_call_far(vm, 0x3385u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3385u:
            vm->cpu.ip = 0x3385u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x3388u; break;
        case 0x3388u:
            vm->cpu.ip = 0x3388u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x338Au; break;
        case 0x338Au:
            vm->cpu.ip = 0x338Au;
            vm->cpu.dx = (uint16_t)(0x0029u);
            pc = 0x338Du; break;
        case 0x338Du:
            vm->cpu.ip = 0x338Du;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x338Fu; break;
        case 0x338Fu:
            vm->cpu.ip = 0x338Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x3391u; break;
        case 0x3391u:
            vm->cpu.ip = 0x3391u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x28E9u));
            pc = 0x3395u; break;
        case 0x3395u:
            vm->cpu.ip = 0x3395u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x3396u; break;
        case 0x3396u:
            vm->cpu.ip = 0x3396u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3397u; break;
        case 0x3397u:
            vm->cpu.ip = 0x3397u;
            st = pr_vm_call_far(vm, 0x339Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x339Cu:
            vm->cpu.ip = 0x339Cu;
            st = pr_vm_call_far(vm, 0x33A1u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x33A1u:
            vm->cpu.ip = 0x33A1u;
            pc = 0x340Du; break;
        case 0x33A3u:
            vm->cpu.ip = 0x33A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x33A5u; break;
        case 0x33A5u:
            vm->cpu.ip = 0x33A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33A6u; break;
        case 0x33A6u:
            vm->cpu.ip = 0x33A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x33A8u; break;
        case 0x33A8u:
            vm->cpu.ip = 0x33A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33A9u; break;
        case 0x33A9u:
            vm->cpu.ip = 0x33A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x33ABu; break;
        case 0x33ABu:
            vm->cpu.ip = 0x33ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33ACu; break;
        case 0x33ACu:
            vm->cpu.ip = 0x33ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x33AEu; break;
        case 0x33AEu:
            vm->cpu.ip = 0x33AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33AFu; break;
        case 0x33AFu:
            vm->cpu.ip = 0x33AFu;
            st = pr_vm_call_far(vm, 0x33B4u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x33B4u:
            vm->cpu.ip = 0x33B4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x33B7u; break;
        case 0x33B7u:
            vm->cpu.ip = 0x33B7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x33BAu; break;
        case 0x33BAu:
            vm->cpu.ip = 0x33BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x33BCu; break;
        case 0x33BCu:
            vm->cpu.ip = 0x33BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33BDu; break;
        case 0x33BDu:
            vm->cpu.ip = 0x33BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x33BFu; break;
        case 0x33BFu:
            vm->cpu.ip = 0x33BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33C0u; break;
        case 0x33C0u:
            vm->cpu.ip = 0x33C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x33C2u; break;
        case 0x33C2u:
            vm->cpu.ip = 0x33C2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33C3u; break;
        case 0x33C3u:
            vm->cpu.ip = 0x33C3u;
            st = pr_vm_call_far(vm, 0x33C8u, 0x00BAu, 0x1816u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x33C8u:
            vm->cpu.ip = 0x33C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x33CBu; break;
        case 0x33CBu:
            vm->cpu.ip = 0x33CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x33CEu; break;
        case 0x33CEu:
            vm->cpu.ip = 0x33CEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x33D0u; break;
        case 0x33D0u:
            vm->cpu.ip = 0x33D0u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x33D1u; break;
        case 0x33D1u:
            vm->cpu.ip = 0x33D1u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x33D2u; break;
        case 0x33D2u:
            vm->cpu.ip = 0x33D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33D3u; break;
        case 0x33D3u:
            vm->cpu.ip = 0x33D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x33D5u; break;
        case 0x33D5u:
            vm->cpu.ip = 0x33D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33D6u; break;
        case 0x33D6u:
            vm->cpu.ip = 0x33D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x33D8u; break;
        case 0x33D8u:
            vm->cpu.ip = 0x33D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33D9u; break;
        case 0x33D9u:
            vm->cpu.ip = 0x33D9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x33DCu; break;
        case 0x33DCu:
            vm->cpu.ip = 0x33DCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x33DDu; break;
        case 0x33DDu:
            vm->cpu.ip = 0x33DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x33DEu; break;
        case 0x33DEu:
            vm->cpu.ip = 0x33DEu;
            st = pr_vm_call_far(vm, 0x33E3u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x33E3u:
            vm->cpu.ip = 0x33E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x33E5u; break;
        case 0x33E5u:
            vm->cpu.ip = 0x33E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33E6u; break;
        case 0x33E6u:
            vm->cpu.ip = 0x33E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x33E8u; break;
        case 0x33E8u:
            vm->cpu.ip = 0x33E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33E9u; break;
        case 0x33E9u:
            vm->cpu.ip = 0x33E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x33EBu; break;
        case 0x33EBu:
            vm->cpu.ip = 0x33EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x33ECu; break;
        case 0x33ECu:
            vm->cpu.ip = 0x33ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x33EFu; break;
        case 0x33EFu:
            vm->cpu.ip = 0x33EFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x33F1u; break;
        case 0x33F1u:
            vm->cpu.ip = 0x33F1u;
            vm->cpu.dx = (uint16_t)(0x0029u);
            pc = 0x33F4u; break;
        case 0x33F4u:
            vm->cpu.ip = 0x33F4u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x33F6u; break;
        case 0x33F6u:
            vm->cpu.ip = 0x33F6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x33F8u; break;
        case 0x33F8u:
            vm->cpu.ip = 0x33F8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x28E9u));
            pc = 0x33FCu; break;
        case 0x33FCu:
            vm->cpu.ip = 0x33FCu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x33FDu; break;
        case 0x33FDu:
            vm->cpu.ip = 0x33FDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x33FEu; break;
        case 0x33FEu:
            vm->cpu.ip = 0x33FEu;
            st = pr_vm_call_far(vm, 0x3403u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3403u:
            vm->cpu.ip = 0x3403u;
            st = pr_vm_call_far(vm, 0x3408u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3408u:
            vm->cpu.ip = 0x3408u;
            st = pr_vm_call_far(vm, 0x340Du, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x340Du:
            vm->cpu.ip = 0x340Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x340Fu; break;
        case 0x340Fu:
            vm->cpu.ip = 0x340Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3410u; break;
        case 0x3410u:
            vm->cpu.ip = 0x3410u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_331a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_331a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
