#include "poolrad/batch16a_vm.h"

/* OVL_001C_2CCF: canonical_seg=0x001C entry=0x2CCF reachable_end=0x2DD3 (260 code B, 260 bound B) */
pr_vm_status pr_vm_body_ovl_001c_2ccf(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2CCFu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2CCFu:
            vm->cpu.ip = 0x2CCFu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2CD0u; break;
        case 0x2CD0u:
            vm->cpu.ip = 0x2CD0u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2CD2u; break;
        case 0x2CD2u:
            vm->cpu.ip = 0x2CD2u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x2CD5u; break;
        case 0x2CD5u:
            vm->cpu.ip = 0x2CD5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2CD7u; break;
        case 0x2CD7u:
            vm->cpu.ip = 0x2CD7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CD8u; break;
        case 0x2CD8u:
            vm->cpu.ip = 0x2CD8u;
            st = pr_vm_call_far(vm, 0x2CDDu, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CDDu:
            vm->cpu.ip = 0x2CDDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7086u))));
            pc = 0x2CE0u; break;
        case 0x2CE0u:
            vm->cpu.ip = 0x2CE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CE1u; break;
        case 0x2CE1u:
            vm->cpu.ip = 0x2CE1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7046u))));
            pc = 0x2CE4u; break;
        case 0x2CE4u:
            vm->cpu.ip = 0x2CE4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CE5u; break;
        case 0x2CE5u:
            vm->cpu.ip = 0x2CE5u;
            st = pr_vm_call_far(vm, 0x2CEAu, 0x002Bu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CEAu:
            vm->cpu.ip = 0x2CEAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x2CEDu; break;
        case 0x2CEDu:
            vm->cpu.ip = 0x2CEDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x2CF0u; break;
        case 0x2CF0u:
            vm->cpu.ip = 0x2CF0u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x7FFFu));
            pc = 0x2CF3u; break;
        case 0x2CF3u:
            vm->cpu.ip = 0x2CF3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x2CF6u; break;
        case 0x2CF6u:
            vm->cpu.ip = 0x2CF6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2CF9u; break;
        case 0x2CF9u:
            vm->cpu.ip = 0x2CF9u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0xAC91u);
            pc = 0x2CFCu; break;
        case 0x2CFCu:
            vm->cpu.ip = 0x2CFCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D5Du : 0x2CFEu; break;
        case 0x2CFEu:
            vm->cpu.ip = 0x2CFEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x2D01u; break;
        case 0x2D01u:
            vm->cpu.ip = 0x2D01u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D02u; break;
        case 0x2D02u:
            vm->cpu.ip = 0x2D02u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x2D05u; break;
        case 0x2D05u:
            vm->cpu.ip = 0x2D05u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D06u; break;
        case 0x2D06u:
            vm->cpu.ip = 0x2D06u;
            st = pr_vm_call_far(vm, 0x2D0Bu, 0x03D5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D0Bu:
            vm->cpu.ip = 0x2D0Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AB1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2D0Eu; break;
        case 0x2D0Eu:
            vm->cpu.ip = 0x2D0Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4431u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2D13u; break;
        case 0x2D13u:
            vm->cpu.ip = 0x2D13u;
            pc = pr_cc_e(&vm->cpu) ? 0x2D5Bu : 0x2D15u; break;
        case 0x2D15u:
            vm->cpu.ip = 0x2D15u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2D1Au; break;
        case 0x2D1Au:
            vm->cpu.ip = 0x2D1Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D38u : 0x2D1Cu; break;
        case 0x2D1Cu:
            vm->cpu.ip = 0x2D1Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2D21u; break;
        case 0x2D21u:
            vm->cpu.ip = 0x2D21u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D38u : 0x2D23u; break;
        case 0x2D23u:
            vm->cpu.ip = 0x2D23u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2D28u; break;
        case 0x2D28u:
            vm->cpu.ip = 0x2D28u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D38u : 0x2D2Au; break;
        case 0x2D2Au:
            vm->cpu.ip = 0x2D2Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2D2Fu; break;
        case 0x2D2Fu:
            vm->cpu.ip = 0x2D2Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D38u : 0x2D31u; break;
        case 0x2D31u:
            vm->cpu.ip = 0x2D31u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E8u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2D36u; break;
        case 0x2D36u:
            vm->cpu.ip = 0x2D36u;
            pc = pr_cc_e(&vm->cpu) ? 0x2D5Bu : 0x2D38u; break;
        case 0x2D38u:
            vm->cpu.ip = 0x2D38u;
            st = pr_vm_call_far(vm, 0x2D3Du, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D3Du:
            vm->cpu.ip = 0x2D3Du;
            st = pr_vm_call_far(vm, 0x2D42u, 0x00BAu, 0x290Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D42u:
            vm->cpu.ip = 0x2D42u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E8u), (uint8_t)(0x00u));
            pc = 0x2D47u; break;
        case 0x2D47u:
            vm->cpu.ip = 0x2D47u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E5u), (uint8_t)(0x00u));
            pc = 0x2D4Cu; break;
        case 0x2D4Cu:
            vm->cpu.ip = 0x2D4Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E6u), (uint8_t)(0x00u));
            pc = 0x2D51u; break;
        case 0x2D51u:
            vm->cpu.ip = 0x2D51u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E0u), (uint8_t)(0x00u));
            pc = 0x2D56u; break;
        case 0x2D56u:
            vm->cpu.ip = 0x2D56u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E3u), (uint8_t)(0x00u));
            pc = 0x2D5Bu; break;
        case 0x2D5Bu:
            vm->cpu.ip = 0x2D5Bu;
            pc = 0x2DCFu; break;
        case 0x2D5Du:
            vm->cpu.ip = 0x2D5Du;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0001u);
            pc = 0x2D60u; break;
        case 0x2D60u:
            vm->cpu.ip = 0x2D60u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D6Cu : 0x2D62u; break;
        case 0x2D62u:
            vm->cpu.ip = 0x2D62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2D64u; break;
        case 0x2D64u:
            vm->cpu.ip = 0x2D64u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D65u; break;
        case 0x2D65u:
            vm->cpu.ip = 0x2D65u;
            st = pr_vm_call_far(vm, 0x2D6Au, 0x002Bu, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D6Au:
            vm->cpu.ip = 0x2D6Au;
            pc = 0x2DCFu; break;
        case 0x2D6Cu:
            vm->cpu.ip = 0x2D6Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0002u);
            pc = 0x2D6Fu; break;
        case 0x2D6Fu:
            vm->cpu.ip = 0x2D6Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D7Bu : 0x2D71u; break;
        case 0x2D71u:
            vm->cpu.ip = 0x2D71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2D73u; break;
        case 0x2D73u:
            vm->cpu.ip = 0x2D73u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D74u; break;
        case 0x2D74u:
            vm->cpu.ip = 0x2D74u;
            st = pr_vm_call_far(vm, 0x2D79u, 0x002Bu, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D79u:
            vm->cpu.ip = 0x2D79u;
            pc = 0x2DCFu; break;
        case 0x2D7Bu:
            vm->cpu.ip = 0x2D7Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x3A04u);
            pc = 0x2D7Eu; break;
        case 0x2D7Eu:
            vm->cpu.ip = 0x2D7Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2DA3u : 0x2D80u; break;
        case 0x2D80u:
            vm->cpu.ip = 0x2D80u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x84CCu)));
            pc = 0x2D83u; break;
        case 0x2D83u:
            vm->cpu.ip = 0x2D83u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0008u);
            pc = 0x2D86u; break;
        case 0x2D86u:
            vm->cpu.ip = 0x2D86u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2D93u : 0x2D88u; break;
        case 0x2D88u:
            vm->cpu.ip = 0x2D88u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2628u)));
            pc = 0x2D8Cu; break;
        case 0x2D8Cu:
            vm->cpu.ip = 0x2D8Cu;
            st = pr_vm_call_far(vm, 0x2D91u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D91u:
            vm->cpu.ip = 0x2D91u;
            pc = 0x2DA1u; break;
        case 0x2D93u:
            vm->cpu.ip = 0x2D93u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x000Au);
            pc = 0x2D96u; break;
        case 0x2D96u:
            vm->cpu.ip = 0x2D96u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2DA1u : 0x2D98u; break;
        case 0x2D98u:
            vm->cpu.ip = 0x2D98u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x262Au)));
            pc = 0x2D9Cu; break;
        case 0x2D9Cu:
            vm->cpu.ip = 0x2D9Cu;
            st = pr_vm_call_far(vm, 0x2DA1u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DA1u:
            vm->cpu.ip = 0x2DA1u;
            pc = 0x2DCFu; break;
        case 0x2DA3u:
            vm->cpu.ip = 0x2DA3u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x401Fu);
            pc = 0x2DA6u; break;
        case 0x2DA6u:
            vm->cpu.ip = 0x2DA6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2DAFu : 0x2DA8u; break;
        case 0x2DA8u:
            vm->cpu.ip = 0x2DA8u;
            st = pr_vm_call_far(vm, 0x2DADu, 0x002Bu, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DADu:
            vm->cpu.ip = 0x2DADu;
            pc = 0x2DCFu; break;
        case 0x2DAFu:
            vm->cpu.ip = 0x2DAFu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x4019u);
            pc = 0x2DB2u; break;
        case 0x2DB2u:
            vm->cpu.ip = 0x2DB2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2DCFu : 0x2DB4u; break;
        case 0x2DB4u:
            vm->cpu.ip = 0x2DB4u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x2DB9u; break;
        case 0x2DB9u:
            vm->cpu.ip = 0x2DB9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2DCFu : 0x2DBBu; break;
        case 0x2DBBu:
            vm->cpu.ip = 0x2DBBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x2DBEu; break;
        case 0x2DBEu:
            vm->cpu.ip = 0x2DBEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2DBFu; break;
        case 0x2DBFu:
            vm->cpu.ip = 0x2DBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x2DC2u; break;
        case 0x2DC2u:
            vm->cpu.ip = 0x2DC2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2DC3u; break;
        case 0x2DC3u:
            vm->cpu.ip = 0x2DC3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x2DC6u; break;
        case 0x2DC6u:
            vm->cpu.ip = 0x2DC6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2DC7u; break;
        case 0x2DC7u:
            vm->cpu.ip = 0x2DC7u;
            st = pr_vm_call_far(vm, 0x2DCCu, 0x03D5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2DCCu:
            vm->cpu.ip = 0x2DCCu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AB0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2DCFu; break;
        case 0x2DCFu:
            vm->cpu.ip = 0x2DCFu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2DD1u; break;
        case 0x2DD1u:
            vm->cpu.ip = 0x2DD1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2DD2u; break;
        case 0x2DD2u:
            vm->cpu.ip = 0x2DD2u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_2ccf(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_2ccf(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
