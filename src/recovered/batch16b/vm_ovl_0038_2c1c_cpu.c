#include "poolrad/batch16b_vm.h"

/* OVL_0038_2C1C: canonical_seg=0x0038 entry=0x2C1C reachable_end=0x2D38 (284 code B, 284 bound B) */
pr_vm_status pr_vm_body_ovl_0038_2c1c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2C1Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2C1Cu:
            vm->cpu.ip = 0x2C1Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2C1Du; break;
        case 0x2C1Du:
            vm->cpu.ip = 0x2C1Du;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2C1Fu; break;
        case 0x2C1Fu:
            vm->cpu.ip = 0x2C1Fu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x2C22u; break;
        case 0x2C22u:
            vm->cpu.ip = 0x2C22u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2C25u; break;
        case 0x2C25u:
            vm->cpu.ip = 0x2C25u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x2C2Au; break;
        case 0x2C2Au:
            vm->cpu.ip = 0x2C2Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x2C2Eu; break;
        case 0x2C2Eu:
            vm->cpu.ip = 0x2C2Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x2C32u; break;
        case 0x2C32u:
            vm->cpu.ip = 0x2C32u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x2C35u; break;
        case 0x2C35u:
            vm->cpu.ip = 0x2C35u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x2C39u; break;
        case 0x2C39u:
            vm->cpu.ip = 0x2C39u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2C3Bu; break;
        case 0x2C3Bu:
            vm->cpu.ip = 0x2C3Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C3Cu; break;
        case 0x2C3Cu:
            vm->cpu.ip = 0x2C3Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x2C3Eu; break;
        case 0x2C3Eu:
            vm->cpu.ip = 0x2C3Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C3Fu; break;
        case 0x2C3Fu:
            vm->cpu.ip = 0x2C3Fu;
            st = pr_vm_call_far(vm, 0x2C44u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C44u:
            vm->cpu.ip = 0x2C44u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x2C46u; break;
        case 0x2C46u:
            vm->cpu.ip = 0x2C46u;
            pc = pr_cc_be(&vm->cpu) ? 0x2C4Bu : 0x2C48u; break;
        case 0x2C48u:
            vm->cpu.ip = 0x2C48u;
            pc = 0x2D32u; break;
        case 0x2C4Bu:
            vm->cpu.ip = 0x2C4Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2C4Eu; break;
        case 0x2C4Eu:
            vm->cpu.ip = 0x2C4Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2C51u; break;
        case 0x2C51u:
            vm->cpu.ip = 0x2C51u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x2C55u; break;
        case 0x2C55u:
            vm->cpu.ip = 0x2C55u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x2C59u; break;
        case 0x2C59u:
            vm->cpu.ip = 0x2C59u;
            st = pr_vm_call_far(vm, 0x2C5Eu, 0x00BAu, 0x255Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C5Eu:
            vm->cpu.ip = 0x2C5Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x2C60u; break;
        case 0x2C60u:
            vm->cpu.ip = 0x2C60u;
            pc = pr_cc_b(&vm->cpu) ? 0x2C65u : 0x2C62u; break;
        case 0x2C62u:
            vm->cpu.ip = 0x2C62u;
            pc = 0x2D32u; break;
        case 0x2C65u:
            vm->cpu.ip = 0x2C65u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2C68u; break;
        case 0x2C68u:
            vm->cpu.ip = 0x2C68u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2C6Bu; break;
        case 0x2C6Bu:
            vm->cpu.ip = 0x2C6Bu;
            st = pr_vm_call_far(vm, 0x2C70u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C70u:
            vm->cpu.ip = 0x2C70u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2C73u; break;
        case 0x2C73u:
            vm->cpu.ip = 0x2C73u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2C76u; break;
        case 0x2C76u:
            vm->cpu.ip = 0x2C76u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2C79u; break;
        case 0x2C79u:
            vm->cpu.ip = 0x2C79u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x2C7Cu; break;
        case 0x2C7Cu:
            vm->cpu.ip = 0x2C7Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2C7Du; break;
        case 0x2C7Du:
            vm->cpu.ip = 0x2C7Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2C7Eu; break;
        case 0x2C7Eu:
            vm->cpu.ip = 0x2C7Eu;
            vm->cpu.di = (uint16_t)(0x2C11u);
            pc = 0x2C81u; break;
        case 0x2C81u:
            vm->cpu.ip = 0x2C81u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2C82u; break;
        case 0x2C82u:
            vm->cpu.ip = 0x2C82u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2C83u; break;
        case 0x2C83u:
            vm->cpu.ip = 0x2C83u;
            st = pr_vm_call_far(vm, 0x2C88u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C88u:
            vm->cpu.ip = 0x2C88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2C8Au; break;
        case 0x2C8Au:
            vm->cpu.ip = 0x2C8Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C8Bu; break;
        case 0x2C8Bu:
            vm->cpu.ip = 0x2C8Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2C8Du; break;
        case 0x2C8Du:
            vm->cpu.ip = 0x2C8Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C8Eu; break;
        case 0x2C8Eu:
            vm->cpu.ip = 0x2C8Eu;
            st = pr_vm_call_far(vm, 0x2C93u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C93u:
            vm->cpu.ip = 0x2C93u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x2C95u; break;
        case 0x2C95u:
            vm->cpu.ip = 0x2C95u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C96u; break;
        case 0x2C96u:
            vm->cpu.ip = 0x2C96u;
            st = pr_vm_call_far(vm, 0x2C9Bu, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C9Bu:
            vm->cpu.ip = 0x2C9Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2C9Eu; break;
        case 0x2C9Eu:
            vm->cpu.ip = 0x2C9Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2CA1u; break;
        case 0x2CA1u:
            vm->cpu.ip = 0x2CA1u;
            st = pr_vm_call_far(vm, 0x2CA6u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CA6u:
            vm->cpu.ip = 0x2CA6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CA7u; break;
        case 0x2CA7u:
            vm->cpu.ip = 0x2CA7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2CAAu; break;
        case 0x2CAAu:
            vm->cpu.ip = 0x2CAAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2CADu; break;
        case 0x2CADu:
            vm->cpu.ip = 0x2CADu;
            st = pr_vm_call_far(vm, 0x2CB2u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CB2u:
            vm->cpu.ip = 0x2CB2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CB3u; break;
        case 0x2CB3u:
            vm->cpu.ip = 0x2CB3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x2CB7u; break;
        case 0x2CB7u:
            vm->cpu.ip = 0x2CB7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x2CBBu; break;
        case 0x2CBBu:
            vm->cpu.ip = 0x2CBBu;
            st = pr_vm_call_far(vm, 0x2CC0u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CC0u:
            vm->cpu.ip = 0x2CC0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CC1u; break;
        case 0x2CC1u:
            vm->cpu.ip = 0x2CC1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x2CC5u; break;
        case 0x2CC5u:
            vm->cpu.ip = 0x2CC5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x2CC9u; break;
        case 0x2CC9u:
            vm->cpu.ip = 0x2CC9u;
            st = pr_vm_call_far(vm, 0x2CCEu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CCEu:
            vm->cpu.ip = 0x2CCEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CCFu; break;
        case 0x2CCFu:
            vm->cpu.ip = 0x2CCFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2CD1u; break;
        case 0x2CD1u:
            vm->cpu.ip = 0x2CD1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CD2u; break;
        case 0x2CD2u:
            vm->cpu.ip = 0x2CD2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Eu));
            pc = 0x2CD4u; break;
        case 0x2CD4u:
            vm->cpu.ip = 0x2CD4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CD5u; break;
        case 0x2CD5u:
            vm->cpu.ip = 0x2CD5u;
            st = pr_vm_call_far(vm, 0x2CDAu, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CDAu:
            vm->cpu.ip = 0x2CDAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x2CDEu; break;
        case 0x2CDEu:
            vm->cpu.ip = 0x2CDEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x2CE2u; break;
        case 0x2CE2u:
            vm->cpu.ip = 0x2CE2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x2CE4u; break;
        case 0x2CE4u:
            vm->cpu.ip = 0x2CE4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CE5u; break;
        case 0x2CE5u:
            vm->cpu.ip = 0x2CE5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2CE7u; break;
        case 0x2CE7u:
            vm->cpu.ip = 0x2CE7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CE8u; break;
        case 0x2CE8u:
            vm->cpu.ip = 0x2CE8u;
            st = pr_vm_call_far(vm, 0x2CEDu, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2CEDu:
            vm->cpu.ip = 0x2CEDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CEEu; break;
        case 0x2CEEu:
            vm->cpu.ip = 0x2CEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x2CF0u; break;
        case 0x2CF0u:
            vm->cpu.ip = 0x2CF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CF1u; break;
        case 0x2CF1u:
            vm->cpu.ip = 0x2CF1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x2CF5u; break;
        case 0x2CF5u:
            vm->cpu.ip = 0x2CF5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x2CF9u; break;
        case 0x2CF9u:
            vm->cpu.ip = 0x2CF9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x2CFBu; break;
        case 0x2CFBu:
            vm->cpu.ip = 0x2CFBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CFCu; break;
        case 0x2CFCu:
            vm->cpu.ip = 0x2CFCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2CFEu; break;
        case 0x2CFEu:
            vm->cpu.ip = 0x2CFEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2CFFu; break;
        case 0x2CFFu:
            vm->cpu.ip = 0x2CFFu;
            st = pr_vm_call_far(vm, 0x2D04u, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D04u:
            vm->cpu.ip = 0x2D04u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D05u; break;
        case 0x2D05u:
            vm->cpu.ip = 0x2D05u;
            st = pr_vm_call_far(vm, 0x2D0Au, 0x00B0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D0Au:
            vm->cpu.ip = 0x2D0Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2D0Du; break;
        case 0x2D0Du:
            vm->cpu.ip = 0x2D0Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2D10u; break;
        case 0x2D10u:
            vm->cpu.ip = 0x2D10u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x79u));
            pc = 0x2D12u; break;
        case 0x2D12u:
            vm->cpu.ip = 0x2D12u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D13u; break;
        case 0x2D13u:
            vm->cpu.ip = 0x2D13u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2D16u; break;
        case 0x2D16u:
            vm->cpu.ip = 0x2D16u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2D19u; break;
        case 0x2D19u:
            vm->cpu.ip = 0x2D19u;
            st = pr_vm_call_far(vm, 0x2D1Eu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D1Eu:
            vm->cpu.ip = 0x2D1Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2D21u; break;
        case 0x2D21u:
            vm->cpu.ip = 0x2D21u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2D24u; break;
        case 0x2D24u:
            vm->cpu.ip = 0x2D24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x50u));
            pc = 0x2D26u; break;
        case 0x2D26u:
            vm->cpu.ip = 0x2D26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D27u; break;
        case 0x2D27u:
            vm->cpu.ip = 0x2D27u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2D29u; break;
        case 0x2D29u:
            vm->cpu.ip = 0x2D29u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2D2Bu; break;
        case 0x2D2Bu:
            vm->cpu.ip = 0x2D2Bu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x2D2Cu; break;
        case 0x2D2Cu:
            vm->cpu.ip = 0x2D2Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2D2Du; break;
        case 0x2D2Du:
            vm->cpu.ip = 0x2D2Du;
            st = pr_vm_call_far(vm, 0x2D32u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2D32u:
            vm->cpu.ip = 0x2D32u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2D34u; break;
        case 0x2D34u:
            vm->cpu.ip = 0x2D34u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2D35u; break;
        case 0x2D35u:
            vm->cpu.ip = 0x2D35u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_2c1c(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_2c1c(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
