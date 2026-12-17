#include "poolrad/batch16b_vm.h"

/* OVL_005E_0C6A: canonical_seg=0x005E entry=0x0C6A reachable_end=0x0D23 (185 code B, 185 bound B) */
pr_vm_status pr_vm_body_ovl_005e_0c6a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0C6Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0C6Au:
            vm->cpu.ip = 0x0C6Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0C6Bu; break;
        case 0x0C6Bu:
            vm->cpu.ip = 0x0C6Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0C6Du; break;
        case 0x0C6Du:
            vm->cpu.ip = 0x0C6Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0016u));
            pc = 0x0C70u; break;
        case 0x0C70u:
            vm->cpu.ip = 0x0C70u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0C77u; break;
        case 0x0C77u:
            vm->cpu.ip = 0x0C77u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C7Au; break;
        case 0x0C7Au:
            vm->cpu.ip = 0x0C7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x0C7Cu; break;
        case 0x0C7Cu:
            vm->cpu.ip = 0x0C7Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C7Du; break;
        case 0x0C7Du:
            vm->cpu.ip = 0x0C7Du;
            st = pr_vm_call_far(vm, 0x0C82u, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C82u:
            vm->cpu.ip = 0x0C82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0C84u; break;
        case 0x0C84u:
            vm->cpu.ip = 0x0C84u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C8Cu : 0x0C86u; break;
        case 0x0C86u:
            vm->cpu.ip = 0x0C86u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0C8Au; break;
        case 0x0C8Au:
            vm->cpu.ip = 0x0C8Au;
            pc = 0x0CD3u; break;
        case 0x0C8Cu:
            vm->cpu.ip = 0x0C8Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0C8Fu; break;
        case 0x0C8Fu:
            vm->cpu.ip = 0x0C8Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C92u; break;
        case 0x0C92u:
            vm->cpu.ip = 0x0C92u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C93u; break;
        case 0x0C93u:
            vm->cpu.ip = 0x0C93u;
            st = pr_vm_call_near(vm, 0x0C96u, 0x0123u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C96u:
            vm->cpu.ip = 0x0C96u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C98u; break;
        case 0x0C98u:
            vm->cpu.ip = 0x0C98u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0C9Au; break;
        case 0x0C9Au:
            vm->cpu.ip = 0x0C9Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C9Du; break;
        case 0x0C9Du:
            vm->cpu.ip = 0x0C9Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0CA0u; break;
        case 0x0CA0u:
            vm->cpu.ip = 0x0CA0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CA3u; break;
        case 0x0CA3u:
            vm->cpu.ip = 0x0CA3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CA4u; break;
        case 0x0CA4u:
            vm->cpu.ip = 0x0CA4u;
            st = pr_vm_call_near(vm, 0x0CA7u, 0x2908u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CA7u:
            vm->cpu.ip = 0x0CA7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0CAAu; break;
        case 0x0CAAu:
            vm->cpu.ip = 0x0CAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0CADu; break;
        case 0x0CADu:
            vm->cpu.ip = 0x0CADu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0CB0u; break;
        case 0x0CB0u:
            vm->cpu.ip = 0x0CB0u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0CB8u : 0x0CB2u; break;
        case 0x0CB2u:
            vm->cpu.ip = 0x0CB2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0CB6u; break;
        case 0x0CB6u:
            vm->cpu.ip = 0x0CB6u;
            pc = 0x0CD3u; break;
        case 0x0CB8u:
            vm->cpu.ip = 0x0CB8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0CBBu; break;
        case 0x0CBBu:
            vm->cpu.ip = 0x0CBBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0CBEu; break;
        case 0x0CBEu:
            vm->cpu.ip = 0x0CBEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CD3u : 0x0CC0u; break;
        case 0x0CC0u:
            vm->cpu.ip = 0x0CC0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0CC2u; break;
        case 0x0CC2u:
            vm->cpu.ip = 0x0CC2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CC3u; break;
        case 0x0CC3u:
            vm->cpu.ip = 0x0CC3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0CC5u; break;
        case 0x0CC5u:
            vm->cpu.ip = 0x0CC5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CC6u; break;
        case 0x0CC6u:
            vm->cpu.ip = 0x0CC6u;
            st = pr_vm_call_far(vm, 0x0CCBu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CCBu:
            vm->cpu.ip = 0x0CCBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0CCDu; break;
        case 0x0CCDu:
            vm->cpu.ip = 0x0CCDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CD3u : 0x0CCFu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0CD3u; break;
        case 0x0CD3u:
            vm->cpu.ip = 0x0CD3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0CD7u; break;
        case 0x0CD7u:
            vm->cpu.ip = 0x0CD7u;
            pc = pr_cc_e(&vm->cpu) ? 0x0CF8u : 0x0CD9u; break;
        case 0x0CD9u:
            vm->cpu.ip = 0x0CD9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0CDCu; break;
        case 0x0CDCu:
            vm->cpu.ip = 0x0CDCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0CDFu; break;
        case 0x0CDFu:
            vm->cpu.ip = 0x0CDFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0CE1u; break;
        case 0x0CE1u:
            vm->cpu.ip = 0x0CE1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CE2u; break;
        case 0x0CE2u:
            vm->cpu.ip = 0x0CE2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x0CE5u; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CE6u; break;
        case 0x0CE6u:
            vm->cpu.ip = 0x0CE6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CE7u; break;
        case 0x0CE7u:
            vm->cpu.ip = 0x0CE7u;
            vm->cpu.di = (uint16_t)(0x0C4Fu);
            pc = 0x0CEAu; break;
        case 0x0CEAu:
            vm->cpu.ip = 0x0CEAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CEBu; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CECu; break;
        case 0x0CECu:
            vm->cpu.ip = 0x0CECu;
            st = pr_vm_call_far(vm, 0x0CF1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            st = pr_vm_call_far(vm, 0x0CF6u, 0x00B0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            pc = 0x0D0Cu; break;
        case 0x0CF8u:
            vm->cpu.ip = 0x0CF8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEAu));
            pc = 0x0CFBu; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CFCu; break;
        case 0x0CFCu:
            vm->cpu.ip = 0x0CFCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CFDu; break;
        case 0x0CFDu:
            vm->cpu.ip = 0x0CFDu;
            vm->cpu.di = (uint16_t)(0x0C58u);
            pc = 0x0D00u; break;
        case 0x0D00u:
            vm->cpu.ip = 0x0D00u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D01u; break;
        case 0x0D01u:
            vm->cpu.ip = 0x0D01u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D02u; break;
        case 0x0D02u:
            vm->cpu.ip = 0x0D02u;
            st = pr_vm_call_far(vm, 0x0D07u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D07u:
            vm->cpu.ip = 0x0D07u;
            st = pr_vm_call_far(vm, 0x0D0Cu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D0Cu:
            vm->cpu.ip = 0x0D0Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0D0Fu; break;
        case 0x0D0Fu:
            vm->cpu.ip = 0x0D0Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D12u; break;
        case 0x0D12u:
            vm->cpu.ip = 0x0D12u;
            st = pr_vm_call_far(vm, 0x0D17u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D17u:
            vm->cpu.ip = 0x0D17u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D1Au; break;
        case 0x0D1Au:
            vm->cpu.ip = 0x0D1Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0D1Du; break;
        case 0x0D1Du:
            vm->cpu.ip = 0x0D1Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0D1Fu; break;
        case 0x0D1Fu:
            vm->cpu.ip = 0x0D1Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0D20u; break;
        case 0x0D20u:
            vm->cpu.ip = 0x0D20u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_0c6a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_0c6a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
