#include "poolrad/batch16b_vm.h"

/* OVL_0038_1A4C: canonical_seg=0x0038 entry=0x1A4C reachable_end=0x1A7F (51 code B, 94 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1a4c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1A4Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1A4Cu:
            vm->cpu.ip = 0x1A4Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1A4Du; break;
        case 0x1A4Du:
            vm->cpu.ip = 0x1A4Du;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1A4Fu; break;
        case 0x1A4Fu:
            vm->cpu.ip = 0x1A4Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x10u));
            pc = 0x1A54u; break;
        case 0x1A54u:
            vm->cpu.ip = 0x1A54u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1A57u; break;
        case 0x1A57u:
            vm->cpu.ip = 0x1A57u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1A5Cu; break;
        case 0x1A5Cu:
            vm->cpu.ip = 0x1A5Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x1A60u; break;
        case 0x1A60u:
            vm->cpu.ip = 0x1A60u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x1A64u; break;
        case 0x1A64u:
            vm->cpu.ip = 0x1A64u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1A66u; break;
        case 0x1A66u:
            vm->cpu.ip = 0x1A66u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A67u; break;
        case 0x1A67u:
            vm->cpu.ip = 0x1A67u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1A69u; break;
        case 0x1A69u:
            vm->cpu.ip = 0x1A69u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A6Au; break;
        case 0x1A6Au:
            vm->cpu.ip = 0x1A6Au;
            st = pr_vm_call_far(vm, 0x1A6Fu, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A6Fu:
            vm->cpu.ip = 0x1A6Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A70u; break;
        case 0x1A70u:
            vm->cpu.ip = 0x1A70u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A72u; break;
        case 0x1A72u:
            vm->cpu.ip = 0x1A72u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A73u; break;
        case 0x1A73u:
            vm->cpu.ip = 0x1A73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1A75u; break;
        case 0x1A75u:
            vm->cpu.ip = 0x1A75u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A76u; break;
        case 0x1A76u:
            vm->cpu.ip = 0x1A76u;
            st = pr_vm_call_far(vm, 0x1A7Bu, 0x00B0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A7Bu:
            vm->cpu.ip = 0x1A7Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1A7Cu; break;
        case 0x1A7Cu:
            vm->cpu.ip = 0x1A7Cu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1a4c(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_1a4c(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
