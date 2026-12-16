#include "poolrad/recovered/batch6a_vm.h"

/* OVL_005E_1B1E: canonical_seg=0x005E entry=0x1B1E reachable_end=0x1BD8 (186 code B, 218 bound B) */
pr_vm_status pr_vm_body_ovl_005e_1b1e(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1B1Eu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1B1Eu:
            vm->cpu.ip = 0x1B1Eu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1B1Fu; break;
        case 0x1B1Fu:
            vm->cpu.ip = 0x1B1Fu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1B21u; break;
        case 0x1B21u:
            vm->cpu.ip = 0x1B21u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x1B24u; break;
        case 0x1B24u:
            vm->cpu.ip = 0x1B24u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1B27u; break;
        case 0x1B27u:
            vm->cpu.ip = 0x1B27u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1B2Au; break;
        case 0x1B2Au:
            vm->cpu.ip = 0x1B2Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1B2Du; break;
        case 0x1B2Du:
            vm->cpu.ip = 0x1B2Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1B30u; break;
        case 0x1B30u:
            vm->cpu.ip = 0x1B30u;
            st = pr_vm_call_far(vm, 0x1B35u, 0x00BAu, 0x255Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B35u:
            vm->cpu.ip = 0x1B35u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B38u; break;
        case 0x1B38u:
            vm->cpu.ip = 0x1B38u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1B3Bu; break;
        case 0x1B3Bu:
            vm->cpu.ip = 0x1B3Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1B3Eu; break;
        case 0x1B3Eu:
            vm->cpu.ip = 0x1B3Eu;
            st = pr_vm_call_far(vm, 0x1B43u, 0x00BAu, 0x2E03u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B43u:
            vm->cpu.ip = 0x1B43u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1B45u; break;
        case 0x1B45u:
            vm->cpu.ip = 0x1B45u;
            pc = pr_cc_e(&vm->cpu) ? 0x1B6Du : 0x1B47u; break;
        case 0x1B47u:
            vm->cpu.ip = 0x1B47u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1B4Au; break;
        case 0x1B4Au:
            vm->cpu.ip = 0x1B4Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x1B4Fu; break;
        case 0x1B4Fu:
            vm->cpu.ip = 0x1B4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1B53u; break;
        case 0x1B53u:
            vm->cpu.ip = 0x1B53u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1B55u; break;
        case 0x1B55u:
            vm->cpu.ip = 0x1B55u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1B57u; break;
        case 0x1B57u:
            vm->cpu.ip = 0x1B57u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1B59u; break;
        case 0x1B59u:
            vm->cpu.ip = 0x1B59u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1B5Bu; break;
        case 0x1B5Bu:
            vm->cpu.ip = 0x1B5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x558Eu))));
            pc = 0x1B5Fu; break;
        case 0x1B5Fu:
            vm->cpu.ip = 0x1B5Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1B61u; break;
        case 0x1B61u:
            vm->cpu.ip = 0x1B61u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x1B62u; break;
        case 0x1B62u:
            vm->cpu.ip = 0x1B62u;
            pr_vm_cwd(vm);
            pc = 0x1B63u; break;
        case 0x1B63u:
            vm->cpu.ip = 0x1B63u;
            vm->cpu.cx = (uint16_t)(0x0003u);
            pc = 0x1B66u; break;
        case 0x1B66u:
            vm->cpu.ip = 0x1B66u;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1B68u; break;
        case 0x1B68u:
            vm->cpu.ip = 0x1B68u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B6Bu; break;
        case 0x1B6Bu:
            vm->cpu.ip = 0x1B6Bu;
            pc = 0x1B73u; break;
        case 0x1B6Du:
            vm->cpu.ip = 0x1B6Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1B70u; break;
        case 0x1B70u:
            vm->cpu.ip = 0x1B70u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B73u; break;
        case 0x1B73u:
            vm->cpu.ip = 0x1B73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1B76u; break;
        case 0x1B76u:
            vm->cpu.ip = 0x1B76u;
            pr_vm_cbw(vm);
            pc = 0x1B77u; break;
        case 0x1B77u:
            vm->cpu.ip = 0x1B77u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1B79u; break;
        case 0x1B79u:
            vm->cpu.ip = 0x1B79u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1B7Cu; break;
        case 0x1B7Cu:
            vm->cpu.ip = 0x1B7Cu;
            pr_vm_cbw(vm);
            pc = 0x1B7Du; break;
        case 0x1B7Du:
            vm->cpu.ip = 0x1B7Du;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1B7Fu; break;
        case 0x1B7Fu:
            vm->cpu.ip = 0x1B7Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1B81u; break;
        case 0x1B81u:
            vm->cpu.ip = 0x1B81u;
            pc = pr_cc_le(&vm->cpu) ? 0x1BA2u : 0x1B83u; break;
        case 0x1B83u:
            vm->cpu.ip = 0x1B83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1B86u; break;
        case 0x1B86u:
            vm->cpu.ip = 0x1B86u;
            pr_vm_cbw(vm);
            pc = 0x1B87u; break;
        case 0x1B87u:
            vm->cpu.ip = 0x1B87u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1B89u; break;
        case 0x1B89u:
            vm->cpu.ip = 0x1B89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1B8Cu; break;
        case 0x1B8Cu:
            vm->cpu.ip = 0x1B8Cu;
            pr_vm_cbw(vm);
            pc = 0x1B8Du; break;
        case 0x1B8Du:
            vm->cpu.ip = 0x1B8Du;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1B8Fu; break;
        case 0x1B8Fu:
            vm->cpu.ip = 0x1B8Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B92u; break;
        case 0x1B92u:
            vm->cpu.ip = 0x1B92u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1B95u; break;
        case 0x1B95u:
            vm->cpu.ip = 0x1B95u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1B98u; break;
        case 0x1B98u:
            vm->cpu.ip = 0x1B98u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1B9Au; break;
        case 0x1B9Au:
            vm->cpu.ip = 0x1B9Au;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1B9Bu; break;
        case 0x1B9Bu:
            vm->cpu.ip = 0x1B9Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1B9Cu; break;
        case 0x1B9Cu:
            vm->cpu.ip = 0x1B9Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1B9Fu; break;
        case 0x1B9Fu:
            vm->cpu.ip = 0x1B9Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1BA2u; break;
        case 0x1BA2u:
            vm->cpu.ip = 0x1BA2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1BA5u; break;
        case 0x1BA5u:
            vm->cpu.ip = 0x1BA5u;
            pr_vm_cbw(vm);
            pc = 0x1BA6u; break;
        case 0x1BA6u:
            vm->cpu.ip = 0x1BA6u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1BA8u; break;
        case 0x1BA8u:
            vm->cpu.ip = 0x1BA8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1BABu; break;
        case 0x1BABu:
            vm->cpu.ip = 0x1BABu;
            pr_vm_cbw(vm);
            pc = 0x1BACu; break;
        case 0x1BACu:
            vm->cpu.ip = 0x1BACu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1BAEu; break;
        case 0x1BAEu:
            vm->cpu.ip = 0x1BAEu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1BB0u; break;
        case 0x1BB0u:
            vm->cpu.ip = 0x1BB0u;
            pc = pr_cc_le(&vm->cpu) ? 0x1BD2u : 0x1BB2u; break;
        case 0x1BB2u:
            vm->cpu.ip = 0x1BB2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1BB5u; break;
        case 0x1BB5u:
            vm->cpu.ip = 0x1BB5u;
            pr_vm_cbw(vm);
            pc = 0x1BB6u; break;
        case 0x1BB6u:
            vm->cpu.ip = 0x1BB6u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1BB8u; break;
        case 0x1BB8u:
            vm->cpu.ip = 0x1BB8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1BBBu; break;
        case 0x1BBBu:
            vm->cpu.ip = 0x1BBBu;
            pr_vm_cbw(vm);
            pc = 0x1BBCu; break;
        case 0x1BBCu:
            vm->cpu.ip = 0x1BBCu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1BBEu; break;
        case 0x1BBEu:
            vm->cpu.ip = 0x1BBEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1BC1u; break;
        case 0x1BC1u:
            vm->cpu.ip = 0x1BC1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1BC4u; break;
        case 0x1BC4u:
            vm->cpu.ip = 0x1BC4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1BC7u; break;
        case 0x1BC7u:
            vm->cpu.ip = 0x1BC7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1BC9u; break;
        case 0x1BC9u:
            vm->cpu.ip = 0x1BC9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x1BCCu; break;
        case 0x1BCCu:
            vm->cpu.ip = 0x1BCCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1BCFu; break;
        case 0x1BCFu:
            vm->cpu.ip = 0x1BCFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1BD2u; break;
        case 0x1BD2u:
            vm->cpu.ip = 0x1BD2u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1BD4u; break;
        case 0x1BD4u:
            vm->cpu.ip = 0x1BD4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1BD5u; break;
        case 0x1BD5u:
            vm->cpu.ip = 0x1BD5u;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_1b1e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_1b1e(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
