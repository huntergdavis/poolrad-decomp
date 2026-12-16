#include "poolrad/recovered/batch4a_vm.h"

/* RES_00BA_1073: canonical_seg=0x00BA entry=0x1073 reachable_end=0x10AD (58 code B, 58 bound B) */
pr_vm_status pr_vm_body_res_00ba_1073(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1073u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1073u:
            vm->cpu.ip = 0x1073u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1074u; break;
        case 0x1074u:
            vm->cpu.ip = 0x1074u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1076u; break;
        case 0x1076u:
            vm->cpu.ip = 0x1076u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0100u));
            pc = 0x107Au; break;
        case 0x107Au:
            vm->cpu.ip = 0x107Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x107Du; break;
        case 0x107Du:
            vm->cpu.ip = 0x107Du;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x107Fu; break;
        case 0x107Fu:
            vm->cpu.ip = 0x107Fu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1080u; break;
        case 0x1080u:
            vm->cpu.ip = 0x1080u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1081u; break;
        case 0x1081u:
            vm->cpu.ip = 0x1081u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1083u; break;
        case 0x1083u:
            vm->cpu.ip = 0x1083u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1084u; break;
        case 0x1084u:
            vm->cpu.ip = 0x1084u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x1088u; break;
        case 0x1088u:
            vm->cpu.ip = 0x1088u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1089u; break;
        case 0x1089u:
            vm->cpu.ip = 0x1089u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x108Au; break;
        case 0x108Au:
            vm->cpu.ip = 0x108Au;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x108Du; break;
        case 0x108Du:
            vm->cpu.ip = 0x108Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x108Eu; break;
        case 0x108Eu:
            vm->cpu.ip = 0x108Eu;
            st = pr_vm_call_far(vm, 0x1093u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1093u:
            vm->cpu.ip = 0x1093u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x1097u; break;
        case 0x1097u:
            vm->cpu.ip = 0x1097u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1098u; break;
        case 0x1098u:
            vm->cpu.ip = 0x1098u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1099u; break;
        case 0x1099u:
            vm->cpu.ip = 0x1099u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x109Cu; break;
        case 0x109Cu:
            vm->cpu.ip = 0x109Cu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x109Du; break;
        case 0x109Du:
            vm->cpu.ip = 0x109Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x109Eu; break;
        case 0x109Eu:
            vm->cpu.ip = 0x109Eu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x10A1u; break;
        case 0x10A1u:
            vm->cpu.ip = 0x10A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10A2u; break;
        case 0x10A2u:
            vm->cpu.ip = 0x10A2u;
            st = pr_vm_call_far(vm, 0x10A7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10A7u:
            vm->cpu.ip = 0x10A7u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x10A9u; break;
        case 0x10A9u:
            vm->cpu.ip = 0x10A9u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10AAu; break;
        case 0x10AAu:
            vm->cpu.ip = 0x10AAu;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_1073(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_1073(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
