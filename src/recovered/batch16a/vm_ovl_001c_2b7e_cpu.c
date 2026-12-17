#include "poolrad/batch16a_vm.h"

/* OVL_001C_2B7E: canonical_seg=0x001C entry=0x2B7E reachable_end=0x2C03 (133 code B, 133 bound B) */
pr_vm_status pr_vm_body_ovl_001c_2b7e(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2B7Eu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2B7Eu:
            vm->cpu.ip = 0x2B7Eu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2B7Fu; break;
        case 0x2B7Fu:
            vm->cpu.ip = 0x2B7Fu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2B81u; break;
        case 0x2B81u:
            vm->cpu.ip = 0x2B81u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x2B84u; break;
        case 0x2B84u:
            vm->cpu.ip = 0x2B84u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x2B86u; break;
        case 0x2B86u:
            vm->cpu.ip = 0x2B86u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B87u; break;
        case 0x2B87u:
            vm->cpu.ip = 0x2B87u;
            st = pr_vm_call_far(vm, 0x2B8Cu, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B8Cu:
            vm->cpu.ip = 0x2B8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2B8Eu; break;
        case 0x2B8Eu:
            vm->cpu.ip = 0x2B8Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B8Fu; break;
        case 0x2B8Fu:
            vm->cpu.ip = 0x2B8Fu;
            st = pr_vm_call_far(vm, 0x2B94u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B94u:
            vm->cpu.ip = 0x2B94u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2B97u; break;
        case 0x2B97u:
            vm->cpu.ip = 0x2B97u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2B9Au; break;
        case 0x2B9Au:
            vm->cpu.ip = 0x2B9Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B9Bu; break;
        case 0x2B9Bu:
            vm->cpu.ip = 0x2B9Bu;
            st = pr_vm_call_far(vm, 0x2BA0u, 0x007Cu, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BA0u:
            vm->cpu.ip = 0x2BA0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x2BA2u; break;
        case 0x2BA2u:
            vm->cpu.ip = 0x2BA2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BA3u; break;
        case 0x2BA3u:
            vm->cpu.ip = 0x2BA3u;
            st = pr_vm_call_far(vm, 0x2BA8u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BA8u:
            vm->cpu.ip = 0x2BA8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2BABu; break;
        case 0x2BABu:
            vm->cpu.ip = 0x2BABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2BAEu; break;
        case 0x2BAEu:
            vm->cpu.ip = 0x2BAEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2BB0u; break;
        case 0x2BB0u:
            vm->cpu.ip = 0x2BB0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2BB2u; break;
        case 0x2BB2u:
            vm->cpu.ip = 0x2BB2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2BB5u; break;
        case 0x2BB5u:
            vm->cpu.ip = 0x2BB5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2BB8u; break;
        case 0x2BB8u:
            vm->cpu.ip = 0x2BB8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), 0x80u)));
            pc = 0x2BBAu; break;
        case 0x2BBAu:
            vm->cpu.ip = 0x2BBAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2BBDu; break;
        case 0x2BBDu:
            vm->cpu.ip = 0x2BBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x2BC0u; break;
        case 0x2BC0u:
            vm->cpu.ip = 0x2BC0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2BC4u; break;
        case 0x2BC4u:
            vm->cpu.ip = 0x2BC4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0084u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2BC9u; break;
        case 0x2BC9u:
            vm->cpu.ip = 0x2BC9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x18u); }
            pc = 0x2BCDu; break;
        case 0x2BCDu:
            vm->cpu.ip = 0x2BCDu;
            pc = pr_cc_e(&vm->cpu) ? 0x2BDBu : 0x2BCFu; break;
        case 0x2BCFu:
            vm->cpu.ip = 0x2BCFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2BD3u; break;
        case 0x2BD3u:
            vm->cpu.ip = 0x2BD3u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu), (uint8_t)(0x00u));
            pc = 0x2BD9u; break;
        case 0x2BD9u:
            vm->cpu.ip = 0x2BD9u;
            pc = 0x2BE5u; break;
        case 0x2BDBu:
            vm->cpu.ip = 0x2BDBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2BDFu; break;
        case 0x2BDFu:
            vm->cpu.ip = 0x2BDFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu), (uint8_t)(0x01u));
            pc = 0x2BE5u; break;
        case 0x2BE5u:
            vm->cpu.ip = 0x2BE5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2BE9u; break;
        case 0x2BE9u:
            vm->cpu.ip = 0x2BE9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2BEDu; break;
        case 0x2BEDu:
            vm->cpu.ip = 0x2BEDu;
            st = pr_vm_call_far(vm, 0x2BF2u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BF2u:
            vm->cpu.ip = 0x2BF2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2BF6u; break;
        case 0x2BF6u:
            vm->cpu.ip = 0x2BF6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2BFAu; break;
        case 0x2BFAu:
            vm->cpu.ip = 0x2BFAu;
            st = pr_vm_call_far(vm, 0x2BFFu, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BFFu:
            vm->cpu.ip = 0x2BFFu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2C01u; break;
        case 0x2C01u:
            vm->cpu.ip = 0x2C01u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2C02u; break;
        case 0x2C02u:
            vm->cpu.ip = 0x2C02u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_2b7e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_2b7e(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
