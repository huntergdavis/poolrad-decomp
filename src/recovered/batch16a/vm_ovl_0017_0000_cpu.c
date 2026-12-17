#include "poolrad/batch16a_vm.h"

/* OVL_0017_0000: canonical_seg=0x0017 entry=0x0000 reachable_end=0x004A (74 code B, 518 bound B) */
pr_vm_status pr_vm_body_ovl_0017_0000(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0000u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0000u:
            vm->cpu.ip = 0x0000u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0001u; break;
        case 0x0001u:
            vm->cpu.ip = 0x0001u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0003u; break;
        case 0x0003u:
            vm->cpu.ip = 0x0003u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x0006u; break;
        case 0x0006u:
            vm->cpu.ip = 0x0006u;
            st = pr_vm_call_far(vm, 0x000Bu, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x000Bu:
            vm->cpu.ip = 0x000Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x000Eu; break;
        case 0x000Eu:
            vm->cpu.ip = 0x000Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0011u; break;
        case 0x0011u:
            vm->cpu.ip = 0x0011u;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x0014u; break;
        case 0x0014u:
            vm->cpu.ip = 0x0014u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0017u; break;
        case 0x0017u:
            vm->cpu.ip = 0x0017u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0019u; break;
        case 0x0019u:
            vm->cpu.ip = 0x0019u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x001Cu; break;
        case 0x001Cu:
            vm->cpu.ip = 0x001Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x001Fu; break;
        case 0x001Fu:
            vm->cpu.ip = 0x001Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0022u; break;
        case 0x0022u:
            vm->cpu.ip = 0x0022u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0025u; break;
        case 0x0025u:
            vm->cpu.ip = 0x0025u;
            st = pr_vm_call_far(vm, 0x002Au, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x002Au:
            vm->cpu.ip = 0x002Au;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x002Du; break;
        case 0x002Du:
            vm->cpu.ip = 0x002Du;
            pc = pr_cc_g(&vm->cpu) ? 0x003Fu : 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            pc = pr_cc_l(&vm->cpu) ? 0x0036u : 0x0031u; break;
        case 0x0031u:
            vm->cpu.ip = 0x0031u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0034u; break;
        case 0x0034u:
            vm->cpu.ip = 0x0034u;
            pc = pr_cc_ae(&vm->cpu) ? 0x003Fu : 0x0036u; break;
        case 0x0036u:
            vm->cpu.ip = 0x0036u;
            st = pr_vm_call_far(vm, 0x003Bu, 0x0A40u, 0x02FDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x003Du; break;
        case 0x003Du:
            vm->cpu.ip = 0x003Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0025u : 0x003Fu; break;
        case 0x003Fu:
            vm->cpu.ip = 0x003Fu;
            st = pr_vm_call_far(vm, 0x0044u, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0044u:
            vm->cpu.ip = 0x0044u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0046u; break;
        case 0x0046u:
            vm->cpu.ip = 0x0046u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0047u; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0017_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0017u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0017_0000(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
