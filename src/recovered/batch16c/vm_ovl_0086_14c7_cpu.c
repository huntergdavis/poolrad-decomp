#include "poolrad/batch16c_vm.h"

/* OVL_0086_14C7: canonical_seg=0x0086 entry=0x14C7 reachable_end=0x150E (71 code B, 84 bound B) */
pr_vm_status pr_vm_body_ovl_0086_14c7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x14C7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x14C7u:
            vm->cpu.ip = 0x14C7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x14C8u; break;
        case 0x14C8u:
            vm->cpu.ip = 0x14C8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x14CAu; break;
        case 0x14CAu:
            vm->cpu.ip = 0x14CAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x14CDu; break;
        case 0x14CDu:
            vm->cpu.ip = 0x14CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x14D0u; break;
        case 0x14D0u:
            vm->cpu.ip = 0x14D0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14D1u; break;
        case 0x14D1u:
            vm->cpu.ip = 0x14D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x14D3u; break;
        case 0x14D3u:
            vm->cpu.ip = 0x14D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14D4u; break;
        case 0x14D4u:
            vm->cpu.ip = 0x14D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x14D6u; break;
        case 0x14D6u:
            vm->cpu.ip = 0x14D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14D7u; break;
        case 0x14D7u:
            vm->cpu.ip = 0x14D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x14DAu; break;
        case 0x14DAu:
            vm->cpu.ip = 0x14DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14DBu; break;
        case 0x14DBu:
            vm->cpu.ip = 0x14DBu;
            st = pr_vm_call_far(vm, 0x14E0u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14E0u:
            vm->cpu.ip = 0x14E0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14E2u; break;
        case 0x14E2u:
            vm->cpu.ip = 0x14E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14E3u; break;
        case 0x14E3u:
            vm->cpu.ip = 0x14E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x14E5u; break;
        case 0x14E5u:
            vm->cpu.ip = 0x14E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14E6u; break;
        case 0x14E6u:
            vm->cpu.ip = 0x14E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x14E8u; break;
        case 0x14E8u:
            vm->cpu.ip = 0x14E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14E9u; break;
        case 0x14E9u:
            vm->cpu.ip = 0x14E9u;
            st = pr_vm_call_far(vm, 0x14EEu, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14EEu:
            vm->cpu.ip = 0x14EEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14F0u; break;
        case 0x14F0u:
            vm->cpu.ip = 0x14F0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.dx = (uint16_t)(_v); }
            pc = 0x14F1u; break;
        case 0x14F1u:
            vm->cpu.ip = 0x14F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x14F3u; break;
        case 0x14F3u:
            vm->cpu.ip = 0x14F3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14F4u; break;
        case 0x14F4u:
            vm->cpu.ip = 0x14F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x14F6u; break;
        case 0x14F6u:
            vm->cpu.ip = 0x14F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14F7u; break;
        case 0x14F7u:
            vm->cpu.ip = 0x14F7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x14FAu; break;
        case 0x14FAu:
            vm->cpu.ip = 0x14FAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x14FBu; break;
        case 0x14FBu:
            vm->cpu.ip = 0x14FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14FCu; break;
        case 0x14FCu:
            vm->cpu.ip = 0x14FCu;
            vm->cpu.di = (uint16_t)(0x14C6u);
            pc = 0x14FFu; break;
        case 0x14FFu:
            vm->cpu.ip = 0x14FFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1500u; break;
        case 0x1500u:
            vm->cpu.ip = 0x1500u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1501u; break;
        case 0x1501u:
            vm->cpu.ip = 0x1501u;
            st = pr_vm_call_far(vm, 0x1506u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1506u:
            vm->cpu.ip = 0x1506u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1507u; break;
        case 0x1507u:
            vm->cpu.ip = 0x1507u;
            st = pr_vm_call_near(vm, 0x150Au, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x150Au:
            vm->cpu.ip = 0x150Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x150Cu; break;
        case 0x150Cu:
            vm->cpu.ip = 0x150Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x150Du; break;
        case 0x150Du:
            vm->cpu.ip = 0x150Du;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_14c7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_14c7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
