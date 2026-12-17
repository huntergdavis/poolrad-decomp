#include "poolrad/batch16c_vm.h"

/* OVL_0086_1123: canonical_seg=0x0086 entry=0x1123 reachable_end=0x1150 (45 code B, 63 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1123(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1123u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1123u:
            vm->cpu.ip = 0x1123u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1124u; break;
        case 0x1124u:
            vm->cpu.ip = 0x1124u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1126u; break;
        case 0x1126u:
            vm->cpu.ip = 0x1126u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x1129u; break;
        case 0x1129u:
            vm->cpu.ip = 0x1129u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x112Cu; break;
        case 0x112Cu:
            vm->cpu.ip = 0x112Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x112Du; break;
        case 0x112Du:
            vm->cpu.ip = 0x112Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x112Fu; break;
        case 0x112Fu:
            vm->cpu.ip = 0x112Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1130u; break;
        case 0x1130u:
            vm->cpu.ip = 0x1130u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1132u; break;
        case 0x1132u:
            vm->cpu.ip = 0x1132u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1133u; break;
        case 0x1133u:
            vm->cpu.ip = 0x1133u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1135u; break;
        case 0x1135u:
            vm->cpu.ip = 0x1135u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1136u; break;
        case 0x1136u:
            vm->cpu.ip = 0x1136u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1138u; break;
        case 0x1138u:
            vm->cpu.ip = 0x1138u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1139u; break;
        case 0x1139u:
            vm->cpu.ip = 0x1139u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x113Cu; break;
        case 0x113Cu:
            vm->cpu.ip = 0x113Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x113Du; break;
        case 0x113Du:
            vm->cpu.ip = 0x113Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x113Eu; break;
        case 0x113Eu:
            vm->cpu.ip = 0x113Eu;
            vm->cpu.di = (uint16_t)(0x1116u);
            pc = 0x1141u; break;
        case 0x1141u:
            vm->cpu.ip = 0x1141u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1142u; break;
        case 0x1142u:
            vm->cpu.ip = 0x1142u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1143u; break;
        case 0x1143u:
            vm->cpu.ip = 0x1143u;
            st = pr_vm_call_far(vm, 0x1148u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1148u:
            vm->cpu.ip = 0x1148u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1149u; break;
        case 0x1149u:
            vm->cpu.ip = 0x1149u;
            st = pr_vm_call_near(vm, 0x114Cu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x114Cu:
            vm->cpu.ip = 0x114Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x114Eu; break;
        case 0x114Eu:
            vm->cpu.ip = 0x114Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x114Fu; break;
        case 0x114Fu:
            vm->cpu.ip = 0x114Fu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1123(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1123(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
