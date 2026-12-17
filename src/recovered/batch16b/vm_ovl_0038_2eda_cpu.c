#include "poolrad/batch16b_vm.h"

/* OVL_0038_2EDA: canonical_seg=0x0038 entry=0x2EDA reachable_end=0x2F4B (113 code B, 113 bound B) */
pr_vm_status pr_vm_body_ovl_0038_2eda(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2EDAu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2EDAu:
            vm->cpu.ip = 0x2EDAu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2EDBu; break;
        case 0x2EDBu:
            vm->cpu.ip = 0x2EDBu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2EDDu; break;
        case 0x2EDDu:
            vm->cpu.ip = 0x2EDDu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x2EE0u; break;
        case 0x2EE0u:
            vm->cpu.ip = 0x2EE0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x2EE3u; break;
        case 0x2EE3u:
            vm->cpu.ip = 0x2EE3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2EE6u; break;
        case 0x2EE6u:
            vm->cpu.ip = 0x2EE6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x2EE9u; break;
        case 0x2EE9u:
            vm->cpu.ip = 0x2EE9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x2EECu; break;
        case 0x2EECu:
            vm->cpu.ip = 0x2EECu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2EF0u; break;
        case 0x2EF0u:
            vm->cpu.ip = 0x2EF0u;
            pc = pr_cc_e(&vm->cpu) ? 0x2F0Du : 0x2EF2u; break;
        case 0x2EF2u:
            vm->cpu.ip = 0x2EF2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2EF5u; break;
        case 0x2EF5u:
            vm->cpu.ip = 0x2EF5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2EF8u; break;
        case 0x2EF8u:
            vm->cpu.ip = 0x2EF8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2EFBu; break;
        case 0x2EFBu:
            vm->cpu.ip = 0x2EFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Du))));
            pc = 0x2EFFu; break;
        case 0x2EFFu:
            vm->cpu.ip = 0x2EFFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F00u; break;
        case 0x2F00u:
            vm->cpu.ip = 0x2F00u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2F02u; break;
        case 0x2F02u:
            vm->cpu.ip = 0x2F02u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2F04u; break;
        case 0x2F04u:
            vm->cpu.ip = 0x2F04u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x2F05u; break;
        case 0x2F05u:
            vm->cpu.ip = 0x2F05u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F06u; break;
        case 0x2F06u:
            vm->cpu.ip = 0x2F06u;
            st = pr_vm_call_far(vm, 0x2F0Bu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F0Bu:
            vm->cpu.ip = 0x2F0Bu;
            pc = 0x2F45u; break;
        case 0x2F0Du:
            vm->cpu.ip = 0x2F0Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2F10u; break;
        case 0x2F10u:
            vm->cpu.ip = 0x2F10u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2F13u; break;
        case 0x2F13u:
            vm->cpu.ip = 0x2F13u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2F16u; break;
        case 0x2F16u:
            vm->cpu.ip = 0x2F16u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Du))));
            pc = 0x2F1Au; break;
        case 0x2F1Au:
            vm->cpu.ip = 0x2F1Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F1Bu; break;
        case 0x2F1Bu:
            vm->cpu.ip = 0x2F1Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2F1Du; break;
        case 0x2F1Du:
            vm->cpu.ip = 0x2F1Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F1Eu; break;
        case 0x2F1Eu:
            vm->cpu.ip = 0x2F1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x2F20u; break;
        case 0x2F20u:
            vm->cpu.ip = 0x2F20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F21u; break;
        case 0x2F21u:
            vm->cpu.ip = 0x2F21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2F23u; break;
        case 0x2F23u:
            vm->cpu.ip = 0x2F23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F24u; break;
        case 0x2F24u:
            vm->cpu.ip = 0x2F24u;
            st = pr_vm_call_far(vm, 0x2F29u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F29u:
            vm->cpu.ip = 0x2F29u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2F2Cu; break;
        case 0x2F2Cu:
            vm->cpu.ip = 0x2F2Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Du))));
            pc = 0x2F30u; break;
        case 0x2F30u:
            vm->cpu.ip = 0x2F30u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F31u; break;
        case 0x2F31u:
            vm->cpu.ip = 0x2F31u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2F34u; break;
        case 0x2F34u:
            vm->cpu.ip = 0x2F34u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2F37u; break;
        case 0x2F37u:
            vm->cpu.ip = 0x2F37u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2F39u; break;
        case 0x2F39u:
            vm->cpu.ip = 0x2F39u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2F3Bu; break;
        case 0x2F3Bu:
            vm->cpu.ip = 0x2F3Bu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x2F3Cu; break;
        case 0x2F3Cu:
            vm->cpu.ip = 0x2F3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F3Du; break;
        case 0x2F3Du:
            vm->cpu.ip = 0x2F3Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2F3Fu; break;
        case 0x2F3Fu:
            vm->cpu.ip = 0x2F3Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F40u; break;
        case 0x2F40u:
            vm->cpu.ip = 0x2F40u;
            st = pr_vm_call_far(vm, 0x2F45u, 0x00B0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F45u:
            vm->cpu.ip = 0x2F45u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2F47u; break;
        case 0x2F47u:
            vm->cpu.ip = 0x2F47u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2F48u; break;
        case 0x2F48u:
            vm->cpu.ip = 0x2F48u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_2eda(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_2eda(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
