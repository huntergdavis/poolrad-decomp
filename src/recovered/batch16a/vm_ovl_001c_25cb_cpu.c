#include "poolrad/batch16a_vm.h"

/* OVL_001C_25CB: canonical_seg=0x001C entry=0x25CB reachable_end=0x266A (159 code B, 159 bound B) */
pr_vm_status pr_vm_body_ovl_001c_25cb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x25CBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x25CBu:
            vm->cpu.ip = 0x25CBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x25CCu; break;
        case 0x25CCu:
            vm->cpu.ip = 0x25CCu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x25CEu; break;
        case 0x25CEu:
            vm->cpu.ip = 0x25CEu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x012Eu));
            pc = 0x25D2u; break;
        case 0x25D2u:
            vm->cpu.ip = 0x25D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x25D4u; break;
        case 0x25D4u:
            vm->cpu.ip = 0x25D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x25D5u; break;
        case 0x25D5u:
            vm->cpu.ip = 0x25D5u;
            st = pr_vm_call_far(vm, 0x25DAu, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25DAu:
            vm->cpu.ip = 0x25DAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x20u));
            pc = 0x25DEu; break;
        case 0x25DEu:
            vm->cpu.ip = 0x25DEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x25E2u; break;
        case 0x25E2u:
            vm->cpu.ip = 0x25E2u;
            pc = 0x25E7u; break;
        case 0x25E4u:
            vm->cpu.ip = 0x25E4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x25E7u; break;
        case 0x25E7u:
            vm->cpu.ip = 0x25E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x25EAu; break;
        case 0x25EAu:
            vm->cpu.ip = 0x25EAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x25ECu; break;
        case 0x25ECu:
            vm->cpu.ip = 0x25ECu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x25EDu; break;
        case 0x25EDu:
            vm->cpu.ip = 0x25EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x25EEu; break;
        case 0x25EEu:
            vm->cpu.ip = 0x25EEu;
            st = pr_vm_call_far(vm, 0x25F3u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25F3u:
            vm->cpu.ip = 0x25F3u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x25F5u; break;
        case 0x25F5u:
            vm->cpu.ip = 0x25F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x25F8u; break;
        case 0x25F8u:
            vm->cpu.ip = 0x25F8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x25FAu; break;
        case 0x25FAu:
            vm->cpu.ip = 0x25FAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x25FCu; break;
        case 0x25FCu:
            vm->cpu.ip = 0x25FCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF8u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x25FFu; break;
        case 0x25FFu:
            vm->cpu.ip = 0x25FFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x2603u; break;
        case 0x2603u:
            vm->cpu.ip = 0x2603u;
            pc = pr_cc_ne(&vm->cpu) ? 0x25E4u : 0x2605u; break;
        case 0x2605u:
            vm->cpu.ip = 0x2605u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF5u));
            pc = 0x2609u; break;
        case 0x2609u:
            vm->cpu.ip = 0x2609u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x260Au; break;
        case 0x260Au:
            vm->cpu.ip = 0x260Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x260Bu; break;
        case 0x260Bu:
            vm->cpu.ip = 0x260Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x260Eu; break;
        case 0x260Eu:
            vm->cpu.ip = 0x260Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x260Fu; break;
        case 0x260Fu:
            vm->cpu.ip = 0x260Fu;
            st = pr_vm_call_far(vm, 0x2614u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2614u:
            vm->cpu.ip = 0x2614u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED2u));
            pc = 0x2618u; break;
        case 0x2618u:
            vm->cpu.ip = 0x2618u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2619u; break;
        case 0x2619u:
            vm->cpu.ip = 0x2619u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x261Au; break;
        case 0x261Au:
            vm->cpu.ip = 0x261Au;
            vm->cpu.di = (uint16_t)(0x25A8u);
            pc = 0x261Du; break;
        case 0x261Du:
            vm->cpu.ip = 0x261Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x261Eu; break;
        case 0x261Eu:
            vm->cpu.ip = 0x261Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x261Fu; break;
        case 0x261Fu:
            vm->cpu.ip = 0x261Fu;
            st = pr_vm_call_far(vm, 0x2624u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2624u:
            vm->cpu.ip = 0x2624u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x2626u; break;
        case 0x2626u:
            vm->cpu.ip = 0x2626u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2627u; break;
        case 0x2627u:
            vm->cpu.ip = 0x2627u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2629u; break;
        case 0x2629u:
            vm->cpu.ip = 0x2629u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x262Au; break;
        case 0x262Au:
            vm->cpu.ip = 0x262Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x262Cu; break;
        case 0x262Cu:
            vm->cpu.ip = 0x262Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x262Du; break;
        case 0x262Du:
            vm->cpu.ip = 0x262Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x262Fu; break;
        case 0x262Fu:
            vm->cpu.ip = 0x262Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2630u; break;
        case 0x2630u:
            vm->cpu.ip = 0x2630u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2632u; break;
        case 0x2632u:
            vm->cpu.ip = 0x2632u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2633u; break;
        case 0x2633u:
            vm->cpu.ip = 0x2633u;
            st = pr_vm_call_far(vm, 0x2638u, 0x002Bu, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2638u:
            vm->cpu.ip = 0x2638u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x263Bu; break;
        case 0x263Bu:
            vm->cpu.ip = 0x263Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x708Bu))));
            pc = 0x263Eu; break;
        case 0x263Eu:
            vm->cpu.ip = 0x263Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x263Fu; break;
        case 0x263Fu:
            vm->cpu.ip = 0x263Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x704Bu))));
            pc = 0x2642u; break;
        case 0x2642u:
            vm->cpu.ip = 0x2642u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2643u; break;
        case 0x2643u:
            vm->cpu.ip = 0x2643u;
            st = pr_vm_call_far(vm, 0x2648u, 0x002Bu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2648u:
            vm->cpu.ip = 0x2648u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x264Bu; break;
        case 0x264Bu:
            vm->cpu.ip = 0x264Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x264Eu; break;
        case 0x264Eu:
            vm->cpu.ip = 0x264Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2650u; break;
        case 0x2650u:
            vm->cpu.ip = 0x2650u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2652u; break;
        case 0x2652u:
            vm->cpu.ip = 0x2652u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF8u))));
            pc = 0x2655u; break;
        case 0x2655u:
            vm->cpu.ip = 0x2655u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2658u; break;
        case 0x2658u:
            vm->cpu.ip = 0x2658u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x265Bu; break;
        case 0x265Bu:
            vm->cpu.ip = 0x265Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x265Eu; break;
        case 0x265Eu:
            vm->cpu.ip = 0x265Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2660u; break;
        case 0x2660u:
            vm->cpu.ip = 0x2660u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2661u; break;
        case 0x2661u:
            vm->cpu.ip = 0x2661u;
            st = pr_vm_call_far(vm, 0x2666u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2666u:
            vm->cpu.ip = 0x2666u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2668u; break;
        case 0x2668u:
            vm->cpu.ip = 0x2668u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2669u; break;
        case 0x2669u:
            vm->cpu.ip = 0x2669u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_25cb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_25cb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
