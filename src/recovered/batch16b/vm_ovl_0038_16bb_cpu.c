#include "poolrad/batch16b_vm.h"

/* OVL_0038_16BB: canonical_seg=0x0038 entry=0x16BB reachable_end=0x16E6 (43 code B, 43 bound B) */
pr_vm_status pr_vm_body_ovl_0038_16bb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x16BBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x16BBu:
            vm->cpu.ip = 0x16BBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x16BCu; break;
        case 0x16BCu:
            vm->cpu.ip = 0x16BCu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x16BEu; break;
        case 0x16BEu:
            vm->cpu.ip = 0x16BEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x16C1u; break;
        case 0x16C1u:
            vm->cpu.ip = 0x16C1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x16C6u; break;
        case 0x16C6u:
            vm->cpu.ip = 0x16C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x16CAu; break;
        case 0x16CAu:
            vm->cpu.ip = 0x16CAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x16CFu; break;
        case 0x16CFu:
            vm->cpu.ip = 0x16CFu;
            pc = pr_cc_e(&vm->cpu) ? 0x16E2u : 0x16D1u; break;
        case 0x16D1u:
            vm->cpu.ip = 0x16D1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x16D4u; break;
        case 0x16D4u:
            vm->cpu.ip = 0x16D4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x16D7u; break;
        case 0x16D7u:
            vm->cpu.ip = 0x16D7u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x16DAu; break;
        case 0x16DAu:
            vm->cpu.ip = 0x16DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16DBu; break;
        case 0x16DBu:
            vm->cpu.ip = 0x16DBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x16DDu; break;
        case 0x16DDu:
            vm->cpu.ip = 0x16DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16DEu; break;
        case 0x16DEu:
            vm->cpu.ip = 0x16DEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x16DFu; break;
        case 0x16DFu:
            vm->cpu.ip = 0x16DFu;
            st = pr_vm_call_near(vm, 0x16E2u, 0x15EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16E2u:
            vm->cpu.ip = 0x16E2u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x16E3u; break;
        case 0x16E3u:
            vm->cpu.ip = 0x16E3u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_16bb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_16bb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
