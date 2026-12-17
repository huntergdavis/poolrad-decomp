#include "poolrad/batch15b_vm.h"

/* OVL_0025_06FB: canonical_seg=0x0025 entry=0x06FB reachable_end=0x0756 (91 code B, 91 bound B) */
pr_vm_status pr_vm_body_ovl_0025_06fb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x06FBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x06FBu:
            vm->cpu.ip = 0x06FBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x06FCu; break;
        case 0x06FCu:
            vm->cpu.ip = 0x06FCu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x06FEu; break;
        case 0x06FEu:
            vm->cpu.ip = 0x06FEu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x0701u; break;
        case 0x0701u:
            vm->cpu.ip = 0x0701u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x04u));
            pc = 0x0705u; break;
        case 0x0705u:
            vm->cpu.ip = 0x0705u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x4900u); }
            pc = 0x070Au; break;
        case 0x070Au:
            vm->cpu.ip = 0x070Au;
            pc = pr_cc_b(&vm->cpu) ? 0x0717u : 0x070Cu; break;
        case 0x070Cu:
            vm->cpu.ip = 0x070Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x4CFFu); }
            pc = 0x0711u; break;
        case 0x0711u:
            vm->cpu.ip = 0x0711u;
            pc = pr_cc_a(&vm->cpu) ? 0x0717u : 0x0713u; break;
        case 0x0713u:
            vm->cpu.ip = 0x0713u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0717u; break;
        case 0x0717u:
            vm->cpu.ip = 0x0717u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x6B00u); }
            pc = 0x071Cu; break;
        case 0x071Cu:
            vm->cpu.ip = 0x071Cu;
            pc = pr_cc_b(&vm->cpu) ? 0x0729u : 0x071Eu; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x6EFFu); }
            pc = 0x0723u; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            pc = pr_cc_a(&vm->cpu) ? 0x0729u : 0x0725u; break;
        case 0x0725u:
            vm->cpu.ip = 0x0725u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0729u; break;
        case 0x0729u:
            vm->cpu.ip = 0x0729u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x9700u); }
            pc = 0x072Eu; break;
        case 0x072Eu:
            vm->cpu.ip = 0x072Eu;
            pc = pr_cc_b(&vm->cpu) ? 0x073Bu : 0x0730u; break;
        case 0x0730u:
            vm->cpu.ip = 0x0730u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x98FFu); }
            pc = 0x0735u; break;
        case 0x0735u:
            vm->cpu.ip = 0x0735u;
            pc = pr_cc_a(&vm->cpu) ? 0x073Bu : 0x0737u; break;
        case 0x0737u:
            vm->cpu.ip = 0x0737u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x02u));
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x9900u); }
            pc = 0x0740u; break;
        case 0x0740u:
            vm->cpu.ip = 0x0740u;
            pc = pr_cc_b(&vm->cpu) ? 0x074Du : 0x0742u; break;
        case 0x0742u:
            vm->cpu.ip = 0x0742u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0xB6FFu); }
            pc = 0x0747u; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            pc = pr_cc_a(&vm->cpu) ? 0x074Du : 0x0749u; break;
        case 0x0749u:
            vm->cpu.ip = 0x0749u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x03u));
            pc = 0x074Du; break;
        case 0x074Du:
            vm->cpu.ip = 0x074Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0753u; break;
        case 0x0753u:
            vm->cpu.ip = 0x0753u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0025_06fb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0025u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0025_06fb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
