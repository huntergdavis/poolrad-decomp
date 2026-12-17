#include "poolrad/batch16b_vm.h"

/* OVL_0038_2610: canonical_seg=0x0038 entry=0x2610 reachable_end=0x264B (59 code B, 59 bound B) */
pr_vm_status pr_vm_body_ovl_0038_2610(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2610u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2610u:
            vm->cpu.ip = 0x2610u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2611u; break;
        case 0x2611u:
            vm->cpu.ip = 0x2611u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2613u; break;
        case 0x2613u:
            vm->cpu.ip = 0x2613u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x2616u; break;
        case 0x2616u:
            vm->cpu.ip = 0x2616u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2619u; break;
        case 0x2619u:
            vm->cpu.ip = 0x2619u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x00u));
            pc = 0x261Eu; break;
        case 0x261Eu:
            vm->cpu.ip = 0x261Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2621u; break;
        case 0x2621u:
            vm->cpu.ip = 0x2621u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2627u; break;
        case 0x2627u:
            vm->cpu.ip = 0x2627u;
            pc = pr_cc_e(&vm->cpu) ? 0x2645u : 0x2629u; break;
        case 0x2629u:
            vm->cpu.ip = 0x2629u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x262Cu; break;
        case 0x262Cu:
            vm->cpu.ip = 0x262Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x262Fu; break;
        case 0x262Fu:
            vm->cpu.ip = 0x262Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x2631u; break;
        case 0x2631u:
            vm->cpu.ip = 0x2631u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2632u; break;
        case 0x2632u:
            vm->cpu.ip = 0x2632u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x2635u; break;
        case 0x2635u:
            vm->cpu.ip = 0x2635u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2636u; break;
        case 0x2636u:
            vm->cpu.ip = 0x2636u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2637u; break;
        case 0x2637u:
            vm->cpu.ip = 0x2637u;
            vm->cpu.di = (uint16_t)(0x2605u);
            pc = 0x263Au; break;
        case 0x263Au:
            vm->cpu.ip = 0x263Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x263Bu; break;
        case 0x263Bu:
            vm->cpu.ip = 0x263Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x263Cu; break;
        case 0x263Cu:
            vm->cpu.ip = 0x263Cu;
            st = pr_vm_call_far(vm, 0x2641u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2641u:
            vm->cpu.ip = 0x2641u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2642u; break;
        case 0x2642u:
            vm->cpu.ip = 0x2642u;
            st = pr_vm_call_near(vm, 0x2645u, 0x0058u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2645u:
            vm->cpu.ip = 0x2645u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2647u; break;
        case 0x2647u:
            vm->cpu.ip = 0x2647u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2648u; break;
        case 0x2648u:
            vm->cpu.ip = 0x2648u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_2610(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_2610(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
