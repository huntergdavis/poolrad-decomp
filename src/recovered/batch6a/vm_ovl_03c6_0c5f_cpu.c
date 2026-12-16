#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C6_0C5F: canonical_seg=0x03C6 entry=0x0C5F reachable_end=0x0CB9 (90 code B, 90 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_0c5f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0C5Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0C5Fu:
            vm->cpu.ip = 0x0C5Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0C60u; break;
        case 0x0C60u:
            vm->cpu.ip = 0x0C60u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0C62u; break;
        case 0x0C62u:
            vm->cpu.ip = 0x0C62u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x0C65u; break;
        case 0x0C65u:
            vm->cpu.ip = 0x0C65u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0C69u; break;
        case 0x0C69u:
            vm->cpu.ip = 0x0C69u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0C6Du; break;
        case 0x0C6Du:
            vm->cpu.ip = 0x0C6Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0C71u; break;
        case 0x0C71u:
            vm->cpu.ip = 0x0C71u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0C77u; break;
        case 0x0C77u:
            vm->cpu.ip = 0x0C77u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C79u; break;
        case 0x0C79u:
            vm->cpu.ip = 0x0C79u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0C7Bu; break;
        case 0x0C7Bu:
            vm->cpu.ip = 0x0C7Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0C7Du; break;
        case 0x0C7Du:
            vm->cpu.ip = 0x0C7Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0C7Fu; break;
        case 0x0C7Fu:
            vm->cpu.ip = 0x0C7Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x0C83u; break;
        case 0x0C83u:
            vm->cpu.ip = 0x0C83u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x0C87u; break;
        case 0x0C87u:
            vm->cpu.ip = 0x0C87u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0C8Au; break;
        case 0x0C8Au:
            vm->cpu.ip = 0x0C8Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C95u : 0x0C8Cu; break;
        case 0x0C8Cu:
            vm->cpu.ip = 0x0C8Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C8Fu; break;
        case 0x0C8Fu:
            vm->cpu.ip = 0x0C8Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C95u : 0x0C91u; break;
        case 0x0C91u:
            vm->cpu.ip = 0x0C91u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0C95u; break;
        case 0x0C95u:
            vm->cpu.ip = 0x0C95u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C99u; break;
        case 0x0C99u:
            vm->cpu.ip = 0x0C99u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CA4u : 0x0C9Bu; break;
        case 0x0C9Bu:
            vm->cpu.ip = 0x0C9Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0C9Eu; break;
        case 0x0C9Eu:
            vm->cpu.ip = 0x0C9Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5F2Au)));
            pc = 0x0CA2u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C71u : 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0CA8u; break;
        case 0x0CA8u:
            vm->cpu.ip = 0x0CA8u;
            pc = pr_cc_e(&vm->cpu) ? 0x0CB0u : 0x0CAAu; break;
        case 0x0CAAu:
            vm->cpu.ip = 0x0CAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0CADu; break;
        case 0x0CADu:
            vm->cpu.ip = 0x0CADu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0CB0u; break;
        case 0x0CB0u:
            vm->cpu.ip = 0x0CB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0CB3u; break;
        case 0x0CB3u:
            vm->cpu.ip = 0x0CB3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0CB5u; break;
        case 0x0CB5u:
            vm->cpu.ip = 0x0CB5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0CB6u; break;
        case 0x0CB6u:
            vm->cpu.ip = 0x0CB6u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_0c5f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C6u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c6_0c5f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
