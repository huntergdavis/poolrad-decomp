#include "poolrad/batch16c_vm.h"

/* OVL_0086_10E9: canonical_seg=0x0086 entry=0x10E9 reachable_end=0x1116 (45 code B, 58 bound B) */
pr_vm_status pr_vm_body_ovl_0086_10e9(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10E9u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10E9u:
            vm->cpu.ip = 0x10E9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x10EAu; break;
        case 0x10EAu:
            vm->cpu.ip = 0x10EAu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x10ECu; break;
        case 0x10ECu:
            vm->cpu.ip = 0x10ECu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x10EFu; break;
        case 0x10EFu:
            vm->cpu.ip = 0x10EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x10F2u; break;
        case 0x10F2u:
            vm->cpu.ip = 0x10F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10F3u; break;
        case 0x10F3u:
            vm->cpu.ip = 0x10F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x10F5u; break;
        case 0x10F5u:
            vm->cpu.ip = 0x10F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10F6u; break;
        case 0x10F6u:
            vm->cpu.ip = 0x10F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10F9u; break;
        case 0x10F9u:
            vm->cpu.ip = 0x10F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x10FBu; break;
        case 0x10FBu:
            vm->cpu.ip = 0x10FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10FCu; break;
        case 0x10FCu:
            vm->cpu.ip = 0x10FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x10FEu; break;
        case 0x10FEu:
            vm->cpu.ip = 0x10FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10FFu; break;
        case 0x10FFu:
            vm->cpu.ip = 0x10FFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x1102u; break;
        case 0x1102u:
            vm->cpu.ip = 0x1102u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1103u; break;
        case 0x1103u:
            vm->cpu.ip = 0x1103u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1104u; break;
        case 0x1104u:
            vm->cpu.ip = 0x1104u;
            vm->cpu.di = (uint16_t)(0x10DDu);
            pc = 0x1107u; break;
        case 0x1107u:
            vm->cpu.ip = 0x1107u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1108u; break;
        case 0x1108u:
            vm->cpu.ip = 0x1108u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1109u; break;
        case 0x1109u:
            vm->cpu.ip = 0x1109u;
            st = pr_vm_call_far(vm, 0x110Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x110Eu:
            vm->cpu.ip = 0x110Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x110Fu; break;
        case 0x110Fu:
            vm->cpu.ip = 0x110Fu;
            st = pr_vm_call_near(vm, 0x1112u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1112u:
            vm->cpu.ip = 0x1112u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1114u; break;
        case 0x1114u:
            vm->cpu.ip = 0x1114u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1115u; break;
        case 0x1115u:
            vm->cpu.ip = 0x1115u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_10e9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_10e9(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
