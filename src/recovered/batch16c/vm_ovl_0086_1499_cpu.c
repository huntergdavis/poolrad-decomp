#include "poolrad/batch16c_vm.h"

/* OVL_0086_1499: canonical_seg=0x0086 entry=0x1499 reachable_end=0x14C6 (45 code B, 46 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1499(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1499u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1499u:
            vm->cpu.ip = 0x1499u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x149Au; break;
        case 0x149Au:
            vm->cpu.ip = 0x149Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x149Cu; break;
        case 0x149Cu:
            vm->cpu.ip = 0x149Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x149Fu; break;
        case 0x149Fu:
            vm->cpu.ip = 0x149Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x14A2u; break;
        case 0x14A2u:
            vm->cpu.ip = 0x14A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14A3u; break;
        case 0x14A3u:
            vm->cpu.ip = 0x14A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x14A5u; break;
        case 0x14A5u:
            vm->cpu.ip = 0x14A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14A6u; break;
        case 0x14A6u:
            vm->cpu.ip = 0x14A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x14A8u; break;
        case 0x14A8u:
            vm->cpu.ip = 0x14A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14A9u; break;
        case 0x14A9u:
            vm->cpu.ip = 0x14A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x14ABu; break;
        case 0x14ABu:
            vm->cpu.ip = 0x14ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14ACu; break;
        case 0x14ACu:
            vm->cpu.ip = 0x14ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x14AEu; break;
        case 0x14AEu:
            vm->cpu.ip = 0x14AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14AFu; break;
        case 0x14AFu:
            vm->cpu.ip = 0x14AFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x14B2u; break;
        case 0x14B2u:
            vm->cpu.ip = 0x14B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x14B3u; break;
        case 0x14B3u:
            vm->cpu.ip = 0x14B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14B4u; break;
        case 0x14B4u:
            vm->cpu.ip = 0x14B4u;
            vm->cpu.di = (uint16_t)(0x148Du);
            pc = 0x14B7u; break;
        case 0x14B7u:
            vm->cpu.ip = 0x14B7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x14B8u; break;
        case 0x14B8u:
            vm->cpu.ip = 0x14B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14B9u; break;
        case 0x14B9u:
            vm->cpu.ip = 0x14B9u;
            st = pr_vm_call_far(vm, 0x14BEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14BEu:
            vm->cpu.ip = 0x14BEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x14BFu; break;
        case 0x14BFu:
            vm->cpu.ip = 0x14BFu;
            st = pr_vm_call_near(vm, 0x14C2u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14C2u:
            vm->cpu.ip = 0x14C2u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x14C4u; break;
        case 0x14C4u:
            vm->cpu.ip = 0x14C4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x14C5u; break;
        case 0x14C5u:
            vm->cpu.ip = 0x14C5u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1499(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1499(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
