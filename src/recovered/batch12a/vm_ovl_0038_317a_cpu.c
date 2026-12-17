#include "poolrad/batch12a_vm.h"

/* OVL_0038_317A: canonical_seg=0x0038 entry=0x317A reachable_end=0x319B (33 code B, 33 bound B) */
pr_vm_status pr_vm_body_ovl_0038_317a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x317Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x317Au:
            vm->cpu.ip = 0x317Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x317Bu; break;
        case 0x317Bu:
            vm->cpu.ip = 0x317Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x317Du; break;
        case 0x317Du:
            vm->cpu.ip = 0x317Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3181u; break;
        case 0x3181u:
            vm->cpu.ip = 0x3181u;
            pc = pr_cc_e(&vm->cpu) ? 0x3197u : 0x3183u; break;
        case 0x3183u:
            vm->cpu.ip = 0x3183u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3186u; break;
        case 0x3186u:
            vm->cpu.ip = 0x3186u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3189u; break;
        case 0x3189u:
            vm->cpu.ip = 0x3189u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x318Bu; break;
        case 0x318Bu:
            vm->cpu.ip = 0x318Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x318Cu; break;
        case 0x318Cu:
            vm->cpu.ip = 0x318Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x318Eu; break;
        case 0x318Eu:
            vm->cpu.ip = 0x318Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x3190u; break;
        case 0x3190u:
            vm->cpu.ip = 0x3190u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x3191u; break;
        case 0x3191u:
            vm->cpu.ip = 0x3191u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3192u; break;
        case 0x3192u:
            vm->cpu.ip = 0x3192u;
            st = pr_vm_call_far(vm, 0x3197u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3197u:
            vm->cpu.ip = 0x3197u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3198u; break;
        case 0x3198u:
            vm->cpu.ip = 0x3198u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_317a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_317a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
