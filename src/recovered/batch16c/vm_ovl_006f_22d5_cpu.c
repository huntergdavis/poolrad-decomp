#include "poolrad/batch16c_vm.h"

/* OVL_006F_22D5: canonical_seg=0x006F entry=0x22D5 reachable_end=0x23E0 (267 code B, 267 bound B) */
pr_vm_status pr_vm_body_ovl_006f_22d5(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x22D5u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x22D5u:
            vm->cpu.ip = 0x22D5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x22D6u; break;
        case 0x22D6u:
            vm->cpu.ip = 0x22D6u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x22D8u; break;
        case 0x22D8u:
            vm->cpu.ip = 0x22D8u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0156u));
            pc = 0x22DCu; break;
        case 0x22DCu:
            vm->cpu.ip = 0x22DCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x22DFu; break;
        case 0x22DFu:
            vm->cpu.ip = 0x22DFu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x22E0u; break;
        case 0x22E0u:
            vm->cpu.ip = 0x22E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22E1u; break;
        case 0x22E1u:
            vm->cpu.ip = 0x22E1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x22E4u; break;
        case 0x22E4u:
            vm->cpu.ip = 0x22E4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x22E5u; break;
        case 0x22E5u:
            vm->cpu.ip = 0x22E5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22E6u; break;
        case 0x22E6u:
            vm->cpu.ip = 0x22E6u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x22E9u; break;
        case 0x22E9u:
            vm->cpu.ip = 0x22E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x22EAu; break;
        case 0x22EAu:
            vm->cpu.ip = 0x22EAu;
            st = pr_vm_call_far(vm, 0x22EFu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22EFu:
            vm->cpu.ip = 0x22EFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x22F2u; break;
        case 0x22F2u:
            vm->cpu.ip = 0x22F2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x22F3u; break;
        case 0x22F3u:
            vm->cpu.ip = 0x22F3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x22F4u; break;
        case 0x22F4u:
            vm->cpu.ip = 0x22F4u;
            st = pr_vm_call_far(vm, 0x22F9u, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x22F9u:
            vm->cpu.ip = 0x22F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x22FBu; break;
        case 0x22FBu:
            vm->cpu.ip = 0x22FBu;
            pc = pr_cc_e(&vm->cpu) ? 0x2300u : 0x22FDu; break;
        case 0x22FDu:
            vm->cpu.ip = 0x22FDu;
            pc = 0x23DAu; break;
        case 0x2300u:
            vm->cpu.ip = 0x2300u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x2303u; break;
        case 0x2303u:
            vm->cpu.ip = 0x2303u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2305u; break;
        case 0x2305u:
            vm->cpu.ip = 0x2305u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2307u; break;
        case 0x2307u:
            vm->cpu.ip = 0x2307u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x2308u; break;
        case 0x2308u:
            vm->cpu.ip = 0x2308u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2309u; break;
        case 0x2309u:
            vm->cpu.ip = 0x2309u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x230Bu; break;
        case 0x230Bu:
            vm->cpu.ip = 0x230Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x230Cu; break;
        case 0x230Cu:
            vm->cpu.ip = 0x230Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFACu));
            pc = 0x230Fu; break;
        case 0x230Fu:
            vm->cpu.ip = 0x230Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2310u; break;
        case 0x2310u:
            vm->cpu.ip = 0x2310u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2311u; break;
        case 0x2311u:
            vm->cpu.ip = 0x2311u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x2314u; break;
        case 0x2314u:
            vm->cpu.ip = 0x2314u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2315u; break;
        case 0x2315u:
            vm->cpu.ip = 0x2315u;
            st = pr_vm_call_far(vm, 0x231Au, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x231Au:
            vm->cpu.ip = 0x231Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEAAu));
            pc = 0x231Eu; break;
        case 0x231Eu:
            vm->cpu.ip = 0x231Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x231Fu; break;
        case 0x231Fu:
            vm->cpu.ip = 0x231Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2320u; break;
        case 0x2320u:
            vm->cpu.ip = 0x2320u;
            vm->cpu.di = (uint16_t)(0x22B7u);
            pc = 0x2323u; break;
        case 0x2323u:
            vm->cpu.ip = 0x2323u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2324u; break;
        case 0x2324u:
            vm->cpu.ip = 0x2324u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2325u; break;
        case 0x2325u:
            vm->cpu.ip = 0x2325u;
            st = pr_vm_call_far(vm, 0x232Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x232Au:
            vm->cpu.ip = 0x232Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFACu));
            pc = 0x232Du; break;
        case 0x232Du:
            vm->cpu.ip = 0x232Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x232Eu; break;
        case 0x232Eu:
            vm->cpu.ip = 0x232Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x232Fu; break;
        case 0x232Fu:
            vm->cpu.ip = 0x232Fu;
            st = pr_vm_call_far(vm, 0x2334u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2334u:
            vm->cpu.ip = 0x2334u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x2337u; break;
        case 0x2337u:
            vm->cpu.ip = 0x2337u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2338u; break;
        case 0x2338u:
            vm->cpu.ip = 0x2338u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2339u; break;
        case 0x2339u:
            vm->cpu.ip = 0x2339u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x233Cu; break;
        case 0x233Cu:
            vm->cpu.ip = 0x233Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x233Du; break;
        case 0x233Du:
            vm->cpu.ip = 0x233Du;
            st = pr_vm_call_far(vm, 0x2342u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2342u:
            vm->cpu.ip = 0x2342u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA9u));
            pc = 0x2345u; break;
        case 0x2345u:
            vm->cpu.ip = 0x2345u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2346u; break;
        case 0x2346u:
            vm->cpu.ip = 0x2346u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2347u; break;
        case 0x2347u:
            vm->cpu.ip = 0x2347u;
            vm->cpu.di = (uint16_t)(0x22D4u);
            pc = 0x234Au; break;
        case 0x234Au:
            vm->cpu.ip = 0x234Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x234Bu; break;
        case 0x234Bu:
            vm->cpu.ip = 0x234Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x234Cu; break;
        case 0x234Cu:
            vm->cpu.ip = 0x234Cu;
            st = pr_vm_call_far(vm, 0x2351u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2351u:
            vm->cpu.ip = 0x2351u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x2354u; break;
        case 0x2354u:
            vm->cpu.ip = 0x2354u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2355u; break;
        case 0x2355u:
            vm->cpu.ip = 0x2355u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2356u; break;
        case 0x2356u:
            vm->cpu.ip = 0x2356u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x2358u; break;
        case 0x2358u:
            vm->cpu.ip = 0x2358u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2359u; break;
        case 0x2359u:
            vm->cpu.ip = 0x2359u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x235Bu; break;
        case 0x235Bu:
            vm->cpu.ip = 0x235Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x235Cu; break;
        case 0x235Cu:
            vm->cpu.ip = 0x235Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x235Eu; break;
        case 0x235Eu:
            vm->cpu.ip = 0x235Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x235Fu; break;
        case 0x235Fu:
            vm->cpu.ip = 0x235Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2361u; break;
        case 0x2361u:
            vm->cpu.ip = 0x2361u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2362u; break;
        case 0x2362u:
            vm->cpu.ip = 0x2362u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2364u; break;
        case 0x2364u:
            vm->cpu.ip = 0x2364u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2365u; break;
        case 0x2365u:
            vm->cpu.ip = 0x2365u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAAu));
            pc = 0x2368u; break;
        case 0x2368u:
            vm->cpu.ip = 0x2368u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2369u; break;
        case 0x2369u:
            vm->cpu.ip = 0x2369u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x236Au; break;
        case 0x236Au:
            vm->cpu.ip = 0x236Au;
            st = pr_vm_call_far(vm, 0x236Fu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x236Fu:
            vm->cpu.ip = 0x236Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFABu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2372u; break;
        case 0x2372u:
            vm->cpu.ip = 0x2372u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFAAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2376u; break;
        case 0x2376u:
            vm->cpu.ip = 0x2376u;
            pc = pr_cc_ne(&vm->cpu) ? 0x23DAu : 0x2378u; break;
        case 0x2378u:
            vm->cpu.ip = 0x2378u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFABu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x53u); }
            pc = 0x237Cu; break;
        case 0x237Cu:
            vm->cpu.ip = 0x237Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x23DAu : 0x237Eu; break;
        case 0x237Eu:
            vm->cpu.ip = 0x237Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x2381u; break;
        case 0x2381u:
            vm->cpu.ip = 0x2381u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2383u; break;
        case 0x2383u:
            vm->cpu.ip = 0x2383u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2385u; break;
        case 0x2385u:
            vm->cpu.ip = 0x2385u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2736u))));
            pc = 0x2389u; break;
        case 0x2389u:
            vm->cpu.ip = 0x2389u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AADu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x238Du; break;
        case 0x238Du:
            vm->cpu.ip = 0x238Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AADu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2392u; break;
        case 0x2392u:
            vm->cpu.ip = 0x2392u;
            pc = pr_cc_ge(&vm->cpu) ? 0x2399u : 0x2394u; break;
        case 0x2394u:
            vm->cpu.ip = 0x2394u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AADu), (uint8_t)(0x0Fu));
            pc = 0x2399u; break;
        case 0x2399u:
            vm->cpu.ip = 0x2399u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AADu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Fu); }
            pc = 0x239Eu; break;
        case 0x239Eu:
            vm->cpu.ip = 0x239Eu;
            pc = pr_cc_le(&vm->cpu) ? 0x23A5u : 0x23A0u; break;
        case 0x23A0u:
            vm->cpu.ip = 0x23A0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AADu), (uint8_t)(0x00u));
            pc = 0x23A5u; break;
        case 0x23A5u:
            vm->cpu.ip = 0x23A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x23A8u; break;
        case 0x23A8u:
            vm->cpu.ip = 0x23A8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x23AAu; break;
        case 0x23AAu:
            vm->cpu.ip = 0x23AAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x23ACu; break;
        case 0x23ACu:
            vm->cpu.ip = 0x23ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x273Fu))));
            pc = 0x23B0u; break;
        case 0x23B0u:
            vm->cpu.ip = 0x23B0u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AAEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x23B4u; break;
        case 0x23B4u:
            vm->cpu.ip = 0x23B4u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AAEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x23B9u; break;
        case 0x23B9u:
            vm->cpu.ip = 0x23B9u;
            pc = pr_cc_ge(&vm->cpu) ? 0x23C0u : 0x23BBu; break;
        case 0x23BBu:
            vm->cpu.ip = 0x23BBu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu), (uint8_t)(0x0Fu));
            pc = 0x23C0u; break;
        case 0x23C0u:
            vm->cpu.ip = 0x23C0u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AAEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Fu); }
            pc = 0x23C5u; break;
        case 0x23C5u:
            vm->cpu.ip = 0x23C5u;
            pc = pr_cc_le(&vm->cpu) ? 0x23CCu : 0x23C7u; break;
        case 0x23C7u:
            vm->cpu.ip = 0x23C7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu), (uint8_t)(0x00u));
            pc = 0x23CCu; break;
        case 0x23CCu:
            vm->cpu.ip = 0x23CCu;
            st = pr_vm_call_far(vm, 0x23D1u, 0x0802u, 0x095Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23D1u:
            vm->cpu.ip = 0x23D1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x23D2u; break;
        case 0x23D2u:
            vm->cpu.ip = 0x23D2u;
            st = pr_vm_call_near(vm, 0x23D5u, 0x1D58u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23D5u:
            vm->cpu.ip = 0x23D5u;
            st = pr_vm_call_far(vm, 0x23DAu, 0x0899u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x23DAu:
            vm->cpu.ip = 0x23DAu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x23DCu; break;
        case 0x23DCu:
            vm->cpu.ip = 0x23DCu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x23DDu; break;
        case 0x23DDu:
            vm->cpu.ip = 0x23DDu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_22d5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006f_22d5(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
