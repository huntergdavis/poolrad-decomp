#include "poolrad/batch16d_vm.h"

/* OVL_0086_24D6: canonical_seg=0x0086 entry=0x24D6 reachable_end=0x251E (72 code B, 106 bound B) */
pr_vm_status pr_vm_body_ovl_0086_24d6(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x24D6u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x24D6u:
            vm->cpu.ip = 0x24D6u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x24D7u; break;
        case 0x24D7u:
            vm->cpu.ip = 0x24D7u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x24D9u; break;
        case 0x24D9u:
            vm->cpu.ip = 0x24D9u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x24DCu; break;
        case 0x24DCu:
            vm->cpu.ip = 0x24DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x24DFu; break;
        case 0x24DFu:
            vm->cpu.ip = 0x24DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24E0u; break;
        case 0x24E0u:
            vm->cpu.ip = 0x24E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x24E3u; break;
        case 0x24E3u:
            vm->cpu.ip = 0x24E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24E4u; break;
        case 0x24E4u:
            vm->cpu.ip = 0x24E4u;
            st = pr_vm_call_far(vm, 0x24E9u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x24E9u:
            vm->cpu.ip = 0x24E9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x24EBu; break;
        case 0x24EBu:
            vm->cpu.ip = 0x24EBu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x24EDu; break;
        case 0x24EDu:
            vm->cpu.ip = 0x24EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x24F1u; break;
        case 0x24F1u:
            vm->cpu.ip = 0x24F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x24F6u; break;
        case 0x24F6u:
            vm->cpu.ip = 0x24F6u;
            pr_vm_cbw(vm);
            pc = 0x24F7u; break;
        case 0x24F7u:
            vm->cpu.ip = 0x24F7u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x24F9u; break;
        case 0x24F9u:
            vm->cpu.ip = 0x24F9u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x24FBu; break;
        case 0x24FBu:
            vm->cpu.ip = 0x24FBu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x24FDu; break;
        case 0x24FDu:
            vm->cpu.ip = 0x24FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x24FEu; break;
        case 0x24FEu:
            vm->cpu.ip = 0x24FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2500u; break;
        case 0x2500u:
            vm->cpu.ip = 0x2500u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2501u; break;
        case 0x2501u:
            vm->cpu.ip = 0x2501u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2503u; break;
        case 0x2503u:
            vm->cpu.ip = 0x2503u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2504u; break;
        case 0x2504u:
            vm->cpu.ip = 0x2504u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2506u; break;
        case 0x2506u:
            vm->cpu.ip = 0x2506u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2507u; break;
        case 0x2507u:
            vm->cpu.ip = 0x2507u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x250Au; break;
        case 0x250Au:
            vm->cpu.ip = 0x250Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x250Bu; break;
        case 0x250Bu:
            vm->cpu.ip = 0x250Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x250Cu; break;
        case 0x250Cu:
            vm->cpu.ip = 0x250Cu;
            vm->cpu.di = (uint16_t)(0x24CBu);
            pc = 0x250Fu; break;
        case 0x250Fu:
            vm->cpu.ip = 0x250Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2510u; break;
        case 0x2510u:
            vm->cpu.ip = 0x2510u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2511u; break;
        case 0x2511u:
            vm->cpu.ip = 0x2511u;
            st = pr_vm_call_far(vm, 0x2516u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2516u:
            vm->cpu.ip = 0x2516u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2517u; break;
        case 0x2517u:
            vm->cpu.ip = 0x2517u;
            st = pr_vm_call_near(vm, 0x251Au, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x251Au:
            vm->cpu.ip = 0x251Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x251Cu; break;
        case 0x251Cu:
            vm->cpu.ip = 0x251Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x251Du; break;
        case 0x251Du:
            vm->cpu.ip = 0x251Du;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_24d6(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_24d6(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
