#include "poolrad/batch16a_vm.h"

/* OVL_0038_05EB: canonical_seg=0x0038 entry=0x05EB reachable_end=0x0647 (92 code B, 92 bound B) */
pr_vm_status pr_vm_body_ovl_0038_05eb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x05EBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x05EBu:
            vm->cpu.ip = 0x05EBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x05ECu; break;
        case 0x05ECu:
            vm->cpu.ip = 0x05ECu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x05EEu; break;
        case 0x05EEu:
            vm->cpu.ip = 0x05EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x05F1u; break;
        case 0x05F1u:
            vm->cpu.ip = 0x05F1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x05F4u; break;
        case 0x05F4u:
            vm->cpu.ip = 0x05F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x05F6u; break;
        case 0x05F6u:
            vm->cpu.ip = 0x05F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05F7u; break;
        case 0x05F7u:
            vm->cpu.ip = 0x05F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x05FAu; break;
        case 0x05FAu:
            vm->cpu.ip = 0x05FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x05FEu; break;
        case 0x05FEu:
            vm->cpu.ip = 0x05FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05FFu; break;
        case 0x05FFu:
            vm->cpu.ip = 0x05FFu;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x0602u; break;
        case 0x0602u:
            vm->cpu.ip = 0x0602u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0604u; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            st = pr_vm_call_near(vm, 0x0607u, 0x001Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0607u:
            vm->cpu.ip = 0x0607u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0609u; break;
        case 0x0609u:
            vm->cpu.ip = 0x0609u;
            pc = pr_cc_e(&vm->cpu) ? 0x0643u : 0x060Bu; break;
        case 0x060Bu:
            vm->cpu.ip = 0x060Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x060Eu; break;
        case 0x060Eu:
            vm->cpu.ip = 0x060Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x011Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0614u; break;
        case 0x0614u:
            vm->cpu.ip = 0x0614u;
            pc = pr_cc_be(&vm->cpu) ? 0x0643u : 0x0616u; break;
        case 0x0616u:
            vm->cpu.ip = 0x0616u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x00u));
            pc = 0x061Bu; break;
        case 0x061Bu:
            vm->cpu.ip = 0x061Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x061Eu; break;
        case 0x061Eu:
            vm->cpu.ip = 0x061Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0621u; break;
        case 0x0621u:
            vm->cpu.ip = 0x0621u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0623u; break;
        case 0x0623u:
            vm->cpu.ip = 0x0623u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0624u; break;
        case 0x0624u:
            vm->cpu.ip = 0x0624u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0626u; break;
        case 0x0626u:
            vm->cpu.ip = 0x0626u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0627u; break;
        case 0x0627u:
            vm->cpu.ip = 0x0627u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0629u; break;
        case 0x0629u:
            vm->cpu.ip = 0x0629u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x062Au; break;
        case 0x062Au:
            vm->cpu.ip = 0x062Au;
            st = pr_vm_call_far(vm, 0x062Fu, 0x00B0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x062Fu:
            vm->cpu.ip = 0x062Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0634u; break;
        case 0x0634u:
            vm->cpu.ip = 0x0634u;
            pc = pr_cc_e(&vm->cpu) ? 0x0643u : 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x063Au; break;
        case 0x063Au:
            vm->cpu.ip = 0x063Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x063Eu; break;
        case 0x063Eu:
            vm->cpu.ip = 0x063Eu;
            st = pr_vm_call_far(vm, 0x0643u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0643u:
            vm->cpu.ip = 0x0643u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0644u; break;
        case 0x0644u:
            vm->cpu.ip = 0x0644u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_05eb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_05eb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
