#include "poolrad/batch16d_vm.h"

/* OVL_009E_1081: canonical_seg=0x009E entry=0x1081 reachable_end=0x10E4 (99 code B, 99 bound B) */
pr_vm_status pr_vm_body_ovl_009e_1081(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1081u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1081u:
            vm->cpu.ip = 0x1081u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1082u; break;
        case 0x1082u:
            vm->cpu.ip = 0x1082u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1084u; break;
        case 0x1084u:
            vm->cpu.ip = 0x1084u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x1087u; break;
        case 0x1087u:
            vm->cpu.ip = 0x1087u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x108Bu; break;
        case 0x108Bu:
            vm->cpu.ip = 0x108Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x108Eu; break;
        case 0x108Eu:
            vm->cpu.ip = 0x108Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1091u; break;
        case 0x1091u:
            vm->cpu.ip = 0x1091u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1094u; break;
        case 0x1094u:
            vm->cpu.ip = 0x1094u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1095u; break;
        case 0x1095u:
            vm->cpu.ip = 0x1095u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x1098u; break;
        case 0x1098u:
            vm->cpu.ip = 0x1098u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1099u; break;
        case 0x1099u:
            vm->cpu.ip = 0x1099u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x109Au; break;
        case 0x109Au:
            vm->cpu.ip = 0x109Au;
            st = pr_vm_call_far(vm, 0x109Fu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x109Fu:
            vm->cpu.ip = 0x109Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x10A1u; break;
        case 0x10A1u:
            vm->cpu.ip = 0x10A1u;
            pc = pr_cc_e(&vm->cpu) ? 0x10DBu : 0x10A3u; break;
        case 0x10A3u:
            vm->cpu.ip = 0x10A3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x10A6u; break;
        case 0x10A6u:
            vm->cpu.ip = 0x10A6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x10A9u; break;
        case 0x10A9u:
            vm->cpu.ip = 0x10A9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x10ACu; break;
        case 0x10ACu:
            vm->cpu.ip = 0x10ACu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10ADu; break;
        case 0x10ADu:
            vm->cpu.ip = 0x10ADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10AEu; break;
        case 0x10AEu:
            vm->cpu.ip = 0x10AEu;
            vm->cpu.di = (uint16_t)(0x1078u);
            pc = 0x10B1u; break;
        case 0x10B1u:
            vm->cpu.ip = 0x10B1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10B2u; break;
        case 0x10B2u:
            vm->cpu.ip = 0x10B2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10B3u; break;
        case 0x10B3u:
            vm->cpu.ip = 0x10B3u;
            st = pr_vm_call_far(vm, 0x10B8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10B8u:
            vm->cpu.ip = 0x10B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x10BAu; break;
        case 0x10BAu:
            vm->cpu.ip = 0x10BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10BBu; break;
        case 0x10BBu:
            vm->cpu.ip = 0x10BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x10BDu; break;
        case 0x10BDu:
            vm->cpu.ip = 0x10BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10BEu; break;
        case 0x10BEu:
            vm->cpu.ip = 0x10BEu;
            st = pr_vm_call_far(vm, 0x10C3u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10C3u:
            vm->cpu.ip = 0x10C3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x10C6u; break;
        case 0x10C6u:
            vm->cpu.ip = 0x10C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x10C9u; break;
        case 0x10C9u:
            vm->cpu.ip = 0x10C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x10CCu; break;
        case 0x10CCu:
            vm->cpu.ip = 0x10CCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10CDu; break;
        case 0x10CDu:
            vm->cpu.ip = 0x10CDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x10D0u; break;
        case 0x10D0u:
            vm->cpu.ip = 0x10D0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x10D3u; break;
        case 0x10D3u:
            vm->cpu.ip = 0x10D3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10D4u; break;
        case 0x10D4u:
            vm->cpu.ip = 0x10D4u;
            st = pr_vm_call_near(vm, 0x10D7u, 0x0026u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10D7u:
            vm->cpu.ip = 0x10D7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x10DBu; break;
        case 0x10DBu:
            vm->cpu.ip = 0x10DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x10DEu; break;
        case 0x10DEu:
            vm->cpu.ip = 0x10DEu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x10E0u; break;
        case 0x10E0u:
            vm->cpu.ip = 0x10E0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10E1u; break;
        case 0x10E1u:
            vm->cpu.ip = 0x10E1u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_1081(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_009e_1081(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
