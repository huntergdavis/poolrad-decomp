#include "poolrad/batch16c_vm.h"

/* OVL_006C_33E7: canonical_seg=0x006C entry=0x33E7 reachable_end=0x34DF (248 code B, 248 bound B) */
pr_vm_status pr_vm_body_ovl_006c_33e7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x33E7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x33E7u:
            vm->cpu.ip = 0x33E7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x33E8u; break;
        case 0x33E8u:
            vm->cpu.ip = 0x33E8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x33EAu; break;
        case 0x33EAu:
            vm->cpu.ip = 0x33EAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0018u));
            pc = 0x33EDu; break;
        case 0x33EDu:
            vm->cpu.ip = 0x33EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x33F1u; break;
        case 0x33F1u:
            vm->cpu.ip = 0x33F1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.di));
            pc = 0x33F4u; break;
        case 0x33F4u:
            vm->cpu.ip = 0x33F4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.es));
            pc = 0x33F7u; break;
        case 0x33F7u:
            vm->cpu.ip = 0x33F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x33FAu; break;
        case 0x33FAu:
            vm->cpu.ip = 0x33FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BBu))));
            pc = 0x33FFu; break;
        case 0x33FFu:
            vm->cpu.ip = 0x33FFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3402u; break;
        case 0x3402u:
            vm->cpu.ip = 0x3402u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x3405u; break;
        case 0x3405u:
            vm->cpu.ip = 0x3405u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu))));
            pc = 0x340Au; break;
        case 0x340Au:
            vm->cpu.ip = 0x340Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x340Du; break;
        case 0x340Du:
            vm->cpu.ip = 0x340Du;
            st = pr_vm_call_far(vm, 0x3412u, 0x03D0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3412u:
            vm->cpu.ip = 0x3412u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x3415u; break;
        case 0x3415u:
            vm->cpu.ip = 0x3415u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3416u; break;
        case 0x3416u:
            vm->cpu.ip = 0x3416u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3417u; break;
        case 0x3417u:
            vm->cpu.ip = 0x3417u;
            vm->cpu.di = (uint16_t)(0x33D7u);
            pc = 0x341Au; break;
        case 0x341Au:
            vm->cpu.ip = 0x341Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x341Bu; break;
        case 0x341Bu:
            vm->cpu.ip = 0x341Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x341Cu; break;
        case 0x341Cu:
            vm->cpu.ip = 0x341Cu;
            st = pr_vm_call_far(vm, 0x3421u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3421u:
            vm->cpu.ip = 0x3421u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x3424u; break;
        case 0x3424u:
            vm->cpu.ip = 0x3424u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3425u; break;
        case 0x3425u:
            vm->cpu.ip = 0x3425u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3426u; break;
        case 0x3426u:
            vm->cpu.ip = 0x3426u;
            vm->cpu.di = (uint16_t)(0x33D8u);
            pc = 0x3429u; break;
        case 0x3429u:
            vm->cpu.ip = 0x3429u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x342Au; break;
        case 0x342Au:
            vm->cpu.ip = 0x342Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x342Bu; break;
        case 0x342Bu:
            vm->cpu.ip = 0x342Bu;
            st = pr_vm_call_far(vm, 0x3430u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3430u:
            vm->cpu.ip = 0x3430u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3432u; break;
        case 0x3432u:
            vm->cpu.ip = 0x3432u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3433u; break;
        case 0x3433u:
            vm->cpu.ip = 0x3433u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x3435u; break;
        case 0x3435u:
            vm->cpu.ip = 0x3435u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3436u; break;
        case 0x3436u:
            vm->cpu.ip = 0x3436u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3438u; break;
        case 0x3438u:
            vm->cpu.ip = 0x3438u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3439u; break;
        case 0x3439u:
            vm->cpu.ip = 0x3439u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x343Bu; break;
        case 0x343Bu:
            vm->cpu.ip = 0x343Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x343Cu; break;
        case 0x343Cu:
            vm->cpu.ip = 0x343Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x343Eu; break;
        case 0x343Eu:
            vm->cpu.ip = 0x343Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x343Fu; break;
        case 0x343Fu:
            vm->cpu.ip = 0x343Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x3442u; break;
        case 0x3442u:
            vm->cpu.ip = 0x3442u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3443u; break;
        case 0x3443u:
            vm->cpu.ip = 0x3443u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3444u; break;
        case 0x3444u:
            vm->cpu.ip = 0x3444u;
            st = pr_vm_call_far(vm, 0x3449u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3449u:
            vm->cpu.ip = 0x3449u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x344Cu; break;
        case 0x344Cu:
            vm->cpu.ip = 0x344Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3450u; break;
        case 0x3450u:
            vm->cpu.ip = 0x3450u;
            pc = pr_cc_ne(&vm->cpu) ? 0x34B7u : 0x3452u; break;
        case 0x3452u:
            vm->cpu.ip = 0x3452u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x3455u; break;
        case 0x3455u:
            vm->cpu.ip = 0x3455u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x3457u; break;
        case 0x3457u:
            vm->cpu.ip = 0x3457u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3479u : 0x3459u; break;
        case 0x3459u:
            vm->cpu.ip = 0x3459u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x345Cu; break;
        case 0x345Cu:
            vm->cpu.ip = 0x345Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Eu); }
            pc = 0x3462u; break;
        case 0x3462u:
            vm->cpu.ip = 0x3462u;
            pc = pr_cc_ae(&vm->cpu) ? 0x346Eu : 0x3464u; break;
        case 0x3464u:
            vm->cpu.ip = 0x3464u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x3467u; break;
        case 0x3467u:
            vm->cpu.ip = 0x3467u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x346Cu; break;
        case 0x346Cu:
            vm->cpu.ip = 0x346Cu;
            pc = 0x3477u; break;
        case 0x346Eu:
            vm->cpu.ip = 0x346Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x3471u; break;
        case 0x3471u:
            vm->cpu.ip = 0x3471u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BBu), (uint8_t)(0x01u));
            pc = 0x3477u; break;
        case 0x3477u:
            vm->cpu.ip = 0x3477u;
            pc = 0x34B7u; break;
        case 0x3479u:
            vm->cpu.ip = 0x3479u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x42u);
            pc = 0x347Bu; break;
        case 0x347Bu:
            vm->cpu.ip = 0x347Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x349Du : 0x347Du; break;
        case 0x347Du:
            vm->cpu.ip = 0x347Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x3480u; break;
        case 0x3480u:
            vm->cpu.ip = 0x3480u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Cu); }
            pc = 0x3486u; break;
        case 0x3486u:
            vm->cpu.ip = 0x3486u;
            pc = pr_cc_ae(&vm->cpu) ? 0x3492u : 0x3488u; break;
        case 0x3488u:
            vm->cpu.ip = 0x3488u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x348Bu; break;
        case 0x348Bu:
            vm->cpu.ip = 0x348Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x3490u; break;
        case 0x3490u:
            vm->cpu.ip = 0x3490u;
            pc = 0x349Bu; break;
        case 0x3492u:
            vm->cpu.ip = 0x3492u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x3495u; break;
        case 0x3495u:
            vm->cpu.ip = 0x3495u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu), (uint8_t)(0x01u));
            pc = 0x349Bu; break;
        case 0x349Bu:
            vm->cpu.ip = 0x349Bu;
            pc = 0x34B7u; break;
        case 0x349Du:
            vm->cpu.ip = 0x349Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x349Fu; break;
        case 0x349Fu:
            vm->cpu.ip = 0x349Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x34B7u : 0x34A1u; break;
        case 0x34A1u:
            vm->cpu.ip = 0x34A1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x34A4u; break;
        case 0x34A4u:
            vm->cpu.ip = 0x34A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BBu))));
            pc = 0x34A9u; break;
        case 0x34A9u:
            vm->cpu.ip = 0x34A9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x34ACu; break;
        case 0x34ACu:
            vm->cpu.ip = 0x34ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x34AFu; break;
        case 0x34AFu:
            vm->cpu.ip = 0x34AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu))));
            pc = 0x34B4u; break;
        case 0x34B4u:
            vm->cpu.ip = 0x34B4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x34B7u; break;
        case 0x34B7u:
            vm->cpu.ip = 0x34B7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x4Bu); }
            pc = 0x34BBu; break;
        case 0x34BBu:
            vm->cpu.ip = 0x34BBu;
            pc = pr_cc_e(&vm->cpu) ? 0x34C0u : 0x34BDu; break;
        case 0x34BDu:
            vm->cpu.ip = 0x34BDu;
            pc = 0x340Du; break;
        case 0x34C0u:
            vm->cpu.ip = 0x34C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x34C3u; break;
        case 0x34C3u:
            vm->cpu.ip = 0x34C3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x34C6u; break;
        case 0x34C6u:
            vm->cpu.ip = 0x34C6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x34CBu; break;
        case 0x34CBu:
            vm->cpu.ip = 0x34CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x34CEu; break;
        case 0x34CEu:
            vm->cpu.ip = 0x34CEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x34D1u; break;
        case 0x34D1u:
            vm->cpu.ip = 0x34D1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x34D6u; break;
        case 0x34D6u:
            vm->cpu.ip = 0x34D6u;
            st = pr_vm_call_far(vm, 0x34DBu, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x34DBu:
            vm->cpu.ip = 0x34DBu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x34DDu; break;
        case 0x34DDu:
            vm->cpu.ip = 0x34DDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x34DEu; break;
        case 0x34DEu:
            vm->cpu.ip = 0x34DEu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006c_33e7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006c_33e7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
