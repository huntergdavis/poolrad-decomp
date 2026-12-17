#include "poolrad/batch16b_vm.h"

/* OVL_0038_19D9: canonical_seg=0x0038 entry=0x19D9 reachable_end=0x1A19 (64 code B, 64 bound B) */
pr_vm_status pr_vm_body_ovl_0038_19d9(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x19D9u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x19D9u:
            vm->cpu.ip = 0x19D9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x19DAu; break;
        case 0x19DAu:
            vm->cpu.ip = 0x19DAu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x19DCu; break;
        case 0x19DCu:
            vm->cpu.ip = 0x19DCu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x19DFu; break;
        case 0x19DFu:
            vm->cpu.ip = 0x19DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x19E2u; break;
        case 0x19E2u:
            vm->cpu.ip = 0x19E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x19E5u; break;
        case 0x19E5u:
            vm->cpu.ip = 0x19E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x19E8u; break;
        case 0x19E8u:
            vm->cpu.ip = 0x19E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x19EDu; break;
        case 0x19EDu:
            vm->cpu.ip = 0x19EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19EEu; break;
        case 0x19EEu:
            vm->cpu.ip = 0x19EEu;
            st = pr_vm_call_far(vm, 0x19F3u, 0x00B0u, 0x008Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19F3u:
            vm->cpu.ip = 0x19F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x19F5u; break;
        case 0x19F5u:
            vm->cpu.ip = 0x19F5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A13u : 0x19F7u; break;
        case 0x19F7u:
            vm->cpu.ip = 0x19F7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x19FAu; break;
        case 0x19FAu:
            vm->cpu.ip = 0x19FAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x19FDu; break;
        case 0x19FDu:
            vm->cpu.ip = 0x19FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Eu));
            pc = 0x19FFu; break;
        case 0x19FFu:
            vm->cpu.ip = 0x19FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A00u; break;
        case 0x1A00u:
            vm->cpu.ip = 0x1A00u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1A03u; break;
        case 0x1A03u:
            vm->cpu.ip = 0x1A03u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x1A07u; break;
        case 0x1A07u:
            vm->cpu.ip = 0x1A07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A08u; break;
        case 0x1A08u:
            vm->cpu.ip = 0x1A08u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x1A0Bu; break;
        case 0x1A0Bu:
            vm->cpu.ip = 0x1A0Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A0Cu; break;
        case 0x1A0Cu:
            vm->cpu.ip = 0x1A0Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A0Du; break;
        case 0x1A0Du:
            vm->cpu.ip = 0x1A0Du;
            st = pr_vm_call_near(vm, 0x1A10u, 0x001Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A10u:
            vm->cpu.ip = 0x1A10u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1A13u; break;
        case 0x1A13u:
            vm->cpu.ip = 0x1A13u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1A15u; break;
        case 0x1A15u:
            vm->cpu.ip = 0x1A15u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1A16u; break;
        case 0x1A16u:
            vm->cpu.ip = 0x1A16u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_19d9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_19d9(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
