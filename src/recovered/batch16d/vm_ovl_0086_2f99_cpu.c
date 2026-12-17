#include "poolrad/batch16d_vm.h"

/* OVL_0086_2F99: canonical_seg=0x0086 entry=0x2F99 reachable_end=0x2FC6 (45 code B, 55 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2f99(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2F99u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2F99u:
            vm->cpu.ip = 0x2F99u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2F9Au; break;
        case 0x2F9Au:
            vm->cpu.ip = 0x2F9Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2F9Cu; break;
        case 0x2F9Cu:
            vm->cpu.ip = 0x2F9Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x2F9Fu; break;
        case 0x2F9Fu:
            vm->cpu.ip = 0x2F9Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2FA2u; break;
        case 0x2FA2u:
            vm->cpu.ip = 0x2FA2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FA3u; break;
        case 0x2FA3u:
            vm->cpu.ip = 0x2FA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2FA5u; break;
        case 0x2FA5u:
            vm->cpu.ip = 0x2FA5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FA6u; break;
        case 0x2FA6u:
            vm->cpu.ip = 0x2FA6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2FA8u; break;
        case 0x2FA8u:
            vm->cpu.ip = 0x2FA8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FA9u; break;
        case 0x2FA9u:
            vm->cpu.ip = 0x2FA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2FABu; break;
        case 0x2FABu:
            vm->cpu.ip = 0x2FABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FACu; break;
        case 0x2FACu:
            vm->cpu.ip = 0x2FACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2FAEu; break;
        case 0x2FAEu:
            vm->cpu.ip = 0x2FAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FAFu; break;
        case 0x2FAFu:
            vm->cpu.ip = 0x2FAFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x2FB2u; break;
        case 0x2FB2u:
            vm->cpu.ip = 0x2FB2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2FB3u; break;
        case 0x2FB3u:
            vm->cpu.ip = 0x2FB3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2FB4u; break;
        case 0x2FB4u:
            vm->cpu.ip = 0x2FB4u;
            vm->cpu.di = (uint16_t)(0x2F8Cu);
            pc = 0x2FB7u; break;
        case 0x2FB7u:
            vm->cpu.ip = 0x2FB7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FB8u; break;
        case 0x2FB8u:
            vm->cpu.ip = 0x2FB8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2FB9u; break;
        case 0x2FB9u:
            vm->cpu.ip = 0x2FB9u;
            st = pr_vm_call_far(vm, 0x2FBEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FBEu:
            vm->cpu.ip = 0x2FBEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2FBFu; break;
        case 0x2FBFu:
            vm->cpu.ip = 0x2FBFu;
            st = pr_vm_call_near(vm, 0x2FC2u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FC2u:
            vm->cpu.ip = 0x2FC2u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2FC4u; break;
        case 0x2FC4u:
            vm->cpu.ip = 0x2FC4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2FC5u; break;
        case 0x2FC5u:
            vm->cpu.ip = 0x2FC5u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2f99(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2f99(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
