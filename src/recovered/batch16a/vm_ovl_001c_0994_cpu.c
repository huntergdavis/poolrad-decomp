#include "poolrad/batch16a_vm.h"

/* OVL_001C_0994: canonical_seg=0x001C entry=0x0994 reachable_end=0x0A09 (117 code B, 117 bound B) */
pr_vm_status pr_vm_body_ovl_001c_0994(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0994u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0994u:
            vm->cpu.ip = 0x0994u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0995u; break;
        case 0x0995u:
            vm->cpu.ip = 0x0995u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0997u; break;
        case 0x0997u:
            vm->cpu.ip = 0x0997u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0204u));
            pc = 0x099Bu; break;
        case 0x099Bu:
            vm->cpu.ip = 0x099Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x099Du; break;
        case 0x099Du:
            vm->cpu.ip = 0x099Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x099Eu; break;
        case 0x099Eu:
            vm->cpu.ip = 0x099Eu;
            st = pr_vm_call_far(vm, 0x09A3u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09A3u:
            vm->cpu.ip = 0x09A3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x09A7u; break;
        case 0x09A7u:
            vm->cpu.ip = 0x09A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7087u))));
            pc = 0x09AAu; break;
        case 0x09AAu:
            vm->cpu.ip = 0x09AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09ABu; break;
        case 0x09ABu:
            vm->cpu.ip = 0x09ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7047u))));
            pc = 0x09AEu; break;
        case 0x09AEu:
            vm->cpu.ip = 0x09AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09AFu; break;
        case 0x09AFu:
            vm->cpu.ip = 0x09AFu;
            st = pr_vm_call_far(vm, 0x09B4u, 0x002Bu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09B4u:
            vm->cpu.ip = 0x09B4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x09B7u; break;
        case 0x09B7u:
            vm->cpu.ip = 0x09B7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFCu));
            pc = 0x09BBu; break;
        case 0x09BBu:
            vm->cpu.ip = 0x09BBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09BCu; break;
        case 0x09BCu:
            vm->cpu.ip = 0x09BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09BDu; break;
        case 0x09BDu:
            vm->cpu.ip = 0x09BDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x09C0u; break;
        case 0x09C0u:
            vm->cpu.ip = 0x09C0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09C1u; break;
        case 0x09C1u:
            vm->cpu.ip = 0x09C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09C2u; break;
        case 0x09C2u:
            vm->cpu.ip = 0x09C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x09C4u; break;
        case 0x09C4u:
            vm->cpu.ip = 0x09C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C5u; break;
        case 0x09C5u:
            vm->cpu.ip = 0x09C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x28u));
            pc = 0x09C7u; break;
        case 0x09C7u:
            vm->cpu.ip = 0x09C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C8u; break;
        case 0x09C8u:
            vm->cpu.ip = 0x09C8u;
            st = pr_vm_call_far(vm, 0x09CDu, 0x0709u, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09CDu:
            vm->cpu.ip = 0x09CDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFCu));
            pc = 0x09D1u; break;
        case 0x09D1u:
            vm->cpu.ip = 0x09D1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09D2u; break;
        case 0x09D2u:
            vm->cpu.ip = 0x09D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D3u; break;
        case 0x09D3u:
            vm->cpu.ip = 0x09D3u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x09D6u; break;
        case 0x09D6u:
            vm->cpu.ip = 0x09D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09D7u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            st = pr_vm_call_far(vm, 0x09DCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09DCu:
            vm->cpu.ip = 0x09DCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09E1u; break;
        case 0x09E1u:
            vm->cpu.ip = 0x09E1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09F7u : 0x09E3u; break;
        case 0x09E3u:
            vm->cpu.ip = 0x09E3u;
            vm->cpu.di = (uint16_t)(0x0992u);
            pc = 0x09E6u; break;
        case 0x09E6u:
            vm->cpu.ip = 0x09E6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09E7u; break;
        case 0x09E7u:
            vm->cpu.ip = 0x09E7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09E8u; break;
        case 0x09E8u:
            vm->cpu.ip = 0x09E8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFCu));
            pc = 0x09ECu; break;
        case 0x09ECu:
            vm->cpu.ip = 0x09ECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09EDu; break;
        case 0x09EDu:
            vm->cpu.ip = 0x09EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09EEu; break;
        case 0x09EEu:
            vm->cpu.ip = 0x09EEu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x09F1u; break;
        case 0x09F1u:
            vm->cpu.ip = 0x09F1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            st = pr_vm_call_far(vm, 0x09F7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09F7u:
            vm->cpu.ip = 0x09F7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x09FAu; break;
        case 0x09FAu:
            vm->cpu.ip = 0x09FAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFCu));
            pc = 0x09FEu; break;
        case 0x09FEu:
            vm->cpu.ip = 0x09FEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09FFu; break;
        case 0x09FFu:
            vm->cpu.ip = 0x09FFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A00u; break;
        case 0x0A00u:
            vm->cpu.ip = 0x0A00u;
            st = pr_vm_call_far(vm, 0x0A05u, 0x002Bu, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A05u:
            vm->cpu.ip = 0x0A05u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0A07u; break;
        case 0x0A07u:
            vm->cpu.ip = 0x0A07u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0A08u; break;
        case 0x0A08u:
            vm->cpu.ip = 0x0A08u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_0994(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_0994(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
