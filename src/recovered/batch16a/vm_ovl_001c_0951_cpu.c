#include "poolrad/batch16a_vm.h"

/* OVL_001C_0951: canonical_seg=0x001C entry=0x0951 reachable_end=0x0992 (65 code B, 67 bound B) */
pr_vm_status pr_vm_body_ovl_001c_0951(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0951u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0951u:
            vm->cpu.ip = 0x0951u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0952u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0954u; break;
        case 0x0954u:
            vm->cpu.ip = 0x0954u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x0957u; break;
        case 0x0957u:
            vm->cpu.ip = 0x0957u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0959u; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x095Au; break;
        case 0x095Au:
            vm->cpu.ip = 0x095Au;
            st = pr_vm_call_far(vm, 0x095Fu, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x095Fu:
            vm->cpu.ip = 0x095Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0963u; break;
        case 0x0963u:
            vm->cpu.ip = 0x0963u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7087u))));
            pc = 0x0966u; break;
        case 0x0966u:
            vm->cpu.ip = 0x0966u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0967u; break;
        case 0x0967u:
            vm->cpu.ip = 0x0967u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7047u))));
            pc = 0x096Au; break;
        case 0x096Au:
            vm->cpu.ip = 0x096Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x096Bu; break;
        case 0x096Bu:
            vm->cpu.ip = 0x096Bu;
            st = pr_vm_call_far(vm, 0x0970u, 0x002Bu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0970u:
            vm->cpu.ip = 0x0970u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0973u; break;
        case 0x0973u:
            vm->cpu.ip = 0x0973u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0976u; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0977u; break;
        case 0x0977u:
            vm->cpu.ip = 0x0977u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0978u; break;
        case 0x0978u:
            vm->cpu.ip = 0x0978u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x097Au; break;
        case 0x097Au:
            vm->cpu.ip = 0x097Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x097Bu; break;
        case 0x097Bu:
            vm->cpu.ip = 0x097Bu;
            st = pr_vm_call_far(vm, 0x0980u, 0x0709u, 0x0B66u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0980u:
            vm->cpu.ip = 0x0980u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0983u; break;
        case 0x0983u:
            vm->cpu.ip = 0x0983u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0986u; break;
        case 0x0986u:
            vm->cpu.ip = 0x0986u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0989u; break;
        case 0x0989u:
            vm->cpu.ip = 0x0989u;
            st = pr_vm_call_far(vm, 0x098Eu, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x098Eu:
            vm->cpu.ip = 0x098Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0990u; break;
        case 0x0990u:
            vm->cpu.ip = 0x0990u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0991u; break;
        case 0x0991u:
            vm->cpu.ip = 0x0991u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_0951(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_0951(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
