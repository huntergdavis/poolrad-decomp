#include "poolrad/batch16b_vm.h"

/* OVL_005E_3A86: canonical_seg=0x005E entry=0x3A86 reachable_end=0x3B79 (243 code B, 269 bound B) */
pr_vm_status pr_vm_body_ovl_005e_3a86(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x3A86u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x3A86u:
            vm->cpu.ip = 0x3A86u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x3A87u; break;
        case 0x3A87u:
            vm->cpu.ip = 0x3A87u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x3A89u; break;
        case 0x3A89u:
            vm->cpu.ip = 0x3A89u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x3A8Cu; break;
        case 0x3A8Cu:
            vm->cpu.ip = 0x3A8Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x3A8Fu; break;
        case 0x3A8Fu:
            vm->cpu.ip = 0x3A8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x3A93u; break;
        case 0x3A93u:
            vm->cpu.ip = 0x3A93u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3A95u; break;
        case 0x3A95u:
            vm->cpu.ip = 0x3A95u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x3A97u; break;
        case 0x3A97u:
            vm->cpu.ip = 0x3A97u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x3A99u; break;
        case 0x3A99u:
            vm->cpu.ip = 0x3A99u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x3A9Bu; break;
        case 0x3A9Bu:
            vm->cpu.ip = 0x3A9Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x3A9Fu; break;
        case 0x3A9Fu:
            vm->cpu.ip = 0x3A9Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x3AA3u; break;
        case 0x3AA3u:
            vm->cpu.ip = 0x3AA3u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x3AA6u; break;
        case 0x3AA6u:
            vm->cpu.ip = 0x3AA6u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x3AAAu; break;
        case 0x3AAAu:
            vm->cpu.ip = 0x3AAAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3AAEu; break;
        case 0x3AAEu:
            vm->cpu.ip = 0x3AAEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3AC7u : 0x3AB0u; break;
        case 0x3AB0u:
            vm->cpu.ip = 0x3AB0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3AB3u; break;
        case 0x3AB3u:
            vm->cpu.ip = 0x3AB3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3AB9u; break;
        case 0x3AB9u:
            vm->cpu.ip = 0x3AB9u;
            pc = pr_cc_e(&vm->cpu) ? 0x3AC7u : 0x3ABBu; break;
        case 0x3ABBu:
            vm->cpu.ip = 0x3ABBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x3ABFu; break;
        case 0x3ABFu:
            vm->cpu.ip = 0x3ABFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3AC5u; break;
        case 0x3AC5u:
            vm->cpu.ip = 0x3AC5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3B01u : 0x3AC7u; break;
        case 0x3AC7u:
            vm->cpu.ip = 0x3AC7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x3ACBu; break;
        case 0x3ACBu:
            vm->cpu.ip = 0x3ACBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x3ACFu; break;
        case 0x3ACFu:
            vm->cpu.ip = 0x3ACFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Au));
            pc = 0x3AD1u; break;
        case 0x3AD1u:
            vm->cpu.ip = 0x3AD1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3AD2u; break;
        case 0x3AD2u:
            vm->cpu.ip = 0x3AD2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x3AD4u; break;
        case 0x3AD4u:
            vm->cpu.ip = 0x3AD4u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x3AD6u; break;
        case 0x3AD6u:
            vm->cpu.ip = 0x3AD6u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x3AD7u; break;
        case 0x3AD7u:
            vm->cpu.ip = 0x3AD7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3AD8u; break;
        case 0x3AD8u:
            vm->cpu.ip = 0x3AD8u;
            st = pr_vm_call_far(vm, 0x3ADDu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3ADDu:
            vm->cpu.ip = 0x3ADDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3AE1u; break;
        case 0x3AE1u:
            vm->cpu.ip = 0x3AE1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3AFFu : 0x3AE3u; break;
        case 0x3AE3u:
            vm->cpu.ip = 0x3AE3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x3AE6u; break;
        case 0x3AE6u:
            vm->cpu.ip = 0x3AE6u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x00u));
            pc = 0x3AEBu; break;
        case 0x3AEBu:
            vm->cpu.ip = 0x3AEBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3AEEu; break;
        case 0x3AEEu:
            vm->cpu.ip = 0x3AEEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3AF1u; break;
        case 0x3AF1u:
            vm->cpu.ip = 0x3AF1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Au));
            pc = 0x3AF3u; break;
        case 0x3AF3u:
            vm->cpu.ip = 0x3AF3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3AF4u; break;
        case 0x3AF4u:
            vm->cpu.ip = 0x3AF4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x3AF7u; break;
        case 0x3AF7u:
            vm->cpu.ip = 0x3AF7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x3AFAu; break;
        case 0x3AFAu:
            vm->cpu.ip = 0x3AFAu;
            st = pr_vm_call_far(vm, 0x3AFFu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3AFFu:
            vm->cpu.ip = 0x3AFFu;
            pc = 0x3B73u; break;
        case 0x3B01u:
            vm->cpu.ip = 0x3B01u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3B04u; break;
        case 0x3B04u:
            vm->cpu.ip = 0x3B04u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0113u), (uint8_t)(0x01u));
            pc = 0x3B0Au; break;
        case 0x3B0Au:
            vm->cpu.ip = 0x3B0Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3B0Du; break;
        case 0x3B0Du:
            vm->cpu.ip = 0x3B0Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0114u), (uint8_t)(0x00u));
            pc = 0x3B13u; break;
        case 0x3B13u:
            vm->cpu.ip = 0x3B13u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3B16u; break;
        case 0x3B16u:
            vm->cpu.ip = 0x3B16u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0115u), (uint8_t)(0x03u));
            pc = 0x3B1Cu; break;
        case 0x3B1Cu:
            vm->cpu.ip = 0x3B1Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3B1Fu; break;
        case 0x3B1Fu:
            vm->cpu.ip = 0x3B1Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0117u), (uint8_t)(0x04u));
            pc = 0x3B25u; break;
        case 0x3B25u:
            vm->cpu.ip = 0x3B25u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3B28u; break;
        case 0x3B28u:
            vm->cpu.ip = 0x3B28u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3B2Bu; break;
        case 0x3B2Bu:
            vm->cpu.ip = 0x3B2Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x3B2Fu; break;
        case 0x3B2Fu:
            vm->cpu.ip = 0x3B2Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x3B33u; break;
        case 0x3B33u:
            vm->cpu.ip = 0x3B33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3B35u; break;
        case 0x3B35u:
            vm->cpu.ip = 0x3B35u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3B36u; break;
        case 0x3B36u:
            vm->cpu.ip = 0x3B36u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x3B38u; break;
        case 0x3B38u:
            vm->cpu.ip = 0x3B38u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x3B3Au; break;
        case 0x3B3Au:
            vm->cpu.ip = 0x3B3Au;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x3B3Bu; break;
        case 0x3B3Bu:
            vm->cpu.ip = 0x3B3Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3B3Cu; break;
        case 0x3B3Cu:
            vm->cpu.ip = 0x3B3Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x3B3Fu; break;
        case 0x3B3Fu:
            vm->cpu.ip = 0x3B3Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3B40u; break;
        case 0x3B40u:
            vm->cpu.ip = 0x3B40u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3B41u; break;
        case 0x3B41u:
            vm->cpu.ip = 0x3B41u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3B42u; break;
        case 0x3B42u:
            vm->cpu.ip = 0x3B42u;
            st = pr_vm_call_near(vm, 0x3B45u, 0x1884u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3B45u:
            vm->cpu.ip = 0x3B45u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3B48u; break;
        case 0x3B48u:
            vm->cpu.ip = 0x3B48u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3B4Bu; break;
        case 0x3B4Bu:
            vm->cpu.ip = 0x3B4Bu;
            st = pr_vm_call_far(vm, 0x3B50u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3B50u:
            vm->cpu.ip = 0x3B50u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3B53u; break;
        case 0x3B53u:
            vm->cpu.ip = 0x3B53u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x3B57u; break;
        case 0x3B57u:
            vm->cpu.ip = 0x3B57u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3B5Du; break;
        case 0x3B5Du:
            vm->cpu.ip = 0x3B5Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x3B73u : 0x3B5Fu; break;
        case 0x3B5Fu:
            vm->cpu.ip = 0x3B5Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3B62u; break;
        case 0x3B62u:
            vm->cpu.ip = 0x3B62u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3B65u; break;
        case 0x3B65u:
            vm->cpu.ip = 0x3B65u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Au));
            pc = 0x3B67u; break;
        case 0x3B67u:
            vm->cpu.ip = 0x3B67u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3B68u; break;
        case 0x3B68u:
            vm->cpu.ip = 0x3B68u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x3B6Bu; break;
        case 0x3B6Bu:
            vm->cpu.ip = 0x3B6Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x3B6Eu; break;
        case 0x3B6Eu:
            vm->cpu.ip = 0x3B6Eu;
            st = pr_vm_call_far(vm, 0x3B73u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3B73u:
            vm->cpu.ip = 0x3B73u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3B75u; break;
        case 0x3B75u:
            vm->cpu.ip = 0x3B75u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3B76u; break;
        case 0x3B76u:
            vm->cpu.ip = 0x3B76u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_3a86(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_3a86(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
