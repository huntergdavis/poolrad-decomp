#include "poolrad/batch16b_vm.h"

/* OVL_005E_3B93: canonical_seg=0x005E entry=0x3B93 reachable_end=0x3C6D (218 code B, 218 bound B) */
pr_vm_status pr_vm_body_ovl_005e_3b93(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x3B93u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x3B93u:
            vm->cpu.ip = 0x3B93u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x3B94u; break;
        case 0x3B94u:
            vm->cpu.ip = 0x3B94u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x3B96u; break;
        case 0x3B96u:
            vm->cpu.ip = 0x3B96u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0106u));
            pc = 0x3B9Au; break;
        case 0x3B9Au:
            vm->cpu.ip = 0x3B9Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x3B9Eu; break;
        case 0x3B9Eu:
            vm->cpu.ip = 0x3B9Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFAu));
            pc = 0x3BA2u; break;
        case 0x3BA2u:
            vm->cpu.ip = 0x3BA2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3BA3u; break;
        case 0x3BA3u:
            vm->cpu.ip = 0x3BA3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3BA4u; break;
        case 0x3BA4u:
            vm->cpu.ip = 0x3BA4u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x3BA7u; break;
        case 0x3BA7u:
            vm->cpu.ip = 0x3BA7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3BA8u; break;
        case 0x3BA8u:
            vm->cpu.ip = 0x3BA8u;
            st = pr_vm_call_far(vm, 0x3BADu, 0x0AF8u, 0x16BCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3BADu:
            vm->cpu.ip = 0x3BADu;
            vm->cpu.di = (uint16_t)(0x3B79u);
            pc = 0x3BB0u; break;
        case 0x3BB0u:
            vm->cpu.ip = 0x3BB0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3BB1u; break;
        case 0x3BB1u:
            vm->cpu.ip = 0x3BB1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3BB2u; break;
        case 0x3BB2u:
            vm->cpu.ip = 0x3BB2u;
            st = pr_vm_call_far(vm, 0x3BB7u, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3BB7u:
            vm->cpu.ip = 0x3BB7u;
            pc = pr_cc_e(&vm->cpu) ? 0x3BBCu : 0x3BB9u; break;
        case 0x3BB9u:
            vm->cpu.ip = 0x3BB9u;
            pc = 0x3C66u; break;
        case 0x3BBCu:
            vm->cpu.ip = 0x3BBCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x3BC0u; break;
        case 0x3BC0u:
            vm->cpu.ip = 0x3BC0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE6u));
            pc = 0x3BC3u; break;
        case 0x3BC3u:
            vm->cpu.ip = 0x3BC3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3BC4u; break;
        case 0x3BC4u:
            vm->cpu.ip = 0x3BC4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3BC5u; break;
        case 0x3BC5u:
            vm->cpu.ip = 0x3BC5u;
            vm->cpu.di = (uint16_t)(0x3B7Fu);
            pc = 0x3BC8u; break;
        case 0x3BC8u:
            vm->cpu.ip = 0x3BC8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3BC9u; break;
        case 0x3BC9u:
            vm->cpu.ip = 0x3BC9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3BCAu; break;
        case 0x3BCAu:
            vm->cpu.ip = 0x3BCAu;
            st = pr_vm_call_far(vm, 0x3BCFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3BCFu:
            vm->cpu.ip = 0x3BCFu;
            st = pr_vm_call_far(vm, 0x3BD4u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3BD4u:
            vm->cpu.ip = 0x3BD4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x3BD7u; break;
        case 0x3BD7u:
            vm->cpu.ip = 0x3BD7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x3BDBu; break;
        case 0x3BDBu:
            vm->cpu.ip = 0x3BDBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x3BDEu; break;
        case 0x3BDEu:
            vm->cpu.ip = 0x3BDEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x3BE1u; break;
        case 0x3BE1u:
            vm->cpu.ip = 0x3BE1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x3BE4u; break;
        case 0x3BE4u:
            vm->cpu.ip = 0x3BE4u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x3BE7u; break;
        case 0x3BE7u:
            vm->cpu.ip = 0x3BE7u;
            pc = pr_cc_e(&vm->cpu) ? 0x3C41u : 0x3BE9u; break;
        case 0x3BE9u:
            vm->cpu.ip = 0x3BE9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x3BECu; break;
        case 0x3BECu:
            vm->cpu.ip = 0x3BECu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x3BF2u; break;
        case 0x3BF2u:
            vm->cpu.ip = 0x3BF2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3C1Eu : 0x3BF4u; break;
        case 0x3BF4u:
            vm->cpu.ip = 0x3BF4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x3BF7u; break;
        case 0x3BF7u:
            vm->cpu.ip = 0x3BF7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x00u));
            pc = 0x3BFDu; break;
        case 0x3BFDu:
            vm->cpu.ip = 0x3BFDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x3C00u; break;
        case 0x3C00u:
            vm->cpu.ip = 0x3C00u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x06u));
            pc = 0x3C06u; break;
        case 0x3C06u:
            vm->cpu.ip = 0x3C06u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x3C09u; break;
        case 0x3C09u:
            vm->cpu.ip = 0x3C09u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x3C0Cu; break;
        case 0x3C0Cu:
            vm->cpu.ip = 0x3C0Cu;
            st = pr_vm_call_far(vm, 0x3C11u, 0x03E0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3C11u:
            vm->cpu.ip = 0x3C11u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3C13u; break;
        case 0x3C13u:
            vm->cpu.ip = 0x3C13u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x3C15u; break;
        case 0x3C15u:
            vm->cpu.ip = 0x3C15u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x3C17u; break;
        case 0x3C17u:
            vm->cpu.ip = 0x3C17u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x3C19u; break;
        case 0x3C19u:
            vm->cpu.ip = 0x3C19u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au), (uint8_t)(0x00u));
            pc = 0x3C1Eu; break;
        case 0x3C1Eu:
            vm->cpu.ip = 0x3C1Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x3C21u; break;
        case 0x3C21u:
            vm->cpu.ip = 0x3C21u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x3C24u; break;
        case 0x3C24u:
            vm->cpu.ip = 0x3C24u;
            st = pr_vm_call_far(vm, 0x3C29u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3C29u:
            vm->cpu.ip = 0x3C29u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3C2Cu; break;
        case 0x3C2Cu:
            vm->cpu.ip = 0x3C2Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x3C2Fu; break;
        case 0x3C2Fu:
            vm->cpu.ip = 0x3C2Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x3C34u; break;
        case 0x3C34u:
            vm->cpu.ip = 0x3C34u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x3C39u; break;
        case 0x3C39u:
            vm->cpu.ip = 0x3C39u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x3C3Cu; break;
        case 0x3C3Cu:
            vm->cpu.ip = 0x3C3Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.dx));
            pc = 0x3C3Fu; break;
        case 0x3C3Fu:
            vm->cpu.ip = 0x3C3Fu;
            pc = 0x3BE1u; break;
        case 0x3C41u:
            vm->cpu.ip = 0x3C41u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x3C45u; break;
        case 0x3C45u:
            vm->cpu.ip = 0x3C45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x3C49u; break;
        case 0x3C49u:
            vm->cpu.ip = 0x3C49u;
            pr_vm_cbw(vm);
            pc = 0x3C4Au; break;
        case 0x3C4Au:
            vm->cpu.ip = 0x3C4Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x3C4Du; break;
        case 0x3C4Du:
            vm->cpu.ip = 0x3C4Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3C4Eu; break;
        case 0x3C4Eu:
            vm->cpu.ip = 0x3C4Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x3C52u; break;
        case 0x3C52u:
            vm->cpu.ip = 0x3C52u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x3C56u; break;
        case 0x3C56u:
            vm->cpu.ip = 0x3C56u;
            pr_vm_cbw(vm);
            pc = 0x3C57u; break;
        case 0x3C57u:
            vm->cpu.ip = 0x3C57u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0003u));
            pc = 0x3C5Au; break;
        case 0x3C5Au:
            vm->cpu.ip = 0x3C5Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3C5Bu; break;
        case 0x3C5Bu:
            vm->cpu.ip = 0x3C5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x3C5Du; break;
        case 0x3C5Du:
            vm->cpu.ip = 0x3C5Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3C5Eu; break;
        case 0x3C5Eu:
            vm->cpu.ip = 0x3C5Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x3C60u; break;
        case 0x3C60u:
            vm->cpu.ip = 0x3C60u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3C61u; break;
        case 0x3C61u:
            vm->cpu.ip = 0x3C61u;
            st = pr_vm_call_far(vm, 0x3C66u, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3C66u:
            vm->cpu.ip = 0x3C66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x3C69u; break;
        case 0x3C69u:
            vm->cpu.ip = 0x3C69u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3C6Bu; break;
        case 0x3C6Bu:
            vm->cpu.ip = 0x3C6Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3C6Cu; break;
        case 0x3C6Cu:
            vm->cpu.ip = 0x3C6Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_3b93(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_3b93(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
