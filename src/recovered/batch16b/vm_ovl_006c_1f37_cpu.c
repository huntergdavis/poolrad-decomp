#include "poolrad/batch16b_vm.h"

/* OVL_006C_1F37: canonical_seg=0x006C entry=0x1F37 reachable_end=0x2033 (252 code B, 252 bound B) */
pr_vm_status pr_vm_body_ovl_006c_1f37(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1F37u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1F37u:
            vm->cpu.ip = 0x1F37u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1F38u; break;
        case 0x1F38u:
            vm->cpu.ip = 0x1F38u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1F3Au; break;
        case 0x1F3Au:
            vm->cpu.ip = 0x1F3Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0214u));
            pc = 0x1F3Eu; break;
        case 0x1F3Eu:
            vm->cpu.ip = 0x1F3Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1F41u; break;
        case 0x1F41u:
            vm->cpu.ip = 0x1F41u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u))));
            pc = 0x1F45u; break;
        case 0x1F45u:
            vm->cpu.ip = 0x1F45u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1F4Au : 0x1F47u; break;
        case 0x1F47u:
            vm->cpu.ip = 0x1F47u;
            pc = 0x202Fu; break;
        case 0x1F4Au:
            vm->cpu.ip = 0x1F4Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1F4Eu; break;
        case 0x1F4Eu:
            vm->cpu.ip = 0x1F4Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.di));
            pc = 0x1F51u; break;
        case 0x1F51u:
            vm->cpu.ip = 0x1F51u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.es));
            pc = 0x1F54u; break;
        case 0x1F54u:
            vm->cpu.ip = 0x1F54u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFBu));
            pc = 0x1F58u; break;
        case 0x1F58u:
            vm->cpu.ip = 0x1F58u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F59u; break;
        case 0x1F59u:
            vm->cpu.ip = 0x1F59u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F5Au; break;
        case 0x1F5Au:
            vm->cpu.ip = 0x1F5Au;
            vm->cpu.di = (uint16_t)(0x1ED2u);
            pc = 0x1F5Du; break;
        case 0x1F5Du:
            vm->cpu.ip = 0x1F5Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1F5Eu; break;
        case 0x1F5Eu:
            vm->cpu.ip = 0x1F5Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F5Fu; break;
        case 0x1F5Fu:
            vm->cpu.ip = 0x1F5Fu;
            st = pr_vm_call_far(vm, 0x1F64u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F64u:
            vm->cpu.ip = 0x1F64u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1F67u; break;
        case 0x1F67u:
            vm->cpu.ip = 0x1F67u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1F68u; break;
        case 0x1F68u:
            vm->cpu.ip = 0x1F68u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F69u; break;
        case 0x1F69u:
            vm->cpu.ip = 0x1F69u;
            st = pr_vm_call_far(vm, 0x1F6Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F6Eu:
            vm->cpu.ip = 0x1F6Eu;
            vm->cpu.di = (uint16_t)(0x1ED8u);
            pc = 0x1F71u; break;
        case 0x1F71u:
            vm->cpu.ip = 0x1F71u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1F72u; break;
        case 0x1F72u:
            vm->cpu.ip = 0x1F72u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F73u; break;
        case 0x1F73u:
            vm->cpu.ip = 0x1F73u;
            st = pr_vm_call_far(vm, 0x1F78u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F78u:
            vm->cpu.ip = 0x1F78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x1F7Au; break;
        case 0x1F7Au:
            vm->cpu.ip = 0x1F7Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F7Bu; break;
        case 0x1F7Bu:
            vm->cpu.ip = 0x1F7Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1F7Du; break;
        case 0x1F7Du:
            vm->cpu.ip = 0x1F7Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F7Eu; break;
        case 0x1F7Eu:
            vm->cpu.ip = 0x1F7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1F80u; break;
        case 0x1F80u:
            vm->cpu.ip = 0x1F80u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F81u; break;
        case 0x1F81u:
            vm->cpu.ip = 0x1F81u;
            st = pr_vm_call_far(vm, 0x1F86u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F86u:
            vm->cpu.ip = 0x1F86u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x1F88u; break;
        case 0x1F88u:
            vm->cpu.ip = 0x1F88u;
            pc = pr_cc_e(&vm->cpu) ? 0x1F8Du : 0x1F8Au; break;
        case 0x1F8Au:
            vm->cpu.ip = 0x1F8Au;
            pc = 0x2010u; break;
        case 0x1F8Du:
            vm->cpu.ip = 0x1F8Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x1F91u; break;
        case 0x1F91u:
            vm->cpu.ip = 0x1F91u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1F92u; break;
        case 0x1F92u:
            vm->cpu.ip = 0x1F92u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F93u; break;
        case 0x1F93u:
            vm->cpu.ip = 0x1F93u;
            vm->cpu.di = (uint16_t)(0x1EE3u);
            pc = 0x1F96u; break;
        case 0x1F96u:
            vm->cpu.ip = 0x1F96u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1F97u; break;
        case 0x1F97u:
            vm->cpu.ip = 0x1F97u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1F98u; break;
        case 0x1F98u:
            vm->cpu.ip = 0x1F98u;
            st = pr_vm_call_far(vm, 0x1F9Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F9Du:
            vm->cpu.ip = 0x1F9Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x1F9Fu; break;
        case 0x1F9Fu:
            vm->cpu.ip = 0x1F9Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FA0u; break;
        case 0x1FA0u:
            vm->cpu.ip = 0x1FA0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1FA2u; break;
        case 0x1FA2u:
            vm->cpu.ip = 0x1FA2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FA3u; break;
        case 0x1FA3u:
            vm->cpu.ip = 0x1FA3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1FA5u; break;
        case 0x1FA5u:
            vm->cpu.ip = 0x1FA5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FA6u; break;
        case 0x1FA6u:
            vm->cpu.ip = 0x1FA6u;
            st = pr_vm_call_far(vm, 0x1FABu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FABu:
            vm->cpu.ip = 0x1FABu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x1FADu; break;
        case 0x1FADu:
            vm->cpu.ip = 0x1FADu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2010u : 0x1FAFu; break;
        case 0x1FAFu:
            vm->cpu.ip = 0x1FAFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1FB2u; break;
        case 0x1FB2u:
            vm->cpu.ip = 0x1FB2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1FB8u; break;
        case 0x1FB8u:
            vm->cpu.ip = 0x1FB8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1FE5u : 0x1FBAu; break;
        case 0x1FBAu:
            vm->cpu.ip = 0x1FBAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDECu));
            pc = 0x1FBEu; break;
        case 0x1FBEu:
            vm->cpu.ip = 0x1FBEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1FBFu; break;
        case 0x1FBFu:
            vm->cpu.ip = 0x1FBFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FC0u; break;
        case 0x1FC0u:
            vm->cpu.ip = 0x1FC0u;
            vm->cpu.di = (uint16_t)(0x1EF2u);
            pc = 0x1FC3u; break;
        case 0x1FC3u:
            vm->cpu.ip = 0x1FC3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1FC4u; break;
        case 0x1FC4u:
            vm->cpu.ip = 0x1FC4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FC5u; break;
        case 0x1FC5u:
            vm->cpu.ip = 0x1FC5u;
            st = pr_vm_call_far(vm, 0x1FCAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FCAu:
            vm->cpu.ip = 0x1FCAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1FCDu; break;
        case 0x1FCDu:
            vm->cpu.ip = 0x1FCDu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1FCEu; break;
        case 0x1FCEu:
            vm->cpu.ip = 0x1FCEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FCFu; break;
        case 0x1FCFu:
            vm->cpu.ip = 0x1FCFu;
            st = pr_vm_call_far(vm, 0x1FD4u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FD4u:
            vm->cpu.ip = 0x1FD4u;
            vm->cpu.di = (uint16_t)(0x1EFCu);
            pc = 0x1FD7u; break;
        case 0x1FD7u:
            vm->cpu.ip = 0x1FD7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1FD8u; break;
        case 0x1FD8u:
            vm->cpu.ip = 0x1FD8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FD9u; break;
        case 0x1FD9u:
            vm->cpu.ip = 0x1FD9u;
            st = pr_vm_call_far(vm, 0x1FDEu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FDEu:
            vm->cpu.ip = 0x1FDEu;
            st = pr_vm_call_far(vm, 0x1FE3u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FE3u:
            vm->cpu.ip = 0x1FE3u;
            pc = 0x2004u; break;
        case 0x1FE5u:
            vm->cpu.ip = 0x1FE5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDECu));
            pc = 0x1FE9u; break;
        case 0x1FE9u:
            vm->cpu.ip = 0x1FE9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1FEAu; break;
        case 0x1FEAu:
            vm->cpu.ip = 0x1FEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FEBu; break;
        case 0x1FEBu:
            vm->cpu.ip = 0x1FEBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1FEEu; break;
        case 0x1FEEu:
            vm->cpu.ip = 0x1FEEu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1FEFu; break;
        case 0x1FEFu:
            vm->cpu.ip = 0x1FEFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FF0u; break;
        case 0x1FF0u:
            vm->cpu.ip = 0x1FF0u;
            st = pr_vm_call_far(vm, 0x1FF5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FF5u:
            vm->cpu.ip = 0x1FF5u;
            vm->cpu.di = (uint16_t)(0x1F07u);
            pc = 0x1FF8u; break;
        case 0x1FF8u:
            vm->cpu.ip = 0x1FF8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1FF9u; break;
        case 0x1FF9u:
            vm->cpu.ip = 0x1FF9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1FFAu; break;
        case 0x1FFAu:
            vm->cpu.ip = 0x1FFAu;
            st = pr_vm_call_far(vm, 0x1FFFu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FFFu:
            vm->cpu.ip = 0x1FFFu;
            st = pr_vm_call_far(vm, 0x2004u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2004u:
            vm->cpu.ip = 0x2004u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2006u; break;
        case 0x2006u:
            vm->cpu.ip = 0x2006u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2007u; break;
        case 0x2007u:
            vm->cpu.ip = 0x2007u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2009u; break;
        case 0x2009u:
            vm->cpu.ip = 0x2009u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x200Au; break;
        case 0x200Au:
            vm->cpu.ip = 0x200Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x200Bu; break;
        case 0x200Bu:
            vm->cpu.ip = 0x200Bu;
            st = pr_vm_call_near(vm, 0x200Eu, 0x3291u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x200Eu:
            vm->cpu.ip = 0x200Eu;
            pc = 0x202Fu; break;
        case 0x2010u:
            vm->cpu.ip = 0x2010u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDECu));
            pc = 0x2014u; break;
        case 0x2014u:
            vm->cpu.ip = 0x2014u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2015u; break;
        case 0x2015u:
            vm->cpu.ip = 0x2015u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2016u; break;
        case 0x2016u:
            vm->cpu.ip = 0x2016u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2019u; break;
        case 0x2019u:
            vm->cpu.ip = 0x2019u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x201Au; break;
        case 0x201Au:
            vm->cpu.ip = 0x201Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x201Bu; break;
        case 0x201Bu:
            vm->cpu.ip = 0x201Bu;
            st = pr_vm_call_far(vm, 0x2020u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2020u:
            vm->cpu.ip = 0x2020u;
            vm->cpu.di = (uint16_t)(0x1F1Bu);
            pc = 0x2023u; break;
        case 0x2023u:
            vm->cpu.ip = 0x2023u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2024u; break;
        case 0x2024u:
            vm->cpu.ip = 0x2024u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2025u; break;
        case 0x2025u:
            vm->cpu.ip = 0x2025u;
            st = pr_vm_call_far(vm, 0x202Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x202Au:
            vm->cpu.ip = 0x202Au;
            st = pr_vm_call_far(vm, 0x202Fu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x202Fu:
            vm->cpu.ip = 0x202Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2031u; break;
        case 0x2031u:
            vm->cpu.ip = 0x2031u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2032u; break;
        case 0x2032u:
            vm->cpu.ip = 0x2032u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006c_1f37(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006c_1f37(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
