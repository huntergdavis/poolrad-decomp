#include "poolrad/batch15b_vm.h"

/* RES_00BA_01FB: canonical_seg=0x00BA entry=0x01FB reachable_end=0x0282 (135 code B, 135 bound B) */
pr_vm_status pr_vm_body_res_00ba_01fb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x01FBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x01FBu:
            vm->cpu.ip = 0x01FBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x01FCu; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x01FEu; break;
        case 0x01FEu:
            vm->cpu.ip = 0x01FEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0205u; break;
        case 0x0205u:
            vm->cpu.ip = 0x0205u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0207u; break;
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x020Bu; break;
        case 0x020Bu:
            vm->cpu.ip = 0x020Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x020Du; break;
        case 0x020Du:
            vm->cpu.ip = 0x020Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x5582u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0212u; break;
        case 0x0212u:
            vm->cpu.ip = 0x0212u;
            pc = pr_cc_ne(&vm->cpu) ? 0x027Eu : 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0217u; break;
        case 0x0217u:
            vm->cpu.ip = 0x0217u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0037u)));
            pc = 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0000u);
            pc = 0x021Eu; break;
        case 0x021Eu:
            vm->cpu.ip = 0x021Eu;
            pc = pr_cc_b(&vm->cpu) ? 0x0236u : 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0096u);
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pc = pr_cc_a(&vm->cpu) ? 0x0236u : 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0072u))));
            pc = 0x022Cu; break;
        case 0x022Cu:
            vm->cpu.ip = 0x022Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x022Fu; break;
        case 0x022Fu:
            vm->cpu.ip = 0x022Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            pc = 0x0254u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0097u);
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            pc = pr_cc_b(&vm->cpu) ? 0x024Bu : 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x018Fu);
            pc = 0x023Eu; break;
        case 0x023Eu:
            vm->cpu.ip = 0x023Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x024Bu : 0x0240u; break;
        case 0x0240u:
            vm->cpu.ip = 0x0240u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0243u; break;
        case 0x0243u:
            vm->cpu.ip = 0x0243u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu), (uint8_t)(0x09u));
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pc = 0x0254u; break;
        case 0x024Bu:
            vm->cpu.ip = 0x024Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x024Eu; break;
        case 0x024Eu:
            vm->cpu.ip = 0x024Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu), (uint8_t)(0x06u));
            pc = 0x0254u; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0257u; break;
        case 0x0257u:
            vm->cpu.ip = 0x0257u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x025Cu; break;
        case 0x025Cu:
            vm->cpu.ip = 0x025Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x027Eu : 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x011Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x09u); }
            pc = 0x0267u; break;
        case 0x0267u:
            vm->cpu.ip = 0x0267u;
            pc = pr_cc_a(&vm->cpu) ? 0x027Eu : 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x026Cu; break;
        case 0x026Cu:
            vm->cpu.ip = 0x026Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu))));
            pc = 0x0271u; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0273u; break;
        case 0x0273u:
            vm->cpu.ip = 0x0273u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x0276u; break;
        case 0x0276u:
            vm->cpu.ip = 0x0276u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0279u; break;
        case 0x0279u:
            vm->cpu.ip = 0x0279u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x027Eu; break;
        case 0x027Eu:
            vm->cpu.ip = 0x027Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_01fb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_01fb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
