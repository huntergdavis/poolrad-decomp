#include "poolrad/batch16c_vm.h"

/* OVL_0086_19C3: canonical_seg=0x0086 entry=0x19C3 reachable_end=0x1A09 (70 code B, 83 bound B) */
pr_vm_status pr_vm_body_ovl_0086_19c3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x19C3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x19C3u:
            vm->cpu.ip = 0x19C3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x19C4u; break;
        case 0x19C4u:
            vm->cpu.ip = 0x19C4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x19C6u; break;
        case 0x19C6u:
            vm->cpu.ip = 0x19C6u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x19C9u; break;
        case 0x19C9u:
            vm->cpu.ip = 0x19C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x19CCu; break;
        case 0x19CCu:
            vm->cpu.ip = 0x19CCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19CDu; break;
        case 0x19CDu:
            vm->cpu.ip = 0x19CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19CFu; break;
        case 0x19CFu:
            vm->cpu.ip = 0x19CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19D0u; break;
        case 0x19D0u:
            vm->cpu.ip = 0x19D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x19D2u; break;
        case 0x19D2u:
            vm->cpu.ip = 0x19D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19D3u; break;
        case 0x19D3u:
            vm->cpu.ip = 0x19D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19D5u; break;
        case 0x19D5u:
            vm->cpu.ip = 0x19D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19D6u; break;
        case 0x19D6u:
            vm->cpu.ip = 0x19D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19D8u; break;
        case 0x19D8u:
            vm->cpu.ip = 0x19D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19D9u; break;
        case 0x19D9u:
            vm->cpu.ip = 0x19D9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x19DCu; break;
        case 0x19DCu:
            vm->cpu.ip = 0x19DCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x19DDu; break;
        case 0x19DDu:
            vm->cpu.ip = 0x19DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19DEu; break;
        case 0x19DEu:
            vm->cpu.ip = 0x19DEu;
            vm->cpu.di = (uint16_t)(0x19C2u);
            pc = 0x19E1u; break;
        case 0x19E1u:
            vm->cpu.ip = 0x19E1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19E2u; break;
        case 0x19E2u:
            vm->cpu.ip = 0x19E2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19E3u; break;
        case 0x19E3u:
            vm->cpu.ip = 0x19E3u;
            st = pr_vm_call_far(vm, 0x19E8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19E8u:
            vm->cpu.ip = 0x19E8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19E9u; break;
        case 0x19E9u:
            vm->cpu.ip = 0x19E9u;
            st = pr_vm_call_near(vm, 0x19ECu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19ECu:
            vm->cpu.ip = 0x19ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x19EEu; break;
        case 0x19EEu:
            vm->cpu.ip = 0x19EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19EFu; break;
        case 0x19EFu:
            vm->cpu.ip = 0x19EFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x19F3u; break;
        case 0x19F3u:
            vm->cpu.ip = 0x19F3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x19F7u; break;
        case 0x19F7u:
            vm->cpu.ip = 0x19F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x19F9u; break;
        case 0x19F9u:
            vm->cpu.ip = 0x19F9u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x19FBu; break;
        case 0x19FBu:
            vm->cpu.ip = 0x19FBu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x19FCu; break;
        case 0x19FCu:
            vm->cpu.ip = 0x19FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19FDu; break;
        case 0x19FDu:
            vm->cpu.ip = 0x19FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x19FFu; break;
        case 0x19FFu:
            vm->cpu.ip = 0x19FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A00u; break;
        case 0x1A00u:
            vm->cpu.ip = 0x1A00u;
            st = pr_vm_call_far(vm, 0x1A05u, 0x00B0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A05u:
            vm->cpu.ip = 0x1A05u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1A07u; break;
        case 0x1A07u:
            vm->cpu.ip = 0x1A07u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1A08u; break;
        case 0x1A08u:
            vm->cpu.ip = 0x1A08u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_19c3(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_19c3(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
