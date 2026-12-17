#include "poolrad/batch16d_vm.h"

/* OVL_0086_228A: canonical_seg=0x0086 entry=0x228A reachable_end=0x232F (165 code B, 165 bound B) */
pr_vm_status pr_vm_body_ovl_0086_228a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x228Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x228Au:
            vm->cpu.ip = 0x228Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x228Bu; break;
        case 0x228Bu:
            vm->cpu.ip = 0x228Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x228Du; break;
        case 0x228Du:
            vm->cpu.ip = 0x228Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x2290u; break;
        case 0x2290u:
            vm->cpu.ip = 0x2290u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x2294u; break;
        case 0x2294u:
            vm->cpu.ip = 0x2294u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x01u));
            pc = 0x2299u; break;
        case 0x2299u:
            vm->cpu.ip = 0x2299u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x229Du; break;
        case 0x229Du:
            vm->cpu.ip = 0x229Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x22A1u; break;
        case 0x22A1u:
            vm->cpu.ip = 0x22A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x22u));
            pc = 0x22A3u; break;
        case 0x22A3u:
            vm->cpu.ip = 0x22A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22A4u; break;
        case 0x22A4u:
            vm->cpu.ip = 0x22A4u;
            st = pr_vm_call_far(vm, 0x22A9u, 0x00B0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22A9u:
            vm->cpu.ip = 0x22A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x22ABu; break;
        case 0x22ABu:
            vm->cpu.ip = 0x22ABu;
            pc = pr_cc_e(&vm->cpu) ? 0x22B1u : 0x22ADu; break;
        case 0x22ADu:
            vm->cpu.ip = 0x22ADu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x22B1u; break;
        case 0x22B1u:
            vm->cpu.ip = 0x22B1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x22B5u; break;
        case 0x22B5u:
            vm->cpu.ip = 0x22B5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x22B9u; break;
        case 0x22B9u:
            vm->cpu.ip = 0x22B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Bu));
            pc = 0x22BBu; break;
        case 0x22BBu:
            vm->cpu.ip = 0x22BBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22BCu; break;
        case 0x22BCu:
            vm->cpu.ip = 0x22BCu;
            st = pr_vm_call_far(vm, 0x22C1u, 0x00B0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22C1u:
            vm->cpu.ip = 0x22C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x22C3u; break;
        case 0x22C3u:
            vm->cpu.ip = 0x22C3u;
            pc = pr_cc_e(&vm->cpu) ? 0x22F5u : 0x22C5u; break;
        case 0x22C5u:
            vm->cpu.ip = 0x22C5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x22C9u; break;
        case 0x22C9u:
            vm->cpu.ip = 0x22C9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x22CDu; break;
        case 0x22CDu:
            vm->cpu.ip = 0x22CDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x22D1u; break;
        case 0x22D1u:
            vm->cpu.ip = 0x22D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Cu));
            pc = 0x22D3u; break;
        case 0x22D3u:
            vm->cpu.ip = 0x22D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22D4u; break;
        case 0x22D4u:
            vm->cpu.ip = 0x22D4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x22D6u; break;
        case 0x22D6u:
            vm->cpu.ip = 0x22D6u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x22D8u; break;
        case 0x22D8u:
            vm->cpu.ip = 0x22D8u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x22D9u; break;
        case 0x22D9u:
            vm->cpu.ip = 0x22D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22DAu; break;
        case 0x22DAu:
            vm->cpu.ip = 0x22DAu;
            st = pr_vm_call_far(vm, 0x22DFu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22DFu:
            vm->cpu.ip = 0x22DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x22E3u; break;
        case 0x22E3u:
            vm->cpu.ip = 0x22E3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x22E7u; break;
        case 0x22E7u:
            vm->cpu.ip = 0x22E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Fu));
            pc = 0x22E9u; break;
        case 0x22E9u:
            vm->cpu.ip = 0x22E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22EAu; break;
        case 0x22EAu:
            vm->cpu.ip = 0x22EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x22ECu; break;
        case 0x22ECu:
            vm->cpu.ip = 0x22ECu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x22EEu; break;
        case 0x22EEu:
            vm->cpu.ip = 0x22EEu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x22EFu; break;
        case 0x22EFu:
            vm->cpu.ip = 0x22EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22F0u; break;
        case 0x22F0u:
            vm->cpu.ip = 0x22F0u;
            st = pr_vm_call_far(vm, 0x22F5u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22F5u:
            vm->cpu.ip = 0x22F5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x22F9u; break;
        case 0x22F9u:
            vm->cpu.ip = 0x22F9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x22FDu; break;
        case 0x22FDu:
            vm->cpu.ip = 0x22FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x32u));
            pc = 0x22FFu; break;
        case 0x22FFu:
            vm->cpu.ip = 0x22FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2300u; break;
        case 0x2300u:
            vm->cpu.ip = 0x2300u;
            st = pr_vm_call_far(vm, 0x2305u, 0x00B0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2305u:
            vm->cpu.ip = 0x2305u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2307u; break;
        case 0x2307u:
            vm->cpu.ip = 0x2307u;
            pc = pr_cc_e(&vm->cpu) ? 0x2323u : 0x2309u; break;
        case 0x2309u:
            vm->cpu.ip = 0x2309u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x230Du; break;
        case 0x230Du:
            vm->cpu.ip = 0x230Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2311u; break;
        case 0x2311u:
            vm->cpu.ip = 0x2311u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2315u; break;
        case 0x2315u:
            vm->cpu.ip = 0x2315u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x39u));
            pc = 0x2317u; break;
        case 0x2317u:
            vm->cpu.ip = 0x2317u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2318u; break;
        case 0x2318u:
            vm->cpu.ip = 0x2318u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x231Au; break;
        case 0x231Au:
            vm->cpu.ip = 0x231Au;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x231Cu; break;
        case 0x231Cu:
            vm->cpu.ip = 0x231Cu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x231Du; break;
        case 0x231Du:
            vm->cpu.ip = 0x231Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x231Eu; break;
        case 0x231Eu:
            vm->cpu.ip = 0x231Eu;
            st = pr_vm_call_far(vm, 0x2323u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2323u:
            vm->cpu.ip = 0x2323u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x00u));
            pc = 0x2328u; break;
        case 0x2328u:
            vm->cpu.ip = 0x2328u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x232Bu; break;
        case 0x232Bu:
            vm->cpu.ip = 0x232Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x232Du; break;
        case 0x232Du:
            vm->cpu.ip = 0x232Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x232Eu; break;
        case 0x232Eu:
            vm->cpu.ip = 0x232Eu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_228a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_228a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
