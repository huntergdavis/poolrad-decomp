#include "poolrad/batch15a_vm.h"

/* OVL_009E_0D63: canonical_seg=0x009E entry=0x0D63 reachable_end=0x0DE3 (128 code B, 128 bound B) */
pr_vm_status pr_vm_body_ovl_009e_0d63(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0D63u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0D63u:
            vm->cpu.ip = 0x0D63u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0D64u; break;
        case 0x0D64u:
            vm->cpu.ip = 0x0D64u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0D66u; break;
        case 0x0D66u:
            vm->cpu.ip = 0x0D66u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x0D69u; break;
        case 0x0D69u:
            vm->cpu.ip = 0x0D69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D6Bu; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D6Cu; break;
        case 0x0D6Cu:
            vm->cpu.ip = 0x0D6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0D6Eu; break;
        case 0x0D6Eu:
            vm->cpu.ip = 0x0D6Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D6Fu; break;
        case 0x0D6Fu:
            vm->cpu.ip = 0x0D6Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D70u; break;
        case 0x0D70u:
            vm->cpu.ip = 0x0D70u;
            st = pr_vm_call_near(vm, 0x0D73u, 0x0DE3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6816u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D76u; break;
        case 0x0D76u:
            vm->cpu.ip = 0x0D76u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6816u))));
            pc = 0x0D79u; break;
        case 0x0D79u:
            vm->cpu.ip = 0x0D79u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D83u : 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0D81u; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            pc = 0x0DDAu; break;
        case 0x0D83u:
            vm->cpu.ip = 0x0D83u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x14u);
            pc = 0x0D85u; break;
        case 0x0D85u:
            vm->cpu.ip = 0x0D85u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D8Du : 0x0D87u; break;
        case 0x0D87u:
            vm->cpu.ip = 0x0D87u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0D8Bu; break;
        case 0x0D8Bu:
            vm->cpu.ip = 0x0D8Bu;
            pc = 0x0DDAu; break;
        case 0x0D8Du:
            vm->cpu.ip = 0x0D8Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0D90u; break;
        case 0x0D90u:
            vm->cpu.ip = 0x0D90u;
            pr_vm_cbw(vm);
            pc = 0x0D91u; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0D96u; break;
        case 0x0D96u:
            vm->cpu.ip = 0x0D96u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0101u))));
            pc = 0x0D9Bu; break;
        case 0x0D9Bu:
            vm->cpu.ip = 0x0D9Bu;
            pr_vm_cbw(vm);
            pc = 0x0D9Cu; break;
        case 0x0D9Cu:
            vm->cpu.ip = 0x0D9Cu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D9Eu; break;
        case 0x0D9Eu:
            vm->cpu.ip = 0x0D9Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6816u))));
            pc = 0x0DA1u; break;
        case 0x0DA1u:
            vm->cpu.ip = 0x0DA1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DA3u; break;
        case 0x0DA3u:
            vm->cpu.ip = 0x0DA3u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0DA5u; break;
        case 0x0DA5u:
            vm->cpu.ip = 0x0DA5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0DA7u; break;
        case 0x0DA7u:
            vm->cpu.ip = 0x0DA7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6816u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DAAu; break;
        case 0x0DAAu:
            vm->cpu.ip = 0x0DAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0DADu; break;
        case 0x0DADu:
            vm->cpu.ip = 0x0DADu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x682Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DB0u; break;
        case 0x0DB0u:
            vm->cpu.ip = 0x0DB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x0DB2u; break;
        case 0x0DB2u:
            vm->cpu.ip = 0x0DB2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DB3u; break;
        case 0x0DB3u:
            vm->cpu.ip = 0x0DB3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0DB6u; break;
        case 0x0DB6u:
            vm->cpu.ip = 0x0DB6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DBAu; break;
        case 0x0DBAu:
            vm->cpu.ip = 0x0DBAu;
            st = pr_vm_call_near(vm, 0x0DBDu, 0x02FAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DBDu:
            vm->cpu.ip = 0x0DBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0DC0u; break;
        case 0x0DC0u:
            vm->cpu.ip = 0x0DC0u;
            pr_vm_cbw(vm);
            pc = 0x0DC1u; break;
        case 0x0DC1u:
            vm->cpu.ip = 0x0DC1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0DC4u; break;
        case 0x0DC4u:
            vm->cpu.ip = 0x0DC4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x006Du))));
            pc = 0x0DCAu; break;
        case 0x0DCAu:
            vm->cpu.ip = 0x0DCAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6816u)));
            pc = 0x0DCEu; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            pc = pr_cc_a(&vm->cpu) ? 0x0DD6u : 0x0DD0u; break;
        case 0x0DD0u:
            vm->cpu.ip = 0x0DD0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0DD4u; break;
        case 0x0DD4u:
            vm->cpu.ip = 0x0DD4u;
            pc = 0x0DDAu; break;
        case 0x0DD6u:
            vm->cpu.ip = 0x0DD6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0DDAu; break;
        case 0x0DDAu:
            vm->cpu.ip = 0x0DDAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0DE0u; break;
        case 0x0DE0u:
            vm->cpu.ip = 0x0DE0u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_0d63(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_009e_0d63(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
