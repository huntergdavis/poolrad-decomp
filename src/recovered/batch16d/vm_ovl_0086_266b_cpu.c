#include "poolrad/batch16d_vm.h"

/* OVL_0086_266B: canonical_seg=0x0086 entry=0x266B reachable_end=0x2764 (249 code B, 249 bound B) */
pr_vm_status pr_vm_body_ovl_0086_266b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x266Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x266Bu:
            vm->cpu.ip = 0x266Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x266Cu; break;
        case 0x266Cu:
            vm->cpu.ip = 0x266Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x266Eu; break;
        case 0x266Eu:
            vm->cpu.ip = 0x266Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x2671u; break;
        case 0x2671u:
            vm->cpu.ip = 0x2671u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x2676u; break;
        case 0x2676u:
            vm->cpu.ip = 0x2676u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x681Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x40u); }
            pc = 0x267Bu; break;
        case 0x267Bu:
            vm->cpu.ip = 0x267Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2692u : 0x267Du; break;
        case 0x267Du:
            vm->cpu.ip = 0x267Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x267Fu; break;
        case 0x267Fu:
            vm->cpu.ip = 0x267Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2680u; break;
        case 0x2680u:
            vm->cpu.ip = 0x2680u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x2682u; break;
        case 0x2682u:
            vm->cpu.ip = 0x2682u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2683u; break;
        case 0x2683u:
            vm->cpu.ip = 0x2683u;
            st = pr_vm_call_far(vm, 0x2688u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2688u:
            vm->cpu.ip = 0x2688u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x268Au; break;
        case 0x268Au:
            vm->cpu.ip = 0x268Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x268Cu; break;
        case 0x268Cu:
            vm->cpu.ip = 0x268Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x268Du; break;
        case 0x268Du:
            vm->cpu.ip = 0x268Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2690u; break;
        case 0x2690u:
            vm->cpu.ip = 0x2690u;
            pc = 0x269Eu; break;
        case 0x2692u:
            vm->cpu.ip = 0x2692u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2695u; break;
        case 0x2695u:
            vm->cpu.ip = 0x2695u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2696u; break;
        case 0x2696u:
            vm->cpu.ip = 0x2696u;
            st = pr_vm_call_far(vm, 0x269Bu, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x269Bu:
            vm->cpu.ip = 0x269Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x269Eu; break;
        case 0x269Eu:
            vm->cpu.ip = 0x269Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x26A2u; break;
        case 0x26A2u:
            vm->cpu.ip = 0x26A2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x26A8u; break;
        case 0x26A8u:
            vm->cpu.ip = 0x26A8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2720u : 0x26AAu; break;
        case 0x26AAu:
            vm->cpu.ip = 0x26AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x26ADu; break;
        case 0x26ADu:
            vm->cpu.ip = 0x26ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x26AEu; break;
        case 0x26AEu:
            vm->cpu.ip = 0x26AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x26B1u; break;
        case 0x26B1u:
            vm->cpu.ip = 0x26B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x26B2u; break;
        case 0x26B2u:
            vm->cpu.ip = 0x26B2u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x26B5u; break;
        case 0x26B5u:
            vm->cpu.ip = 0x26B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x26B6u; break;
        case 0x26B6u:
            vm->cpu.ip = 0x26B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x26B8u; break;
        case 0x26B8u:
            vm->cpu.ip = 0x26B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x26B9u; break;
        case 0x26B9u:
            vm->cpu.ip = 0x26B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x26BBu; break;
        case 0x26BBu:
            vm->cpu.ip = 0x26BBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x26BCu; break;
        case 0x26BCu:
            vm->cpu.ip = 0x26BCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x26C0u; break;
        case 0x26C0u:
            vm->cpu.ip = 0x26C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x26C4u; break;
        case 0x26C4u:
            vm->cpu.ip = 0x26C4u;
            st = pr_vm_call_far(vm, 0x26C9u, 0x03DBu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x26C9u:
            vm->cpu.ip = 0x26C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x26CCu; break;
        case 0x26CCu:
            vm->cpu.ip = 0x26CCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x26CFu; break;
        case 0x26CFu:
            vm->cpu.ip = 0x26CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x26D1u; break;
        case 0x26D1u:
            vm->cpu.ip = 0x26D1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x26D4u; break;
        case 0x26D4u:
            vm->cpu.ip = 0x26D4u;
            pc = pr_cc_a(&vm->cpu) ? 0x271Au : 0x26D6u; break;
        case 0x26D6u:
            vm->cpu.ip = 0x26D6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x26D9u; break;
        case 0x26D9u:
            vm->cpu.ip = 0x26D9u;
            pc = 0x26DEu; break;
        case 0x26DBu:
            vm->cpu.ip = 0x26DBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x26DEu; break;
        case 0x26DEu:
            vm->cpu.ip = 0x26DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x26E1u; break;
        case 0x26E1u:
            vm->cpu.ip = 0x26E1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x26E3u; break;
        case 0x26E3u:
            vm->cpu.ip = 0x26E3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x26E5u; break;
        case 0x26E5u:
            vm->cpu.ip = 0x26E5u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x26E7u; break;
        case 0x26E7u:
            vm->cpu.ip = 0x26E7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x26E9u; break;
        case 0x26E9u:
            vm->cpu.ip = 0x26E9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x26EBu; break;
        case 0x26EBu:
            vm->cpu.ip = 0x26EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6718u))));
            pc = 0x26EFu; break;
        case 0x26EFu:
            vm->cpu.ip = 0x26EFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x26F1u; break;
        case 0x26F1u:
            vm->cpu.ip = 0x26F1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x26F3u; break;
        case 0x26F3u:
            vm->cpu.ip = 0x26F3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x26F5u; break;
        case 0x26F5u:
            vm->cpu.ip = 0x26F5u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x26F7u; break;
        case 0x26F7u:
            vm->cpu.ip = 0x26F7u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x26FBu; break;
        case 0x26FBu:
            vm->cpu.ip = 0x26FBu;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x26FFu; break;
        case 0x26FFu:
            vm->cpu.ip = 0x26FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2702u; break;
        case 0x2702u:
            vm->cpu.ip = 0x2702u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2704u; break;
        case 0x2704u:
            vm->cpu.ip = 0x2704u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2706u; break;
        case 0x2706u:
            vm->cpu.ip = 0x2706u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2708u; break;
        case 0x2708u:
            vm->cpu.ip = 0x2708u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x270Au; break;
        case 0x270Au:
            vm->cpu.ip = 0x270Au;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.cx));
            pc = 0x270Eu; break;
        case 0x270Eu:
            vm->cpu.ip = 0x270Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.bx));
            pc = 0x2712u; break;
        case 0x2712u:
            vm->cpu.ip = 0x2712u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2715u; break;
        case 0x2715u:
            vm->cpu.ip = 0x2715u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x2718u; break;
        case 0x2718u:
            vm->cpu.ip = 0x2718u;
            pc = pr_cc_ne(&vm->cpu) ? 0x26DBu : 0x271Au; break;
        case 0x271Au:
            vm->cpu.ip = 0x271Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x271Du; break;
        case 0x271Du:
            vm->cpu.ip = 0x271Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6C94u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2720u; break;
        case 0x2720u:
            vm->cpu.ip = 0x2720u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x2723u; break;
        case 0x2723u:
            vm->cpu.ip = 0x2723u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2724u; break;
        case 0x2724u:
            vm->cpu.ip = 0x2724u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x2727u; break;
        case 0x2727u:
            vm->cpu.ip = 0x2727u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2728u; break;
        case 0x2728u:
            vm->cpu.ip = 0x2728u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x272Au; break;
        case 0x272Au:
            vm->cpu.ip = 0x272Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x272Bu; break;
        case 0x272Bu:
            vm->cpu.ip = 0x272Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x272Du; break;
        case 0x272Du:
            vm->cpu.ip = 0x272Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x272Eu; break;
        case 0x272Eu:
            vm->cpu.ip = 0x272Eu;
            st = pr_vm_call_far(vm, 0x2733u, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2733u:
            vm->cpu.ip = 0x2733u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2736u; break;
        case 0x2736u:
            vm->cpu.ip = 0x2736u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2737u; break;
        case 0x2737u:
            vm->cpu.ip = 0x2737u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2739u; break;
        case 0x2739u:
            vm->cpu.ip = 0x2739u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x273Au; break;
        case 0x273Au:
            vm->cpu.ip = 0x273Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x273Cu; break;
        case 0x273Cu:
            vm->cpu.ip = 0x273Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x273Du; break;
        case 0x273Du:
            vm->cpu.ip = 0x273Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2740u; break;
        case 0x2740u:
            vm->cpu.ip = 0x2740u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2741u; break;
        case 0x2741u:
            vm->cpu.ip = 0x2741u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x2743u; break;
        case 0x2743u:
            vm->cpu.ip = 0x2743u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2744u; break;
        case 0x2744u:
            vm->cpu.ip = 0x2744u;
            st = pr_vm_call_far(vm, 0x2749u, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2749u:
            vm->cpu.ip = 0x2749u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x274Au; break;
        case 0x274Au:
            vm->cpu.ip = 0x274Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x274Cu; break;
        case 0x274Cu:
            vm->cpu.ip = 0x274Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x274Du; break;
        case 0x274Du:
            vm->cpu.ip = 0x274Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x2750u; break;
        case 0x2750u:
            vm->cpu.ip = 0x2750u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2751u; break;
        case 0x2751u:
            vm->cpu.ip = 0x2751u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2752u; break;
        case 0x2752u:
            vm->cpu.ip = 0x2752u;
            vm->cpu.di = (uint16_t)(0x266Au);
            pc = 0x2755u; break;
        case 0x2755u:
            vm->cpu.ip = 0x2755u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2756u; break;
        case 0x2756u:
            vm->cpu.ip = 0x2756u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2757u; break;
        case 0x2757u:
            vm->cpu.ip = 0x2757u;
            st = pr_vm_call_far(vm, 0x275Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x275Cu:
            vm->cpu.ip = 0x275Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x275Du; break;
        case 0x275Du:
            vm->cpu.ip = 0x275Du;
            st = pr_vm_call_near(vm, 0x2760u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2760u:
            vm->cpu.ip = 0x2760u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2762u; break;
        case 0x2762u:
            vm->cpu.ip = 0x2762u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2763u; break;
        case 0x2763u:
            vm->cpu.ip = 0x2763u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_266b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_266b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
