#include "poolrad/recovered/batch4a_vm.h"

/* OVL_03B9_0000: canonical_seg=0x03B9 entry=0x0000 reachable_end=0x0050 (80 code B, 80 bound B) */
pr_vm_status pr_vm_body_ovl_03b9_0000(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0000u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0000u:
            vm->cpu.ip = 0x0000u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0001u; break;
        case 0x0001u:
            vm->cpu.ip = 0x0001u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0003u; break;
        case 0x0003u:
            vm->cpu.ip = 0x0003u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0006u; break;
        case 0x0006u:
            vm->cpu.ip = 0x0006u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0009u; break;
        case 0x0009u:
            vm->cpu.ip = 0x0009u;
            pc = pr_cc_e(&vm->cpu) ? 0x004Cu : 0x000Bu; break;
        case 0x000Bu:
            vm->cpu.ip = 0x000Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x000Fu; break;
        case 0x000Fu:
            vm->cpu.ip = 0x000Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x003Bu : 0x0011u; break;
        case 0x0011u:
            vm->cpu.ip = 0x0011u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0014u; break;
        case 0x0014u:
            vm->cpu.ip = 0x0014u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0015u; break;
        case 0x0015u:
            vm->cpu.ip = 0x0015u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0016u; break;
        case 0x0016u:
            vm->cpu.ip = 0x0016u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0019u; break;
        case 0x0019u:
            vm->cpu.ip = 0x0019u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x001Au; break;
        case 0x001Au:
            vm->cpu.ip = 0x001Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x001Bu; break;
        case 0x001Bu:
            vm->cpu.ip = 0x001Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x001Du; break;
        case 0x001Du:
            vm->cpu.ip = 0x001Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x001Eu; break;
        case 0x001Eu:
            vm->cpu.ip = 0x001Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0020u; break;
        case 0x0020u:
            vm->cpu.ip = 0x0020u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0021u; break;
        case 0x0021u:
            vm->cpu.ip = 0x0021u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0024u; break;
        case 0x0024u:
            vm->cpu.ip = 0x0024u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0027u; break;
        case 0x0027u:
            vm->cpu.ip = 0x0027u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x002Bu; break;
        case 0x002Bu:
            vm->cpu.ip = 0x002Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            st = pr_vm_call_far(vm, 0x0034u, 0x0464u, 0x0D71u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0034u:
            vm->cpu.ip = 0x0034u;
            st = pr_vm_call_far(vm, 0x0039u, 0x0464u, 0x1B52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0039u:
            vm->cpu.ip = 0x0039u;
            pc = 0x004Cu; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x003Eu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0041u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0044u; break;
        case 0x0044u:
            vm->cpu.ip = 0x0044u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0047u; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            st = pr_vm_call_far(vm, 0x004Cu, 0x0464u, 0x1951u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x004Du; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b9_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B9u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b9_0000(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
