#include "poolrad/batch16b_vm.h"

/* OVL_0068_073B: canonical_seg=0x0068 entry=0x073B reachable_end=0x07F4 (185 code B, 221 bound B) */
pr_vm_status pr_vm_body_ovl_0068_073b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x073Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x073Cu; break;
        case 0x073Cu:
            vm->cpu.ip = 0x073Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x073Eu; break;
        case 0x073Eu:
            vm->cpu.ip = 0x073Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2628u)));
            pc = 0x0742u; break;
        case 0x0742u:
            vm->cpu.ip = 0x0742u;
            st = pr_vm_call_far(vm, 0x0747u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x074Au; break;
        case 0x074Au:
            vm->cpu.ip = 0x074Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x074Cu; break;
        case 0x074Cu:
            vm->cpu.ip = 0x074Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x074Eu; break;
        case 0x074Eu:
            vm->cpu.ip = 0x074Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AADu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x0756u; break;
        case 0x0756u:
            vm->cpu.ip = 0x0756u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0759u; break;
        case 0x0759u:
            vm->cpu.ip = 0x0759u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x075Bu; break;
        case 0x075Bu:
            vm->cpu.ip = 0x075Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x075Du; break;
        case 0x075Du:
            vm->cpu.ip = 0x075Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x0761u; break;
        case 0x0761u:
            vm->cpu.ip = 0x0761u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AAEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x0765u; break;
        case 0x0765u:
            vm->cpu.ip = 0x0765u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AADu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x076Au; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            pc = pr_cc_ge(&vm->cpu) ? 0x0771u : 0x076Cu; break;
        case 0x076Cu:
            vm->cpu.ip = 0x076Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AADu), (uint8_t)(0x0Fu));
            pc = 0x0771u; break;
        case 0x0771u:
            vm->cpu.ip = 0x0771u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AADu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Fu); }
            pc = 0x0776u; break;
        case 0x0776u:
            vm->cpu.ip = 0x0776u;
            pc = pr_cc_le(&vm->cpu) ? 0x077Du : 0x0778u; break;
        case 0x0778u:
            vm->cpu.ip = 0x0778u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AADu), (uint8_t)(0x00u));
            pc = 0x077Du; break;
        case 0x077Du:
            vm->cpu.ip = 0x077Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AAEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0782u; break;
        case 0x0782u:
            vm->cpu.ip = 0x0782u;
            pc = pr_cc_ge(&vm->cpu) ? 0x0789u : 0x0784u; break;
        case 0x0784u:
            vm->cpu.ip = 0x0784u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu), (uint8_t)(0x0Fu));
            pc = 0x0789u; break;
        case 0x0789u:
            vm->cpu.ip = 0x0789u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AAEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Fu); }
            pc = 0x078Eu; break;
        case 0x078Eu:
            vm->cpu.ip = 0x078Eu;
            pc = pr_cc_le(&vm->cpu) ? 0x0795u : 0x0790u; break;
        case 0x0790u:
            vm->cpu.ip = 0x0790u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu), (uint8_t)(0x00u));
            pc = 0x0795u; break;
        case 0x0795u:
            vm->cpu.ip = 0x0795u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0798u; break;
        case 0x0798u:
            vm->cpu.ip = 0x0798u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0799u; break;
        case 0x0799u:
            vm->cpu.ip = 0x0799u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x079Cu; break;
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x079Du; break;
        case 0x079Du:
            vm->cpu.ip = 0x079Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x07A0u; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07A1u; break;
        case 0x07A1u:
            vm->cpu.ip = 0x07A1u;
            st = pr_vm_call_far(vm, 0x07A6u, 0x03D5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07A6u:
            vm->cpu.ip = 0x07A6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AB0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07A9u; break;
        case 0x07A9u:
            vm->cpu.ip = 0x07A9u;
            vm->cpu.di = (uint16_t)(0x6DDEu);
            pc = 0x07ACu; break;
        case 0x07ACu:
            vm->cpu.ip = 0x07ACu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x07ADu; break;
        case 0x07ADu:
            vm->cpu.ip = 0x07ADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x07AEu; break;
        case 0x07AEu:
            vm->cpu.ip = 0x07AEu;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x07B1u; break;
        case 0x07B1u:
            vm->cpu.ip = 0x07B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07B2u; break;
        case 0x07B2u:
            vm->cpu.ip = 0x07B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07B5u; break;
        case 0x07B5u:
            vm->cpu.ip = 0x07B5u;
            st = pr_vm_call_far(vm, 0x07BAu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07BAu:
            vm->cpu.ip = 0x07BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x07BDu; break;
        case 0x07BDu:
            vm->cpu.ip = 0x07BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07BEu; break;
        case 0x07BEu:
            vm->cpu.ip = 0x07BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x07C1u; break;
        case 0x07C1u:
            vm->cpu.ip = 0x07C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07C2u; break;
        case 0x07C2u:
            vm->cpu.ip = 0x07C2u;
            st = pr_vm_call_far(vm, 0x07C7u, 0x03D5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07C7u:
            vm->cpu.ip = 0x07C7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AB1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x07CAu; break;
        case 0x07CAu:
            vm->cpu.ip = 0x07CAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x07CEu; break;
        case 0x07CEu:
            vm->cpu.ip = 0x07CEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u)));
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x07D6u; break;
        case 0x07D6u:
            vm->cpu.ip = 0x07D6u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x07D8u; break;
        case 0x07D8u:
            vm->cpu.ip = 0x07D8u;
            pc = pr_cc_be(&vm->cpu) ? 0x07E7u : 0x07DAu; break;
        case 0x07DAu:
            vm->cpu.ip = 0x07DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07DCu; break;
        case 0x07DCu:
            vm->cpu.ip = 0x07DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07DDu; break;
        case 0x07DDu:
            vm->cpu.ip = 0x07DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x07DFu; break;
        case 0x07DFu:
            vm->cpu.ip = 0x07DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07E0u; break;
        case 0x07E0u:
            vm->cpu.ip = 0x07E0u;
            st = pr_vm_call_far(vm, 0x07E5u, 0x008Cu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07E5u:
            vm->cpu.ip = 0x07E5u;
            pc = 0x07F2u; break;
        case 0x07E7u:
            vm->cpu.ip = 0x07E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07E9u; break;
        case 0x07E9u:
            vm->cpu.ip = 0x07E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07EAu; break;
        case 0x07EAu:
            vm->cpu.ip = 0x07EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x07ECu; break;
        case 0x07ECu:
            vm->cpu.ip = 0x07ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x07EDu; break;
        case 0x07EDu:
            vm->cpu.ip = 0x07EDu;
            st = pr_vm_call_far(vm, 0x07F2u, 0x008Cu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07F2u:
            vm->cpu.ip = 0x07F2u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x07F3u; break;
        case 0x07F3u:
            vm->cpu.ip = 0x07F3u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0068_073b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0068u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0068_073b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
