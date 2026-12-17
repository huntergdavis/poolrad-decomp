#include "poolrad/batch16b_vm.h"

/* OVL_0038_28BF: canonical_seg=0x0038 entry=0x28BF reachable_end=0x2901 (66 code B, 66 bound B) */
pr_vm_status pr_vm_body_ovl_0038_28bf(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x28BFu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x28BFu:
            vm->cpu.ip = 0x28BFu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x28C0u; break;
        case 0x28C0u:
            vm->cpu.ip = 0x28C0u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x28C2u; break;
        case 0x28C2u:
            vm->cpu.ip = 0x28C2u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Au));
            pc = 0x28C5u; break;
        case 0x28C5u:
            vm->cpu.ip = 0x28C5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x28C8u; break;
        case 0x28C8u:
            vm->cpu.ip = 0x28C8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x00u));
            pc = 0x28CDu; break;
        case 0x28CDu:
            vm->cpu.ip = 0x28CDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x28D0u; break;
        case 0x28D0u:
            vm->cpu.ip = 0x28D0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x28D3u; break;
        case 0x28D3u:
            vm->cpu.ip = 0x28D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x28D5u; break;
        case 0x28D5u:
            vm->cpu.ip = 0x28D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x28D6u; break;
        case 0x28D6u:
            vm->cpu.ip = 0x28D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x28D8u; break;
        case 0x28D8u:
            vm->cpu.ip = 0x28D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x28D9u; break;
        case 0x28D9u:
            vm->cpu.ip = 0x28D9u;
            st = pr_vm_call_far(vm, 0x28DEu, 0x03E0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28DEu:
            vm->cpu.ip = 0x28DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x28E1u; break;
        case 0x28E1u:
            vm->cpu.ip = 0x28E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x28E4u; break;
        case 0x28E4u:
            vm->cpu.ip = 0x28E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x28E6u; break;
        case 0x28E6u:
            vm->cpu.ip = 0x28E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x28E7u; break;
        case 0x28E7u:
            vm->cpu.ip = 0x28E7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE6u));
            pc = 0x28EAu; break;
        case 0x28EAu:
            vm->cpu.ip = 0x28EAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x28EBu; break;
        case 0x28EBu:
            vm->cpu.ip = 0x28EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x28ECu; break;
        case 0x28ECu:
            vm->cpu.ip = 0x28ECu;
            vm->cpu.di = (uint16_t)(0x28A5u);
            pc = 0x28EFu; break;
        case 0x28EFu:
            vm->cpu.ip = 0x28EFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x28F0u; break;
        case 0x28F0u:
            vm->cpu.ip = 0x28F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x28F1u; break;
        case 0x28F1u:
            vm->cpu.ip = 0x28F1u;
            st = pr_vm_call_far(vm, 0x28F6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28F6u:
            vm->cpu.ip = 0x28F6u;
            st = pr_vm_call_far(vm, 0x28FBu, 0x00B0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28FBu:
            vm->cpu.ip = 0x28FBu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x28FDu; break;
        case 0x28FDu:
            vm->cpu.ip = 0x28FDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x28FEu; break;
        case 0x28FEu:
            vm->cpu.ip = 0x28FEu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_28bf(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_28bf(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
