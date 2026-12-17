#include "poolrad/batch16d_vm.h"

/* OVL_009E_100A: canonical_seg=0x009E entry=0x100A reachable_end=0x1041 (55 code B, 55 bound B) */
pr_vm_status pr_vm_body_ovl_009e_100a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x100Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x100Au:
            vm->cpu.ip = 0x100Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x100Bu; break;
        case 0x100Bu:
            vm->cpu.ip = 0x100Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x100Du; break;
        case 0x100Du:
            vm->cpu.ip = 0x100Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x1010u; break;
        case 0x1010u:
            vm->cpu.ip = 0x1010u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x1014u; break;
        case 0x1014u:
            vm->cpu.ip = 0x1014u;
            pc = 0x1019u; break;
        case 0x1016u:
            vm->cpu.ip = 0x1016u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1019u; break;
        case 0x1019u:
            vm->cpu.ip = 0x1019u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x101Cu; break;
        case 0x101Cu:
            vm->cpu.ip = 0x101Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x101Fu; break;
        case 0x101Fu:
            vm->cpu.ip = 0x101Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1022u; break;
        case 0x1022u:
            vm->cpu.ip = 0x1022u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1024u; break;
        case 0x1024u:
            vm->cpu.ip = 0x1024u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1026u; break;
        case 0x1026u:
            vm->cpu.ip = 0x1026u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0C13u))));
            pc = 0x102Au; break;
        case 0x102Au:
            vm->cpu.ip = 0x102Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x102Bu; break;
        case 0x102Bu:
            vm->cpu.ip = 0x102Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x102Du; break;
        case 0x102Du:
            vm->cpu.ip = 0x102Du;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x102Fu; break;
        case 0x102Fu:
            vm->cpu.ip = 0x102Fu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1030u; break;
        case 0x1030u:
            vm->cpu.ip = 0x1030u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1031u; break;
        case 0x1031u:
            vm->cpu.ip = 0x1031u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1032u; break;
        case 0x1032u:
            vm->cpu.ip = 0x1032u;
            st = pr_vm_call_near(vm, 0x1035u, 0x0026u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1035u:
            vm->cpu.ip = 0x1035u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x10u); }
            pc = 0x1039u; break;
        case 0x1039u:
            vm->cpu.ip = 0x1039u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1016u : 0x103Bu; break;
        case 0x103Bu:
            vm->cpu.ip = 0x103Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x103Du; break;
        case 0x103Du:
            vm->cpu.ip = 0x103Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x103Eu; break;
        case 0x103Eu:
            vm->cpu.ip = 0x103Eu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_100a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_100a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
