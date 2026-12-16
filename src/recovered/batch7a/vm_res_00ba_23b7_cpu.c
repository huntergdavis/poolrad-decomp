#include "poolrad/batch7a_vm.h"

/* RES_00BA_23B7: canonical_seg=0x00BA entry=0x23B7 reachable_end=0x23DB (36 code B, 36 bound B) */
pr_vm_status pr_vm_body_res_00ba_23b7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x23B7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x23B7u:
            vm->cpu.ip = 0x23B7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x23B8u; break;
        case 0x23B8u:
            vm->cpu.ip = 0x23B8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x23BAu; break;
        case 0x23BAu:
            vm->cpu.ip = 0x23BAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x23BDu; break;
        case 0x23BDu:
            vm->cpu.ip = 0x23BDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x23C0u; break;
        case 0x23C0u:
            vm->cpu.ip = 0x23C0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x23C6u; break;
        case 0x23C6u:
            vm->cpu.ip = 0x23C6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x23CEu : 0x23C8u; break;
        case 0x23C8u:
            vm->cpu.ip = 0x23C8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x23CCu; break;
        case 0x23CCu:
            vm->cpu.ip = 0x23CCu;
            pc = 0x23D2u; break;
        case 0x23CEu:
            vm->cpu.ip = 0x23CEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x23D2u; break;
        case 0x23D2u:
            vm->cpu.ip = 0x23D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x23D5u; break;
        case 0x23D5u:
            vm->cpu.ip = 0x23D5u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x23D7u; break;
        case 0x23D7u:
            vm->cpu.ip = 0x23D7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x23D8u; break;
        case 0x23D8u:
            vm->cpu.ip = 0x23D8u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_23b7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_23b7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
