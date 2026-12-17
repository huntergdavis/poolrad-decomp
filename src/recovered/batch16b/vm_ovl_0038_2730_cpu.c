#include "poolrad/batch16b_vm.h"

/* OVL_0038_2730: canonical_seg=0x0038 entry=0x2730 reachable_end=0x27D9 (169 code B, 169 bound B) */
pr_vm_status pr_vm_body_ovl_0038_2730(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2730u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2730u:
            vm->cpu.ip = 0x2730u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2731u; break;
        case 0x2731u:
            vm->cpu.ip = 0x2731u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2733u; break;
        case 0x2733u:
            vm->cpu.ip = 0x2733u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x2736u; break;
        case 0x2736u:
            vm->cpu.ip = 0x2736u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x273Au; break;
        case 0x273Au:
            vm->cpu.ip = 0x273Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x273Du; break;
        case 0x273Du:
            vm->cpu.ip = 0x273Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x2743u; break;
        case 0x2743u:
            vm->cpu.ip = 0x2743u;
            pc = pr_cc_ne(&vm->cpu) ? 0x276Cu : 0x2745u; break;
        case 0x2745u:
            vm->cpu.ip = 0x2745u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2748u; break;
        case 0x2748u:
            vm->cpu.ip = 0x2748u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x274Du; break;
        case 0x274Du:
            vm->cpu.ip = 0x274Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x2752u; break;
        case 0x2752u:
            vm->cpu.ip = 0x2752u;
            pc = pr_cc_ae(&vm->cpu) ? 0x276Cu : 0x2754u; break;
        case 0x2754u:
            vm->cpu.ip = 0x2754u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2757u; break;
        case 0x2757u:
            vm->cpu.ip = 0x2757u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x275Cu; break;
        case 0x275Cu:
            vm->cpu.ip = 0x275Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Eu))));
            pc = 0x2760u; break;
        case 0x2760u:
            vm->cpu.ip = 0x2760u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2762u; break;
        case 0x2762u:
            vm->cpu.ip = 0x2762u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x2764u; break;
        case 0x2764u:
            vm->cpu.ip = 0x2764u;
            vm->cpu.ax = (uint16_t)(0x0006u);
            pc = 0x2767u; break;
        case 0x2767u:
            vm->cpu.ip = 0x2767u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x2769u; break;
        case 0x2769u:
            vm->cpu.ip = 0x2769u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x276Cu; break;
        case 0x276Cu:
            vm->cpu.ip = 0x276Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x276Fu; break;
        case 0x276Fu:
            vm->cpu.ip = 0x276Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x2775u; break;
        case 0x2775u:
            vm->cpu.ip = 0x2775u;
            pc = pr_cc_ne(&vm->cpu) ? 0x277Bu : 0x2777u; break;
        case 0x2777u:
            vm->cpu.ip = 0x2777u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x06u));
            pc = 0x277Bu; break;
        case 0x277Bu:
            vm->cpu.ip = 0x277Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x277Fu; break;
        case 0x277Fu:
            vm->cpu.ip = 0x277Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x27D3u : 0x2781u; break;
        case 0x2781u:
            vm->cpu.ip = 0x2781u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2784u; break;
        case 0x2784u:
            vm->cpu.ip = 0x2784u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2787u; break;
        case 0x2787u:
            vm->cpu.ip = 0x2787u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x278Au; break;
        case 0x278Au:
            vm->cpu.ip = 0x278Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x278Bu; break;
        case 0x278Bu:
            vm->cpu.ip = 0x278Bu;
            st = pr_vm_call_far(vm, 0x2790u, 0x00B0u, 0x008Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2790u:
            vm->cpu.ip = 0x2790u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2792u; break;
        case 0x2792u:
            vm->cpu.ip = 0x2792u;
            pc = pr_cc_e(&vm->cpu) ? 0x27D3u : 0x2794u; break;
        case 0x2794u:
            vm->cpu.ip = 0x2794u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2797u; break;
        case 0x2797u:
            vm->cpu.ip = 0x2797u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x279Au; break;
        case 0x279Au:
            vm->cpu.ip = 0x279Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x5Fu));
            pc = 0x279Cu; break;
        case 0x279Cu:
            vm->cpu.ip = 0x279Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x279Du; break;
        case 0x279Du:
            vm->cpu.ip = 0x279Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x279Fu; break;
        case 0x279Fu:
            vm->cpu.ip = 0x279Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27A0u; break;
        case 0x27A0u:
            vm->cpu.ip = 0x27A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x27A2u; break;
        case 0x27A2u:
            vm->cpu.ip = 0x27A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27A3u; break;
        case 0x27A3u:
            vm->cpu.ip = 0x27A3u;
            st = pr_vm_call_far(vm, 0x27A8u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27A8u:
            vm->cpu.ip = 0x27A8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x27AAu; break;
        case 0x27AAu:
            vm->cpu.ip = 0x27AAu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x27ABu; break;
        case 0x27ABu:
            vm->cpu.ip = 0x27ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27ACu; break;
        case 0x27ACu:
            vm->cpu.ip = 0x27ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x27AEu; break;
        case 0x27AEu:
            vm->cpu.ip = 0x27AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27AFu; break;
        case 0x27AFu:
            vm->cpu.ip = 0x27AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x27B1u; break;
        case 0x27B1u:
            vm->cpu.ip = 0x27B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27B2u; break;
        case 0x27B2u:
            vm->cpu.ip = 0x27B2u;
            st = pr_vm_call_far(vm, 0x27B7u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27B7u:
            vm->cpu.ip = 0x27B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x27BAu; break;
        case 0x27BAu:
            vm->cpu.ip = 0x27BAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x00u));
            pc = 0x27BFu; break;
        case 0x27BFu:
            vm->cpu.ip = 0x27BFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x27C2u; break;
        case 0x27C2u:
            vm->cpu.ip = 0x27C2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x27C5u; break;
        case 0x27C5u:
            vm->cpu.ip = 0x27C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x63u));
            pc = 0x27C7u; break;
        case 0x27C7u:
            vm->cpu.ip = 0x27C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x27C8u; break;
        case 0x27C8u:
            vm->cpu.ip = 0x27C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x27CBu; break;
        case 0x27CBu:
            vm->cpu.ip = 0x27CBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x27CEu; break;
        case 0x27CEu:
            vm->cpu.ip = 0x27CEu;
            st = pr_vm_call_far(vm, 0x27D3u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x27D3u:
            vm->cpu.ip = 0x27D3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x27D5u; break;
        case 0x27D5u:
            vm->cpu.ip = 0x27D5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x27D6u; break;
        case 0x27D6u:
            vm->cpu.ip = 0x27D6u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_2730(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_2730(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
