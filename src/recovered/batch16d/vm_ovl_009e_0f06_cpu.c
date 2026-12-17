#include "poolrad/batch16d_vm.h"

/* OVL_009E_0F06: canonical_seg=0x009E entry=0x0F06 reachable_end=0x0FD2 (204 code B, 204 bound B) */
pr_vm_status pr_vm_body_ovl_009e_0f06(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0F06u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0F06u:
            vm->cpu.ip = 0x0F06u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0F07u; break;
        case 0x0F07u:
            vm->cpu.ip = 0x0F07u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0F09u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x002Au));
            pc = 0x0F0Cu; break;
        case 0x0F0Cu:
            vm->cpu.ip = 0x0F0Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F0Fu; break;
        case 0x0F0Fu:
            vm->cpu.ip = 0x0F0Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0F10u; break;
        case 0x0F10u:
            vm->cpu.ip = 0x0F10u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F11u; break;
        case 0x0F11u:
            vm->cpu.ip = 0x0F11u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0F14u; break;
        case 0x0F14u:
            vm->cpu.ip = 0x0F14u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F15u; break;
        case 0x0F15u:
            vm->cpu.ip = 0x0F15u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F16u; break;
        case 0x0F16u:
            vm->cpu.ip = 0x0F16u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F19u; break;
        case 0x0F19u:
            vm->cpu.ip = 0x0F19u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F1Au; break;
        case 0x0F1Au:
            vm->cpu.ip = 0x0F1Au;
            st = pr_vm_call_far(vm, 0x0F1Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F1Fu:
            vm->cpu.ip = 0x0F1Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F22u; break;
        case 0x0F22u:
            vm->cpu.ip = 0x0F22u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F28u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F2Du : 0x0F2Au; break;
        case 0x0F2Au:
            vm->cpu.ip = 0x0F2Au;
            pc = 0x0FCCu; break;
        case 0x0F2Du:
            vm->cpu.ip = 0x0F2Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0F30u; break;
        case 0x0F30u:
            vm->cpu.ip = 0x0F30u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F33u; break;
        case 0x0F33u:
            vm->cpu.ip = 0x0F33u;
            st = pr_vm_call_far(vm, 0x0F38u, 0x03E0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F38u:
            vm->cpu.ip = 0x0F38u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F3Bu; break;
        case 0x0F3Bu:
            vm->cpu.ip = 0x0F3Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0F3Eu; break;
        case 0x0F3Eu:
            vm->cpu.ip = 0x0F3Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F41u; break;
        case 0x0F41u:
            vm->cpu.ip = 0x0F41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0F43u; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F44u; break;
        case 0x0F44u:
            vm->cpu.ip = 0x0F44u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F47u; break;
        case 0x0F47u:
            vm->cpu.ip = 0x0F47u;
            st = pr_vm_call_far(vm, 0x0F4Cu, 0x03E0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F4Cu:
            vm->cpu.ip = 0x0F4Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0F4Fu; break;
        case 0x0F4Fu:
            vm->cpu.ip = 0x0F4Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F52u; break;
        case 0x0F52u:
            vm->cpu.ip = 0x0F52u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0F55u; break;
        case 0x0F55u:
            vm->cpu.ip = 0x0F55u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F56u; break;
        case 0x0F56u:
            vm->cpu.ip = 0x0F56u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F57u; break;
        case 0x0F57u:
            vm->cpu.ip = 0x0F57u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0F59u; break;
        case 0x0F59u:
            vm->cpu.ip = 0x0F59u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F5Au; break;
        case 0x0F5Au:
            vm->cpu.ip = 0x0F5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0F5Cu; break;
        case 0x0F5Cu:
            vm->cpu.ip = 0x0F5Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F5Du; break;
        case 0x0F5Du:
            vm->cpu.ip = 0x0F5Du;
            st = pr_vm_call_far(vm, 0x0F62u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F62u:
            vm->cpu.ip = 0x0F62u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F65u; break;
        case 0x0F65u:
            vm->cpu.ip = 0x0F65u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x00u));
            pc = 0x0F6Bu; break;
        case 0x0F6Bu:
            vm->cpu.ip = 0x0F6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0F6Eu; break;
        case 0x0F6Eu:
            vm->cpu.ip = 0x0F6Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F71u; break;
        case 0x0F71u:
            vm->cpu.ip = 0x0F71u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F76u; break;
        case 0x0F76u:
            vm->cpu.ip = 0x0F76u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F79u; break;
        case 0x0F79u:
            vm->cpu.ip = 0x0F79u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0F7Fu; break;
        case 0x0F7Fu:
            vm->cpu.ip = 0x0F7Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0F8Au : 0x0F81u; break;
        case 0x0F81u:
            vm->cpu.ip = 0x0F81u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0F84u; break;
        case 0x0F84u:
            vm->cpu.ip = 0x0F84u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(0x00u));
            pc = 0x0F8Au; break;
        case 0x0F8Au:
            vm->cpu.ip = 0x0F8Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0F8Cu; break;
        case 0x0F8Cu:
            vm->cpu.ip = 0x0F8Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F8Du; break;
        case 0x0F8Du:
            vm->cpu.ip = 0x0F8Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0F8Fu; break;
        case 0x0F8Fu:
            vm->cpu.ip = 0x0F8Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F90u; break;
        case 0x0F90u:
            vm->cpu.ip = 0x0F90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0F93u; break;
        case 0x0F93u:
            vm->cpu.ip = 0x0F93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F94u; break;
        case 0x0F94u:
            vm->cpu.ip = 0x0F94u;
            st = pr_vm_call_far(vm, 0x0F99u, 0x03E0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F99u:
            vm->cpu.ip = 0x0F99u;
            st = pr_vm_call_far(vm, 0x0F9Eu, 0x0464u, 0x1B52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F9Eu:
            vm->cpu.ip = 0x0F9Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0FA1u; break;
        case 0x0FA1u:
            vm->cpu.ip = 0x0FA1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FA3u; break;
        case 0x0FA3u:
            vm->cpu.ip = 0x0FA3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FA5u; break;
        case 0x0FA5u:
            vm->cpu.ip = 0x0FA5u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0FA7u; break;
        case 0x0FA7u:
            vm->cpu.ip = 0x0FA7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0FA9u; break;
        case 0x0FA9u:
            vm->cpu.ip = 0x0FA9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au), (uint8_t)(0x00u));
            pc = 0x0FAEu; break;
        case 0x0FAEu:
            vm->cpu.ip = 0x0FAEu;
            st = pr_vm_call_far(vm, 0x0FB3u, 0x03E0u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FB3u:
            vm->cpu.ip = 0x0FB3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0FB6u; break;
        case 0x0FB6u:
            vm->cpu.ip = 0x0FB6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0FB9u; break;
        case 0x0FB9u:
            vm->cpu.ip = 0x0FB9u;
            st = pr_vm_call_far(vm, 0x0FBEu, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FBEu:
            vm->cpu.ip = 0x0FBEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0FC0u; break;
        case 0x0FC0u:
            vm->cpu.ip = 0x0FC0u;
            pc = pr_cc_e(&vm->cpu) ? 0x0FCCu : 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0FC5u; break;
        case 0x0FC5u:
            vm->cpu.ip = 0x0FC5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0FC8u; break;
        case 0x0FC8u:
            vm->cpu.ip = 0x0FC8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FC9u; break;
        case 0x0FC9u:
            vm->cpu.ip = 0x0FC9u;
            st = pr_vm_call_near(vm, 0x0FCCu, 0x100Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FCCu:
            vm->cpu.ip = 0x0FCCu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0FCEu; break;
        case 0x0FCEu:
            vm->cpu.ip = 0x0FCEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0FCFu; break;
        case 0x0FCFu:
            vm->cpu.ip = 0x0FCFu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_0f06(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_009e_0f06(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
