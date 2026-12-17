#include "poolrad/batch16a_vm.h"

/* OVL_0020_0D38: canonical_seg=0x0020 entry=0x0D38 reachable_end=0x0E2E (246 code B, 405 bound B) */
pr_vm_status pr_vm_body_ovl_0020_0d38(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0D38u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0D38u:
            vm->cpu.ip = 0x0D38u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0D39u; break;
        case 0x0D39u:
            vm->cpu.ip = 0x0D39u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0D3Bu; break;
        case 0x0D3Bu:
            vm->cpu.ip = 0x0D3Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Cu));
            pc = 0x0D3Eu; break;
        case 0x0D3Eu:
            vm->cpu.ip = 0x0D3Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0D42u; break;
        case 0x0D42u:
            vm->cpu.ip = 0x0D42u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0D45u; break;
        case 0x0D45u:
            vm->cpu.ip = 0x0D45u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D49u; break;
        case 0x0D49u:
            vm->cpu.ip = 0x0D49u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D4Eu : 0x0D4Bu; break;
        case 0x0D4Bu:
            vm->cpu.ip = 0x0D4Bu;
            pc = 0x0E24u; break;
        case 0x0D4Eu:
            vm->cpu.ip = 0x0D4Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D51u; break;
        case 0x0D51u:
            vm->cpu.ip = 0x0D51u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D55u; break;
        case 0x0D55u:
            vm->cpu.ip = 0x0D55u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D5Au : 0x0D57u; break;
        case 0x0D57u:
            vm->cpu.ip = 0x0D57u;
            pc = 0x0E18u; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x0D5Du; break;
        case 0x0D5Du:
            vm->cpu.ip = 0x0D5Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D5Eu; break;
        case 0x0D5Eu:
            vm->cpu.ip = 0x0D5Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D5Fu; break;
        case 0x0D5Fu:
            vm->cpu.ip = 0x0D5Fu;
            vm->cpu.di = (uint16_t)(0x0D20u);
            pc = 0x0D62u; break;
        case 0x0D62u:
            vm->cpu.ip = 0x0D62u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D63u; break;
        case 0x0D63u:
            vm->cpu.ip = 0x0D63u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D64u; break;
        case 0x0D64u:
            vm->cpu.ip = 0x0D64u;
            st = pr_vm_call_far(vm, 0x0D69u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D69u:
            vm->cpu.ip = 0x0D69u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE5u));
            pc = 0x0D6Cu; break;
        case 0x0D6Cu:
            vm->cpu.ip = 0x0D6Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D6Du; break;
        case 0x0D6Du:
            vm->cpu.ip = 0x0D6Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D6Eu; break;
        case 0x0D6Eu:
            vm->cpu.ip = 0x0D6Eu;
            vm->cpu.di = (uint16_t)(0x0D27u);
            pc = 0x0D71u; break;
        case 0x0D71u:
            vm->cpu.ip = 0x0D71u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D72u; break;
        case 0x0D72u:
            vm->cpu.ip = 0x0D72u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D73u; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            st = pr_vm_call_far(vm, 0x0D78u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D78u:
            vm->cpu.ip = 0x0D78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0D7Au; break;
        case 0x0D7Au:
            vm->cpu.ip = 0x0D7Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D7Eu; break;
        case 0x0D7Eu:
            vm->cpu.ip = 0x0D7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0D80u; break;
        case 0x0D80u:
            vm->cpu.ip = 0x0D80u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D81u; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D83u; break;
        case 0x0D83u:
            vm->cpu.ip = 0x0D83u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D84u; break;
        case 0x0D84u:
            vm->cpu.ip = 0x0D84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D86u; break;
        case 0x0D86u:
            vm->cpu.ip = 0x0D86u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D87u; break;
        case 0x0D87u:
            vm->cpu.ip = 0x0D87u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x0D8Au; break;
        case 0x0D8Au:
            vm->cpu.ip = 0x0D8Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D8Bu; break;
        case 0x0D8Bu:
            vm->cpu.ip = 0x0D8Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D8Cu; break;
        case 0x0D8Cu:
            vm->cpu.ip = 0x0D8Cu;
            st = pr_vm_call_far(vm, 0x0D91u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D94u; break;
        case 0x0D94u:
            vm->cpu.ip = 0x0D94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0D97u; break;
        case 0x0D97u:
            vm->cpu.ip = 0x0D97u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x0D99u; break;
        case 0x0D99u:
            vm->cpu.ip = 0x0D99u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DA7u : 0x0D9Bu; break;
        case 0x0D9Bu:
            vm->cpu.ip = 0x0D9Bu;
            st = pr_vm_call_far(vm, 0x0DA0u, 0x008Fu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            st = pr_vm_call_far(vm, 0x0DA5u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DA5u:
            vm->cpu.ip = 0x0DA5u;
            pc = 0x0DDBu; break;
        case 0x0DA7u:
            vm->cpu.ip = 0x0DA7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x49u);
            pc = 0x0DA9u; break;
        case 0x0DA9u:
            vm->cpu.ip = 0x0DA9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DB1u : 0x0DABu; break;
        case 0x0DABu:
            vm->cpu.ip = 0x0DABu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DACu; break;
        case 0x0DACu:
            vm->cpu.ip = 0x0DACu;
            st = pr_vm_call_near(vm, 0x0DAFu, 0x0C06u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DAFu:
            vm->cpu.ip = 0x0DAFu;
            pc = 0x0DDBu; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x0DB3u; break;
        case 0x0DB3u:
            vm->cpu.ip = 0x0DB3u;
            pc = pr_cc_e(&vm->cpu) ? 0x0DB9u : 0x0DB5u; break;
        case 0x0DB5u:
            vm->cpu.ip = 0x0DB5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0DB7u; break;
        case 0x0DB7u:
            vm->cpu.ip = 0x0DB7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DBFu : 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0DBDu; break;
        case 0x0DBDu:
            vm->cpu.ip = 0x0DBDu;
            pc = 0x0DDBu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x0DC1u; break;
        case 0x0DC1u:
            vm->cpu.ip = 0x0DC1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DCEu : 0x0DC3u; break;
        case 0x0DC3u:
            vm->cpu.ip = 0x0DC3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DC7u; break;
        case 0x0DC7u:
            vm->cpu.ip = 0x0DC7u;
            st = pr_vm_call_far(vm, 0x0DCCu, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DCCu:
            vm->cpu.ip = 0x0DCCu;
            pc = 0x0DDBu; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x0DD0u; break;
        case 0x0DD0u:
            vm->cpu.ip = 0x0DD0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DDBu : 0x0DD2u; break;
        case 0x0DD2u:
            vm->cpu.ip = 0x0DD2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DD5u; break;
        case 0x0DD5u:
            vm->cpu.ip = 0x0DD5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DD6u; break;
        case 0x0DD6u:
            vm->cpu.ip = 0x0DD6u;
            st = pr_vm_call_far(vm, 0x0DDBu, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DDBu:
            vm->cpu.ip = 0x0DDBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0DE3u; break;
        case 0x0DE3u:
            vm->cpu.ip = 0x0DE3u;
            st = pr_vm_call_far(vm, 0x0DE8u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DE8u:
            vm->cpu.ip = 0x0DE8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0DEBu; break;
        case 0x0DEBu:
            vm->cpu.ip = 0x0DEBu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0DECu; break;
        case 0x0DECu:
            vm->cpu.ip = 0x0DECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DEDu; break;
        case 0x0DEDu:
            vm->cpu.ip = 0x0DEDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DF0u; break;
        case 0x0DF0u:
            vm->cpu.ip = 0x0DF0u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0DF1u; break;
        case 0x0DF1u:
            vm->cpu.ip = 0x0DF1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DF2u; break;
        case 0x0DF2u:
            vm->cpu.ip = 0x0DF2u;
            st = pr_vm_call_far(vm, 0x0DF7u, 0x008Fu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DF7u:
            vm->cpu.ip = 0x0DF7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0DFAu; break;
        case 0x0DFAu:
            vm->cpu.ip = 0x0DFAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DFEu; break;
        case 0x0DFEu:
            vm->cpu.ip = 0x0DFEu;
            pc = pr_cc_e(&vm->cpu) ? 0x0E09u : 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E03u; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E07u; break;
        case 0x0E07u:
            vm->cpu.ip = 0x0E07u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E0Du : 0x0E09u; break;
        case 0x0E09u:
            vm->cpu.ip = 0x0E09u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0E0Du; break;
        case 0x0E0Du:
            vm->cpu.ip = 0x0E0Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E11u; break;
        case 0x0E11u:
            vm->cpu.ip = 0x0E11u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E16u : 0x0E13u; break;
        case 0x0E13u:
            vm->cpu.ip = 0x0E13u;
            pc = 0x0D5Au; break;
        case 0x0E16u:
            vm->cpu.ip = 0x0E16u;
            pc = 0x0E22u; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            st = pr_vm_call_far(vm, 0x0E1Du, 0x008Fu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E1Du:
            vm->cpu.ip = 0x0E1Du;
            st = pr_vm_call_far(vm, 0x0E22u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            pc = 0x0E28u; break;
        case 0x0E24u:
            vm->cpu.ip = 0x0E24u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E25u; break;
        case 0x0E25u:
            vm->cpu.ip = 0x0E25u;
            st = pr_vm_call_near(vm, 0x0E28u, 0x0C06u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E28u:
            vm->cpu.ip = 0x0E28u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0E2Au; break;
        case 0x0E2Au:
            vm->cpu.ip = 0x0E2Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0E2Bu; break;
        case 0x0E2Bu:
            vm->cpu.ip = 0x0E2Bu;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0020_0d38(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0020u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0020_0d38(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
