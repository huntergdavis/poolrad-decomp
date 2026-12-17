#include "poolrad/batch16c_vm.h"

/* OVL_0086_1A16: canonical_seg=0x0086 entry=0x1A16 reachable_end=0x1A43 (45 code B, 57 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1a16(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1A16u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1A16u:
            vm->cpu.ip = 0x1A16u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1A17u; break;
        case 0x1A17u:
            vm->cpu.ip = 0x1A17u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1A19u; break;
        case 0x1A19u:
            vm->cpu.ip = 0x1A19u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x1A1Cu; break;
        case 0x1A1Cu:
            vm->cpu.ip = 0x1A1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1A1Fu; break;
        case 0x1A1Fu:
            vm->cpu.ip = 0x1A1Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A20u; break;
        case 0x1A20u:
            vm->cpu.ip = 0x1A20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A22u; break;
        case 0x1A22u:
            vm->cpu.ip = 0x1A22u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A23u; break;
        case 0x1A23u:
            vm->cpu.ip = 0x1A23u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A25u; break;
        case 0x1A25u:
            vm->cpu.ip = 0x1A25u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A26u; break;
        case 0x1A26u:
            vm->cpu.ip = 0x1A26u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A28u; break;
        case 0x1A28u:
            vm->cpu.ip = 0x1A28u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A29u; break;
        case 0x1A29u:
            vm->cpu.ip = 0x1A29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A2Bu; break;
        case 0x1A2Bu:
            vm->cpu.ip = 0x1A2Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A2Cu; break;
        case 0x1A2Cu:
            vm->cpu.ip = 0x1A2Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x1A2Fu; break;
        case 0x1A2Fu:
            vm->cpu.ip = 0x1A2Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A30u; break;
        case 0x1A30u:
            vm->cpu.ip = 0x1A30u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A31u; break;
        case 0x1A31u:
            vm->cpu.ip = 0x1A31u;
            vm->cpu.di = (uint16_t)(0x1A09u);
            pc = 0x1A34u; break;
        case 0x1A34u:
            vm->cpu.ip = 0x1A34u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A35u; break;
        case 0x1A35u:
            vm->cpu.ip = 0x1A35u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A36u; break;
        case 0x1A36u:
            vm->cpu.ip = 0x1A36u;
            st = pr_vm_call_far(vm, 0x1A3Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A3Bu:
            vm->cpu.ip = 0x1A3Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A3Cu; break;
        case 0x1A3Cu:
            vm->cpu.ip = 0x1A3Cu;
            st = pr_vm_call_near(vm, 0x1A3Fu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A3Fu:
            vm->cpu.ip = 0x1A3Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1A41u; break;
        case 0x1A41u:
            vm->cpu.ip = 0x1A41u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1A42u; break;
        case 0x1A42u:
            vm->cpu.ip = 0x1A42u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1a16(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1a16(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
