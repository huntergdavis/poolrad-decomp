#include "poolrad/batch16a_vm.h"

/* OVL_001C_03B4: canonical_seg=0x001C entry=0x03B4 reachable_end=0x044B (151 code B, 156 bound B) */
pr_vm_status pr_vm_body_ovl_001c_03b4(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x03B4u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x03B5u; break;
        case 0x03B5u:
            vm->cpu.ip = 0x03B5u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x03BAu; break;
        case 0x03BAu:
            vm->cpu.ip = 0x03BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x03BCu; break;
        case 0x03BCu:
            vm->cpu.ip = 0x03BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03BDu; break;
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            st = pr_vm_call_far(vm, 0x03C2u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x03C4u; break;
        case 0x03C4u:
            vm->cpu.ip = 0x03C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03C5u; break;
        case 0x03C5u:
            vm->cpu.ip = 0x03C5u;
            st = pr_vm_call_far(vm, 0x03CAu, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03CAu:
            vm->cpu.ip = 0x03CAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6F81u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x03CDu; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x03CFu; break;
        case 0x03CFu:
            vm->cpu.ip = 0x03CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03D0u; break;
        case 0x03D0u:
            vm->cpu.ip = 0x03D0u;
            st = pr_vm_call_far(vm, 0x03D5u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0580u), (uint16_t)(vm->cpu.ax));
            pc = 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x03E0u; break;
        case 0x03E0u:
            vm->cpu.ip = 0x03E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            st = pr_vm_call_far(vm, 0x03E6u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03E6u:
            vm->cpu.ip = 0x03E6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6F82u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x03E9u; break;
        case 0x03E9u:
            vm->cpu.ip = 0x03E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x03ECu; break;
        case 0x03ECu:
            vm->cpu.ip = 0x03ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03EDu; break;
        case 0x03EDu:
            vm->cpu.ip = 0x03EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F1u; break;
        case 0x03F1u:
            vm->cpu.ip = 0x03F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x03F4u; break;
        case 0x03F4u:
            vm->cpu.ip = 0x03F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F5u; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            st = pr_vm_call_far(vm, 0x03FAu, 0x002Bu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03FAu:
            vm->cpu.ip = 0x03FAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03FCu; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u), (uint16_t)(vm->cpu.ax));
            pc = 0x0405u; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0409u; break;
        case 0x0409u:
            vm->cpu.ip = 0x0409u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0580u)));
            pc = 0x040Eu; break;
        case 0x040Eu:
            vm->cpu.ip = 0x040Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u)));
            pc = 0x0417u; break;
        case 0x0417u:
            vm->cpu.ip = 0x0417u;
            pc = pr_cc_ae(&vm->cpu) ? 0x042Bu : 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x041Du; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0580u)));
            pc = 0x0422u; break;
        case 0x0422u:
            vm->cpu.ip = 0x0422u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0426u; break;
        case 0x0426u:
            vm->cpu.ip = 0x0426u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u), (uint16_t)(vm->cpu.ax));
            pc = 0x042Bu; break;
        case 0x042Bu:
            vm->cpu.ip = 0x042Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F81u))));
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x042Fu; break;
        case 0x042Fu:
            vm->cpu.ip = 0x042Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F82u))));
            pc = 0x0432u; break;
        case 0x0432u:
            vm->cpu.ip = 0x0432u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0433u; break;
        case 0x0433u:
            vm->cpu.ip = 0x0433u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0437u; break;
        case 0x0437u:
            vm->cpu.ip = 0x0437u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u))));
            pc = 0x043Cu; break;
        case 0x043Cu:
            vm->cpu.ip = 0x043Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x043Du; break;
        case 0x043Du:
            vm->cpu.ip = 0x043Du;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x0440u; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0441u; break;
        case 0x0441u:
            vm->cpu.ip = 0x0441u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0442u; break;
        case 0x0442u:
            vm->cpu.ip = 0x0442u;
            st = pr_vm_call_far(vm, 0x0447u, 0x002Bu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x044Au; break;
        case 0x044Au:
            vm->cpu.ip = 0x044Au;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_03b4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_03b4(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
