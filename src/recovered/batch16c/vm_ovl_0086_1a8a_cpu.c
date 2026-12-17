#include "poolrad/batch16c_vm.h"

/* OVL_0086_1A8A: canonical_seg=0x0086 entry=0x1A8A reachable_end=0x1AC0 (54 code B, 66 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1a8a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1A8Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1A8Au:
            vm->cpu.ip = 0x1A8Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1A8Bu; break;
        case 0x1A8Bu:
            vm->cpu.ip = 0x1A8Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1A8Du; break;
        case 0x1A8Du:
            vm->cpu.ip = 0x1A8Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x1A90u; break;
        case 0x1A90u:
            vm->cpu.ip = 0x1A90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1A93u; break;
        case 0x1A93u:
            vm->cpu.ip = 0x1A93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A94u; break;
        case 0x1A94u:
            vm->cpu.ip = 0x1A94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1A96u; break;
        case 0x1A96u:
            vm->cpu.ip = 0x1A96u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A97u; break;
        case 0x1A97u:
            vm->cpu.ip = 0x1A97u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1A99u; break;
        case 0x1A99u:
            vm->cpu.ip = 0x1A99u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A9Au; break;
        case 0x1A9Au:
            vm->cpu.ip = 0x1A9Au;
            st = pr_vm_call_far(vm, 0x1A9Fu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A9Fu:
            vm->cpu.ip = 0x1A9Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AA0u; break;
        case 0x1AA0u:
            vm->cpu.ip = 0x1AA0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1AA2u; break;
        case 0x1AA2u:
            vm->cpu.ip = 0x1AA2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AA3u; break;
        case 0x1AA3u:
            vm->cpu.ip = 0x1AA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1AA5u; break;
        case 0x1AA5u:
            vm->cpu.ip = 0x1AA5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AA6u; break;
        case 0x1AA6u:
            vm->cpu.ip = 0x1AA6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1AA8u; break;
        case 0x1AA8u:
            vm->cpu.ip = 0x1AA8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AA9u; break;
        case 0x1AA9u:
            vm->cpu.ip = 0x1AA9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x1AACu; break;
        case 0x1AACu:
            vm->cpu.ip = 0x1AACu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AADu; break;
        case 0x1AADu:
            vm->cpu.ip = 0x1AADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AAEu; break;
        case 0x1AAEu:
            vm->cpu.ip = 0x1AAEu;
            vm->cpu.di = (uint16_t)(0x1A7Cu);
            pc = 0x1AB1u; break;
        case 0x1AB1u:
            vm->cpu.ip = 0x1AB1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AB2u; break;
        case 0x1AB2u:
            vm->cpu.ip = 0x1AB2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AB3u; break;
        case 0x1AB3u:
            vm->cpu.ip = 0x1AB3u;
            st = pr_vm_call_far(vm, 0x1AB8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AB8u:
            vm->cpu.ip = 0x1AB8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AB9u; break;
        case 0x1AB9u:
            vm->cpu.ip = 0x1AB9u;
            st = pr_vm_call_near(vm, 0x1ABCu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ABCu:
            vm->cpu.ip = 0x1ABCu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1ABEu; break;
        case 0x1ABEu:
            vm->cpu.ip = 0x1ABEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1ABFu; break;
        case 0x1ABFu:
            vm->cpu.ip = 0x1ABFu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1a8a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1a8a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
