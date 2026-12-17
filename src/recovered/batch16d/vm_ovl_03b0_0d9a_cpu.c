#include "poolrad/batch16d_vm.h"

/* OVL_03B0_0D9A: canonical_seg=0x03B0 entry=0x0D9A reachable_end=0x10AA (784 code B, 823 bound B) */
pr_vm_status pr_vm_body_ovl_03b0_0d9a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0D9Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0D9Bu; break;
        case 0x0D9Bu:
            vm->cpu.ip = 0x0D9Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0D9Du; break;
        case 0x0D9Du:
            vm->cpu.ip = 0x0D9Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x018Eu));
            pc = 0x0DA1u; break;
        case 0x0DA1u:
            vm->cpu.ip = 0x0DA1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x002Au)));
            pc = 0x0DA4u; break;
        case 0x0DA4u:
            vm->cpu.ip = 0x0DA4u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0DA5u; break;
        case 0x0DA5u:
            vm->cpu.ip = 0x0DA5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DA6u; break;
        case 0x0DA6u:
            vm->cpu.ip = 0x0DA6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x0DA9u; break;
        case 0x0DA9u:
            vm->cpu.ip = 0x0DA9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DAAu; break;
        case 0x0DAAu:
            vm->cpu.ip = 0x0DAAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DABu; break;
        case 0x0DABu:
            vm->cpu.ip = 0x0DABu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0DAEu; break;
        case 0x0DAEu:
            vm->cpu.ip = 0x0DAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DAFu; break;
        case 0x0DAFu:
            vm->cpu.ip = 0x0DAFu;
            st = pr_vm_call_far(vm, 0x0DB4u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DB4u:
            vm->cpu.ip = 0x0DB4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0026u)));
            pc = 0x0DB7u; break;
        case 0x0DB7u:
            vm->cpu.ip = 0x0DB7u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0DB8u; break;
        case 0x0DB8u:
            vm->cpu.ip = 0x0DB8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFADu));
            pc = 0x0DBCu; break;
        case 0x0DBCu:
            vm->cpu.ip = 0x0DBCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DBDu; break;
        case 0x0DBDu:
            vm->cpu.ip = 0x0DBDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DBEu; break;
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0DC1u; break;
        case 0x0DC1u:
            vm->cpu.ip = 0x0DC1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DC2u; break;
        case 0x0DC2u:
            vm->cpu.ip = 0x0DC2u;
            st = pr_vm_call_far(vm, 0x0DC7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DC7u:
            vm->cpu.ip = 0x0DC7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0DCAu; break;
        case 0x0DCAu:
            vm->cpu.ip = 0x0DCAu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u))));
            pc = 0x0DCDu; break;
        case 0x0DCDu:
            vm->cpu.ip = 0x0DCDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DEAu : 0x0DCFu; break;
        case 0x0DCFu:
            vm->cpu.ip = 0x0DCFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0DD2u; break;
        case 0x0DD2u:
            vm->cpu.ip = 0x0DD2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0DD4u; break;
        case 0x0DD4u:
            vm->cpu.ip = 0x0DD4u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x0DD7u; break;
        case 0x0DD7u:
            vm->cpu.ip = 0x0DD7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DDAu; break;
        case 0x0DDAu:
            vm->cpu.ip = 0x0DDAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0DDCu; break;
        case 0x0DDCu:
            vm->cpu.ip = 0x0DDCu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.ax));
            pc = 0x0DE3u; break;
        case 0x0DE3u:
            vm->cpu.ip = 0x0DE3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0DE7u; break;
        case 0x0DE7u:
            vm->cpu.ip = 0x0DE7u;
            pc = 0x10A1u; break;
        case 0x0DEAu:
            vm->cpu.ip = 0x0DEAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu), (uint8_t)(0x01u));
            pc = 0x0DEFu; break;
        case 0x0DEFu:
            vm->cpu.ip = 0x0DEFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Eu))));
            pc = 0x0DF2u; break;
        case 0x0DF2u:
            vm->cpu.ip = 0x0DF2u;
            pr_vm_cbw(vm);
            pc = 0x0DF3u; break;
        case 0x0DF3u:
            vm->cpu.ip = 0x0DF3u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0DF5u; break;
        case 0x0DF5u:
            vm->cpu.ip = 0x0DF5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au))));
            pc = 0x0DF8u; break;
        case 0x0DF8u:
            vm->cpu.ip = 0x0DF8u;
            pr_vm_cbw(vm);
            pc = 0x0DF9u; break;
        case 0x0DF9u:
            vm->cpu.ip = 0x0DF9u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0DFBu; break;
        case 0x0DFBu:
            vm->cpu.ip = 0x0DFBu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0DFCu; break;
        case 0x0DFCu:
            vm->cpu.ip = 0x0DFCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFACu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DFFu; break;
        case 0x0DFFu:
            vm->cpu.ip = 0x0DFFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x0E02u; break;
        case 0x0E02u:
            vm->cpu.ip = 0x0E02u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0E05u; break;
        case 0x0E05u:
            vm->cpu.ip = 0x0E05u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E06u; break;
        case 0x0E06u:
            vm->cpu.ip = 0x0E06u;
            st = pr_vm_call_near(vm, 0x0E09u, 0x0067u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E09u:
            vm->cpu.ip = 0x0E09u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFAAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0E0Cu; break;
        case 0x0E0Cu:
            vm->cpu.ip = 0x0E0Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Cu))));
            pc = 0x0E0Fu; break;
        case 0x0E0Fu:
            vm->cpu.ip = 0x0E0Fu;
            pr_vm_cbw(vm);
            pc = 0x0E10u; break;
        case 0x0E10u:
            vm->cpu.ip = 0x0E10u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0E12u; break;
        case 0x0E12u:
            vm->cpu.ip = 0x0E12u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u))));
            pc = 0x0E15u; break;
        case 0x0E15u:
            vm->cpu.ip = 0x0E15u;
            pr_vm_cbw(vm);
            pc = 0x0E16u; break;
        case 0x0E16u:
            vm->cpu.ip = 0x0E16u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0E18u; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0E19u; break;
        case 0x0E19u:
            vm->cpu.ip = 0x0E19u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA7u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0E1Fu; break;
        case 0x0E1Fu:
            vm->cpu.ip = 0x0E1Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF77u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E26u; break;
        case 0x0E26u:
            vm->cpu.ip = 0x0E26u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF79u), (uint16_t)(vm->cpu.dx));
            pc = 0x0E2Au; break;
        case 0x0E2Au:
            vm->cpu.ip = 0x0E2Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0E2Cu; break;
        case 0x0E2Cu:
            vm->cpu.ip = 0x0E2Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF75u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E30u; break;
        case 0x0E30u:
            vm->cpu.ip = 0x0E30u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF77u)));
            pc = 0x0E34u; break;
        case 0x0E34u:
            vm->cpu.ip = 0x0E34u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF79u))));
            pc = 0x0E38u; break;
        case 0x0E38u:
            vm->cpu.ip = 0x0E38u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E5Fu : 0x0E3Au; break;
        case 0x0E3Au:
            vm->cpu.ip = 0x0E3Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF77u)));
            pc = 0x0E3Eu; break;
        case 0x0E3Eu:
            vm->cpu.ip = 0x0E3Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0029u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E43u; break;
        case 0x0E43u:
            vm->cpu.ip = 0x0E43u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E5Fu : 0x0E45u; break;
        case 0x0E45u:
            vm->cpu.ip = 0x0E45u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF77u)));
            pc = 0x0E49u; break;
        case 0x0E49u:
            vm->cpu.ip = 0x0E49u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0E4Du; break;
        case 0x0E4Du:
            vm->cpu.ip = 0x0E4Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0E51u; break;
        case 0x0E51u:
            vm->cpu.ip = 0x0E51u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF77u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E55u; break;
        case 0x0E55u:
            vm->cpu.ip = 0x0E55u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF79u), (uint16_t)(vm->cpu.dx));
            pc = 0x0E59u; break;
        case 0x0E59u:
            vm->cpu.ip = 0x0E59u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF75u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0E5Du; break;
        case 0x0E5Du:
            vm->cpu.ip = 0x0E5Du;
            pc = 0x0E30u; break;
        case 0x0E5Fu:
            vm->cpu.ip = 0x0E5Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0E62u; break;
        case 0x0E62u:
            vm->cpu.ip = 0x0E62u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x0E65u; break;
        case 0x0E65u:
            vm->cpu.ip = 0x0E65u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF77u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E69u; break;
        case 0x0E69u:
            vm->cpu.ip = 0x0E69u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF79u), (uint16_t)(vm->cpu.dx));
            pc = 0x0E6Du; break;
        case 0x0E6Du:
            vm->cpu.ip = 0x0E6Du;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0E6Fu; break;
        case 0x0E6Fu:
            vm->cpu.ip = 0x0E6Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF73u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E73u; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF77u)));
            pc = 0x0E77u; break;
        case 0x0E77u:
            vm->cpu.ip = 0x0E77u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF79u))));
            pc = 0x0E7Bu; break;
        case 0x0E7Bu:
            vm->cpu.ip = 0x0E7Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0E97u : 0x0E7Du; break;
        case 0x0E7Du:
            vm->cpu.ip = 0x0E7Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF77u)));
            pc = 0x0E81u; break;
        case 0x0E81u:
            vm->cpu.ip = 0x0E81u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0E85u; break;
        case 0x0E85u:
            vm->cpu.ip = 0x0E85u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x0E89u; break;
        case 0x0E89u:
            vm->cpu.ip = 0x0E89u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF77u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E8Du; break;
        case 0x0E8Du:
            vm->cpu.ip = 0x0E8Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF79u), (uint16_t)(vm->cpu.dx));
            pc = 0x0E91u; break;
        case 0x0E91u:
            vm->cpu.ip = 0x0E91u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF73u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0E95u; break;
        case 0x0E95u:
            vm->cpu.ip = 0x0E95u;
            pc = 0x0E73u; break;
        case 0x0E97u:
            vm->cpu.ip = 0x0E97u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B29u)));
            pc = 0x0E9Au; break;
        case 0x0E9Au:
            vm->cpu.ip = 0x0E9Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0E9Du; break;
        case 0x0E9Du:
            vm->cpu.ip = 0x0E9Du;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0EA0u; break;
        case 0x0EA0u:
            vm->cpu.ip = 0x0EA0u;
            pc = pr_cc_le(&vm->cpu) ? 0x0EB2u : 0x0EA2u; break;
        case 0x0EA2u:
            vm->cpu.ip = 0x0EA2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0EA5u; break;
        case 0x0EA5u:
            vm->cpu.ip = 0x0EA5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0EA8u; break;
        case 0x0EA8u:
            vm->cpu.ip = 0x0EA8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B29u), (uint16_t)(vm->cpu.ax));
            pc = 0x0EABu; break;
        case 0x0EABu:
            vm->cpu.ip = 0x0EABu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0EAEu; break;
        case 0x0EAEu:
            vm->cpu.ip = 0x0EAEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x0EB2u; break;
        case 0x0EB2u:
            vm->cpu.ip = 0x0EB2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B29u)));
            pc = 0x0EB5u; break;
        case 0x0EB5u:
            vm->cpu.ip = 0x0EB5u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF73u)));
            pc = 0x0EB9u; break;
        case 0x0EB9u:
            vm->cpu.ip = 0x0EB9u;
            pc = pr_cc_le(&vm->cpu) ? 0x0EC7u : 0x0EBBu; break;
        case 0x0EBBu:
            vm->cpu.ip = 0x0EBBu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0EBDu; break;
        case 0x0EBDu:
            vm->cpu.ip = 0x0EBDu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B29u), (uint16_t)(vm->cpu.ax));
            pc = 0x0EC0u; break;
        case 0x0EC0u:
            vm->cpu.ip = 0x0EC0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0EC3u; break;
        case 0x0EC3u:
            vm->cpu.ip = 0x0EC3u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x0EC7u; break;
        case 0x0EC7u:
            vm->cpu.ip = 0x0EC7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0ECAu; break;
        case 0x0ECAu:
            vm->cpu.ip = 0x0ECAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0ECDu; break;
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0ECFu; break;
        case 0x0ECFu:
            vm->cpu.ip = 0x0ECFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ED0u; break;
        case 0x0ED0u:
            vm->cpu.ip = 0x0ED0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0ED1u; break;
        case 0x0ED1u:
            vm->cpu.ip = 0x0ED1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0ED2u; break;
        case 0x0ED2u:
            vm->cpu.ip = 0x0ED2u;
            st = pr_vm_call_near(vm, 0x0ED5u, 0x0CC5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ED5u:
            vm->cpu.ip = 0x0ED5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0ED8u; break;
        case 0x0ED8u:
            vm->cpu.ip = 0x0ED8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0EDCu; break;
        case 0x0EDCu:
            vm->cpu.ip = 0x0EDCu;
            pc = pr_cc_e(&vm->cpu) ? 0x0EE7u : 0x0EDEu; break;
        case 0x0EDEu:
            vm->cpu.ip = 0x0EDEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B29u)));
            pc = 0x0EE2u; break;
        case 0x0EE2u:
            vm->cpu.ip = 0x0EE2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0EE3u; break;
        case 0x0EE3u:
            vm->cpu.ip = 0x0EE3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EE4u; break;
        case 0x0EE4u:
            vm->cpu.ip = 0x0EE4u;
            st = pr_vm_call_near(vm, 0x0EE7u, 0x07A4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EE7u:
            vm->cpu.ip = 0x0EE7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0EEAu; break;
        case 0x0EEAu:
            vm->cpu.ip = 0x0EEAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0EEEu; break;
        case 0x0EEEu:
            vm->cpu.ip = 0x0EEEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0EF1u; break;
        case 0x0EF1u:
            vm->cpu.ip = 0x0EF1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0EF4u; break;
        case 0x0EF4u:
            vm->cpu.ip = 0x0EF4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0EF5u; break;
        case 0x0EF5u:
            vm->cpu.ip = 0x0EF5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EF6u; break;
        case 0x0EF6u:
            vm->cpu.ip = 0x0EF6u;
            st = pr_vm_call_near(vm, 0x0EF9u, 0x0969u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EF9u:
            vm->cpu.ip = 0x0EF9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFADu));
            pc = 0x0EFCu; break;
        case 0x0EFCu:
            vm->cpu.ip = 0x0EFCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EFDu; break;
        case 0x0EFDu:
            vm->cpu.ip = 0x0EFDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EFEu; break;
        case 0x0EFEu:
            vm->cpu.ip = 0x0EFEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF7Du));
            pc = 0x0F02u; break;
        case 0x0F02u:
            vm->cpu.ip = 0x0F02u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F03u; break;
        case 0x0F03u:
            vm->cpu.ip = 0x0F03u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F04u; break;
        case 0x0F04u:
            vm->cpu.ip = 0x0F04u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F07u; break;
        case 0x0F07u:
            vm->cpu.ip = 0x0F07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F08u; break;
        case 0x0F08u:
            vm->cpu.ip = 0x0F08u;
            st = pr_vm_call_far(vm, 0x0F0Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F0Du:
            vm->cpu.ip = 0x0F0Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF7Cu), (uint8_t)(0x00u));
            pc = 0x0F12u; break;
        case 0x0F12u:
            vm->cpu.ip = 0x0F12u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF7Bu), (uint8_t)(0x00u));
            pc = 0x0F17u; break;
        case 0x0F17u:
            vm->cpu.ip = 0x0F17u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFAAu)));
            pc = 0x0F1Au; break;
        case 0x0F1Au:
            vm->cpu.ip = 0x0F1Au;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA7u))));
            pc = 0x0F1Du; break;
        case 0x0F1Du:
            vm->cpu.ip = 0x0F1Du;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B29u)));
            pc = 0x0F21u; break;
        case 0x0F21u:
            vm->cpu.ip = 0x0F21u;
            pc = pr_cc_le(&vm->cpu) ? 0x0F52u : 0x0F23u; break;
        case 0x0F23u:
            vm->cpu.ip = 0x0F23u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE73u));
            pc = 0x0F27u; break;
        case 0x0F27u:
            vm->cpu.ip = 0x0F27u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F28u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F29u; break;
        case 0x0F29u:
            vm->cpu.ip = 0x0F29u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF7Du));
            pc = 0x0F2Du; break;
        case 0x0F2Du:
            vm->cpu.ip = 0x0F2Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F2Eu; break;
        case 0x0F2Eu:
            vm->cpu.ip = 0x0F2Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F2Fu; break;
        case 0x0F2Fu:
            vm->cpu.ip = 0x0F2Fu;
            st = pr_vm_call_far(vm, 0x0F34u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F34u:
            vm->cpu.ip = 0x0F34u;
            vm->cpu.di = (uint16_t)(0x0D88u);
            pc = 0x0F37u; break;
        case 0x0F37u:
            vm->cpu.ip = 0x0F37u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F38u; break;
        case 0x0F38u:
            vm->cpu.ip = 0x0F38u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F39u; break;
        case 0x0F39u:
            vm->cpu.ip = 0x0F39u;
            st = pr_vm_call_far(vm, 0x0F3Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F3Eu:
            vm->cpu.ip = 0x0F3Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF7Du));
            pc = 0x0F42u; break;
        case 0x0F42u:
            vm->cpu.ip = 0x0F42u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F43u; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F44u; break;
        case 0x0F44u:
            vm->cpu.ip = 0x0F44u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F47u; break;
        case 0x0F47u:
            vm->cpu.ip = 0x0F47u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F48u; break;
        case 0x0F48u:
            vm->cpu.ip = 0x0F48u;
            st = pr_vm_call_far(vm, 0x0F4Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F4Du:
            vm->cpu.ip = 0x0F4Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF7Cu), (uint8_t)(0x01u));
            pc = 0x0F52u; break;
        case 0x0F52u:
            vm->cpu.ip = 0x0F52u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B29u)));
            pc = 0x0F55u; break;
        case 0x0F55u:
            vm->cpu.ip = 0x0F55u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF75u)));
            pc = 0x0F59u; break;
        case 0x0F59u:
            vm->cpu.ip = 0x0F59u;
            pc = pr_cc_le(&vm->cpu) ? 0x0F8Au : 0x0F5Bu; break;
        case 0x0F5Bu:
            vm->cpu.ip = 0x0F5Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE73u));
            pc = 0x0F5Fu; break;
        case 0x0F5Fu:
            vm->cpu.ip = 0x0F5Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F60u; break;
        case 0x0F60u:
            vm->cpu.ip = 0x0F60u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F61u; break;
        case 0x0F61u:
            vm->cpu.ip = 0x0F61u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF7Du));
            pc = 0x0F65u; break;
        case 0x0F65u:
            vm->cpu.ip = 0x0F65u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F66u; break;
        case 0x0F66u:
            vm->cpu.ip = 0x0F66u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F67u; break;
        case 0x0F67u:
            vm->cpu.ip = 0x0F67u;
            st = pr_vm_call_far(vm, 0x0F6Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F6Cu:
            vm->cpu.ip = 0x0F6Cu;
            vm->cpu.di = (uint16_t)(0x0D8Eu);
            pc = 0x0F6Fu; break;
        case 0x0F6Fu:
            vm->cpu.ip = 0x0F6Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F70u; break;
        case 0x0F70u:
            vm->cpu.ip = 0x0F70u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F71u; break;
        case 0x0F71u:
            vm->cpu.ip = 0x0F71u;
            st = pr_vm_call_far(vm, 0x0F76u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F76u:
            vm->cpu.ip = 0x0F76u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF7Du));
            pc = 0x0F7Au; break;
        case 0x0F7Au:
            vm->cpu.ip = 0x0F7Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F7Bu; break;
        case 0x0F7Bu:
            vm->cpu.ip = 0x0F7Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F7Cu; break;
        case 0x0F7Cu:
            vm->cpu.ip = 0x0F7Cu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0F7Fu; break;
        case 0x0F7Fu:
            vm->cpu.ip = 0x0F7Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F80u; break;
        case 0x0F80u:
            vm->cpu.ip = 0x0F80u;
            st = pr_vm_call_far(vm, 0x0F85u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F85u:
            vm->cpu.ip = 0x0F85u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF7Bu), (uint8_t)(0x01u));
            pc = 0x0F8Au; break;
        case 0x0F8Au:
            vm->cpu.ip = 0x0F8Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0012u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F8Eu; break;
        case 0x0F8Eu:
            vm->cpu.ip = 0x0F8Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0FBAu : 0x0F90u; break;
        case 0x0F90u:
            vm->cpu.ip = 0x0F90u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE73u));
            pc = 0x0F94u; break;
        case 0x0F94u:
            vm->cpu.ip = 0x0F94u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F95u; break;
        case 0x0F95u:
            vm->cpu.ip = 0x0F95u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F96u; break;
        case 0x0F96u:
            vm->cpu.ip = 0x0F96u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF7Du));
            pc = 0x0F9Au; break;
        case 0x0F9Au:
            vm->cpu.ip = 0x0F9Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F9Bu; break;
        case 0x0F9Bu:
            vm->cpu.ip = 0x0F9Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F9Cu; break;
        case 0x0F9Cu:
            vm->cpu.ip = 0x0F9Cu;
            st = pr_vm_call_far(vm, 0x0FA1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FA1u:
            vm->cpu.ip = 0x0FA1u;
            vm->cpu.di = (uint16_t)(0x0D94u);
            pc = 0x0FA4u; break;
        case 0x0FA4u:
            vm->cpu.ip = 0x0FA4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FA5u; break;
        case 0x0FA5u:
            vm->cpu.ip = 0x0FA5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FA6u; break;
        case 0x0FA6u:
            vm->cpu.ip = 0x0FA6u;
            st = pr_vm_call_far(vm, 0x0FABu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FABu:
            vm->cpu.ip = 0x0FABu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF7Du));
            pc = 0x0FAFu; break;
        case 0x0FAFu:
            vm->cpu.ip = 0x0FAFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FB0u; break;
        case 0x0FB0u:
            vm->cpu.ip = 0x0FB0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FB1u; break;
        case 0x0FB1u:
            vm->cpu.ip = 0x0FB1u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0FB4u; break;
        case 0x0FB4u:
            vm->cpu.ip = 0x0FB4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FB5u; break;
        case 0x0FB5u:
            vm->cpu.ip = 0x0FB5u;
            st = pr_vm_call_far(vm, 0x0FBAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FBAu:
            vm->cpu.ip = 0x0FBAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x0FBDu; break;
        case 0x0FBDu:
            vm->cpu.ip = 0x0FBDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FBEu; break;
        case 0x0FBEu:
            vm->cpu.ip = 0x0FBEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FBFu; break;
        case 0x0FBFu:
            vm->cpu.ip = 0x0FBFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF7Du));
            pc = 0x0FC3u; break;
        case 0x0FC3u:
            vm->cpu.ip = 0x0FC3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FC4u; break;
        case 0x0FC4u:
            vm->cpu.ip = 0x0FC4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FC5u; break;
        case 0x0FC5u:
            vm->cpu.ip = 0x0FC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0024u))));
            pc = 0x0FC8u; break;
        case 0x0FC8u:
            vm->cpu.ip = 0x0FC8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FC9u; break;
        case 0x0FC9u:
            vm->cpu.ip = 0x0FC9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0022u))));
            pc = 0x0FCCu; break;
        case 0x0FCCu:
            vm->cpu.ip = 0x0FCCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FCDu; break;
        case 0x0FCDu:
            vm->cpu.ip = 0x0FCDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0020u))));
            pc = 0x0FD0u; break;
        case 0x0FD0u:
            vm->cpu.ip = 0x0FD0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FD1u; break;
        case 0x0FD1u:
            vm->cpu.ip = 0x0FD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0FD3u; break;
        case 0x0FD3u:
            vm->cpu.ip = 0x0FD3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FD4u; break;
        case 0x0FD4u:
            vm->cpu.ip = 0x0FD4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0FD6u; break;
        case 0x0FD6u:
            vm->cpu.ip = 0x0FD6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FD7u; break;
        case 0x0FD7u:
            vm->cpu.ip = 0x0FD7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA9u));
            pc = 0x0FDAu; break;
        case 0x0FDAu:
            vm->cpu.ip = 0x0FDAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FDBu; break;
        case 0x0FDBu:
            vm->cpu.ip = 0x0FDBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FDCu; break;
        case 0x0FDCu:
            vm->cpu.ip = 0x0FDCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FDDu; break;
        case 0x0FDDu:
            vm->cpu.ip = 0x0FDDu;
            st = pr_vm_call_near(vm, 0x0FE0u, 0x03BDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FE0u:
            vm->cpu.ip = 0x0FE0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0FE3u; break;
        case 0x0FE3u:
            vm->cpu.ip = 0x0FE3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0FE6u; break;
        case 0x0FE6u:
            vm->cpu.ip = 0x0FE6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0FE9u; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0FEAu; break;
        case 0x0FEAu:
            vm->cpu.ip = 0x0FEAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FEBu; break;
        case 0x0FEBu:
            vm->cpu.ip = 0x0FEBu;
            st = pr_vm_call_near(vm, 0x0FEEu, 0x0A08u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FEEu:
            vm->cpu.ip = 0x0FEEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFA9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0FF2u; break;
        case 0x0FF2u:
            vm->cpu.ip = 0x0FF2u;
            pc = pr_cc_e(&vm->cpu) ? 0x103Du : 0x0FF4u; break;
        case 0x0FF4u:
            vm->cpu.ip = 0x0FF4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA6u))));
            pc = 0x0FF7u; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x0FF9u; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1005u : 0x0FFBu; break;
        case 0x0FFBu:
            vm->cpu.ip = 0x0FFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0FFDu; break;
        case 0x0FFDu:
            vm->cpu.ip = 0x0FFDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FFEu; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0FFFu; break;
        case 0x0FFFu:
            vm->cpu.ip = 0x0FFFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1000u; break;
        case 0x1000u:
            vm->cpu.ip = 0x1000u;
            st = pr_vm_call_near(vm, 0x1003u, 0x0CC5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1003u:
            vm->cpu.ip = 0x1003u;
            pc = 0x103Bu; break;
        case 0x1005u:
            vm->cpu.ip = 0x1005u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x1007u; break;
        case 0x1007u:
            vm->cpu.ip = 0x1007u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1013u : 0x1009u; break;
        case 0x1009u:
            vm->cpu.ip = 0x1009u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x100Bu; break;
        case 0x100Bu:
            vm->cpu.ip = 0x100Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x100Cu; break;
        case 0x100Cu:
            vm->cpu.ip = 0x100Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x100Du; break;
        case 0x100Du:
            vm->cpu.ip = 0x100Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x100Eu; break;
        case 0x100Eu:
            vm->cpu.ip = 0x100Eu;
            st = pr_vm_call_near(vm, 0x1011u, 0x0CC5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1011u:
            vm->cpu.ip = 0x1011u;
            pc = 0x103Bu; break;
        case 0x1013u:
            vm->cpu.ip = 0x1013u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x49u);
            pc = 0x1015u; break;
        case 0x1015u:
            vm->cpu.ip = 0x1015u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1028u : 0x1017u; break;
        case 0x1017u:
            vm->cpu.ip = 0x1017u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF7Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x101Cu; break;
        case 0x101Cu:
            vm->cpu.ip = 0x101Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x1026u : 0x101Eu; break;
        case 0x101Eu:
            vm->cpu.ip = 0x101Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1020u; break;
        case 0x1020u:
            vm->cpu.ip = 0x1020u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1021u; break;
        case 0x1021u:
            vm->cpu.ip = 0x1021u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1022u; break;
        case 0x1022u:
            vm->cpu.ip = 0x1022u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1023u; break;
        case 0x1023u:
            vm->cpu.ip = 0x1023u;
            st = pr_vm_call_near(vm, 0x1026u, 0x0C33u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1026u:
            vm->cpu.ip = 0x1026u;
            pc = 0x103Bu; break;
        case 0x1028u:
            vm->cpu.ip = 0x1028u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x51u);
            pc = 0x102Au; break;
        case 0x102Au:
            vm->cpu.ip = 0x102Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x103Bu : 0x102Cu; break;
        case 0x102Cu:
            vm->cpu.ip = 0x102Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF7Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1031u; break;
        case 0x1031u:
            vm->cpu.ip = 0x1031u;
            pc = pr_cc_e(&vm->cpu) ? 0x103Bu : 0x1033u; break;
        case 0x1033u:
            vm->cpu.ip = 0x1033u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1035u; break;
        case 0x1035u:
            vm->cpu.ip = 0x1035u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1036u; break;
        case 0x1036u:
            vm->cpu.ip = 0x1036u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1037u; break;
        case 0x1037u:
            vm->cpu.ip = 0x1037u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1038u; break;
        case 0x1038u:
            vm->cpu.ip = 0x1038u;
            st = pr_vm_call_near(vm, 0x103Bu, 0x0C33u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x103Bu:
            vm->cpu.ip = 0x103Bu;
            pc = 0x109Eu; break;
        case 0x103Du:
            vm->cpu.ip = 0x103Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA6u))));
            pc = 0x1040u; break;
        case 0x1040u:
            vm->cpu.ip = 0x1040u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x1042u; break;
        case 0x1042u:
            vm->cpu.ip = 0x1042u;
            pc = pr_cc_ne(&vm->cpu) ? 0x104Eu : 0x1044u; break;
        case 0x1044u:
            vm->cpu.ip = 0x1044u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1046u; break;
        case 0x1046u:
            vm->cpu.ip = 0x1046u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1047u; break;
        case 0x1047u:
            vm->cpu.ip = 0x1047u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1048u; break;
        case 0x1048u:
            vm->cpu.ip = 0x1048u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1049u; break;
        case 0x1049u:
            vm->cpu.ip = 0x1049u;
            st = pr_vm_call_near(vm, 0x104Cu, 0x0C33u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x104Cu:
            vm->cpu.ip = 0x104Cu;
            pc = 0x109Eu; break;
        case 0x104Eu:
            vm->cpu.ip = 0x104Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x1050u; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            pc = pr_cc_ne(&vm->cpu) ? 0x105Cu : 0x1052u; break;
        case 0x1052u:
            vm->cpu.ip = 0x1052u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1054u; break;
        case 0x1054u:
            vm->cpu.ip = 0x1054u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1055u; break;
        case 0x1055u:
            vm->cpu.ip = 0x1055u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1056u; break;
        case 0x1056u:
            vm->cpu.ip = 0x1056u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1057u; break;
        case 0x1057u:
            vm->cpu.ip = 0x1057u;
            st = pr_vm_call_near(vm, 0x105Au, 0x0C33u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x105Au:
            vm->cpu.ip = 0x105Au;
            pc = 0x109Eu; break;
        case 0x105Cu:
            vm->cpu.ip = 0x105Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Bu);
            pc = 0x105Eu; break;
        case 0x105Eu:
            vm->cpu.ip = 0x105Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x1068u : 0x1060u; break;
        case 0x1060u:
            vm->cpu.ip = 0x1060u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x1062u; break;
        case 0x1062u:
            vm->cpu.ip = 0x1062u;
            pc = pr_cc_e(&vm->cpu) ? 0x1068u : 0x1064u; break;
        case 0x1064u:
            vm->cpu.ip = 0x1064u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1066u; break;
        case 0x1066u:
            vm->cpu.ip = 0x1066u;
            pc = pr_cc_ne(&vm->cpu) ? 0x107Cu : 0x1068u; break;
        case 0x1068u:
            vm->cpu.ip = 0x1068u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x106Bu; break;
        case 0x106Bu:
            vm->cpu.ip = 0x106Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x106Du; break;
        case 0x106Du:
            vm->cpu.ip = 0x106Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x1070u; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.ax));
            pc = 0x1074u; break;
        case 0x1074u:
            vm->cpu.ip = 0x1074u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x1078u; break;
        case 0x1078u:
            vm->cpu.ip = 0x1078u;
            pc = 0x10A1u; break;
        case 0x107Cu:
            vm->cpu.ip = 0x107Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x107Fu; break;
        case 0x107Fu:
            vm->cpu.ip = 0x107Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x1082u; break;
        case 0x1082u:
            vm->cpu.ip = 0x1082u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1085u; break;
        case 0x1085u:
            vm->cpu.ip = 0x1085u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1088u; break;
        case 0x1088u:
            vm->cpu.ip = 0x1088u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1089u; break;
        case 0x1089u:
            vm->cpu.ip = 0x1089u;
            st = pr_vm_call_near(vm, 0x108Cu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x108Cu:
            vm->cpu.ip = 0x108Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x108Fu; break;
        case 0x108Fu:
            vm->cpu.ip = 0x108Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x1092u; break;
        case 0x1092u:
            vm->cpu.ip = 0x1092u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x1096u; break;
        case 0x1096u:
            vm->cpu.ip = 0x1096u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA6u))));
            pc = 0x1099u; break;
        case 0x1099u:
            vm->cpu.ip = 0x1099u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x109Cu; break;
        case 0x109Cu:
            vm->cpu.ip = 0x109Cu;
            pc = 0x10A1u; break;
        case 0x109Eu:
            vm->cpu.ip = 0x109Eu;
            pc = 0x0EEEu; break;
        case 0x10A1u:
            vm->cpu.ip = 0x10A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x10A4u; break;
        case 0x10A4u:
            vm->cpu.ip = 0x10A4u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x10A6u; break;
        case 0x10A6u:
            vm->cpu.ip = 0x10A6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x10A7u; break;
        case 0x10A7u:
            vm->cpu.ip = 0x10A7u;
            pr_vm_retf(vm, 0x0028u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b0_0d9a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B0u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b0_0d9a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
