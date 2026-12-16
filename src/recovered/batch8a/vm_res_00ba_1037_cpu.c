#include "poolrad/recovered/batch8a_vm.h"

/* RES_00BA_1037: canonical_seg=0x00BA entry=0x1037 reachable_end=0x1073 (60 code B, 60 bound B) */
pr_vm_status pr_vm_body_res_00ba_1037(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1037u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1037u:
            vm->cpu.ip = 0x1037u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1038u; break;
        case 0x1038u:
            vm->cpu.ip = 0x1038u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x103Au; break;
        case 0x103Au:
            vm->cpu.ip = 0x103Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0100u));
            pc = 0x103Eu; break;
        case 0x103Eu:
            vm->cpu.ip = 0x103Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1041u; break;
        case 0x1041u:
            vm->cpu.ip = 0x1041u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1043u; break;
        case 0x1043u:
            vm->cpu.ip = 0x1043u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1045u; break;
        case 0x1045u:
            vm->cpu.ip = 0x1045u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1046u; break;
        case 0x1046u:
            vm->cpu.ip = 0x1046u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1047u; break;
        case 0x1047u:
            vm->cpu.ip = 0x1047u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1049u; break;
        case 0x1049u:
            vm->cpu.ip = 0x1049u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x104Au; break;
        case 0x104Au:
            vm->cpu.ip = 0x104Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x104Eu; break;
        case 0x104Eu:
            vm->cpu.ip = 0x104Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x104Fu; break;
        case 0x104Fu:
            vm->cpu.ip = 0x104Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1050u; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x1053u; break;
        case 0x1053u:
            vm->cpu.ip = 0x1053u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1054u; break;
        case 0x1054u:
            vm->cpu.ip = 0x1054u;
            st = pr_vm_call_far(vm, 0x1059u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1059u:
            vm->cpu.ip = 0x1059u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x105Du; break;
        case 0x105Du:
            vm->cpu.ip = 0x105Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x105Eu; break;
        case 0x105Eu:
            vm->cpu.ip = 0x105Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x105Fu; break;
        case 0x105Fu:
            vm->cpu.ip = 0x105Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1062u; break;
        case 0x1062u:
            vm->cpu.ip = 0x1062u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1063u; break;
        case 0x1063u:
            vm->cpu.ip = 0x1063u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1064u; break;
        case 0x1064u:
            vm->cpu.ip = 0x1064u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x1067u; break;
        case 0x1067u:
            vm->cpu.ip = 0x1067u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1068u; break;
        case 0x1068u:
            vm->cpu.ip = 0x1068u;
            st = pr_vm_call_far(vm, 0x106Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x106Du:
            vm->cpu.ip = 0x106Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x106Fu; break;
        case 0x106Fu:
            vm->cpu.ip = 0x106Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1070u; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_1037(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_1037(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
