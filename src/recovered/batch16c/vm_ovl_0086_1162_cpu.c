#include "poolrad/batch16c_vm.h"

/* OVL_0086_1162: canonical_seg=0x0086 entry=0x1162 reachable_end=0x118F (45 code B, 46 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1162(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1162u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1162u:
            vm->cpu.ip = 0x1162u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1163u; break;
        case 0x1163u:
            vm->cpu.ip = 0x1163u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1165u; break;
        case 0x1165u:
            vm->cpu.ip = 0x1165u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x1168u; break;
        case 0x1168u:
            vm->cpu.ip = 0x1168u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x116Bu; break;
        case 0x116Bu:
            vm->cpu.ip = 0x116Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x116Cu; break;
        case 0x116Cu:
            vm->cpu.ip = 0x116Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x116Eu; break;
        case 0x116Eu:
            vm->cpu.ip = 0x116Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x116Fu; break;
        case 0x116Fu:
            vm->cpu.ip = 0x116Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1171u; break;
        case 0x1171u:
            vm->cpu.ip = 0x1171u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1172u; break;
        case 0x1172u:
            vm->cpu.ip = 0x1172u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1174u; break;
        case 0x1174u:
            vm->cpu.ip = 0x1174u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1175u; break;
        case 0x1175u:
            vm->cpu.ip = 0x1175u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1177u; break;
        case 0x1177u:
            vm->cpu.ip = 0x1177u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1178u; break;
        case 0x1178u:
            vm->cpu.ip = 0x1178u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x117Bu; break;
        case 0x117Bu:
            vm->cpu.ip = 0x117Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x117Cu; break;
        case 0x117Cu:
            vm->cpu.ip = 0x117Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x117Du; break;
        case 0x117Du:
            vm->cpu.ip = 0x117Du;
            vm->cpu.di = (uint16_t)(0x1150u);
            pc = 0x1180u; break;
        case 0x1180u:
            vm->cpu.ip = 0x1180u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1181u; break;
        case 0x1181u:
            vm->cpu.ip = 0x1181u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1182u; break;
        case 0x1182u:
            vm->cpu.ip = 0x1182u;
            st = pr_vm_call_far(vm, 0x1187u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1187u:
            vm->cpu.ip = 0x1187u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1188u; break;
        case 0x1188u:
            vm->cpu.ip = 0x1188u;
            st = pr_vm_call_near(vm, 0x118Bu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x118Bu:
            vm->cpu.ip = 0x118Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x118Du; break;
        case 0x118Du:
            vm->cpu.ip = 0x118Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x118Eu; break;
        case 0x118Eu:
            vm->cpu.ip = 0x118Eu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1162(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1162(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
