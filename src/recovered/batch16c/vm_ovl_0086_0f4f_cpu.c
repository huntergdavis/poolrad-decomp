#include "poolrad/batch16c_vm.h"

/* OVL_0086_0F4F: canonical_seg=0x0086 entry=0x0F4F reachable_end=0x1004 (181 code B, 192 bound B) */
pr_vm_status pr_vm_body_ovl_0086_0f4f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0F4Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0F4Fu:
            vm->cpu.ip = 0x0F4Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0F50u; break;
        case 0x0F50u:
            vm->cpu.ip = 0x0F50u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0F52u; break;
        case 0x0F52u:
            vm->cpu.ip = 0x0F52u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x002Cu));
            pc = 0x0F55u; break;
        case 0x0F55u:
            vm->cpu.ip = 0x0F55u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F58u; break;
        case 0x0F58u:
            vm->cpu.ip = 0x0F58u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0F59u; break;
        case 0x0F59u:
            vm->cpu.ip = 0x0F59u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F5Au; break;
        case 0x0F5Au:
            vm->cpu.ip = 0x0F5Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0F5Du; break;
        case 0x0F5Du:
            vm->cpu.ip = 0x0F5Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F5Eu; break;
        case 0x0F5Eu:
            vm->cpu.ip = 0x0F5Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F5Fu; break;
        case 0x0F5Fu:
            vm->cpu.ip = 0x0F5Fu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F62u; break;
        case 0x0F62u:
            vm->cpu.ip = 0x0F62u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F63u; break;
        case 0x0F63u:
            vm->cpu.ip = 0x0F63u;
            st = pr_vm_call_far(vm, 0x0F68u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F68u:
            vm->cpu.ip = 0x0F68u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x0F6Du; break;
        case 0x0F6Du:
            vm->cpu.ip = 0x0F6Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x0F70u; break;
        case 0x0F70u:
            vm->cpu.ip = 0x0F70u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F73u; break;
        case 0x0F73u:
            vm->cpu.ip = 0x0F73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0F75u; break;
        case 0x0F75u:
            vm->cpu.ip = 0x0F75u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u)));
            pc = 0x0F78u; break;
        case 0x0F78u:
            vm->cpu.ip = 0x0F78u;
            pc = pr_cc_a(&vm->cpu) ? 0x0FE5u : 0x0F7Au; break;
        case 0x0F7Au:
            vm->cpu.ip = 0x0F7Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0F7Du; break;
        case 0x0F7Du:
            vm->cpu.ip = 0x0F7Du;
            pc = 0x0F82u; break;
        case 0x0F7Fu:
            vm->cpu.ip = 0x0F7Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0F82u; break;
        case 0x0F82u:
            vm->cpu.ip = 0x0F82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0F85u; break;
        case 0x0F85u:
            vm->cpu.ip = 0x0F85u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0F87u; break;
        case 0x0F87u:
            vm->cpu.ip = 0x0F87u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F89u; break;
        case 0x0F89u:
            vm->cpu.ip = 0x0F89u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0F8Bu; break;
        case 0x0F8Bu:
            vm->cpu.ip = 0x0F8Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0F8Du; break;
        case 0x0F8Du:
            vm->cpu.ip = 0x0F8Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x0F91u; break;
        case 0x0F91u:
            vm->cpu.ip = 0x0F91u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x0F96u; break;
        case 0x0F96u:
            vm->cpu.ip = 0x0F96u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F99u; break;
        case 0x0F99u:
            vm->cpu.ip = 0x0F99u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FC8u : 0x0F9Bu; break;
        case 0x0F9Bu:
            vm->cpu.ip = 0x0F9Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x681Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0FA0u; break;
        case 0x0FA0u:
            vm->cpu.ip = 0x0FA0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FDDu : 0x0FA2u; break;
        case 0x0FA2u:
            vm->cpu.ip = 0x0FA2u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x0FA7u; break;
        case 0x0FA7u:
            vm->cpu.ip = 0x0FA7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0FDDu : 0x0FA9u; break;
        case 0x0FA9u:
            vm->cpu.ip = 0x0FA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0FACu; break;
        case 0x0FACu:
            vm->cpu.ip = 0x0FACu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FAEu; break;
        case 0x0FAEu:
            vm->cpu.ip = 0x0FAEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FB0u; break;
        case 0x0FB0u:
            vm->cpu.ip = 0x0FB0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0FB2u; break;
        case 0x0FB2u:
            vm->cpu.ip = 0x0FB2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0FB4u; break;
        case 0x0FB4u:
            vm->cpu.ip = 0x0FB4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u)));
            pc = 0x0FB8u; break;
        case 0x0FB8u:
            vm->cpu.ip = 0x0FB8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x0FBCu; break;
        case 0x0FBCu:
            vm->cpu.ip = 0x0FBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0FBEu; break;
        case 0x0FBEu:
            vm->cpu.ip = 0x0FBEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FBFu; break;
        case 0x0FBFu:
            vm->cpu.ip = 0x0FBFu;
            st = pr_vm_call_far(vm, 0x0FC4u, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FC4u:
            vm->cpu.ip = 0x0FC4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0FC6u; break;
        case 0x0FC6u:
            vm->cpu.ip = 0x0FC6u;
            pc = pr_cc_be(&vm->cpu) ? 0x0FDDu : 0x0FC8u; break;
        case 0x0FC8u:
            vm->cpu.ip = 0x0FC8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0FCBu; break;
        case 0x0FCBu:
            vm->cpu.ip = 0x0FCBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0FCDu; break;
        case 0x0FCDu:
            vm->cpu.ip = 0x0FCDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0FCFu; break;
        case 0x0FCFu:
            vm->cpu.ip = 0x0FCFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0FD1u; break;
        case 0x0FD1u:
            vm->cpu.ip = 0x0FD1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0FD3u; break;
        case 0x0FD3u:
            vm->cpu.ip = 0x0FD3u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0FD5u; break;
        case 0x0FD5u:
            vm->cpu.ip = 0x0FD5u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.ax));
            pc = 0x0FD9u; break;
        case 0x0FD9u:
            vm->cpu.ip = 0x0FD9u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.ax));
            pc = 0x0FDDu; break;
        case 0x0FDDu:
            vm->cpu.ip = 0x0FDDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x0FE0u; break;
        case 0x0FE0u:
            vm->cpu.ip = 0x0FE0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u)));
            pc = 0x0FE3u; break;
        case 0x0FE3u:
            vm->cpu.ip = 0x0FE3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F7Fu : 0x0FE5u; break;
        case 0x0FE5u:
            vm->cpu.ip = 0x0FE5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x0FE8u; break;
        case 0x0FE8u:
            vm->cpu.ip = 0x0FE8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FE9u; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0FEBu; break;
        case 0x0FEBu:
            vm->cpu.ip = 0x0FEBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FECu; break;
        case 0x0FECu:
            vm->cpu.ip = 0x0FECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0FEEu; break;
        case 0x0FEEu:
            vm->cpu.ip = 0x0FEEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FEFu; break;
        case 0x0FEFu:
            vm->cpu.ip = 0x0FEFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0FF1u; break;
        case 0x0FF1u:
            vm->cpu.ip = 0x0FF1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FF2u; break;
        case 0x0FF2u:
            vm->cpu.ip = 0x0FF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0FF4u; break;
        case 0x0FF4u:
            vm->cpu.ip = 0x0FF4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FF5u; break;
        case 0x0FF5u:
            vm->cpu.ip = 0x0FF5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x0FF8u; break;
        case 0x0FF8u:
            vm->cpu.ip = 0x0FF8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FF9u; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FFAu; break;
        case 0x0FFAu:
            vm->cpu.ip = 0x0FFAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FFBu; break;
        case 0x0FFBu:
            vm->cpu.ip = 0x0FFBu;
            st = pr_vm_call_near(vm, 0x0FFEu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1000u; break;
        case 0x1000u:
            vm->cpu.ip = 0x1000u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1001u; break;
        case 0x1001u:
            vm->cpu.ip = 0x1001u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_0f4f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_0f4f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
