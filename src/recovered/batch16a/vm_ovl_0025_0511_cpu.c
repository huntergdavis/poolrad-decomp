#include "poolrad/batch16a_vm.h"

/* OVL_0025_0511: canonical_seg=0x0025 entry=0x0511 reachable_end=0x0544 (51 code B, 61 bound B) */
pr_vm_status pr_vm_body_ovl_0025_0511(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0511u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0512u; break;
        case 0x0512u:
            vm->cpu.ip = 0x0512u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0514u; break;
        case 0x0514u:
            vm->cpu.ip = 0x0514u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E1u), (uint8_t)(0x00u));
            pc = 0x0519u; break;
        case 0x0519u:
            vm->cpu.ip = 0x0519u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x051Cu; break;
        case 0x051Cu:
            vm->cpu.ip = 0x051Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x051Fu; break;
        case 0x051Fu:
            vm->cpu.ip = 0x051Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0522u; break;
        case 0x0522u:
            vm->cpu.ip = 0x0522u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49FEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0525u; break;
        case 0x0525u:
            vm->cpu.ip = 0x0525u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0529u; break;
        case 0x0529u:
            vm->cpu.ip = 0x0529u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x052Cu; break;
        case 0x052Cu:
            vm->cpu.ip = 0x052Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x052Du; break;
        case 0x052Du:
            vm->cpu.ip = 0x052Du;
            st = pr_vm_call_far(vm, 0x0532u, 0x03D0u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0532u:
            vm->cpu.ip = 0x0532u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0534u; break;
        case 0x0534u:
            vm->cpu.ip = 0x0534u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0537u; break;
        case 0x0537u:
            vm->cpu.ip = 0x0537u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0538u; break;
        case 0x0538u:
            vm->cpu.ip = 0x0538u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x053Au; break;
        case 0x053Au:
            vm->cpu.ip = 0x053Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x053Bu; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            st = pr_vm_call_far(vm, 0x0540u, 0x03D0u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0540u:
            vm->cpu.ip = 0x0540u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0541u; break;
        case 0x0541u:
            vm->cpu.ip = 0x0541u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0025_0511(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0025u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0025_0511(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
