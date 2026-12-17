#include "poolrad/batch16d_vm.h"

/* OVL_009E_0CB7: canonical_seg=0x009E entry=0x0CB7 reachable_end=0x0D63 (172 code B, 172 bound B) */
pr_vm_status pr_vm_body_ovl_009e_0cb7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0CB7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0CB7u:
            vm->cpu.ip = 0x0CB7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0CB8u; break;
        case 0x0CB8u:
            vm->cpu.ip = 0x0CB8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0CBAu; break;
        case 0x0CBAu:
            vm->cpu.ip = 0x0CBAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x0CBDu; break;
        case 0x0CBDu:
            vm->cpu.ip = 0x0CBDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0CC1u; break;
        case 0x0CC1u:
            vm->cpu.ip = 0x0CC1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0CC4u; break;
        case 0x0CC4u:
            vm->cpu.ip = 0x0CC4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0CC7u; break;
        case 0x0CC7u:
            vm->cpu.ip = 0x0CC7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CC8u; break;
        case 0x0CC8u:
            vm->cpu.ip = 0x0CC8u;
            st = pr_vm_call_near(vm, 0x0CCBu, 0x0FD2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CCBu:
            vm->cpu.ip = 0x0CCBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0CCDu; break;
        case 0x0CCDu:
            vm->cpu.ip = 0x0CCDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CCEu; break;
        case 0x0CCEu:
            vm->cpu.ip = 0x0CCEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x0CD0u; break;
        case 0x0CD0u:
            vm->cpu.ip = 0x0CD0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CD1u; break;
        case 0x0CD1u:
            vm->cpu.ip = 0x0CD1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CD2u; break;
        case 0x0CD2u:
            vm->cpu.ip = 0x0CD2u;
            st = pr_vm_call_near(vm, 0x0CD5u, 0x0DE3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CD5u:
            vm->cpu.ip = 0x0CD5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6822u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0CD8u; break;
        case 0x0CD8u:
            vm->cpu.ip = 0x0CD8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6822u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0CDDu; break;
        case 0x0CDDu:
            vm->cpu.ip = 0x0CDDu;
            pc = pr_cc_le(&vm->cpu) ? 0x0D5Au : 0x0CDFu; break;
        case 0x0CDFu:
            vm->cpu.ip = 0x0CDFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6822u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0CE4u; break;
        case 0x0CE4u:
            vm->cpu.ip = 0x0CE4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CEBu : 0x0CE6u; break;
        case 0x0CE6u:
            vm->cpu.ip = 0x0CE6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6822u), (uint8_t)(0x64u));
            pc = 0x0CEBu; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0CEDu; break;
        case 0x0CEDu:
            vm->cpu.ip = 0x0CEDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CEEu; break;
        case 0x0CEEu:
            vm->cpu.ip = 0x0CEEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0CF1u; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0CF4u; break;
        case 0x0CF4u:
            vm->cpu.ip = 0x0CF4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CF5u; break;
        case 0x0CF5u:
            vm->cpu.ip = 0x0CF5u;
            st = pr_vm_call_near(vm, 0x0CF8u, 0x02FAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CF8u:
            vm->cpu.ip = 0x0CF8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x10u));
            pc = 0x0CFAu; break;
        case 0x0CFAu:
            vm->cpu.ip = 0x0CFAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CFBu; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CFEu; break;
        case 0x0CFEu:
            vm->cpu.ip = 0x0CFEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0D01u; break;
        case 0x0D01u:
            vm->cpu.ip = 0x0D01u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D02u; break;
        case 0x0D02u:
            vm->cpu.ip = 0x0D02u;
            st = pr_vm_call_near(vm, 0x0D05u, 0x02FAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D05u:
            vm->cpu.ip = 0x0D05u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0D08u; break;
        case 0x0D08u:
            vm->cpu.ip = 0x0D08u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D0Eu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D1Eu : 0x0D10u; break;
        case 0x0D10u:
            vm->cpu.ip = 0x0D10u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0D14u; break;
        case 0x0D14u:
            vm->cpu.ip = 0x0D14u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x06E2u))));
            pc = 0x0D19u; break;
        case 0x0D19u:
            vm->cpu.ip = 0x0D19u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D1Cu; break;
        case 0x0D1Cu:
            vm->cpu.ip = 0x0D1Cu;
            pc = 0x0D2Au; break;
        case 0x0D1Eu:
            vm->cpu.ip = 0x0D1Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0D22u; break;
        case 0x0D22u:
            vm->cpu.ip = 0x0D22u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x06E0u))));
            pc = 0x0D27u; break;
        case 0x0D27u:
            vm->cpu.ip = 0x0D27u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D2Au; break;
        case 0x0D2Au:
            vm->cpu.ip = 0x0D2Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6822u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D2Fu; break;
        case 0x0D2Fu:
            vm->cpu.ip = 0x0D2Fu;
            pc = pr_cc_l(&vm->cpu) ? 0x0D5Au : 0x0D31u; break;
        case 0x0D31u:
            vm->cpu.ip = 0x0D31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0D34u; break;
        case 0x0D34u:
            vm->cpu.ip = 0x0D34u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D36u; break;
        case 0x0D36u:
            vm->cpu.ip = 0x0D36u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D38u; break;
        case 0x0D38u:
            vm->cpu.ip = 0x0D38u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0D3Bu; break;
        case 0x0D3Bu:
            vm->cpu.ip = 0x0D3Bu;
            pr_vm_cbw(vm);
            pc = 0x0D3Cu; break;
        case 0x0D3Cu:
            vm->cpu.ip = 0x0D3Cu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D3Eu; break;
        case 0x0D3Eu:
            vm->cpu.ip = 0x0D3Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0D41u; break;
        case 0x0D41u:
            vm->cpu.ip = 0x0D41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0110u))));
            pc = 0x0D46u; break;
        case 0x0D46u:
            vm->cpu.ip = 0x0D46u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0D4Au; break;
        case 0x0D4Au:
            vm->cpu.ip = 0x0D4Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6822u))));
            pc = 0x0D4Du; break;
        case 0x0D4Du:
            vm->cpu.ip = 0x0D4Du;
            pr_vm_cbw(vm);
            pc = 0x0D4Eu; break;
        case 0x0D4Eu:
            vm->cpu.ip = 0x0D4Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0D50u; break;
        case 0x0D50u:
            vm->cpu.ip = 0x0D50u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0D52u; break;
        case 0x0D52u:
            vm->cpu.ip = 0x0D52u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.bx);
            pc = 0x0D54u; break;
        case 0x0D54u:
            vm->cpu.ip = 0x0D54u;
            pc = pr_cc_l(&vm->cpu) ? 0x0D5Au : 0x0D56u; break;
        case 0x0D56u:
            vm->cpu.ip = 0x0D56u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0D5Au; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0D5Du; break;
        case 0x0D5Du:
            vm->cpu.ip = 0x0D5Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0D5Fu; break;
        case 0x0D5Fu:
            vm->cpu.ip = 0x0D5Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0D60u; break;
        case 0x0D60u:
            vm->cpu.ip = 0x0D60u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_0cb7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_009e_0cb7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
