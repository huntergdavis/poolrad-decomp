#include "poolrad/batch16d_vm.h"

/* OVL_0086_2892: canonical_seg=0x0086 entry=0x2892 reachable_end=0x28BC (42 code B, 42 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2892(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2892u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2892u:
            vm->cpu.ip = 0x2892u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2893u; break;
        case 0x2893u:
            vm->cpu.ip = 0x2893u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2895u; break;
        case 0x2895u:
            vm->cpu.ip = 0x2895u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x2898u; break;
        case 0x2898u:
            vm->cpu.ip = 0x2898u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Au));
            pc = 0x289Au; break;
        case 0x289Au:
            vm->cpu.ip = 0x289Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x289Bu; break;
        case 0x289Bu:
            vm->cpu.ip = 0x289Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x289Fu; break;
        case 0x289Fu:
            vm->cpu.ip = 0x289Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x28A4u; break;
        case 0x28A4u:
            vm->cpu.ip = 0x28A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x28A5u; break;
        case 0x28A5u:
            vm->cpu.ip = 0x28A5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x28A8u; break;
        case 0x28A8u:
            vm->cpu.ip = 0x28A8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x28A9u; break;
        case 0x28A9u:
            vm->cpu.ip = 0x28A9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x28AAu; break;
        case 0x28AAu:
            vm->cpu.ip = 0x28AAu;
            vm->cpu.di = (uint16_t)(0x2888u);
            pc = 0x28ADu; break;
        case 0x28ADu:
            vm->cpu.ip = 0x28ADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x28AEu; break;
        case 0x28AEu:
            vm->cpu.ip = 0x28AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x28AFu; break;
        case 0x28AFu:
            vm->cpu.ip = 0x28AFu;
            st = pr_vm_call_far(vm, 0x28B4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28B4u:
            vm->cpu.ip = 0x28B4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x28B5u; break;
        case 0x28B5u:
            vm->cpu.ip = 0x28B5u;
            st = pr_vm_call_near(vm, 0x28B8u, 0x2764u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28B8u:
            vm->cpu.ip = 0x28B8u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x28BAu; break;
        case 0x28BAu:
            vm->cpu.ip = 0x28BAu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x28BBu; break;
        case 0x28BBu:
            vm->cpu.ip = 0x28BBu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2892(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2892(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
