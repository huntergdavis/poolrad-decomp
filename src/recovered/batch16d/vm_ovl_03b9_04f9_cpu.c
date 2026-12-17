#include "poolrad/batch16d_vm.h"

/* OVL_03B9_04F9: canonical_seg=0x03B9 entry=0x04F9 reachable_end=0x05CF (214 code B, 224 bound B) */
pr_vm_status pr_vm_body_ovl_03b9_04f9(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x04F9u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x04F9u:
            vm->cpu.ip = 0x04F9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x04FCu; break;
        case 0x04FCu:
            vm->cpu.ip = 0x04FCu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x04FFu; break;
        case 0x04FFu:
            vm->cpu.ip = 0x04FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0503u; break;
        case 0x0503u:
            vm->cpu.ip = 0x0503u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0509u; break;
        case 0x0509u:
            vm->cpu.ip = 0x0509u;
            pc = pr_cc_e(&vm->cpu) ? 0x0517u : 0x050Bu; break;
        case 0x050Bu:
            vm->cpu.ip = 0x050Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x050Fu; break;
        case 0x050Fu:
            vm->cpu.ip = 0x050Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00BCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0515u; break;
        case 0x0515u:
            vm->cpu.ip = 0x0515u;
            pc = pr_cc_ne(&vm->cpu) ? 0x051Au : 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            pc = 0x05CBu; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Cu));
            pc = 0x051Cu; break;
        case 0x051Cu:
            vm->cpu.ip = 0x051Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x051Du; break;
        case 0x051Du:
            vm->cpu.ip = 0x051Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x051Fu; break;
        case 0x051Fu:
            vm->cpu.ip = 0x051Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0520u; break;
        case 0x0520u:
            vm->cpu.ip = 0x0520u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0522u; break;
        case 0x0522u:
            vm->cpu.ip = 0x0522u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0523u; break;
        case 0x0523u:
            vm->cpu.ip = 0x0523u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0525u; break;
        case 0x0525u:
            vm->cpu.ip = 0x0525u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0526u; break;
        case 0x0526u:
            vm->cpu.ip = 0x0526u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0529u; break;
        case 0x0529u:
            vm->cpu.ip = 0x0529u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x052Bu; break;
        case 0x052Bu:
            vm->cpu.ip = 0x052Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x052Cu; break;
        case 0x052Cu:
            vm->cpu.ip = 0x052Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x052Fu; break;
        case 0x052Fu:
            vm->cpu.ip = 0x052Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0530u; break;
        case 0x0530u:
            vm->cpu.ip = 0x0530u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0531u; break;
        case 0x0531u:
            vm->cpu.ip = 0x0531u;
            vm->cpu.di = (uint16_t)(0x04F8u);
            pc = 0x0534u; break;
        case 0x0534u:
            vm->cpu.ip = 0x0534u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0536u; break;
        case 0x0536u:
            vm->cpu.ip = 0x0536u;
            st = pr_vm_call_far(vm, 0x053Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            st = pr_vm_call_far(vm, 0x0540u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0540u:
            vm->cpu.ip = 0x0540u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0544u; break;
        case 0x0544u:
            vm->cpu.ip = 0x0544u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.di));
            pc = 0x0547u; break;
        case 0x0547u:
            vm->cpu.ip = 0x0547u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.es));
            pc = 0x054Au; break;
        case 0x054Au:
            vm->cpu.ip = 0x054Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x054Du; break;
        case 0x054Du:
            vm->cpu.ip = 0x054Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BBu))));
            pc = 0x0552u; break;
        case 0x0552u:
            vm->cpu.ip = 0x0552u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0554u; break;
        case 0x0554u:
            vm->cpu.ip = 0x0554u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0556u; break;
        case 0x0556u:
            vm->cpu.ip = 0x0556u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x286Fu))));
            pc = 0x055Au; break;
        case 0x055Au:
            vm->cpu.ip = 0x055Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x055Cu; break;
        case 0x055Cu:
            vm->cpu.ip = 0x055Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x055Eu; break;
        case 0x055Eu:
            vm->cpu.ip = 0x055Eu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x055Fu; break;
        case 0x055Fu:
            vm->cpu.ip = 0x055Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0560u; break;
        case 0x0560u:
            vm->cpu.ip = 0x0560u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0562u; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0563u; break;
        case 0x0563u:
            vm->cpu.ip = 0x0563u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0566u; break;
        case 0x0566u:
            vm->cpu.ip = 0x0566u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0568u; break;
        case 0x0568u:
            vm->cpu.ip = 0x0568u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x056Bu; break;
        case 0x056Bu:
            vm->cpu.ip = 0x056Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            st = pr_vm_call_far(vm, 0x0571u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0571u:
            vm->cpu.ip = 0x0571u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0574u; break;
        case 0x0574u:
            vm->cpu.ip = 0x0574u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu))));
            pc = 0x0579u; break;
        case 0x0579u:
            vm->cpu.ip = 0x0579u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x057Bu; break;
        case 0x057Bu:
            vm->cpu.ip = 0x057Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x057Du; break;
        case 0x057Du:
            vm->cpu.ip = 0x057Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x287Du))));
            pc = 0x0581u; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0583u; break;
        case 0x0583u:
            vm->cpu.ip = 0x0583u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0589u; break;
        case 0x0589u:
            vm->cpu.ip = 0x0589u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x058Au; break;
        case 0x058Au:
            vm->cpu.ip = 0x058Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x058Eu; break;
        case 0x058Eu:
            vm->cpu.ip = 0x058Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x058Fu; break;
        case 0x058Fu:
            vm->cpu.ip = 0x058Fu;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x0592u; break;
        case 0x0592u:
            vm->cpu.ip = 0x0592u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            st = pr_vm_call_far(vm, 0x0598u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0598u:
            vm->cpu.ip = 0x0598u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x059Bu; break;
        case 0x059Bu:
            vm->cpu.ip = 0x059Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BBu))));
            pc = 0x05A0u; break;
        case 0x05A0u:
            vm->cpu.ip = 0x05A0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05A2u; break;
        case 0x05A2u:
            vm->cpu.ip = 0x05A2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05A4u; break;
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x286Fu))));
            pc = 0x05A8u; break;
        case 0x05A8u:
            vm->cpu.ip = 0x05A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05A9u; break;
        case 0x05A9u:
            vm->cpu.ip = 0x05A9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x05ACu; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu))));
            pc = 0x05B1u; break;
        case 0x05B1u:
            vm->cpu.ip = 0x05B1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05B5u; break;
        case 0x05B5u:
            vm->cpu.ip = 0x05B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x287Du))));
            pc = 0x05B9u; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05BBu; break;
        case 0x05BBu:
            vm->cpu.ip = 0x05BBu;
            st = pr_vm_call_near(vm, 0x05BEu, 0x05D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05BEu:
            vm->cpu.ip = 0x05BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Cu));
            pc = 0x05C0u; break;
        case 0x05C0u:
            vm->cpu.ip = 0x05C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C1u; break;
        case 0x05C1u:
            vm->cpu.ip = 0x05C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x05C3u; break;
        case 0x05C3u:
            vm->cpu.ip = 0x05C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C4u; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x05C6u; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05C7u; break;
        case 0x05C7u:
            vm->cpu.ip = 0x05C7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05C8u; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            st = pr_vm_call_near(vm, 0x05CBu, 0x0697u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05CBu:
            vm->cpu.ip = 0x05CBu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x05CEu; break;
        case 0x05CEu:
            vm->cpu.ip = 0x05CEu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b9_04f9(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B9u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b9_04f9(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
