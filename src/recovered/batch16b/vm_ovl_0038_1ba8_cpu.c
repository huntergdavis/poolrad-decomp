#include "poolrad/batch16b_vm.h"

/* OVL_0038_1BA8: canonical_seg=0x0038 entry=0x1BA8 reachable_end=0x1C8D (229 code B, 261 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1ba8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1BA8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1BA8u:
            vm->cpu.ip = 0x1BA8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1BA9u; break;
        case 0x1BA9u:
            vm->cpu.ip = 0x1BA9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1BABu; break;
        case 0x1BABu:
            vm->cpu.ip = 0x1BABu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Eu));
            pc = 0x1BAEu; break;
        case 0x1BAEu:
            vm->cpu.ip = 0x1BAEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1BB1u; break;
        case 0x1BB1u:
            vm->cpu.ip = 0x1BB1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1BB5u; break;
        case 0x1BB5u:
            vm->cpu.ip = 0x1BB5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1BB8u; break;
        case 0x1BB8u:
            vm->cpu.ip = 0x1BB8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1BBBu; break;
        case 0x1BBBu:
            vm->cpu.ip = 0x1BBBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1BBEu; break;
        case 0x1BBEu:
            vm->cpu.ip = 0x1BBEu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1BC1u; break;
        case 0x1BC1u:
            vm->cpu.ip = 0x1BC1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BC6u : 0x1BC3u; break;
        case 0x1BC3u:
            vm->cpu.ip = 0x1BC3u;
            pc = 0x1C87u; break;
        case 0x1BC6u:
            vm->cpu.ip = 0x1BC6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1BC9u; break;
        case 0x1BC9u:
            vm->cpu.ip = 0x1BC9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1BCCu; break;
        case 0x1BCCu:
            vm->cpu.ip = 0x1BCCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x52u));
            pc = 0x1BCEu; break;
        case 0x1BCEu:
            vm->cpu.ip = 0x1BCEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BCFu; break;
        case 0x1BCFu:
            vm->cpu.ip = 0x1BCFu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1BD1u; break;
        case 0x1BD1u:
            vm->cpu.ip = 0x1BD1u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1BD3u; break;
        case 0x1BD3u:
            vm->cpu.ip = 0x1BD3u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1BD4u; break;
        case 0x1BD4u:
            vm->cpu.ip = 0x1BD4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BD5u; break;
        case 0x1BD5u:
            vm->cpu.ip = 0x1BD5u;
            st = pr_vm_call_far(vm, 0x1BDAu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BDAu:
            vm->cpu.ip = 0x1BDAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1BDDu; break;
        case 0x1BDDu:
            vm->cpu.ip = 0x1BDDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1BE3u; break;
        case 0x1BE3u:
            vm->cpu.ip = 0x1BE3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BE8u : 0x1BE5u; break;
        case 0x1BE5u:
            vm->cpu.ip = 0x1BE5u;
            pc = 0x1C71u; break;
        case 0x1BE8u:
            vm->cpu.ip = 0x1BE8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1BEBu; break;
        case 0x1BEBu:
            vm->cpu.ip = 0x1BEBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1BEEu; break;
        case 0x1BEEu:
            vm->cpu.ip = 0x1BEEu;
            st = pr_vm_call_far(vm, 0x1BF3u, 0x00BAu, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BF3u:
            vm->cpu.ip = 0x1BF3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1BF6u; break;
        case 0x1BF6u:
            vm->cpu.ip = 0x1BF6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu)));
            pc = 0x1BFBu; break;
        case 0x1BFBu:
            vm->cpu.ip = 0x1BFBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C71u : 0x1BFDu; break;
        case 0x1BFDu:
            vm->cpu.ip = 0x1BFDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x1C01u; break;
        case 0x1C01u:
            vm->cpu.ip = 0x1C01u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C04u; break;
        case 0x1C04u:
            vm->cpu.ip = 0x1C04u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x1C09u; break;
        case 0x1C09u:
            vm->cpu.ip = 0x1C09u;
            pr_vm_cbw(vm);
            pc = 0x1C0Au; break;
        case 0x1C0Au:
            vm->cpu.ip = 0x1C0Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C0Cu; break;
        case 0x1C0Cu:
            vm->cpu.ip = 0x1C0Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6814u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x1C11u; break;
        case 0x1C11u:
            vm->cpu.ip = 0x1C11u;
            pc = pr_cc_b(&vm->cpu) ? 0x1C16u : 0x1C13u; break;
        case 0x1C13u:
            vm->cpu.ip = 0x1C13u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1C16u; break;
        case 0x1C16u:
            vm->cpu.ip = 0x1C16u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C19u; break;
        case 0x1C19u:
            vm->cpu.ip = 0x1C19u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x1C1Eu; break;
        case 0x1C1Eu:
            vm->cpu.ip = 0x1C1Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C24u : 0x1C20u; break;
        case 0x1C20u:
            vm->cpu.ip = 0x1C20u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x1C24u; break;
        case 0x1C24u:
            vm->cpu.ip = 0x1C24u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1C27u; break;
        case 0x1C27u:
            vm->cpu.ip = 0x1C27u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C2Au; break;
        case 0x1C2Au:
            vm->cpu.ip = 0x1C2Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1C2Cu; break;
        case 0x1C2Cu:
            vm->cpu.ip = 0x1C2Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C2Du; break;
        case 0x1C2Du:
            vm->cpu.ip = 0x1C2Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x1C30u; break;
        case 0x1C30u:
            vm->cpu.ip = 0x1C30u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C31u; break;
        case 0x1C31u:
            vm->cpu.ip = 0x1C31u;
            st = pr_vm_call_far(vm, 0x1C36u, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C36u:
            vm->cpu.ip = 0x1C36u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C39u; break;
        case 0x1C39u:
            vm->cpu.ip = 0x1C39u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1C3Cu; break;
        case 0x1C3Cu:
            vm->cpu.ip = 0x1C3Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C3Fu; break;
        case 0x1C3Fu:
            vm->cpu.ip = 0x1C3Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x34u));
            pc = 0x1C41u; break;
        case 0x1C41u:
            vm->cpu.ip = 0x1C41u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C42u; break;
        case 0x1C42u:
            vm->cpu.ip = 0x1C42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1C44u; break;
        case 0x1C44u:
            vm->cpu.ip = 0x1C44u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C45u; break;
        case 0x1C45u:
            vm->cpu.ip = 0x1C45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1C47u; break;
        case 0x1C47u:
            vm->cpu.ip = 0x1C47u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C48u; break;
        case 0x1C48u:
            vm->cpu.ip = 0x1C48u;
            st = pr_vm_call_far(vm, 0x1C4Du, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C4Du:
            vm->cpu.ip = 0x1C4Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C4Fu; break;
        case 0x1C4Fu:
            vm->cpu.ip = 0x1C4Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C50u; break;
        case 0x1C50u:
            vm->cpu.ip = 0x1C50u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x1C52u; break;
        case 0x1C52u:
            vm->cpu.ip = 0x1C52u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C53u; break;
        case 0x1C53u:
            vm->cpu.ip = 0x1C53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1C55u; break;
        case 0x1C55u:
            vm->cpu.ip = 0x1C55u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C56u; break;
        case 0x1C56u:
            vm->cpu.ip = 0x1C56u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1C58u; break;
        case 0x1C58u:
            vm->cpu.ip = 0x1C58u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C59u; break;
        case 0x1C59u:
            vm->cpu.ip = 0x1C59u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x1C5Cu; break;
        case 0x1C5Cu:
            vm->cpu.ip = 0x1C5Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C5Du; break;
        case 0x1C5Du:
            vm->cpu.ip = 0x1C5Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE3u));
            pc = 0x1C60u; break;
        case 0x1C60u:
            vm->cpu.ip = 0x1C60u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1C61u; break;
        case 0x1C61u:
            vm->cpu.ip = 0x1C61u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C62u; break;
        case 0x1C62u:
            vm->cpu.ip = 0x1C62u;
            vm->cpu.di = (uint16_t)(0x1B91u);
            pc = 0x1C65u; break;
        case 0x1C65u:
            vm->cpu.ip = 0x1C65u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1C66u; break;
        case 0x1C66u:
            vm->cpu.ip = 0x1C66u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C67u; break;
        case 0x1C67u:
            vm->cpu.ip = 0x1C67u;
            st = pr_vm_call_far(vm, 0x1C6Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C6Cu:
            vm->cpu.ip = 0x1C6Cu;
            st = pr_vm_call_far(vm, 0x1C71u, 0x00B0u, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C71u:
            vm->cpu.ip = 0x1C71u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1C74u; break;
        case 0x1C74u:
            vm->cpu.ip = 0x1C74u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1C79u; break;
        case 0x1C79u:
            vm->cpu.ip = 0x1C79u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1C7Eu; break;
        case 0x1C7Eu:
            vm->cpu.ip = 0x1C7Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1C81u; break;
        case 0x1C81u:
            vm->cpu.ip = 0x1C81u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1C84u; break;
        case 0x1C84u:
            vm->cpu.ip = 0x1C84u;
            pc = 0x1BBBu; break;
        case 0x1C87u:
            vm->cpu.ip = 0x1C87u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1C89u; break;
        case 0x1C89u:
            vm->cpu.ip = 0x1C89u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1C8Au; break;
        case 0x1C8Au:
            vm->cpu.ip = 0x1C8Au;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1ba8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_1ba8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
