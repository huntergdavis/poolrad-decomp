#include "poolrad/batch16d_vm.h"

/* OVL_0086_2540: canonical_seg=0x0086 entry=0x2540 reachable_end=0x25F3 (179 code B, 196 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2540(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2540u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2540u:
            vm->cpu.ip = 0x2540u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2541u; break;
        case 0x2541u:
            vm->cpu.ip = 0x2541u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2543u; break;
        case 0x2543u:
            vm->cpu.ip = 0x2543u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Au));
            pc = 0x2546u; break;
        case 0x2546u:
            vm->cpu.ip = 0x2546u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x254Au; break;
        case 0x254Au:
            vm->cpu.ip = 0x254Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x254Eu; break;
        case 0x254Eu:
            vm->cpu.ip = 0x254Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x24u));
            pc = 0x2550u; break;
        case 0x2550u:
            vm->cpu.ip = 0x2550u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2551u; break;
        case 0x2551u:
            vm->cpu.ip = 0x2551u;
            st = pr_vm_call_far(vm, 0x2556u, 0x00B0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2556u:
            vm->cpu.ip = 0x2556u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2558u; break;
        case 0x2558u:
            vm->cpu.ip = 0x2558u;
            pc = pr_cc_e(&vm->cpu) ? 0x257Bu : 0x255Au; break;
        case 0x255Au:
            vm->cpu.ip = 0x255Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x255Eu; break;
        case 0x255Eu:
            vm->cpu.ip = 0x255Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2562u; break;
        case 0x2562u:
            vm->cpu.ip = 0x2562u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2564u; break;
        case 0x2564u:
            vm->cpu.ip = 0x2564u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2565u; break;
        case 0x2565u:
            vm->cpu.ip = 0x2565u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x2568u; break;
        case 0x2568u:
            vm->cpu.ip = 0x2568u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2569u; break;
        case 0x2569u:
            vm->cpu.ip = 0x2569u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x256Au; break;
        case 0x256Au:
            vm->cpu.ip = 0x256Au;
            vm->cpu.di = (uint16_t)(0x251Eu);
            pc = 0x256Du; break;
        case 0x256Du:
            vm->cpu.ip = 0x256Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x256Eu; break;
        case 0x256Eu:
            vm->cpu.ip = 0x256Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x256Fu; break;
        case 0x256Fu:
            vm->cpu.ip = 0x256Fu;
            st = pr_vm_call_far(vm, 0x2574u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2574u:
            vm->cpu.ip = 0x2574u;
            st = pr_vm_call_far(vm, 0x2579u, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2579u:
            vm->cpu.ip = 0x2579u;
            pc = 0x25EFu; break;
        case 0x257Bu:
            vm->cpu.ip = 0x257Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x257Fu; break;
        case 0x257Fu:
            vm->cpu.ip = 0x257Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2583u; break;
        case 0x2583u:
            vm->cpu.ip = 0x2583u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x2588u; break;
        case 0x2588u:
            vm->cpu.ip = 0x2588u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x258Du; break;
        case 0x258Du:
            vm->cpu.ip = 0x258Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x2590u; break;
        case 0x2590u:
            vm->cpu.ip = 0x2590u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x2593u; break;
        case 0x2593u:
            vm->cpu.ip = 0x2593u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2596u; break;
        case 0x2596u:
            vm->cpu.ip = 0x2596u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2599u; break;
        case 0x2599u:
            vm->cpu.ip = 0x2599u;
            pc = pr_cc_e(&vm->cpu) ? 0x25CAu : 0x259Bu; break;
        case 0x259Bu:
            vm->cpu.ip = 0x259Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x259Fu; break;
        case 0x259Fu:
            vm->cpu.ip = 0x259Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x25CAu : 0x25A1u; break;
        case 0x25A1u:
            vm->cpu.ip = 0x25A1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x25A4u; break;
        case 0x25A4u:
            vm->cpu.ip = 0x25A4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0036u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x25A9u; break;
        case 0x25A9u:
            vm->cpu.ip = 0x25A9u;
            pc = pr_cc_e(&vm->cpu) ? 0x25B7u : 0x25ABu; break;
        case 0x25ABu:
            vm->cpu.ip = 0x25ABu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x25AFu; break;
        case 0x25AFu:
            vm->cpu.ip = 0x25AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x25B2u; break;
        case 0x25B2u:
            vm->cpu.ip = 0x25B2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0036u), (uint8_t)(0x00u));
            pc = 0x25B7u; break;
        case 0x25B7u:
            vm->cpu.ip = 0x25B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x25BAu; break;
        case 0x25BAu:
            vm->cpu.ip = 0x25BAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x25BEu; break;
        case 0x25BEu:
            vm->cpu.ip = 0x25BEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x25C2u; break;
        case 0x25C2u:
            vm->cpu.ip = 0x25C2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x25C5u; break;
        case 0x25C5u:
            vm->cpu.ip = 0x25C5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x25C8u; break;
        case 0x25C8u:
            vm->cpu.ip = 0x25C8u;
            pc = 0x2593u; break;
        case 0x25CAu:
            vm->cpu.ip = 0x25CAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x25CEu; break;
        case 0x25CEu:
            vm->cpu.ip = 0x25CEu;
            pc = pr_cc_e(&vm->cpu) ? 0x25EFu : 0x25D0u; break;
        case 0x25D0u:
            vm->cpu.ip = 0x25D0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x25D4u; break;
        case 0x25D4u:
            vm->cpu.ip = 0x25D4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x25D8u; break;
        case 0x25D8u:
            vm->cpu.ip = 0x25D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x25DAu; break;
        case 0x25DAu:
            vm->cpu.ip = 0x25DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x25DBu; break;
        case 0x25DBu:
            vm->cpu.ip = 0x25DBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE6u));
            pc = 0x25DEu; break;
        case 0x25DEu:
            vm->cpu.ip = 0x25DEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x25DFu; break;
        case 0x25DFu:
            vm->cpu.ip = 0x25DFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x25E0u; break;
        case 0x25E0u:
            vm->cpu.ip = 0x25E0u;
            vm->cpu.di = (uint16_t)(0x252Bu);
            pc = 0x25E3u; break;
        case 0x25E3u:
            vm->cpu.ip = 0x25E3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x25E4u; break;
        case 0x25E4u:
            vm->cpu.ip = 0x25E4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x25E5u; break;
        case 0x25E5u:
            vm->cpu.ip = 0x25E5u;
            st = pr_vm_call_far(vm, 0x25EAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25EAu:
            vm->cpu.ip = 0x25EAu;
            st = pr_vm_call_far(vm, 0x25EFu, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25EFu:
            vm->cpu.ip = 0x25EFu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x25F1u; break;
        case 0x25F1u:
            vm->cpu.ip = 0x25F1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x25F2u; break;
        case 0x25F2u:
            vm->cpu.ip = 0x25F2u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2540(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2540(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
