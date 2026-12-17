#include "poolrad/batch16d_vm.h"

/* OVL_009E_0C4F: canonical_seg=0x009E entry=0x0C4F reachable_end=0x0CB7 (104 code B, 104 bound B) */
pr_vm_status pr_vm_body_ovl_009e_0c4f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0C4Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0C4Fu:
            vm->cpu.ip = 0x0C4Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0C50u; break;
        case 0x0C50u:
            vm->cpu.ip = 0x0C50u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0C52u; break;
        case 0x0C52u:
            vm->cpu.ip = 0x0C52u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x0C55u; break;
        case 0x0C55u:
            vm->cpu.ip = 0x0C55u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0C59u; break;
        case 0x0C59u:
            vm->cpu.ip = 0x0C59u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0C5Bu; break;
        case 0x0C5Bu:
            vm->cpu.ip = 0x0C5Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C5Cu; break;
        case 0x0C5Cu:
            vm->cpu.ip = 0x0C5Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0C5Eu; break;
        case 0x0C5Eu:
            vm->cpu.ip = 0x0C5Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C5Fu; break;
        case 0x0C5Fu:
            vm->cpu.ip = 0x0C5Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C60u; break;
        case 0x0C60u:
            vm->cpu.ip = 0x0C60u;
            st = pr_vm_call_near(vm, 0x0C63u, 0x0DE3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C63u:
            vm->cpu.ip = 0x0C63u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6822u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C66u; break;
        case 0x0C66u:
            vm->cpu.ip = 0x0C66u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6822u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0C6Bu; break;
        case 0x0C6Bu:
            vm->cpu.ip = 0x0C6Bu;
            pc = pr_cc_le(&vm->cpu) ? 0x0CAEu : 0x0C6Du; break;
        case 0x0C6Du:
            vm->cpu.ip = 0x0C6Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6822u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0C72u; break;
        case 0x0C72u:
            vm->cpu.ip = 0x0C72u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C79u : 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6822u), (uint8_t)(0x64u));
            pc = 0x0C79u; break;
        case 0x0C79u:
            vm->cpu.ip = 0x0C79u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x10u));
            pc = 0x0C7Bu; break;
        case 0x0C7Bu:
            vm->cpu.ip = 0x0C7Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C7Cu; break;
        case 0x0C7Cu:
            vm->cpu.ip = 0x0C7Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C7Fu; break;
        case 0x0C7Fu:
            vm->cpu.ip = 0x0C7Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0C82u; break;
        case 0x0C82u:
            vm->cpu.ip = 0x0C82u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C83u; break;
        case 0x0C83u:
            vm->cpu.ip = 0x0C83u;
            st = pr_vm_call_near(vm, 0x0C86u, 0x02FAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C86u:
            vm->cpu.ip = 0x0C86u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6822u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C8Bu; break;
        case 0x0C8Bu:
            vm->cpu.ip = 0x0C8Bu;
            pc = pr_cc_l(&vm->cpu) ? 0x0CAEu : 0x0C8Du; break;
        case 0x0C8Du:
            vm->cpu.ip = 0x0C8Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0C90u; break;
        case 0x0C90u:
            vm->cpu.ip = 0x0C90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u))));
            pc = 0x0C95u; break;
        case 0x0C95u:
            vm->cpu.ip = 0x0C95u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C97u; break;
        case 0x0C97u:
            vm->cpu.ip = 0x0C97u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0C99u; break;
        case 0x0C99u:
            vm->cpu.ip = 0x0C99u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0C9Cu; break;
        case 0x0C9Cu:
            vm->cpu.ip = 0x0C9Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C9Eu; break;
        case 0x0C9Eu:
            vm->cpu.ip = 0x0C9Eu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0CA0u; break;
        case 0x0CA0u:
            vm->cpu.ip = 0x0CA0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6822u))));
            pc = 0x0CA3u; break;
        case 0x0CA3u:
            vm->cpu.ip = 0x0CA3u;
            pr_vm_cbw(vm);
            pc = 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0CA6u; break;
        case 0x0CA6u:
            vm->cpu.ip = 0x0CA6u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x0CA8u; break;
        case 0x0CA8u:
            vm->cpu.ip = 0x0CA8u;
            pc = pr_cc_le(&vm->cpu) ? 0x0CAEu : 0x0CAAu; break;
        case 0x0CAAu:
            vm->cpu.ip = 0x0CAAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0CAEu; break;
        case 0x0CAEu:
            vm->cpu.ip = 0x0CAEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0CB1u; break;
        case 0x0CB1u:
            vm->cpu.ip = 0x0CB1u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0CB3u; break;
        case 0x0CB3u:
            vm->cpu.ip = 0x0CB3u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0CB4u; break;
        case 0x0CB4u:
            vm->cpu.ip = 0x0CB4u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_0c4f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_0c4f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
