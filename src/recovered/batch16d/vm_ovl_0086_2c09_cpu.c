#include "poolrad/batch16d_vm.h"

/* OVL_0086_2C09: canonical_seg=0x0086 entry=0x2C09 reachable_end=0x2C37 (46 code B, 58 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2c09(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2C09u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2C09u:
            vm->cpu.ip = 0x2C09u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2C0Au; break;
        case 0x2C0Au:
            vm->cpu.ip = 0x2C0Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2C0Cu; break;
        case 0x2C0Cu:
            vm->cpu.ip = 0x2C0Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x2C0Fu; break;
        case 0x2C0Fu:
            vm->cpu.ip = 0x2C0Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x2C11u; break;
        case 0x2C11u:
            vm->cpu.ip = 0x2C11u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C12u; break;
        case 0x2C12u:
            vm->cpu.ip = 0x2C12u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2C16u; break;
        case 0x2C16u:
            vm->cpu.ip = 0x2C16u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2C1Au; break;
        case 0x2C1Au:
            vm->cpu.ip = 0x2C1Au;
            st = pr_vm_call_far(vm, 0x2C1Fu, 0x00BAu, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C1Fu:
            vm->cpu.ip = 0x2C1Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C20u; break;
        case 0x2C20u:
            vm->cpu.ip = 0x2C20u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x2C23u; break;
        case 0x2C23u:
            vm->cpu.ip = 0x2C23u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2C24u; break;
        case 0x2C24u:
            vm->cpu.ip = 0x2C24u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2C25u; break;
        case 0x2C25u:
            vm->cpu.ip = 0x2C25u;
            vm->cpu.di = (uint16_t)(0x2BFFu);
            pc = 0x2C28u; break;
        case 0x2C28u:
            vm->cpu.ip = 0x2C28u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2C29u; break;
        case 0x2C29u:
            vm->cpu.ip = 0x2C29u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2C2Au; break;
        case 0x2C2Au:
            vm->cpu.ip = 0x2C2Au;
            st = pr_vm_call_far(vm, 0x2C2Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C2Fu:
            vm->cpu.ip = 0x2C2Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2C30u; break;
        case 0x2C30u:
            vm->cpu.ip = 0x2C30u;
            st = pr_vm_call_near(vm, 0x2C33u, 0x2764u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C33u:
            vm->cpu.ip = 0x2C33u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2C35u; break;
        case 0x2C35u:
            vm->cpu.ip = 0x2C35u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2C36u; break;
        case 0x2C36u:
            vm->cpu.ip = 0x2C36u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2c09(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2c09(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
