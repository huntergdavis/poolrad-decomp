#include "poolrad/batch15a_vm.h"

/* RES_0A40_029C: canonical_seg=0x0A40 entry=0x029C reachable_end=0x02BD (33 code B, 33 bound B) */
pr_vm_status pr_vm_body_res_0a40_029c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x029Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x029Cu:
            vm->cpu.ip = 0x029Cu;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x02A2u; break;
        case 0x02A2u:
            vm->cpu.ip = 0x02A2u;
            vm->cpu.dx = (uint16_t)(pr_vm_or16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x02A4u; break;
        case 0x02A4u:
            vm->cpu.ip = 0x02A4u;
            pc = pr_cc_e(&vm->cpu) ? 0x02BAu : 0x02A6u; break;
        case 0x02A6u:
            vm->cpu.ip = 0x02A6u;
            vm->cpu.ax = (uint16_t)(0x0040u);
            pc = 0x02A9u; break;
        case 0x02A9u:
            vm->cpu.ip = 0x02A9u;
            vm->cpu.es = (uint16_t)(vm->cpu.ax);
            pc = 0x02ABu; break;
        case 0x02ABu:
            vm->cpu.ip = 0x02ABu;
            vm->cpu.di = (uint16_t)(pr_vm_xor16(vm, vm->cpu.di, vm->cpu.di));
            pc = 0x02ADu; break;
        case 0x02ADu:
            vm->cpu.ip = 0x02ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x84FCu)));
            pc = 0x02B4u; break;
        case 0x02B4u:
            vm->cpu.ip = 0x02B4u;
            st = pr_vm_call_near(vm, 0x02B7u, 0x02BDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02B7u:
            vm->cpu.ip = 0x02B7u;
            vm->cpu.dx = (uint16_t)(pr_vm_dec16(vm, vm->cpu.dx));
            pc = 0x02B8u; break;
        case 0x02B8u:
            vm->cpu.ip = 0x02B8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x02B0u : 0x02BAu; break;
        case 0x02BAu:
            vm->cpu.ip = 0x02BAu;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0a40_029c(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0A40u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0a40_029c(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
