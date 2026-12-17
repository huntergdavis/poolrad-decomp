#include "poolrad/batch16a_vm.h"

/* OVL_001E_02ED: canonical_seg=0x001E entry=0x02ED reachable_end=0x03C6 (217 code B, 276 bound B) */
pr_vm_status pr_vm_body_ovl_001e_02ed(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x02EDu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x02EDu:
            vm->cpu.ip = 0x02EDu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x02EEu; break;
        case 0x02EEu:
            vm->cpu.ip = 0x02EEu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x02F0u; break;
        case 0x02F0u:
            vm->cpu.ip = 0x02F0u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0118u));
            pc = 0x02F4u; break;
        case 0x02F4u:
            vm->cpu.ip = 0x02F4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF9u), (uint8_t)(0x00u));
            pc = 0x02F9u; break;
        case 0x02F9u:
            vm->cpu.ip = 0x02F9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint8_t)(0x00u));
            pc = 0x02FEu; break;
        case 0x02FEu:
            vm->cpu.ip = 0x02FEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(0x59u));
            pc = 0x0303u; break;
        case 0x0303u:
            vm->cpu.ip = 0x0303u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x01u));
            pc = 0x0308u; break;
        case 0x0308u:
            vm->cpu.ip = 0x0308u;
            pc = 0x030Eu; break;
        case 0x030Au:
            vm->cpu.ip = 0x030Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x030Eu; break;
        case 0x030Eu:
            vm->cpu.ip = 0x030Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0312u; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0316u; break;
        case 0x0316u:
            vm->cpu.ip = 0x0316u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu))));
            pc = 0x031Au; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x031Cu; break;
        case 0x031Cu:
            vm->cpu.ip = 0x031Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x031Eu; break;
        case 0x031Eu:
            vm->cpu.ip = 0x031Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0113u))));
            pc = 0x0322u; break;
        case 0x0322u:
            vm->cpu.ip = 0x0322u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0323u; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0326u; break;
        case 0x0326u:
            vm->cpu.ip = 0x0326u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0327u; break;
        case 0x0327u:
            vm->cpu.ip = 0x0327u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            st = pr_vm_call_far(vm, 0x032Du, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x032Fu; break;
        case 0x032Fu:
            vm->cpu.ip = 0x032Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0336u : 0x0331u; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF9u), (uint8_t)(0x01u));
            pc = 0x0336u; break;
        case 0x0336u:
            vm->cpu.ip = 0x0336u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x033Bu; break;
        case 0x033Bu:
            vm->cpu.ip = 0x033Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x030Au : 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0342u; break;
        case 0x0342u:
            vm->cpu.ip = 0x0342u;
            pc = pr_cc_ne(&vm->cpu) ? 0x035Cu : 0x0344u; break;
        case 0x0344u:
            vm->cpu.ip = 0x0344u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE8u));
            pc = 0x0348u; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0349u; break;
        case 0x0349u:
            vm->cpu.ip = 0x0349u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            vm->cpu.di = (uint16_t)(0x02CFu);
            pc = 0x034Du; break;
        case 0x034Du:
            vm->cpu.ip = 0x034Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x034Eu; break;
        case 0x034Eu:
            vm->cpu.ip = 0x034Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x034Fu; break;
        case 0x034Fu:
            vm->cpu.ip = 0x034Fu;
            st = pr_vm_call_far(vm, 0x0354u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0354u:
            vm->cpu.ip = 0x0354u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0355u; break;
        case 0x0355u:
            vm->cpu.ip = 0x0355u;
            st = pr_vm_call_near(vm, 0x0358u, 0x0013u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x035Cu; break;
        case 0x035Cu:
            vm->cpu.ip = 0x035Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x0361u; break;
        case 0x0361u:
            vm->cpu.ip = 0x0361u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03C2u : 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0367u; break;
        case 0x0367u:
            vm->cpu.ip = 0x0367u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0368u; break;
        case 0x0368u:
            vm->cpu.ip = 0x0368u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            vm->cpu.di = (uint16_t)(0x02E0u);
            pc = 0x036Cu; break;
        case 0x036Cu:
            vm->cpu.ip = 0x036Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x036Eu; break;
        case 0x036Eu:
            vm->cpu.ip = 0x036Eu;
            st = pr_vm_call_far(vm, 0x0373u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0373u:
            vm->cpu.ip = 0x0373u;
            vm->cpu.ax = (uint16_t)(0x03E8u);
            pc = 0x0376u; break;
        case 0x0376u:
            vm->cpu.ip = 0x0376u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0377u; break;
        case 0x0377u:
            vm->cpu.ip = 0x0377u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            st = pr_vm_call_near(vm, 0x037Bu, 0x00BFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x0384u; break;
        case 0x0384u:
            vm->cpu.ip = 0x0384u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03C2u : 0x0386u; break;
        case 0x0386u:
            vm->cpu.ip = 0x0386u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x01u));
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu), (uint8_t)(0x01u));
            pc = 0x0390u; break;
        case 0x0390u:
            vm->cpu.ip = 0x0390u;
            pc = 0x0396u; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0396u; break;
        case 0x0396u:
            vm->cpu.ip = 0x0396u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x039Au; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x039Eu; break;
        case 0x039Eu:
            vm->cpu.ip = 0x039Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFAu))));
            pc = 0x03A2u; break;
        case 0x03A2u:
            vm->cpu.ip = 0x03A2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03A4u; break;
        case 0x03A4u:
            vm->cpu.ip = 0x03A4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x03A6u; break;
        case 0x03A6u:
            vm->cpu.ip = 0x03A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0113u))));
            pc = 0x03AAu; break;
        case 0x03AAu:
            vm->cpu.ip = 0x03AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03ABu; break;
        case 0x03ABu:
            vm->cpu.ip = 0x03ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03ADu; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x03AFu; break;
        case 0x03AFu:
            vm->cpu.ip = 0x03AFu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x03B0u; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03B1u; break;
        case 0x03B1u:
            vm->cpu.ip = 0x03B1u;
            st = pr_vm_call_far(vm, 0x03B6u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03B6u:
            vm->cpu.ip = 0x03B6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x03BBu; break;
        case 0x03BBu:
            vm->cpu.ip = 0x03BBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0392u : 0x03BDu; break;
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Fu), (uint8_t)(0x00u));
            pc = 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x03C4u; break;
        case 0x03C4u:
            vm->cpu.ip = 0x03C4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x03C5u; break;
        case 0x03C5u:
            vm->cpu.ip = 0x03C5u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_02ed(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_02ed(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
