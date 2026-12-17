#include "poolrad/batch16b_vm.h"

/* OVL_0038_1A19: canonical_seg=0x0038 entry=0x1A19 reachable_end=0x1A4C (51 code B, 51 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1a19(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1A19u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1A19u:
            vm->cpu.ip = 0x1A19u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1A1Au; break;
        case 0x1A1Au:
            vm->cpu.ip = 0x1A1Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1A1Cu; break;
        case 0x1A1Cu:
            vm->cpu.ip = 0x1A1Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x09u));
            pc = 0x1A21u; break;
        case 0x1A21u:
            vm->cpu.ip = 0x1A21u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1A24u; break;
        case 0x1A24u:
            vm->cpu.ip = 0x1A24u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1A29u; break;
        case 0x1A29u:
            vm->cpu.ip = 0x1A29u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x1A2Du; break;
        case 0x1A2Du:
            vm->cpu.ip = 0x1A2Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x1A31u; break;
        case 0x1A31u:
            vm->cpu.ip = 0x1A31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x1A33u; break;
        case 0x1A33u:
            vm->cpu.ip = 0x1A33u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A34u; break;
        case 0x1A34u:
            vm->cpu.ip = 0x1A34u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1A36u; break;
        case 0x1A36u:
            vm->cpu.ip = 0x1A36u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A37u; break;
        case 0x1A37u:
            vm->cpu.ip = 0x1A37u;
            st = pr_vm_call_far(vm, 0x1A3Cu, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A3Cu:
            vm->cpu.ip = 0x1A3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A3Du; break;
        case 0x1A3Du:
            vm->cpu.ip = 0x1A3Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A3Fu; break;
        case 0x1A3Fu:
            vm->cpu.ip = 0x1A3Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A40u; break;
        case 0x1A40u:
            vm->cpu.ip = 0x1A40u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A42u; break;
        case 0x1A42u:
            vm->cpu.ip = 0x1A42u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A43u; break;
        case 0x1A43u:
            vm->cpu.ip = 0x1A43u;
            st = pr_vm_call_far(vm, 0x1A48u, 0x00B0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A48u:
            vm->cpu.ip = 0x1A48u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1A49u; break;
        case 0x1A49u:
            vm->cpu.ip = 0x1A49u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1a19(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_1a19(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
