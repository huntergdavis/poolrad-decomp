#include "poolrad/batch16d_vm.h"

/* OVL_0086_30A2: canonical_seg=0x0086 entry=0x30A2 reachable_end=0x30CF (45 code B, 55 bound B) */
pr_vm_status pr_vm_body_ovl_0086_30a2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x30A2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x30A2u:
            vm->cpu.ip = 0x30A2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x30A3u; break;
        case 0x30A3u:
            vm->cpu.ip = 0x30A3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x30A5u; break;
        case 0x30A5u:
            vm->cpu.ip = 0x30A5u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x30A8u; break;
        case 0x30A8u:
            vm->cpu.ip = 0x30A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x30ABu; break;
        case 0x30ABu:
            vm->cpu.ip = 0x30ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30ACu; break;
        case 0x30ACu:
            vm->cpu.ip = 0x30ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x30AEu; break;
        case 0x30AEu:
            vm->cpu.ip = 0x30AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30AFu; break;
        case 0x30AFu:
            vm->cpu.ip = 0x30AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x30B1u; break;
        case 0x30B1u:
            vm->cpu.ip = 0x30B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30B2u; break;
        case 0x30B2u:
            vm->cpu.ip = 0x30B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x30B4u; break;
        case 0x30B4u:
            vm->cpu.ip = 0x30B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30B5u; break;
        case 0x30B5u:
            vm->cpu.ip = 0x30B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x30B7u; break;
        case 0x30B7u:
            vm->cpu.ip = 0x30B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x30B8u; break;
        case 0x30B8u:
            vm->cpu.ip = 0x30B8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x30BBu; break;
        case 0x30BBu:
            vm->cpu.ip = 0x30BBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x30BCu; break;
        case 0x30BCu:
            vm->cpu.ip = 0x30BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30BDu; break;
        case 0x30BDu:
            vm->cpu.ip = 0x30BDu;
            vm->cpu.di = (uint16_t)(0x3097u);
            pc = 0x30C0u; break;
        case 0x30C0u:
            vm->cpu.ip = 0x30C0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30C1u; break;
        case 0x30C1u:
            vm->cpu.ip = 0x30C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x30C2u; break;
        case 0x30C2u:
            vm->cpu.ip = 0x30C2u;
            st = pr_vm_call_far(vm, 0x30C7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30C7u:
            vm->cpu.ip = 0x30C7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x30C8u; break;
        case 0x30C8u:
            vm->cpu.ip = 0x30C8u;
            st = pr_vm_call_near(vm, 0x30CBu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30CBu:
            vm->cpu.ip = 0x30CBu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x30CDu; break;
        case 0x30CDu:
            vm->cpu.ip = 0x30CDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x30CEu; break;
        case 0x30CEu:
            vm->cpu.ip = 0x30CEu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_30a2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_30a2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
