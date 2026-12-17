#include "poolrad/batch16c_vm.h"

/* OVL_0077_0D70: canonical_seg=0x0077 entry=0x0D70 reachable_end=0x0E63 (243 code B, 392 bound B) */
pr_vm_status pr_vm_body_ovl_0077_0d70(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0D70u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0D70u:
            vm->cpu.ip = 0x0D70u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0D71u; break;
        case 0x0D71u:
            vm->cpu.ip = 0x0D71u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0D73u; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0028u));
            pc = 0x0D76u; break;
        case 0x0D76u:
            vm->cpu.ip = 0x0D76u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0D7Au; break;
        case 0x0D7Au:
            vm->cpu.ip = 0x0D7Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0034u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D82u; break;
        case 0x0D82u:
            vm->cpu.ip = 0x0D82u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D9Bu : 0x0D84u; break;
        case 0x0D84u:
            vm->cpu.ip = 0x0D84u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x0D87u; break;
        case 0x0D87u:
            vm->cpu.ip = 0x0D87u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D88u; break;
        case 0x0D88u:
            vm->cpu.ip = 0x0D88u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D89u; break;
        case 0x0D89u:
            vm->cpu.ip = 0x0D89u;
            vm->cpu.di = (uint16_t)(0x0D20u);
            pc = 0x0D8Cu; break;
        case 0x0D8Cu:
            vm->cpu.ip = 0x0D8Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D8Du; break;
        case 0x0D8Du:
            vm->cpu.ip = 0x0D8Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D8Eu; break;
        case 0x0D8Eu:
            vm->cpu.ip = 0x0D8Eu;
            st = pr_vm_call_far(vm, 0x0D93u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            st = pr_vm_call_far(vm, 0x0D98u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D98u:
            vm->cpu.ip = 0x0D98u;
            pc = 0x0E49u; break;
        case 0x0D9Bu:
            vm->cpu.ip = 0x0D9Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0D9Eu; break;
        case 0x0D9Eu:
            vm->cpu.ip = 0x0D9Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DA1u; break;
        case 0x0DA1u:
            vm->cpu.ip = 0x0DA1u;
            st = pr_vm_call_far(vm, 0x0DA6u, 0x0096u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DA6u:
            vm->cpu.ip = 0x0DA6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0DA8u; break;
        case 0x0DA8u:
            vm->cpu.ip = 0x0DA8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DB1u : 0x0DAAu; break;
        case 0x0DAAu:
            vm->cpu.ip = 0x0DAAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0DAEu; break;
        case 0x0DAEu:
            vm->cpu.ip = 0x0DAEu;
            pc = 0x0E49u; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DB4u; break;
        case 0x0DB4u:
            vm->cpu.ip = 0x0DB4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            pc = pr_cc_a(&vm->cpu) ? 0x0DCFu : 0x0DBBu; break;
        case 0x0DBBu:
            vm->cpu.ip = 0x0DBBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DBEu; break;
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0DC3u; break;
        case 0x0DC3u:
            vm->cpu.ip = 0x0DC3u;
            pc = pr_cc_a(&vm->cpu) ? 0x0DCFu : 0x0DC5u; break;
        case 0x0DC5u:
            vm->cpu.ip = 0x0DC5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DC8u; break;
        case 0x0DC8u:
            vm->cpu.ip = 0x0DC8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0DCDu; break;
        case 0x0DCDu:
            vm->cpu.ip = 0x0DCDu;
            pc = pr_cc_be(&vm->cpu) ? 0x0E45u : 0x0DCFu; break;
        case 0x0DCFu:
            vm->cpu.ip = 0x0DCFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0DD3u; break;
        case 0x0DD3u:
            vm->cpu.ip = 0x0DD3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0DD7u; break;
        case 0x0DD7u:
            vm->cpu.ip = 0x0DD7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DD9u; break;
        case 0x0DD9u:
            vm->cpu.ip = 0x0DD9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DDAu; break;
        case 0x0DDAu:
            vm->cpu.ip = 0x0DDAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x0DDCu; break;
        case 0x0DDCu:
            vm->cpu.ip = 0x0DDCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DE0u; break;
        case 0x0DE0u:
            vm->cpu.ip = 0x0DE0u;
            st = pr_vm_call_far(vm, 0x0DE5u, 0x00BAu, 0x1816u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DE5u:
            vm->cpu.ip = 0x0DE5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0DE9u; break;
        case 0x0DE9u:
            vm->cpu.ip = 0x0DE9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0DECu; break;
        case 0x0DECu:
            vm->cpu.ip = 0x0DECu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DEEu; break;
        case 0x0DEEu:
            vm->cpu.ip = 0x0DEEu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0DEFu; break;
        case 0x0DEFu:
            vm->cpu.ip = 0x0DEFu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0DF0u; break;
        case 0x0DF0u:
            vm->cpu.ip = 0x0DF0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E24u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DF3u; break;
        case 0x0DF3u:
            vm->cpu.ip = 0x0DF3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E25u), (uint8_t)(0x15u));
            pc = 0x0DF8u; break;
        case 0x0DF8u:
            vm->cpu.ip = 0x0DF8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DFAu; break;
        case 0x0DFAu:
            vm->cpu.ip = 0x0DFAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DFBu; break;
        case 0x0DFBu:
            vm->cpu.ip = 0x0DFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x0DFDu; break;
        case 0x0DFDu:
            vm->cpu.ip = 0x0DFDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DFEu; break;
        case 0x0DFEu:
            vm->cpu.ip = 0x0DFEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E01u; break;
        case 0x0E01u:
            vm->cpu.ip = 0x0E01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0E03u; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E04u; break;
        case 0x0E04u:
            vm->cpu.ip = 0x0E04u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0E06u; break;
        case 0x0E06u:
            vm->cpu.ip = 0x0E06u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E07u; break;
        case 0x0E07u:
            vm->cpu.ip = 0x0E07u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0E09u; break;
        case 0x0E09u:
            vm->cpu.ip = 0x0E09u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E0Au; break;
        case 0x0E0Au:
            vm->cpu.ip = 0x0E0Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD9u));
            pc = 0x0E0Du; break;
        case 0x0E0Du:
            vm->cpu.ip = 0x0E0Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E0Eu; break;
        case 0x0E0Eu:
            vm->cpu.ip = 0x0E0Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E0Fu; break;
        case 0x0E0Fu:
            vm->cpu.ip = 0x0E0Fu;
            vm->cpu.di = (uint16_t)(0x0D32u);
            pc = 0x0E12u; break;
        case 0x0E12u:
            vm->cpu.ip = 0x0E12u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E13u; break;
        case 0x0E13u:
            vm->cpu.ip = 0x0E13u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E14u; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            st = pr_vm_call_far(vm, 0x0E19u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E19u:
            vm->cpu.ip = 0x0E19u;
            st = pr_vm_call_far(vm, 0x0E1Eu, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E1Eu:
            vm->cpu.ip = 0x0E1Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE7u));
            pc = 0x0E21u; break;
        case 0x0E21u:
            vm->cpu.ip = 0x0E21u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E23u; break;
        case 0x0E23u:
            vm->cpu.ip = 0x0E23u;
            vm->cpu.di = (uint16_t)(0x0D58u);
            pc = 0x0E26u; break;
        case 0x0E26u:
            vm->cpu.ip = 0x0E26u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E27u; break;
        case 0x0E27u:
            vm->cpu.ip = 0x0E27u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E28u; break;
        case 0x0E28u:
            vm->cpu.ip = 0x0E28u;
            st = pr_vm_call_far(vm, 0x0E2Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E2Du:
            vm->cpu.ip = 0x0E2Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0E2Fu; break;
        case 0x0E2Fu:
            vm->cpu.ip = 0x0E2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E30u; break;
        case 0x0E30u:
            vm->cpu.ip = 0x0E30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0E32u; break;
        case 0x0E32u:
            vm->cpu.ip = 0x0E32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E33u; break;
        case 0x0E33u:
            vm->cpu.ip = 0x0E33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0E35u; break;
        case 0x0E35u:
            vm->cpu.ip = 0x0E35u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E36u; break;
        case 0x0E36u:
            vm->cpu.ip = 0x0E36u;
            st = pr_vm_call_far(vm, 0x0E3Bu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E3Bu:
            vm->cpu.ip = 0x0E3Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x0E3Du; break;
        case 0x0E3Du:
            vm->cpu.ip = 0x0E3Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E43u : 0x0E3Fu; break;
        case 0x0E3Fu:
            vm->cpu.ip = 0x0E3Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0E43u; break;
        case 0x0E43u:
            vm->cpu.ip = 0x0E43u;
            pc = 0x0E49u; break;
        case 0x0E45u:
            vm->cpu.ip = 0x0E45u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0E49u; break;
        case 0x0E49u:
            vm->cpu.ip = 0x0E49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E4Bu; break;
        case 0x0E4Bu:
            vm->cpu.ip = 0x0E4Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E4Cu; break;
        case 0x0E4Cu:
            vm->cpu.ip = 0x0E4Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x0E4Eu; break;
        case 0x0E4Eu:
            vm->cpu.ip = 0x0E4Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E4Fu; break;
        case 0x0E4Fu:
            vm->cpu.ip = 0x0E4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0E51u; break;
        case 0x0E51u:
            vm->cpu.ip = 0x0E51u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E52u; break;
        case 0x0E52u:
            vm->cpu.ip = 0x0E52u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0E54u; break;
        case 0x0E54u:
            vm->cpu.ip = 0x0E54u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E55u; break;
        case 0x0E55u:
            vm->cpu.ip = 0x0E55u;
            st = pr_vm_call_far(vm, 0x0E5Au, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E5Au:
            vm->cpu.ip = 0x0E5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0E5Du; break;
        case 0x0E5Du:
            vm->cpu.ip = 0x0E5Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0E5Fu; break;
        case 0x0E5Fu:
            vm->cpu.ip = 0x0E5Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0E60u; break;
        case 0x0E60u:
            vm->cpu.ip = 0x0E60u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_0d70(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0077u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0077_0d70(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
