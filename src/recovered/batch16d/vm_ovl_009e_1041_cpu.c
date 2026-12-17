#include "poolrad/batch16d_vm.h"

/* OVL_009E_1041: canonical_seg=0x009E entry=0x1041 reachable_end=0x1078 (55 code B, 64 bound B) */
pr_vm_status pr_vm_body_ovl_009e_1041(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1041u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1041u:
            vm->cpu.ip = 0x1041u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1042u; break;
        case 0x1042u:
            vm->cpu.ip = 0x1042u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1044u; break;
        case 0x1044u:
            vm->cpu.ip = 0x1044u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x1047u; break;
        case 0x1047u:
            vm->cpu.ip = 0x1047u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x104Bu; break;
        case 0x104Bu:
            vm->cpu.ip = 0x104Bu;
            pc = 0x1050u; break;
        case 0x104Du:
            vm->cpu.ip = 0x104Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1050u; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1053u; break;
        case 0x1053u:
            vm->cpu.ip = 0x1053u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1056u; break;
        case 0x1056u:
            vm->cpu.ip = 0x1056u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1059u; break;
        case 0x1059u:
            vm->cpu.ip = 0x1059u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x105Bu; break;
        case 0x105Bu:
            vm->cpu.ip = 0x105Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x105Du; break;
        case 0x105Du:
            vm->cpu.ip = 0x105Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0C23u))));
            pc = 0x1061u; break;
        case 0x1061u:
            vm->cpu.ip = 0x1061u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1062u; break;
        case 0x1062u:
            vm->cpu.ip = 0x1062u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1064u; break;
        case 0x1064u:
            vm->cpu.ip = 0x1064u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1066u; break;
        case 0x1066u:
            vm->cpu.ip = 0x1066u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1067u; break;
        case 0x1067u:
            vm->cpu.ip = 0x1067u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1068u; break;
        case 0x1068u:
            vm->cpu.ip = 0x1068u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1069u; break;
        case 0x1069u:
            vm->cpu.ip = 0x1069u;
            st = pr_vm_call_near(vm, 0x106Cu, 0x0026u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x106Cu:
            vm->cpu.ip = 0x106Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x1070u; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            pc = pr_cc_ne(&vm->cpu) ? 0x104Du : 0x1072u; break;
        case 0x1072u:
            vm->cpu.ip = 0x1072u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1074u; break;
        case 0x1074u:
            vm->cpu.ip = 0x1074u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1075u; break;
        case 0x1075u:
            vm->cpu.ip = 0x1075u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_1041(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_009e_1041(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
