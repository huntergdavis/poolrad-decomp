#include "poolrad/recovered/batch6a_vm.h"

/* RES_00BA_255B: canonical_seg=0x00BA entry=0x255B reachable_end=0x2637 (220 code B, 220 bound B) */
pr_vm_status pr_vm_body_res_00ba_255b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x255Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x255Bu:
            vm->cpu.ip = 0x255Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x255Cu; break;
        case 0x255Cu:
            vm->cpu.ip = 0x255Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x255Eu; break;
        case 0x255Eu:
            vm->cpu.ip = 0x255Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0300u));
            pc = 0x2562u; break;
        case 0x2562u:
            vm->cpu.ip = 0x2562u;
            vm->cpu.di = (uint16_t)(0x671Bu);
            pc = 0x2565u; break;
        case 0x2565u:
            vm->cpu.ip = 0x2565u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2566u; break;
        case 0x2566u:
            vm->cpu.ip = 0x2566u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2567u; break;
        case 0x2567u:
            vm->cpu.ip = 0x2567u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD02u));
            pc = 0x256Bu; break;
        case 0x256Bu:
            vm->cpu.ip = 0x256Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x256Cu; break;
        case 0x256Cu:
            vm->cpu.ip = 0x256Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x256Du; break;
        case 0x256Du:
            vm->cpu.ip = 0x256Du;
            vm->cpu.ax = (uint16_t)(0x00D8u);
            pc = 0x2570u; break;
        case 0x2570u:
            vm->cpu.ip = 0x2570u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2571u; break;
        case 0x2571u:
            vm->cpu.ip = 0x2571u;
            st = pr_vm_call_far(vm, 0x2576u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2576u:
            vm->cpu.ip = 0x2576u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x257Au; break;
        case 0x257Au:
            vm->cpu.ip = 0x257Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x01u));
            pc = 0x257Fu; break;
        case 0x257Fu:
            vm->cpu.ip = 0x257Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2582u; break;
        case 0x2582u:
            vm->cpu.ip = 0x2582u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2585u; break;
        case 0x2585u:
            vm->cpu.ip = 0x2585u;
            st = pr_vm_call_far(vm, 0x258Au, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x258Au:
            vm->cpu.ip = 0x258Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x258Bu; break;
        case 0x258Bu:
            vm->cpu.ip = 0x258Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x258Eu; break;
        case 0x258Eu:
            vm->cpu.ip = 0x258Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2591u; break;
        case 0x2591u:
            vm->cpu.ip = 0x2591u;
            st = pr_vm_call_far(vm, 0x2596u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2596u:
            vm->cpu.ip = 0x2596u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2597u; break;
        case 0x2597u:
            vm->cpu.ip = 0x2597u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x259Au; break;
        case 0x259Au:
            vm->cpu.ip = 0x259Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x259Bu; break;
        case 0x259Bu:
            vm->cpu.ip = 0x259Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x259Du; break;
        case 0x259Du:
            vm->cpu.ip = 0x259Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x259Eu; break;
        case 0x259Eu:
            vm->cpu.ip = 0x259Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x25A1u; break;
        case 0x25A1u:
            vm->cpu.ip = 0x25A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x25A4u; break;
        case 0x25A4u:
            vm->cpu.ip = 0x25A4u;
            st = pr_vm_call_far(vm, 0x25A9u, 0x03E0u, 0x0066u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25A9u:
            vm->cpu.ip = 0x25A9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x25AAu; break;
        case 0x25AAu:
            vm->cpu.ip = 0x25AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x25AEu; break;
        case 0x25AEu:
            vm->cpu.ip = 0x25AEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x25B2u; break;
        case 0x25B2u:
            vm->cpu.ip = 0x25B2u;
            st = pr_vm_call_far(vm, 0x25B7u, 0x03DBu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x25B7u:
            vm->cpu.ip = 0x25B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x25BBu; break;
        case 0x25BBu:
            vm->cpu.ip = 0x25BBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(0x00u));
            pc = 0x25C0u; break;
        case 0x25C0u:
            vm->cpu.ip = 0x25C0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFD01u), (uint8_t)(0x01u));
            pc = 0x25C5u; break;
        case 0x25C5u:
            vm->cpu.ip = 0x25C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFD01u))));
            pc = 0x25C9u; break;
        case 0x25C9u:
            vm->cpu.ip = 0x25C9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x25CBu; break;
        case 0x25CBu:
            vm->cpu.ip = 0x25CBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x25CDu; break;
        case 0x25CDu:
            vm->cpu.ip = 0x25CDu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x25CFu; break;
        case 0x25CFu:
            vm->cpu.ip = 0x25CFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x25D1u; break;
        case 0x25D1u:
            vm->cpu.ip = 0x25D1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x25D3u; break;
        case 0x25D3u:
            vm->cpu.ip = 0x25D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6718u))));
            pc = 0x25D7u; break;
        case 0x25D7u:
            vm->cpu.ip = 0x25D7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x25D9u; break;
        case 0x25D9u:
            vm->cpu.ip = 0x25D9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x25DBu; break;
        case 0x25DBu:
            vm->cpu.ip = 0x25DBu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x25DDu; break;
        case 0x25DDu:
            vm->cpu.ip = 0x25DDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x25DFu; break;
        case 0x25DFu:
            vm->cpu.ip = 0x25DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x25E3u; break;
        case 0x25E3u:
            vm->cpu.ip = 0x25E3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x25E7u; break;
        case 0x25E7u:
            vm->cpu.ip = 0x25E7u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x25EAu; break;
        case 0x25EAu:
            vm->cpu.ip = 0x25EAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x25F1u : 0x25ECu; break;
        case 0x25ECu:
            vm->cpu.ip = 0x25ECu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x25EFu; break;
        case 0x25EFu:
            vm->cpu.ip = 0x25EFu;
            pc = pr_cc_e(&vm->cpu) ? 0x2601u : 0x25F1u; break;
        case 0x25F1u:
            vm->cpu.ip = 0x25F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFD01u))));
            pc = 0x25F5u; break;
        case 0x25F5u:
            vm->cpu.ip = 0x25F5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au)));
            pc = 0x25F9u; break;
        case 0x25F9u:
            vm->cpu.ip = 0x25F9u;
            pc = pr_cc_ae(&vm->cpu) ? 0x2601u : 0x25FBu; break;
        case 0x25FBu:
            vm->cpu.ip = 0x25FBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFD01u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x25FFu; break;
        case 0x25FFu:
            vm->cpu.ip = 0x25FFu;
            pc = 0x25C5u; break;
        case 0x2601u:
            vm->cpu.ip = 0x2601u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFD01u))));
            pc = 0x2605u; break;
        case 0x2605u:
            vm->cpu.ip = 0x2605u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2607u; break;
        case 0x2607u:
            vm->cpu.ip = 0x2607u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2609u; break;
        case 0x2609u:
            vm->cpu.ip = 0x2609u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x260Bu; break;
        case 0x260Bu:
            vm->cpu.ip = 0x260Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x260Du; break;
        case 0x260Du:
            vm->cpu.ip = 0x260Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x260Fu; break;
        case 0x260Fu:
            vm->cpu.ip = 0x260Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6719u))));
            pc = 0x2613u; break;
        case 0x2613u:
            vm->cpu.ip = 0x2613u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2615u; break;
        case 0x2615u:
            vm->cpu.ip = 0x2615u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x2617u; break;
        case 0x2617u:
            vm->cpu.ip = 0x2617u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x261Au; break;
        case 0x261Au:
            vm->cpu.ip = 0x261Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD02u));
            pc = 0x261Eu; break;
        case 0x261Eu:
            vm->cpu.ip = 0x261Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x261Fu; break;
        case 0x261Fu:
            vm->cpu.ip = 0x261Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2620u; break;
        case 0x2620u:
            vm->cpu.ip = 0x2620u;
            vm->cpu.di = (uint16_t)(0x671Bu);
            pc = 0x2623u; break;
        case 0x2623u:
            vm->cpu.ip = 0x2623u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2624u; break;
        case 0x2624u:
            vm->cpu.ip = 0x2624u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2625u; break;
        case 0x2625u:
            vm->cpu.ip = 0x2625u;
            vm->cpu.ax = (uint16_t)(0x00D8u);
            pc = 0x2628u; break;
        case 0x2628u:
            vm->cpu.ip = 0x2628u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2629u; break;
        case 0x2629u:
            vm->cpu.ip = 0x2629u;
            st = pr_vm_call_far(vm, 0x262Eu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x262Eu:
            vm->cpu.ip = 0x262Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2631u; break;
        case 0x2631u:
            vm->cpu.ip = 0x2631u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2633u; break;
        case 0x2633u:
            vm->cpu.ip = 0x2633u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2634u; break;
        case 0x2634u:
            vm->cpu.ip = 0x2634u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_255b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_255b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
