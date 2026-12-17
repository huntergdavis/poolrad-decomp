#include "poolrad/batch16b_vm.h"

/* OVL_006A_04A1: canonical_seg=0x006A entry=0x04A1 reachable_end=0x056E (205 code B, 259 bound B) */
pr_vm_status pr_vm_body_ovl_006a_04a1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x04A1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x04A1u:
            vm->cpu.ip = 0x04A1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x04A2u; break;
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x04A4u; break;
        case 0x04A4u:
            vm->cpu.ip = 0x04A4u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Eu));
            pc = 0x04A7u; break;
        case 0x04A7u:
            vm->cpu.ip = 0x04A7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x04ABu; break;
        case 0x04ABu:
            vm->cpu.ip = 0x04ABu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(0xFFFFu));
            pc = 0x04B0u; break;
        case 0x04B0u:
            vm->cpu.ip = 0x04B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x04B2u; break;
        case 0x04B2u:
            vm->cpu.ip = 0x04B2u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DB5u), (uint16_t)(vm->cpu.ax));
            pc = 0x04B5u; break;
        case 0x04B5u:
            vm->cpu.ip = 0x04B5u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DB7u), (uint16_t)(vm->cpu.ax));
            pc = 0x04B8u; break;
        case 0x04B8u:
            vm->cpu.ip = 0x04B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04BAu; break;
        case 0x04BAu:
            vm->cpu.ip = 0x04BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04BCu; break;
        case 0x04BCu:
            vm->cpu.ip = 0x04BCu;
            st = pr_vm_call_near(vm, 0x04BFu, 0x036Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04BFu:
            vm->cpu.ip = 0x04BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x04C1u; break;
        case 0x04C1u:
            vm->cpu.ip = 0x04C1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04C6u : 0x04C3u; break;
        case 0x04C3u:
            vm->cpu.ip = 0x04C3u;
            pc = 0x055Fu; break;
        case 0x04C6u:
            vm->cpu.ip = 0x04C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04C8u; break;
        case 0x04C8u:
            vm->cpu.ip = 0x04C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04C9u; break;
        case 0x04C9u:
            vm->cpu.ip = 0x04C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04CBu; break;
        case 0x04CBu:
            vm->cpu.ip = 0x04CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04CCu; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04D0u; break;
        case 0x04D0u:
            vm->cpu.ip = 0x04D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04D1u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x04D4u; break;
        case 0x04D4u:
            vm->cpu.ip = 0x04D4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04D5u; break;
        case 0x04D5u:
            vm->cpu.ip = 0x04D5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            st = pr_vm_call_far(vm, 0x04DBu, 0x0085u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04DBu:
            vm->cpu.ip = 0x04DBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04DEu; break;
        case 0x04DEu:
            vm->cpu.ip = 0x04DEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04E2u; break;
        case 0x04E2u:
            vm->cpu.ip = 0x04E2u;
            pc = pr_cc_e(&vm->cpu) ? 0x0528u : 0x04E4u; break;
        case 0x04E4u:
            vm->cpu.ip = 0x04E4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x01u));
            pc = 0x04E8u; break;
        case 0x04E8u:
            vm->cpu.ip = 0x04E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04EAu; break;
        case 0x04EAu:
            vm->cpu.ip = 0x04EAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04EBu; break;
        case 0x04EBu:
            vm->cpu.ip = 0x04EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x04EDu; break;
        case 0x04EDu:
            vm->cpu.ip = 0x04EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04EEu; break;
        case 0x04EEu:
            vm->cpu.ip = 0x04EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F1u; break;
        case 0x04F1u:
            vm->cpu.ip = 0x04F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x04F3u; break;
        case 0x04F3u:
            vm->cpu.ip = 0x04F3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F4u; break;
        case 0x04F4u:
            vm->cpu.ip = 0x04F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04F6u; break;
        case 0x04F6u:
            vm->cpu.ip = 0x04F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F7u; break;
        case 0x04F7u:
            vm->cpu.ip = 0x04F7u;
            st = pr_vm_call_far(vm, 0x04FCu, 0x03F1u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04FCu:
            vm->cpu.ip = 0x04FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04FEu; break;
        case 0x04FEu:
            vm->cpu.ip = 0x04FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04FFu; break;
        case 0x04FFu:
            vm->cpu.ip = 0x04FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0501u; break;
        case 0x0501u:
            vm->cpu.ip = 0x0501u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0502u; break;
        case 0x0502u:
            vm->cpu.ip = 0x0502u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0505u; break;
        case 0x0505u:
            vm->cpu.ip = 0x0505u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0507u; break;
        case 0x0507u:
            vm->cpu.ip = 0x0507u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0508u; break;
        case 0x0508u:
            vm->cpu.ip = 0x0508u;
            st = pr_vm_call_far(vm, 0x050Du, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x050Du:
            vm->cpu.ip = 0x050Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0510u; break;
        case 0x0510u:
            vm->cpu.ip = 0x0510u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0511u; break;
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0513u; break;
        case 0x0513u:
            vm->cpu.ip = 0x0513u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0514u; break;
        case 0x0514u:
            vm->cpu.ip = 0x0514u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0516u; break;
        case 0x0516u:
            vm->cpu.ip = 0x0516u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x051Au; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x051Bu; break;
        case 0x051Bu:
            vm->cpu.ip = 0x051Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x051Cu; break;
        case 0x051Cu:
            vm->cpu.ip = 0x051Cu;
            st = pr_vm_call_far(vm, 0x0521u, 0x0096u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0521u:
            vm->cpu.ip = 0x0521u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(0xFFFFu));
            pc = 0x0526u; break;
        case 0x0526u:
            vm->cpu.ip = 0x0526u;
            pc = 0x0556u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x052Cu; break;
        case 0x052Cu:
            vm->cpu.ip = 0x052Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0534u : 0x052Eu; break;
        case 0x052Eu:
            vm->cpu.ip = 0x052Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x01u));
            pc = 0x0532u; break;
        case 0x0532u:
            vm->cpu.ip = 0x0532u;
            pc = 0x0556u; break;
        case 0x0534u:
            vm->cpu.ip = 0x0534u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0538u; break;
        case 0x0538u:
            vm->cpu.ip = 0x0538u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x053Cu; break;
        case 0x053Cu:
            vm->cpu.ip = 0x053Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE2u));
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0540u; break;
        case 0x0540u:
            vm->cpu.ip = 0x0540u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0541u; break;
        case 0x0541u:
            vm->cpu.ip = 0x0541u;
            vm->cpu.di = (uint16_t)(0x0489u);
            pc = 0x0544u; break;
        case 0x0544u:
            vm->cpu.ip = 0x0544u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0545u; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0546u; break;
        case 0x0546u:
            vm->cpu.ip = 0x0546u;
            st = pr_vm_call_far(vm, 0x054Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x054Du; break;
        case 0x054Du:
            vm->cpu.ip = 0x054Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x054Eu; break;
        case 0x054Eu:
            vm->cpu.ip = 0x054Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0550u; break;
        case 0x0550u:
            vm->cpu.ip = 0x0550u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0551u; break;
        case 0x0551u:
            vm->cpu.ip = 0x0551u;
            st = pr_vm_call_far(vm, 0x0556u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0556u:
            vm->cpu.ip = 0x0556u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x055Au; break;
        case 0x055Au:
            vm->cpu.ip = 0x055Au;
            pc = pr_cc_e(&vm->cpu) ? 0x055Fu : 0x055Cu; break;
        case 0x055Cu:
            vm->cpu.ip = 0x055Cu;
            pc = 0x04C6u; break;
        case 0x055Fu:
            vm->cpu.ip = 0x055Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0563u; break;
        case 0x0563u:
            vm->cpu.ip = 0x0563u;
            pc = pr_cc_e(&vm->cpu) ? 0x056Au : 0x0565u; break;
        case 0x0565u:
            vm->cpu.ip = 0x0565u;
            st = pr_vm_call_far(vm, 0x056Au, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x056Du; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_04a1(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_04a1(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
