#include "poolrad/recovered/batch4c_vm.h"

/* RES_0464_0D71: canonical_seg=0x0464 entry=0x0D71 reachable_end=0x1484 (1811 code B, 1811 bound B) */
pr_vm_status pr_vm_body_res_0464_0d71(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0D71u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0D71u:
            vm->cpu.ip = 0x0D71u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0D72u; break;
        case 0x0D72u:
            vm->cpu.ip = 0x0D72u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0D74u; break;
        case 0x0D74u:
            vm->cpu.ip = 0x0D74u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0024u));
            pc = 0x0D77u; break;
        case 0x0D77u:
            vm->cpu.ip = 0x0D77u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0D7Au; break;
        case 0x0D7Au:
            vm->cpu.ip = 0x0D7Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0D87u : 0x0D7Fu; break;
        case 0x0D7Fu:
            vm->cpu.ip = 0x0D7Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D82u; break;
        case 0x0D82u:
            vm->cpu.ip = 0x0D82u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0D85u; break;
        case 0x0D85u:
            vm->cpu.ip = 0x0D85u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D8Au : 0x0D87u; break;
        case 0x0D87u:
            vm->cpu.ip = 0x0D87u;
            pc = 0x147Eu; break;
        case 0x0D8Au:
            vm->cpu.ip = 0x0D8Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0D8Du; break;
        case 0x0D8Du:
            vm->cpu.ip = 0x0D8Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x01u)));
            pc = 0x0D8Fu; break;
        case 0x0D8Fu:
            vm->cpu.ip = 0x0D8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D91u; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            pc = pr_cc_be(&vm->cpu) ? 0x0DA0u : 0x0D93u; break;
        case 0x0D93u:
            vm->cpu.ip = 0x0D93u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0D96u; break;
        case 0x0D96u:
            vm->cpu.ip = 0x0D96u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u)));
            pc = 0x0D9Au; break;
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u))));
            pc = 0x0D9Eu; break;
        case 0x0D9Eu:
            vm->cpu.ip = 0x0D9Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DA4u : 0x0DA0u; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0DA2u; break;
        case 0x0DA2u:
            vm->cpu.ip = 0x0DA2u;
            pc = 0x0DA6u; break;
        case 0x0DA4u:
            vm->cpu.ip = 0x0DA4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DA6u; break;
        case 0x0DA6u:
            vm->cpu.ip = 0x0DA6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DA9u; break;
        case 0x0DA9u:
            vm->cpu.ip = 0x0DA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0DACu; break;
        case 0x0DACu:
            vm->cpu.ip = 0x0DACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x04u)));
            pc = 0x0DAEu; break;
        case 0x0DAEu:
            vm->cpu.ip = 0x0DAEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0DB0u; break;
        case 0x0DB0u:
            vm->cpu.ip = 0x0DB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0DB2u; break;
        case 0x0DB2u:
            vm->cpu.ip = 0x0DB2u;
            pc = pr_cc_be(&vm->cpu) ? 0x0DB5u : 0x0DB4u; break;
        case 0x0DB4u:
            vm->cpu.ip = 0x0DB4u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0DB5u; break;
        case 0x0DB5u:
            vm->cpu.ip = 0x0DB5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DB8u; break;
        case 0x0DB8u:
            vm->cpu.ip = 0x0DB8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x5370u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DBDu; break;
        case 0x0DBDu:
            vm->cpu.ip = 0x0DBDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0DC2u : 0x0DBFu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            pc = 0x0FCAu; break;
        case 0x0DC2u:
            vm->cpu.ip = 0x0DC2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0014u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            pc = pr_cc_ge(&vm->cpu) ? 0x0DE9u : 0x0DC8u; break;
        case 0x0DC8u:
            vm->cpu.ip = 0x0DC8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0DCBu; break;
        case 0x0DCBu:
            vm->cpu.ip = 0x0DCBu;
            pr_vm_cwd(vm);
            pc = 0x0DCCu; break;
        case 0x0DCCu:
            vm->cpu.ip = 0x0DCCu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0DCEu; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0DD0u; break;
        case 0x0DD0u:
            vm->cpu.ip = 0x0DD0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0DD3u; break;
        case 0x0DD3u:
            vm->cpu.ip = 0x0DD3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0DD6u; break;
        case 0x0DD6u:
            vm->cpu.ip = 0x0DD6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0DD9u; break;
        case 0x0DD9u:
            vm->cpu.ip = 0x0DD9u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            pc = pr_cc_be(&vm->cpu) ? 0x0DE2u : 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            pc = 0x147Eu; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0DE4u; break;
        case 0x0DE4u:
            vm->cpu.ip = 0x0DE4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0DE7u; break;
        case 0x0DE7u:
            vm->cpu.ip = 0x0DE7u;
            pc = 0x0E03u; break;
        case 0x0DE9u:
            vm->cpu.ip = 0x0DE9u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0DEBu; break;
        case 0x0DEBu:
            vm->cpu.ip = 0x0DEBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0DEEu; break;
        case 0x0DEEu:
            vm->cpu.ip = 0x0DEEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0DF1u; break;
        case 0x0DF1u:
            vm->cpu.ip = 0x0DF1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0DF4u; break;
        case 0x0DF4u:
            vm->cpu.ip = 0x0DF4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0DF7u; break;
        case 0x0DF7u:
            vm->cpu.ip = 0x0DF7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DFAu; break;
        case 0x0DFAu:
            vm->cpu.ip = 0x0DFAu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0DFEu; break;
        case 0x0DFEu:
            vm->cpu.ip = 0x0DFEu;
            pc = pr_cc_be(&vm->cpu) ? 0x0E03u : 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            pc = 0x147Eu; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0E06u; break;
        case 0x0E06u:
            vm->cpu.ip = 0x0E06u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0E0Au; break;
        case 0x0E0Au:
            vm->cpu.ip = 0x0E0Au;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0E0Cu; break;
        case 0x0E0Cu:
            vm->cpu.ip = 0x0E0Cu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0E0Eu; break;
        case 0x0E0Eu:
            vm->cpu.ip = 0x0E0Eu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0E10u; break;
        case 0x0E10u:
            vm->cpu.ip = 0x0E10u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0E13u; break;
        case 0x0E13u:
            vm->cpu.ip = 0x0E13u;
            pr_vm_cwd(vm);
            pc = 0x0E14u; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0E16u; break;
        case 0x0E16u:
            vm->cpu.ip = 0x0E16u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0E18u; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0E1Au; break;
        case 0x0E1Au:
            vm->cpu.ip = 0x0E1Au;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E1Fu; break;
        case 0x0E1Fu:
            vm->cpu.ip = 0x0E1Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0E23u; break;
        case 0x0E23u:
            vm->cpu.ip = 0x0E23u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0E25u; break;
        case 0x0E25u:
            vm->cpu.ip = 0x0E25u;
            pr_vm_cmp16(vm, vm->cpu.dx, vm->cpu.bx);
            pc = 0x0E27u; break;
        case 0x0E27u:
            vm->cpu.ip = 0x0E27u;
            pc = pr_cc_l(&vm->cpu) ? 0x0E2Fu : 0x0E29u; break;
        case 0x0E29u:
            vm->cpu.ip = 0x0E29u;
            pc = pr_cc_g(&vm->cpu) ? 0x0E6Eu : 0x0E2Bu; break;
        case 0x0E2Bu:
            vm->cpu.ip = 0x0E2Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x0E2Du; break;
        case 0x0E2Du:
            vm->cpu.ip = 0x0E2Du;
            pc = pr_cc_ae(&vm->cpu) ? 0x0E6Eu : 0x0E2Fu; break;
        case 0x0E2Fu:
            vm->cpu.ip = 0x0E2Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E32u; break;
        case 0x0E32u:
            vm->cpu.ip = 0x0E32u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0E36u; break;
        case 0x0E36u:
            vm->cpu.ip = 0x0E36u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0E38u; break;
        case 0x0E38u:
            vm->cpu.ip = 0x0E38u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0E39u; break;
        case 0x0E39u:
            vm->cpu.ip = 0x0E39u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E3Au; break;
        case 0x0E3Au:
            vm->cpu.ip = 0x0E3Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0E3Du; break;
        case 0x0E3Du:
            vm->cpu.ip = 0x0E3Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0E41u; break;
        case 0x0E41u:
            vm->cpu.ip = 0x0E41u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0E43u; break;
        case 0x0E43u:
            vm->cpu.ip = 0x0E43u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0E45u; break;
        case 0x0E45u:
            vm->cpu.ip = 0x0E45u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0E47u; break;
        case 0x0E47u:
            vm->cpu.ip = 0x0E47u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0E4Au; break;
        case 0x0E4Au:
            vm->cpu.ip = 0x0E4Au;
            pr_vm_cwd(vm);
            pc = 0x0E4Bu; break;
        case 0x0E4Bu:
            vm->cpu.ip = 0x0E4Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0E4Du; break;
        case 0x0E4Du:
            vm->cpu.ip = 0x0E4Du;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0E4Fu; break;
        case 0x0E4Fu:
            vm->cpu.ip = 0x0E4Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.cx = (uint16_t)(_v); }
            pc = 0x0E50u; break;
        case 0x0E50u:
            vm->cpu.ip = 0x0E50u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x0E51u; break;
        case 0x0E51u:
            vm->cpu.ip = 0x0E51u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0E53u; break;
        case 0x0E53u:
            vm->cpu.ip = 0x0E53u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0E55u; break;
        case 0x0E55u:
            vm->cpu.ip = 0x0E55u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0E58u; break;
        case 0x0E58u:
            vm->cpu.ip = 0x0E58u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0E5Bu; break;
        case 0x0E5Bu:
            vm->cpu.ip = 0x0E5Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0E5Eu; break;
        case 0x0E5Eu:
            vm->cpu.ip = 0x0E5Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0E62u; break;
        case 0x0E62u:
            vm->cpu.ip = 0x0E62u;
            pc = pr_cc_be(&vm->cpu) ? 0x0E67u : 0x0E64u; break;
        case 0x0E64u:
            vm->cpu.ip = 0x0E64u;
            pc = 0x147Eu; break;
        case 0x0E67u:
            vm->cpu.ip = 0x0E67u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0E69u; break;
        case 0x0E69u:
            vm->cpu.ip = 0x0E69u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E6Cu; break;
        case 0x0E6Cu:
            vm->cpu.ip = 0x0E6Cu;
            pc = 0x0EABu; break;
        case 0x0E6Eu:
            vm->cpu.ip = 0x0E6Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0E70u; break;
        case 0x0E70u:
            vm->cpu.ip = 0x0E70u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0E73u; break;
        case 0x0E73u:
            vm->cpu.ip = 0x0E73u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0E76u; break;
        case 0x0E76u:
            vm->cpu.ip = 0x0E76u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0E7Au; break;
        case 0x0E7Au:
            vm->cpu.ip = 0x0E7Au;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0E7Cu; break;
        case 0x0E7Cu:
            vm->cpu.ip = 0x0E7Cu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0E7Eu; break;
        case 0x0E7Eu:
            vm->cpu.ip = 0x0E7Eu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0E80u; break;
        case 0x0E80u:
            vm->cpu.ip = 0x0E80u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0E83u; break;
        case 0x0E83u:
            vm->cpu.ip = 0x0E83u;
            pr_vm_cwd(vm);
            pc = 0x0E84u; break;
        case 0x0E84u:
            vm->cpu.ip = 0x0E84u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0E86u; break;
        case 0x0E86u:
            vm->cpu.ip = 0x0E86u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0E88u; break;
        case 0x0E88u:
            vm->cpu.ip = 0x0E88u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0E8Au; break;
        case 0x0E8Au:
            vm->cpu.ip = 0x0E8Au;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0E8Cu; break;
        case 0x0E8Cu:
            vm->cpu.ip = 0x0E8Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E8Fu; break;
        case 0x0E8Fu:
            vm->cpu.ip = 0x0E8Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0E93u; break;
        case 0x0E93u:
            vm->cpu.ip = 0x0E93u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0E95u; break;
        case 0x0E95u:
            vm->cpu.ip = 0x0E95u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0E97u; break;
        case 0x0E97u:
            vm->cpu.ip = 0x0E97u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0E99u; break;
        case 0x0E99u:
            vm->cpu.ip = 0x0E99u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E9Cu; break;
        case 0x0E9Cu:
            vm->cpu.ip = 0x0E9Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0E9Fu; break;
        case 0x0E9Fu:
            vm->cpu.ip = 0x0E9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0EA2u; break;
        case 0x0EA2u:
            vm->cpu.ip = 0x0EA2u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0EA6u; break;
        case 0x0EA6u:
            vm->cpu.ip = 0x0EA6u;
            pc = pr_cc_be(&vm->cpu) ? 0x0EABu : 0x0EA8u; break;
        case 0x0EA8u:
            vm->cpu.ip = 0x0EA8u;
            pc = 0x147Eu; break;
        case 0x0EABu:
            vm->cpu.ip = 0x0EABu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0012u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0EAFu; break;
        case 0x0EAFu:
            vm->cpu.ip = 0x0EAFu;
            pc = pr_cc_ge(&vm->cpu) ? 0x0F23u : 0x0EB1u; break;
        case 0x0EB1u:
            vm->cpu.ip = 0x0EB1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0EB4u; break;
        case 0x0EB4u:
            vm->cpu.ip = 0x0EB4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0EB8u; break;
        case 0x0EB8u:
            vm->cpu.ip = 0x0EB8u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0EBAu; break;
        case 0x0EBAu:
            vm->cpu.ip = 0x0EBAu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0EBCu; break;
        case 0x0EBCu:
            vm->cpu.ip = 0x0EBCu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0EBEu; break;
        case 0x0EBEu:
            vm->cpu.ip = 0x0EBEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x0EC1u; break;
        case 0x0EC1u:
            vm->cpu.ip = 0x0EC1u;
            pr_vm_cwd(vm);
            pc = 0x0EC2u; break;
        case 0x0EC2u:
            vm->cpu.ip = 0x0EC2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0EC4u; break;
        case 0x0EC4u:
            vm->cpu.ip = 0x0EC4u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0EC6u; break;
        case 0x0EC6u:
            vm->cpu.ip = 0x0EC6u;
            pr_vm_cwd(vm);
            pc = 0x0EC7u; break;
        case 0x0EC7u:
            vm->cpu.ip = 0x0EC7u;
            st = pr_vm_call_far(vm, 0x0ECCu, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ECCu:
            vm->cpu.ip = 0x0ECCu;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x0ECFu; break;
        case 0x0ECFu:
            vm->cpu.ip = 0x0ECFu;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x0ED1u; break;
        case 0x0ED1u:
            vm->cpu.ip = 0x0ED1u;
            st = pr_vm_call_far(vm, 0x0ED6u, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ED6u:
            vm->cpu.ip = 0x0ED6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0ED9u; break;
        case 0x0ED9u:
            vm->cpu.ip = 0x0ED9u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0EDBu; break;
        case 0x0EDBu:
            vm->cpu.ip = 0x0EDBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0EDEu; break;
        case 0x0EDEu:
            vm->cpu.ip = 0x0EDEu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0EE0u; break;
        case 0x0EE0u:
            vm->cpu.ip = 0x0EE0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0EE3u; break;
        case 0x0EE3u:
            vm->cpu.ip = 0x0EE3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x0EE6u; break;
        case 0x0EE6u:
            vm->cpu.ip = 0x0EE6u;
            pr_vm_cwd(vm);
            pc = 0x0EE7u; break;
        case 0x0EE7u:
            vm->cpu.ip = 0x0EE7u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0EE9u; break;
        case 0x0EE9u:
            vm->cpu.ip = 0x0EE9u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0EEBu; break;
        case 0x0EEBu:
            vm->cpu.ip = 0x0EEBu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0EEDu; break;
        case 0x0EEDu:
            vm->cpu.ip = 0x0EEDu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0EEFu; break;
        case 0x0EEFu:
            vm->cpu.ip = 0x0EEFu;
            pr_vm_cwd(vm);
            pc = 0x0EF0u; break;
        case 0x0EF0u:
            vm->cpu.ip = 0x0EF0u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0EF2u; break;
        case 0x0EF2u:
            vm->cpu.ip = 0x0EF2u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0EF4u; break;
        case 0x0EF4u:
            vm->cpu.ip = 0x0EF4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0EF7u; break;
        case 0x0EF7u:
            vm->cpu.ip = 0x0EF7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0EFAu; break;
        case 0x0EFAu:
            vm->cpu.ip = 0x0EFAu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0EFBu; break;
        case 0x0EFBu:
            vm->cpu.ip = 0x0EFBu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0EFDu; break;
        case 0x0EFDu:
            vm->cpu.ip = 0x0EFDu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0EFFu; break;
        case 0x0EFFu:
            vm->cpu.ip = 0x0EFFu;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0F01u; break;
        case 0x0F01u:
            vm->cpu.ip = 0x0F01u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0F04u; break;
        case 0x0F04u:
            vm->cpu.ip = 0x0F04u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F07u; break;
        case 0x0F07u:
            vm->cpu.ip = 0x0F07u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x0F0Bu; break;
        case 0x0F0Bu:
            vm->cpu.ip = 0x0F0Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0F0Cu; break;
        case 0x0F0Cu:
            vm->cpu.ip = 0x0F0Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x0F0Fu; break;
        case 0x0F0Fu:
            vm->cpu.ip = 0x0F0Fu;
            pc = pr_cc_b(&vm->cpu) ? 0x0F1Du : 0x0F11u; break;
        case 0x0F11u:
            vm->cpu.ip = 0x0F11u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F14u; break;
        case 0x0F14u:
            vm->cpu.ip = 0x0F14u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0F17u; break;
        case 0x0F17u:
            vm->cpu.ip = 0x0F17u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0F18u; break;
        case 0x0F18u:
            vm->cpu.ip = 0x0F18u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x0F1Bu; break;
        case 0x0F1Bu:
            vm->cpu.ip = 0x0F1Bu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0F20u : 0x0F1Du; break;
        case 0x0F1Du:
            vm->cpu.ip = 0x0F1Du;
            pc = 0x147Eu; break;
        case 0x0F20u:
            vm->cpu.ip = 0x0F20u;
            pc = 0x0FC8u; break;
        case 0x0F23u:
            vm->cpu.ip = 0x0F23u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0F25u; break;
        case 0x0F25u:
            vm->cpu.ip = 0x0F25u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F28u; break;
        case 0x0F28u:
            vm->cpu.ip = 0x0F28u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x0F2Bu; break;
        case 0x0F2Bu:
            vm->cpu.ip = 0x0F2Bu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0F2Du; break;
        case 0x0F2Du:
            vm->cpu.ip = 0x0F2Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0F2Fu; break;
        case 0x0F2Fu:
            vm->cpu.ip = 0x0F2Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0F32u; break;
        case 0x0F32u:
            vm->cpu.ip = 0x0F32u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0F35u; break;
        case 0x0F35u:
            vm->cpu.ip = 0x0F35u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F38u; break;
        case 0x0F38u:
            vm->cpu.ip = 0x0F38u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0F3Cu; break;
        case 0x0F3Cu:
            vm->cpu.ip = 0x0F3Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0F3Fu; break;
        case 0x0F3Fu:
            vm->cpu.ip = 0x0F3Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F42u; break;
        case 0x0F42u:
            vm->cpu.ip = 0x0F42u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0F45u; break;
        case 0x0F45u:
            vm->cpu.ip = 0x0F45u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0F49u; break;
        case 0x0F49u:
            vm->cpu.ip = 0x0F49u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F4Cu; break;
        case 0x0F4Cu:
            vm->cpu.ip = 0x0F4Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0F4Fu; break;
        case 0x0F4Fu:
            vm->cpu.ip = 0x0F4Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0F51u; break;
        case 0x0F51u:
            vm->cpu.ip = 0x0F51u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0F52u; break;
        case 0x0F52u:
            vm->cpu.ip = 0x0F52u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F53u; break;
        case 0x0F53u:
            vm->cpu.ip = 0x0F53u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x0F56u; break;
        case 0x0F56u:
            vm->cpu.ip = 0x0F56u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0F58u; break;
        case 0x0F58u:
            vm->cpu.ip = 0x0F58u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0F5Au; break;
        case 0x0F5Au:
            vm->cpu.ip = 0x0F5Au;
            pr_vm_cwd(vm);
            pc = 0x0F5Bu; break;
        case 0x0F5Bu:
            vm->cpu.ip = 0x0F5Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.cx = (uint16_t)(_v); }
            pc = 0x0F5Cu; break;
        case 0x0F5Cu:
            vm->cpu.ip = 0x0F5Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x0F5Du; break;
        case 0x0F5Du:
            vm->cpu.ip = 0x0F5Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0F5Fu; break;
        case 0x0F5Fu:
            vm->cpu.ip = 0x0F5Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0F61u; break;
        case 0x0F61u:
            vm->cpu.ip = 0x0F61u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0F63u; break;
        case 0x0F63u:
            vm->cpu.ip = 0x0F63u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0F65u; break;
        case 0x0F65u:
            vm->cpu.ip = 0x0F65u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F68u; break;
        case 0x0F68u:
            vm->cpu.ip = 0x0F68u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0F6Bu; break;
        case 0x0F6Bu:
            vm->cpu.ip = 0x0F6Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0F6Du; break;
        case 0x0F6Du:
            vm->cpu.ip = 0x0F6Du;
            pr_vm_cmp16(vm, vm->cpu.dx, vm->cpu.bx);
            pc = 0x0F6Fu; break;
        case 0x0F6Fu:
            vm->cpu.ip = 0x0F6Fu;
            pc = pr_cc_l(&vm->cpu) ? 0x0F77u : 0x0F71u; break;
        case 0x0F71u:
            vm->cpu.ip = 0x0F71u;
            pc = pr_cc_g(&vm->cpu) ? 0x0F95u : 0x0F73u; break;
        case 0x0F73u:
            vm->cpu.ip = 0x0F73u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x0F75u; break;
        case 0x0F75u:
            vm->cpu.ip = 0x0F75u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0F95u : 0x0F77u; break;
        case 0x0F77u:
            vm->cpu.ip = 0x0F77u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x0F7Au; break;
        case 0x0F7Au:
            vm->cpu.ip = 0x0F7Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0F7Cu; break;
        case 0x0F7Cu:
            vm->cpu.ip = 0x0F7Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0F7Eu; break;
        case 0x0F7Eu:
            vm->cpu.ip = 0x0F7Eu;
            pr_vm_cwd(vm);
            pc = 0x0F7Fu; break;
        case 0x0F7Fu:
            vm->cpu.ip = 0x0F7Fu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0F81u; break;
        case 0x0F81u:
            vm->cpu.ip = 0x0F81u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x0F83u; break;
        case 0x0F83u:
            vm->cpu.ip = 0x0F83u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0F86u; break;
        case 0x0F86u:
            vm->cpu.ip = 0x0F86u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0F89u; break;
        case 0x0F89u:
            vm->cpu.ip = 0x0F89u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0F8Au; break;
        case 0x0F8Au:
            vm->cpu.ip = 0x0F8Au;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0F8Cu; break;
        case 0x0F8Cu:
            vm->cpu.ip = 0x0F8Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0F8Eu; break;
        case 0x0F8Eu:
            vm->cpu.ip = 0x0F8Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0F90u; break;
        case 0x0F90u:
            vm->cpu.ip = 0x0F90u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0F93u; break;
        case 0x0F93u:
            vm->cpu.ip = 0x0F93u;
            pc = 0x0F9Fu; break;
        case 0x0F95u:
            vm->cpu.ip = 0x0F95u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0F98u; break;
        case 0x0F98u:
            vm->cpu.ip = 0x0F98u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0F9Bu; break;
        case 0x0F9Bu:
            vm->cpu.ip = 0x0F9Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0F9Cu; break;
        case 0x0F9Cu:
            vm->cpu.ip = 0x0F9Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0F9Fu; break;
        case 0x0F9Fu:
            vm->cpu.ip = 0x0F9Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0FA2u; break;
        case 0x0FA2u:
            vm->cpu.ip = 0x0FA2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x0FA6u; break;
        case 0x0FA6u:
            vm->cpu.ip = 0x0FA6u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0FA7u; break;
        case 0x0FA7u:
            vm->cpu.ip = 0x0FA7u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x0FAAu; break;
        case 0x0FAAu:
            vm->cpu.ip = 0x0FAAu;
            pc = pr_cc_b(&vm->cpu) ? 0x0FC5u : 0x0FACu; break;
        case 0x0FACu:
            vm->cpu.ip = 0x0FACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FAFu; break;
        case 0x0FAFu:
            vm->cpu.ip = 0x0FAFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x0FB3u; break;
        case 0x0FB3u:
            vm->cpu.ip = 0x0FB3u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0FB4u; break;
        case 0x0FB4u:
            vm->cpu.ip = 0x0FB4u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x0FB7u; break;
        case 0x0FB7u:
            vm->cpu.ip = 0x0FB7u;
            pc = pr_cc_b(&vm->cpu) ? 0x0FC5u : 0x0FB9u; break;
        case 0x0FB9u:
            vm->cpu.ip = 0x0FB9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0FBCu; break;
        case 0x0FBCu:
            vm->cpu.ip = 0x0FBCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0FBFu; break;
        case 0x0FBFu:
            vm->cpu.ip = 0x0FBFu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0FC0u; break;
        case 0x0FC0u:
            vm->cpu.ip = 0x0FC0u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x0FC3u; break;
        case 0x0FC3u:
            vm->cpu.ip = 0x0FC3u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0FC8u : 0x0FC5u; break;
        case 0x0FC5u:
            vm->cpu.ip = 0x0FC5u;
            pc = 0x147Eu; break;
        case 0x0FC8u:
            vm->cpu.ip = 0x0FC8u;
            pc = 0x1029u; break;
        case 0x0FCAu:
            vm->cpu.ip = 0x0FCAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0FCCu; break;
        case 0x0FCCu:
            vm->cpu.ip = 0x0FCCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0FCFu; break;
        case 0x0FCFu:
            vm->cpu.ip = 0x0FCFu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0FD1u; break;
        case 0x0FD1u:
            vm->cpu.ip = 0x0FD1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0FD4u; break;
        case 0x0FD4u:
            vm->cpu.ip = 0x0FD4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0FD6u; break;
        case 0x0FD6u:
            vm->cpu.ip = 0x0FD6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0FD9u; break;
        case 0x0FD9u:
            vm->cpu.ip = 0x0FD9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x0FDCu; break;
        case 0x0FDCu:
            vm->cpu.ip = 0x0FDCu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0FDEu; break;
        case 0x0FDEu:
            vm->cpu.ip = 0x0FDEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0FE0u; break;
        case 0x0FE0u:
            vm->cpu.ip = 0x0FE0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0FE3u; break;
        case 0x0FE3u:
            vm->cpu.ip = 0x0FE3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0FE6u; break;
        case 0x0FE6u:
            vm->cpu.ip = 0x0FE6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FE9u; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0FEDu; break;
        case 0x0FEDu:
            vm->cpu.ip = 0x0FEDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x0FF0u; break;
        case 0x0FF0u:
            vm->cpu.ip = 0x0FF0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0FF3u; break;
        case 0x0FF3u:
            vm->cpu.ip = 0x0FF3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0FF6u; break;
        case 0x0FF6u:
            vm->cpu.ip = 0x0FF6u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0FF7u; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0FFAu; break;
        case 0x0FFAu:
            vm->cpu.ip = 0x0FFAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x0FFDu; break;
        case 0x0FFDu:
            vm->cpu.ip = 0x0FFDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1000u; break;
        case 0x1000u:
            vm->cpu.ip = 0x1000u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1003u; break;
        case 0x1003u:
            vm->cpu.ip = 0x1003u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x1007u; break;
        case 0x1007u:
            vm->cpu.ip = 0x1007u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1009u; break;
        case 0x1009u:
            vm->cpu.ip = 0x1009u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x100Bu; break;
        case 0x100Bu:
            vm->cpu.ip = 0x100Bu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x100Du; break;
        case 0x100Du:
            vm->cpu.ip = 0x100Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x1010u; break;
        case 0x1010u:
            vm->cpu.ip = 0x1010u;
            pr_vm_cwd(vm);
            pc = 0x1011u; break;
        case 0x1011u:
            vm->cpu.ip = 0x1011u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x1013u; break;
        case 0x1013u:
            vm->cpu.ip = 0x1013u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x1015u; break;
        case 0x1015u:
            vm->cpu.ip = 0x1015u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1017u; break;
        case 0x1017u:
            vm->cpu.ip = 0x1017u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x1019u; break;
        case 0x1019u:
            vm->cpu.ip = 0x1019u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x101Cu; break;
        case 0x101Cu:
            vm->cpu.ip = 0x101Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x1020u; break;
        case 0x1020u:
            vm->cpu.ip = 0x1020u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1022u; break;
        case 0x1022u:
            vm->cpu.ip = 0x1022u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x1024u; break;
        case 0x1024u:
            vm->cpu.ip = 0x1024u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x1026u; break;
        case 0x1026u:
            vm->cpu.ip = 0x1026u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1029u; break;
        case 0x1029u:
            vm->cpu.ip = 0x1029u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Eu))));
            pc = 0x102Cu; break;
        case 0x102Cu:
            vm->cpu.ip = 0x102Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x102Eu; break;
        case 0x102Eu:
            vm->cpu.ip = 0x102Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x1037u : 0x1030u; break;
        case 0x1030u:
            vm->cpu.ip = 0x1030u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1032u; break;
        case 0x1032u:
            vm->cpu.ip = 0x1032u;
            pc = pr_cc_e(&vm->cpu) ? 0x1037u : 0x1034u; break;
        case 0x1034u:
            vm->cpu.ip = 0x1034u;
            pc = 0x1271u; break;
        case 0x1037u:
            vm->cpu.ip = 0x1037u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4A1Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x103Cu; break;
        case 0x103Cu:
            vm->cpu.ip = 0x103Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x10A2u : 0x103Eu; break;
        case 0x103Eu:
            vm->cpu.ip = 0x103Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1041u; break;
        case 0x1041u:
            vm->cpu.ip = 0x1041u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1043u; break;
        case 0x1043u:
            vm->cpu.ip = 0x1043u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint16_t)(vm->cpu.ax));
            pc = 0x1046u; break;
        case 0x1046u:
            vm->cpu.ip = 0x1046u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1049u; break;
        case 0x1049u:
            vm->cpu.ip = 0x1049u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x104Du; break;
        case 0x104Du:
            vm->cpu.ip = 0x104Du;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1050u; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x1053u; break;
        case 0x1053u:
            vm->cpu.ip = 0x1053u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1055u; break;
        case 0x1055u:
            vm->cpu.ip = 0x1055u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x1058u; break;
        case 0x1058u:
            vm->cpu.ip = 0x1058u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x105Bu; break;
        case 0x105Bu:
            vm->cpu.ip = 0x105Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x105Du; break;
        case 0x105Du:
            vm->cpu.ip = 0x105Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1060u; break;
        case 0x1060u:
            vm->cpu.ip = 0x1060u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1063u; break;
        case 0x1063u:
            vm->cpu.ip = 0x1063u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1065u; break;
        case 0x1065u:
            vm->cpu.ip = 0x1065u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1068u; break;
        case 0x1068u:
            vm->cpu.ip = 0x1068u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x106Bu; break;
        case 0x106Bu:
            vm->cpu.ip = 0x106Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x106Du; break;
        case 0x106Du:
            vm->cpu.ip = 0x106Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1070u; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1073u; break;
        case 0x1073u:
            vm->cpu.ip = 0x1073u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1075u; break;
        case 0x1075u:
            vm->cpu.ip = 0x1075u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1078u; break;
        case 0x1078u:
            vm->cpu.ip = 0x1078u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x107Bu; break;
        case 0x107Bu:
            vm->cpu.ip = 0x107Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x107Du; break;
        case 0x107Du:
            vm->cpu.ip = 0x107Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1080u; break;
        case 0x1080u:
            vm->cpu.ip = 0x1080u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1083u; break;
        case 0x1083u:
            vm->cpu.ip = 0x1083u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x1086u; break;
        case 0x1086u:
            vm->cpu.ip = 0x1086u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x1089u; break;
        case 0x1089u:
            vm->cpu.ip = 0x1089u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x108Bu; break;
        case 0x108Bu:
            vm->cpu.ip = 0x108Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x108Eu; break;
        case 0x108Eu:
            vm->cpu.ip = 0x108Eu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x1092u; break;
        case 0x1092u:
            vm->cpu.ip = 0x1092u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u))));
            pc = 0x1095u; break;
        case 0x1095u:
            vm->cpu.ip = 0x1095u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1098u; break;
        case 0x1098u:
            vm->cpu.ip = 0x1098u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x109Bu; break;
        case 0x109Bu:
            vm->cpu.ip = 0x109Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x109Du; break;
        case 0x109Du:
            vm->cpu.ip = 0x109Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x10A0u; break;
        case 0x10A0u:
            vm->cpu.ip = 0x10A0u;
            pc = 0x1114u; break;
        case 0x10A2u:
            vm->cpu.ip = 0x10A2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x10A5u; break;
        case 0x10A5u:
            vm->cpu.ip = 0x10A5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10A7u; break;
        case 0x10A7u:
            vm->cpu.ip = 0x10A7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10A9u; break;
        case 0x10A9u:
            vm->cpu.ip = 0x10A9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint16_t)(vm->cpu.ax));
            pc = 0x10ACu; break;
        case 0x10ACu:
            vm->cpu.ip = 0x10ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x10AFu; break;
        case 0x10AFu:
            vm->cpu.ip = 0x10AFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x10B3u; break;
        case 0x10B3u:
            vm->cpu.ip = 0x10B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x10B6u; break;
        case 0x10B6u:
            vm->cpu.ip = 0x10B6u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x10B9u; break;
        case 0x10B9u:
            vm->cpu.ip = 0x10B9u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10BBu; break;
        case 0x10BBu:
            vm->cpu.ip = 0x10BBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10BDu; break;
        case 0x10BDu:
            vm->cpu.ip = 0x10BDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x10C0u; break;
        case 0x10C0u:
            vm->cpu.ip = 0x10C0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x10C3u; break;
        case 0x10C3u:
            vm->cpu.ip = 0x10C3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10C5u; break;
        case 0x10C5u:
            vm->cpu.ip = 0x10C5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10C7u; break;
        case 0x10C7u:
            vm->cpu.ip = 0x10C7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x10CAu; break;
        case 0x10CAu:
            vm->cpu.ip = 0x10CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x10CDu; break;
        case 0x10CDu:
            vm->cpu.ip = 0x10CDu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10CFu; break;
        case 0x10CFu:
            vm->cpu.ip = 0x10CFu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10D1u; break;
        case 0x10D1u:
            vm->cpu.ip = 0x10D1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x10D4u; break;
        case 0x10D4u:
            vm->cpu.ip = 0x10D4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x10D7u; break;
        case 0x10D7u:
            vm->cpu.ip = 0x10D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10D9u; break;
        case 0x10D9u:
            vm->cpu.ip = 0x10D9u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10DBu; break;
        case 0x10DBu:
            vm->cpu.ip = 0x10DBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x10DEu; break;
        case 0x10DEu:
            vm->cpu.ip = 0x10DEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x10E1u; break;
        case 0x10E1u:
            vm->cpu.ip = 0x10E1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10E3u; break;
        case 0x10E3u:
            vm->cpu.ip = 0x10E3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10E5u; break;
        case 0x10E5u:
            vm->cpu.ip = 0x10E5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x10E8u; break;
        case 0x10E8u:
            vm->cpu.ip = 0x10E8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x10EBu; break;
        case 0x10EBu:
            vm->cpu.ip = 0x10EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10EDu; break;
        case 0x10EDu:
            vm->cpu.ip = 0x10EDu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x10EFu; break;
        case 0x10EFu:
            vm->cpu.ip = 0x10EFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x10F2u; break;
        case 0x10F2u:
            vm->cpu.ip = 0x10F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x10F5u; break;
        case 0x10F5u:
            vm->cpu.ip = 0x10F5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x10FBu; break;
        case 0x10FBu:
            vm->cpu.ip = 0x10FBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x10FDu; break;
        case 0x10FDu:
            vm->cpu.ip = 0x10FDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1100u; break;
        case 0x1100u:
            vm->cpu.ip = 0x1100u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x1104u; break;
        case 0x1104u:
            vm->cpu.ip = 0x1104u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u))));
            pc = 0x1107u; break;
        case 0x1107u:
            vm->cpu.ip = 0x1107u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x110Au; break;
        case 0x110Au:
            vm->cpu.ip = 0x110Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x110Du; break;
        case 0x110Du:
            vm->cpu.ip = 0x110Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x110Fu; break;
        case 0x110Fu:
            vm->cpu.ip = 0x110Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1111u; break;
        case 0x1111u:
            vm->cpu.ip = 0x1111u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1114u; break;
        case 0x1114u:
            vm->cpu.ip = 0x1114u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x1117u; break;
        case 0x1117u:
            vm->cpu.ip = 0x1117u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint16_t)(vm->cpu.ax));
            pc = 0x111Au; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x111Cu; break;
        case 0x111Cu:
            vm->cpu.ip = 0x111Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x111Fu; break;
        case 0x111Fu:
            vm->cpu.ip = 0x111Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x1124u : 0x1121u; break;
        case 0x1121u:
            vm->cpu.ip = 0x1121u;
            pc = 0x126Eu; break;
        case 0x1124u:
            vm->cpu.ip = 0x1124u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1127u; break;
        case 0x1127u:
            vm->cpu.ip = 0x1127u;
            pc = 0x112Cu; break;
        case 0x1129u:
            vm->cpu.ip = 0x1129u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x112Cu; break;
        case 0x112Cu:
            vm->cpu.ip = 0x112Cu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x112Fu; break;
        case 0x112Fu:
            vm->cpu.ip = 0x112Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4A28u), (uint8_t)(0x01u));
            pc = 0x1134u; break;
        case 0x1134u:
            vm->cpu.ip = 0x1134u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1137u; break;
        case 0x1137u:
            vm->cpu.ip = 0x1137u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x113Au; break;
        case 0x113Au:
            vm->cpu.ip = 0x113Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x113Du; break;
        case 0x113Du:
            vm->cpu.ip = 0x113Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1140u; break;
        case 0x1140u:
            vm->cpu.ip = 0x1140u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1143u; break;
        case 0x1143u:
            vm->cpu.ip = 0x1143u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1146u; break;
        case 0x1146u:
            vm->cpu.ip = 0x1146u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1149u; break;
        case 0x1149u:
            vm->cpu.ip = 0x1149u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x114Bu; break;
        case 0x114Bu:
            vm->cpu.ip = 0x114Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x114Fu; break;
        case 0x114Fu:
            vm->cpu.ip = 0x114Fu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1152u; break;
        case 0x1152u:
            vm->cpu.ip = 0x1152u;
            pc = pr_cc_be(&vm->cpu) ? 0x116Cu : 0x1154u; break;
        case 0x1154u:
            vm->cpu.ip = 0x1154u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x1157u; break;
        case 0x1157u:
            vm->cpu.ip = 0x1157u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x115Au; break;
        case 0x115Au:
            vm->cpu.ip = 0x115Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x115Cu; break;
        case 0x115Cu:
            vm->cpu.ip = 0x115Cu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1160u; break;
        case 0x1160u:
            vm->cpu.ip = 0x1160u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1163u; break;
        case 0x1163u:
            vm->cpu.ip = 0x1163u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1166u; break;
        case 0x1166u:
            vm->cpu.ip = 0x1166u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1168u; break;
        case 0x1168u:
            vm->cpu.ip = 0x1168u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u), (uint16_t)(vm->cpu.ax));
            pc = 0x116Cu; break;
        case 0x116Cu:
            vm->cpu.ip = 0x116Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1170u; break;
        case 0x1170u:
            vm->cpu.ip = 0x1170u;
            pc = pr_cc_e(&vm->cpu) ? 0x1197u : 0x1172u; break;
        case 0x1172u:
            vm->cpu.ip = 0x1172u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1175u; break;
        case 0x1175u:
            vm->cpu.ip = 0x1175u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1178u; break;
        case 0x1178u:
            vm->cpu.ip = 0x1178u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x117Au; break;
        case 0x117Au:
            vm->cpu.ip = 0x117Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x117Eu; break;
        case 0x117Eu:
            vm->cpu.ip = 0x117Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x117Fu; break;
        case 0x117Fu:
            vm->cpu.ip = 0x117Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1180u; break;
        case 0x1180u:
            vm->cpu.ip = 0x1180u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x1183u; break;
        case 0x1183u:
            vm->cpu.ip = 0x1183u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4A24u)));
            pc = 0x1187u; break;
        case 0x1187u:
            vm->cpu.ip = 0x1187u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1189u; break;
        case 0x1189u:
            vm->cpu.ip = 0x1189u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x118Du; break;
        case 0x118Du:
            vm->cpu.ip = 0x118Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x118Eu; break;
        case 0x118Eu:
            vm->cpu.ip = 0x118Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x118Fu; break;
        case 0x118Fu:
            vm->cpu.ip = 0x118Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1192u; break;
        case 0x1192u:
            vm->cpu.ip = 0x1192u;
            st = pr_vm_call_far(vm, 0x1197u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1197u:
            vm->cpu.ip = 0x1197u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x119Au; break;
        case 0x119Au:
            vm->cpu.ip = 0x119Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x119Du; break;
        case 0x119Du:
            vm->cpu.ip = 0x119Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x11A1u; break;
        case 0x11A1u:
            vm->cpu.ip = 0x11A1u;
            pc = pr_cc_e(&vm->cpu) ? 0x1202u : 0x11A3u; break;
        case 0x11A3u:
            vm->cpu.ip = 0x11A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x11A6u; break;
        case 0x11A6u:
            vm->cpu.ip = 0x11A6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11A9u; break;
        case 0x11A9u:
            vm->cpu.ip = 0x11A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11ABu; break;
        case 0x11ABu:
            vm->cpu.ip = 0x11ABu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x11AEu; break;
        case 0x11AEu:
            vm->cpu.ip = 0x11AEu;
            pc = pr_cc_g(&vm->cpu) ? 0x1200u : 0x11B0u; break;
        case 0x11B0u:
            vm->cpu.ip = 0x11B0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x70C7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11B3u; break;
        case 0x11B3u:
            vm->cpu.ip = 0x11B3u;
            pc = 0x11B9u; break;
        case 0x11B5u:
            vm->cpu.ip = 0x11B5u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x70C7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x11B9u; break;
        case 0x11B9u:
            vm->cpu.ip = 0x11B9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x11BCu; break;
        case 0x11BCu:
            vm->cpu.ip = 0x11BCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x11BFu; break;
        case 0x11BFu:
            vm->cpu.ip = 0x11BFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x11C1u; break;
        case 0x11C1u:
            vm->cpu.ip = 0x11C1u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x11C5u; break;
        case 0x11C5u:
            vm->cpu.ip = 0x11C5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x11C8u; break;
        case 0x11C8u:
            vm->cpu.ip = 0x11C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x11CBu; break;
        case 0x11CBu:
            vm->cpu.ip = 0x11CBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u)));
            pc = 0x11CFu; break;
        case 0x11CFu:
            vm->cpu.ip = 0x11CFu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x11D1u; break;
        case 0x11D1u:
            vm->cpu.ip = 0x11D1u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x11D4u; break;
        case 0x11D4u:
            vm->cpu.ip = 0x11D4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x11D7u; break;
        case 0x11D7u:
            vm->cpu.ip = 0x11D7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x11DAu; break;
        case 0x11DAu:
            vm->cpu.ip = 0x11DAu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x11DCu; break;
        case 0x11DCu:
            vm->cpu.ip = 0x11DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x11E0u; break;
        case 0x11E0u:
            vm->cpu.ip = 0x11E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu))));
            pc = 0x11E2u; break;
        case 0x11E2u:
            vm->cpu.ip = 0x11E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_cl(&vm->cpu))));
            pc = 0x11E4u; break;
        case 0x11E4u:
            vm->cpu.ip = 0x11E4u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11E6u; break;
        case 0x11E6u:
            vm->cpu.ip = 0x11E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x11E9u; break;
        case 0x11E9u:
            vm->cpu.ip = 0x11E9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x11ECu; break;
        case 0x11ECu:
            vm->cpu.ip = 0x11ECu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x11EEu; break;
        case 0x11EEu:
            vm->cpu.ip = 0x11EEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x11F2u; break;
        case 0x11F2u:
            vm->cpu.ip = 0x11F2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x11F5u; break;
        case 0x11F5u:
            vm->cpu.ip = 0x11F5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x11F8u; break;
        case 0x11F8u:
            vm->cpu.ip = 0x11F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x70C7u))));
            pc = 0x11FBu; break;
        case 0x11FBu:
            vm->cpu.ip = 0x11FBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x11FEu; break;
        case 0x11FEu:
            vm->cpu.ip = 0x11FEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x11B5u : 0x1200u; break;
        case 0x1200u:
            vm->cpu.ip = 0x1200u;
            pc = 0x1232u; break;
        case 0x1202u:
            vm->cpu.ip = 0x1202u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1205u; break;
        case 0x1205u:
            vm->cpu.ip = 0x1205u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1208u; break;
        case 0x1208u:
            vm->cpu.ip = 0x1208u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x120Au; break;
        case 0x120Au:
            vm->cpu.ip = 0x120Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x120Eu; break;
        case 0x120Eu:
            vm->cpu.ip = 0x120Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x120Fu; break;
        case 0x120Fu:
            vm->cpu.ip = 0x120Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1210u; break;
        case 0x1210u:
            vm->cpu.ip = 0x1210u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1213u; break;
        case 0x1213u:
            vm->cpu.ip = 0x1213u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1216u; break;
        case 0x1216u:
            vm->cpu.ip = 0x1216u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1218u; break;
        case 0x1218u:
            vm->cpu.ip = 0x1218u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x121Cu; break;
        case 0x121Cu:
            vm->cpu.ip = 0x121Cu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x121Du; break;
        case 0x121Du:
            vm->cpu.ip = 0x121Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x121Eu; break;
        case 0x121Eu:
            vm->cpu.ip = 0x121Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1221u; break;
        case 0x1221u:
            vm->cpu.ip = 0x1221u;
            st = pr_vm_call_far(vm, 0x1226u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1226u:
            vm->cpu.ip = 0x1226u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1229u; break;
        case 0x1229u:
            vm->cpu.ip = 0x1229u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x122Cu; break;
        case 0x122Cu:
            vm->cpu.ip = 0x122Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x122Fu; break;
        case 0x122Fu:
            vm->cpu.ip = 0x122Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1232u; break;
        case 0x1232u:
            vm->cpu.ip = 0x1232u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1235u; break;
        case 0x1235u:
            vm->cpu.ip = 0x1235u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x1236u; break;
        case 0x1236u:
            vm->cpu.ip = 0x1236u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1239u; break;
        case 0x1239u:
            vm->cpu.ip = 0x1239u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x123Bu; break;
        case 0x123Bu:
            vm->cpu.ip = 0x123Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x123Fu; break;
        case 0x123Fu:
            vm->cpu.ip = 0x123Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x124Eu : 0x1241u; break;
        case 0x1241u:
            vm->cpu.ip = 0x1241u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1244u; break;
        case 0x1244u:
            vm->cpu.ip = 0x1244u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x1245u; break;
        case 0x1245u:
            vm->cpu.ip = 0x1245u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1248u; break;
        case 0x1248u:
            vm->cpu.ip = 0x1248u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x124Au; break;
        case 0x124Au:
            vm->cpu.ip = 0x124Au;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u), (uint16_t)(vm->cpu.ax));
            pc = 0x124Eu; break;
        case 0x124Eu:
            vm->cpu.ip = 0x124Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1251u; break;
        case 0x1251u:
            vm->cpu.ip = 0x1251u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1254u; break;
        case 0x1254u:
            vm->cpu.ip = 0x1254u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1257u; break;
        case 0x1257u:
            vm->cpu.ip = 0x1257u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x125Au; break;
        case 0x125Au:
            vm->cpu.ip = 0x125Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x125Du; break;
        case 0x125Du:
            vm->cpu.ip = 0x125Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1260u; break;
        case 0x1260u:
            vm->cpu.ip = 0x1260u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE3u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1263u; break;
        case 0x1263u:
            vm->cpu.ip = 0x1263u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x1266u; break;
        case 0x1266u:
            vm->cpu.ip = 0x1266u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x1269u; break;
        case 0x1269u:
            vm->cpu.ip = 0x1269u;
            pc = pr_cc_e(&vm->cpu) ? 0x126Eu : 0x126Bu; break;
        case 0x126Bu:
            vm->cpu.ip = 0x126Bu;
            pc = 0x1129u; break;
        case 0x126Eu:
            vm->cpu.ip = 0x126Eu;
            pc = 0x147Eu; break;
        case 0x1271u:
            vm->cpu.ip = 0x1271u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1273u; break;
        case 0x1273u:
            vm->cpu.ip = 0x1273u;
            pc = pr_cc_e(&vm->cpu) ? 0x1278u : 0x1275u; break;
        case 0x1275u:
            vm->cpu.ip = 0x1275u;
            pc = 0x147Eu; break;
        case 0x1278u:
            vm->cpu.ip = 0x1278u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x127Bu; break;
        case 0x127Bu:
            vm->cpu.ip = 0x127Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint16_t)(vm->cpu.ax));
            pc = 0x127Eu; break;
        case 0x127Eu:
            vm->cpu.ip = 0x127Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1281u; break;
        case 0x1281u:
            vm->cpu.ip = 0x1281u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x1285u; break;
        case 0x1285u:
            vm->cpu.ip = 0x1285u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1288u; break;
        case 0x1288u:
            vm->cpu.ip = 0x1288u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x128Bu; break;
        case 0x128Bu:
            vm->cpu.ip = 0x128Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x128Du; break;
        case 0x128Du:
            vm->cpu.ip = 0x128Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x128Fu; break;
        case 0x128Fu:
            vm->cpu.ip = 0x128Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.ax));
            pc = 0x1292u; break;
        case 0x1292u:
            vm->cpu.ip = 0x1292u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1295u; break;
        case 0x1295u:
            vm->cpu.ip = 0x1295u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1297u; break;
        case 0x1297u:
            vm->cpu.ip = 0x1297u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1299u; break;
        case 0x1299u:
            vm->cpu.ip = 0x1299u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x129Cu; break;
        case 0x129Cu:
            vm->cpu.ip = 0x129Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x129Fu; break;
        case 0x129Fu:
            vm->cpu.ip = 0x129Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12A1u; break;
        case 0x12A1u:
            vm->cpu.ip = 0x12A1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12A3u; break;
        case 0x12A3u:
            vm->cpu.ip = 0x12A3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x12A6u; break;
        case 0x12A6u:
            vm->cpu.ip = 0x12A6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x12A9u; break;
        case 0x12A9u:
            vm->cpu.ip = 0x12A9u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12ABu; break;
        case 0x12ABu:
            vm->cpu.ip = 0x12ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12ADu; break;
        case 0x12ADu:
            vm->cpu.ip = 0x12ADu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x12B0u; break;
        case 0x12B0u:
            vm->cpu.ip = 0x12B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x12B3u; break;
        case 0x12B3u:
            vm->cpu.ip = 0x12B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12B5u; break;
        case 0x12B5u:
            vm->cpu.ip = 0x12B5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12B7u; break;
        case 0x12B7u:
            vm->cpu.ip = 0x12B7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x12BAu; break;
        case 0x12BAu:
            vm->cpu.ip = 0x12BAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x12BDu; break;
        case 0x12BDu:
            vm->cpu.ip = 0x12BDu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12BFu; break;
        case 0x12BFu:
            vm->cpu.ip = 0x12BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12C1u; break;
        case 0x12C1u:
            vm->cpu.ip = 0x12C1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x12C4u; break;
        case 0x12C4u:
            vm->cpu.ip = 0x12C4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x12C7u; break;
        case 0x12C7u:
            vm->cpu.ip = 0x12C7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x12CAu; break;
        case 0x12CAu:
            vm->cpu.ip = 0x12CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x12CDu; break;
        case 0x12CDu:
            vm->cpu.ip = 0x12CDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x12CFu; break;
        case 0x12CFu:
            vm->cpu.ip = 0x12CFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x12D2u; break;
        case 0x12D2u:
            vm->cpu.ip = 0x12D2u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u)));
            pc = 0x12D6u; break;
        case 0x12D6u:
            vm->cpu.ip = 0x12D6u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u))));
            pc = 0x12D9u; break;
        case 0x12D9u:
            vm->cpu.ip = 0x12D9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x12DCu; break;
        case 0x12DCu:
            vm->cpu.ip = 0x12DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x12DFu; break;
        case 0x12DFu:
            vm->cpu.ip = 0x12DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12E1u; break;
        case 0x12E1u:
            vm->cpu.ip = 0x12E1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12E3u; break;
        case 0x12E3u:
            vm->cpu.ip = 0x12E3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint16_t)(vm->cpu.ax));
            pc = 0x12E6u; break;
        case 0x12E6u:
            vm->cpu.ip = 0x12E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x12E9u; break;
        case 0x12E9u:
            vm->cpu.ip = 0x12E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12EBu; break;
        case 0x12EBu:
            vm->cpu.ip = 0x12EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12EDu; break;
        case 0x12EDu:
            vm->cpu.ip = 0x12EDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x12F0u; break;
        case 0x12F0u:
            vm->cpu.ip = 0x12F0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x12F3u; break;
        case 0x12F3u:
            vm->cpu.ip = 0x12F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12F5u; break;
        case 0x12F5u:
            vm->cpu.ip = 0x12F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x12F7u; break;
        case 0x12F7u:
            vm->cpu.ip = 0x12F7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x12FAu; break;
        case 0x12FAu:
            vm->cpu.ip = 0x12FAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint8_t)(0x04u));
            pc = 0x12FEu; break;
        case 0x12FEu:
            vm->cpu.ip = 0x12FEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1301u; break;
        case 0x1301u:
            vm->cpu.ip = 0x1301u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1303u; break;
        case 0x1303u:
            vm->cpu.ip = 0x1303u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1305u; break;
        case 0x1305u:
            vm->cpu.ip = 0x1305u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1308u; break;
        case 0x1308u:
            vm->cpu.ip = 0x1308u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x130Bu; break;
        case 0x130Bu:
            vm->cpu.ip = 0x130Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu), (uint16_t)(vm->cpu.ax));
            pc = 0x130Eu; break;
        case 0x130Eu:
            vm->cpu.ip = 0x130Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1310u; break;
        case 0x1310u:
            vm->cpu.ip = 0x1310u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x1313u; break;
        case 0x1313u:
            vm->cpu.ip = 0x1313u;
            pc = pr_cc_be(&vm->cpu) ? 0x1318u : 0x1315u; break;
        case 0x1315u:
            vm->cpu.ip = 0x1315u;
            pc = 0x147Eu; break;
        case 0x1318u:
            vm->cpu.ip = 0x1318u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint16_t)(vm->cpu.ax));
            pc = 0x131Bu; break;
        case 0x131Bu:
            vm->cpu.ip = 0x131Bu;
            pc = 0x1320u; break;
        case 0x131Du:
            vm->cpu.ip = 0x131Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE8u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1320u; break;
        case 0x1320u:
            vm->cpu.ip = 0x1320u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1323u; break;
        case 0x1323u:
            vm->cpu.ip = 0x1323u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4A28u), (uint8_t)(0x01u));
            pc = 0x1328u; break;
        case 0x1328u:
            vm->cpu.ip = 0x1328u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x132Bu; break;
        case 0x132Bu:
            vm->cpu.ip = 0x132Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x132Eu; break;
        case 0x132Eu:
            vm->cpu.ip = 0x132Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1331u; break;
        case 0x1331u:
            vm->cpu.ip = 0x1331u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1334u; break;
        case 0x1334u:
            vm->cpu.ip = 0x1334u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1337u; break;
        case 0x1337u:
            vm->cpu.ip = 0x1337u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x133Au; break;
        case 0x133Au:
            vm->cpu.ip = 0x133Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x133Du; break;
        case 0x133Du:
            vm->cpu.ip = 0x133Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1340u; break;
        case 0x1340u:
            vm->cpu.ip = 0x1340u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1343u; break;
        case 0x1343u:
            vm->cpu.ip = 0x1343u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1345u; break;
        case 0x1345u:
            vm->cpu.ip = 0x1345u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u)));
            pc = 0x1349u; break;
        case 0x1349u:
            vm->cpu.ip = 0x1349u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x134Cu; break;
        case 0x134Cu:
            vm->cpu.ip = 0x134Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x1366u : 0x134Eu; break;
        case 0x134Eu:
            vm->cpu.ip = 0x134Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x1351u; break;
        case 0x1351u:
            vm->cpu.ip = 0x1351u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1354u; break;
        case 0x1354u:
            vm->cpu.ip = 0x1354u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1356u; break;
        case 0x1356u:
            vm->cpu.ip = 0x1356u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4AD0u), (uint16_t)(vm->cpu.ax));
            pc = 0x135Au; break;
        case 0x135Au:
            vm->cpu.ip = 0x135Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x135Du; break;
        case 0x135Du:
            vm->cpu.ip = 0x135Du;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1360u; break;
        case 0x1360u:
            vm->cpu.ip = 0x1360u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1362u; break;
        case 0x1362u:
            vm->cpu.ip = 0x1362u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4C20u), (uint16_t)(vm->cpu.ax));
            pc = 0x1366u; break;
        case 0x1366u:
            vm->cpu.ip = 0x1366u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFDFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x136Au; break;
        case 0x136Au:
            vm->cpu.ip = 0x136Au;
            pc = pr_cc_e(&vm->cpu) ? 0x1391u : 0x136Cu; break;
        case 0x136Cu:
            vm->cpu.ip = 0x136Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x136Fu; break;
        case 0x136Fu:
            vm->cpu.ip = 0x136Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1372u; break;
        case 0x1372u:
            vm->cpu.ip = 0x1372u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1374u; break;
        case 0x1374u:
            vm->cpu.ip = 0x1374u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x1378u; break;
        case 0x1378u:
            vm->cpu.ip = 0x1378u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1379u; break;
        case 0x1379u:
            vm->cpu.ip = 0x1379u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x137Au; break;
        case 0x137Au:
            vm->cpu.ip = 0x137Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x137Du; break;
        case 0x137Du:
            vm->cpu.ip = 0x137Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x4A24u)));
            pc = 0x1381u; break;
        case 0x1381u:
            vm->cpu.ip = 0x1381u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1383u; break;
        case 0x1383u:
            vm->cpu.ip = 0x1383u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x1387u; break;
        case 0x1387u:
            vm->cpu.ip = 0x1387u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1388u; break;
        case 0x1388u:
            vm->cpu.ip = 0x1388u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1389u; break;
        case 0x1389u:
            vm->cpu.ip = 0x1389u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x138Cu; break;
        case 0x138Cu:
            vm->cpu.ip = 0x138Cu;
            st = pr_vm_call_far(vm, 0x1391u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1391u:
            vm->cpu.ip = 0x1391u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1394u; break;
        case 0x1394u:
            vm->cpu.ip = 0x1394u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1397u; break;
        case 0x1397u:
            vm->cpu.ip = 0x1397u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x139Bu; break;
        case 0x139Bu:
            vm->cpu.ip = 0x139Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x140Cu : 0x139Du; break;
        case 0x139Du:
            vm->cpu.ip = 0x139Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x13A0u; break;
        case 0x13A0u:
            vm->cpu.ip = 0x13A0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x13A3u; break;
        case 0x13A3u:
            vm->cpu.ip = 0x13A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x13A5u; break;
        case 0x13A5u:
            vm->cpu.ip = 0x13A5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x13A8u; break;
        case 0x13A8u:
            vm->cpu.ip = 0x13A8u;
            pc = pr_cc_g(&vm->cpu) ? 0x140Au : 0x13AAu; break;
        case 0x13AAu:
            vm->cpu.ip = 0x13AAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x70C7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x13ADu; break;
        case 0x13ADu:
            vm->cpu.ip = 0x13ADu;
            pc = 0x13B3u; break;
        case 0x13AFu:
            vm->cpu.ip = 0x13AFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x70C7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x13B3u; break;
        case 0x13B3u:
            vm->cpu.ip = 0x13B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x13B6u; break;
        case 0x13B6u:
            vm->cpu.ip = 0x13B6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x13B9u; break;
        case 0x13B9u:
            vm->cpu.ip = 0x13B9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x13BBu; break;
        case 0x13BBu:
            vm->cpu.ip = 0x13BBu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x13BFu; break;
        case 0x13BFu:
            vm->cpu.ip = 0x13BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u)));
            pc = 0x13C2u; break;
        case 0x13C2u:
            vm->cpu.ip = 0x13C2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x13C5u; break;
        case 0x13C5u:
            vm->cpu.ip = 0x13C5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u)));
            pc = 0x13C9u; break;
        case 0x13C9u:
            vm->cpu.ip = 0x13C9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x13CBu; break;
        case 0x13CBu:
            vm->cpu.ip = 0x13CBu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x13CEu; break;
        case 0x13CEu:
            vm->cpu.ip = 0x13CEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x13D1u; break;
        case 0x13D1u:
            vm->cpu.ip = 0x13D1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x13D4u; break;
        case 0x13D4u:
            vm->cpu.ip = 0x13D4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x13D6u; break;
        case 0x13D6u:
            vm->cpu.ip = 0x13D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x13DAu; break;
        case 0x13DAu:
            vm->cpu.ip = 0x13DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_cpu_dl(&vm->cpu))));
            pc = 0x13DCu; break;
        case 0x13DCu:
            vm->cpu.ip = 0x13DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_cl(&vm->cpu))));
            pc = 0x13DEu; break;
        case 0x13DEu:
            vm->cpu.ip = 0x13DEu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x13E0u; break;
        case 0x13E0u:
            vm->cpu.ip = 0x13E0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x13E3u; break;
        case 0x13E3u:
            vm->cpu.ip = 0x13E3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x13E6u; break;
        case 0x13E6u:
            vm->cpu.ip = 0x13E6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x13E8u; break;
        case 0x13E8u:
            vm->cpu.ip = 0x13E8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x13ECu; break;
        case 0x13ECu:
            vm->cpu.ip = 0x13ECu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x13EFu; break;
        case 0x13EFu:
            vm->cpu.ip = 0x13EFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE5u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x13F2u; break;
        case 0x13F2u:
            vm->cpu.ip = 0x13F2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x13F6u; break;
        case 0x13F6u:
            vm->cpu.ip = 0x13F6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x13FFu : 0x13F8u; break;
        case 0x13F8u:
            vm->cpu.ip = 0x13F8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE5u), (uint8_t)(0x04u));
            pc = 0x13FCu; break;
        case 0x13FCu:
            vm->cpu.ip = 0x13FCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE6u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x13FFu; break;
        case 0x13FFu:
            vm->cpu.ip = 0x13FFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1402u; break;
        case 0x1402u:
            vm->cpu.ip = 0x1402u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x70C7u))));
            pc = 0x1405u; break;
        case 0x1405u:
            vm->cpu.ip = 0x1405u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDCu)));
            pc = 0x1408u; break;
        case 0x1408u:
            vm->cpu.ip = 0x1408u;
            pc = pr_cc_ne(&vm->cpu) ? 0x13AFu : 0x140Au; break;
        case 0x140Au:
            vm->cpu.ip = 0x140Au;
            pc = 0x143Cu; break;
        case 0x140Cu:
            vm->cpu.ip = 0x140Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x140Fu; break;
        case 0x140Fu:
            vm->cpu.ip = 0x140Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1412u; break;
        case 0x1412u:
            vm->cpu.ip = 0x1412u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1414u; break;
        case 0x1414u:
            vm->cpu.ip = 0x1414u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x1418u; break;
        case 0x1418u:
            vm->cpu.ip = 0x1418u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1419u; break;
        case 0x1419u:
            vm->cpu.ip = 0x1419u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x141Au; break;
        case 0x141Au:
            vm->cpu.ip = 0x141Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x141Du; break;
        case 0x141Du:
            vm->cpu.ip = 0x141Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1420u; break;
        case 0x1420u:
            vm->cpu.ip = 0x1420u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1422u; break;
        case 0x1422u:
            vm->cpu.ip = 0x1422u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0017u));
            pc = 0x1426u; break;
        case 0x1426u:
            vm->cpu.ip = 0x1426u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1427u; break;
        case 0x1427u:
            vm->cpu.ip = 0x1427u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1428u; break;
        case 0x1428u:
            vm->cpu.ip = 0x1428u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x142Bu; break;
        case 0x142Bu:
            vm->cpu.ip = 0x142Bu;
            st = pr_vm_call_far(vm, 0x1430u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1430u:
            vm->cpu.ip = 0x1430u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1433u; break;
        case 0x1433u:
            vm->cpu.ip = 0x1433u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1436u; break;
        case 0x1436u:
            vm->cpu.ip = 0x1436u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1439u; break;
        case 0x1439u:
            vm->cpu.ip = 0x1439u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x143Cu; break;
        case 0x143Cu:
            vm->cpu.ip = 0x143Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x143Fu; break;
        case 0x143Fu:
            vm->cpu.ip = 0x143Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x1440u; break;
        case 0x1440u:
            vm->cpu.ip = 0x1440u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1443u; break;
        case 0x1443u:
            vm->cpu.ip = 0x1443u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1445u; break;
        case 0x1445u:
            vm->cpu.ip = 0x1445u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u)));
            pc = 0x1449u; break;
        case 0x1449u:
            vm->cpu.ip = 0x1449u;
            pc = pr_cc_be(&vm->cpu) ? 0x1458u : 0x144Bu; break;
        case 0x144Bu:
            vm->cpu.ip = 0x144Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x144Eu; break;
        case 0x144Eu:
            vm->cpu.ip = 0x144Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x144Fu; break;
        case 0x144Fu:
            vm->cpu.ip = 0x144Fu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x1452u; break;
        case 0x1452u:
            vm->cpu.ip = 0x1452u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1454u; break;
        case 0x1454u:
            vm->cpu.ip = 0x1454u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x4D70u), (uint16_t)(vm->cpu.ax));
            pc = 0x1458u; break;
        case 0x1458u:
            vm->cpu.ip = 0x1458u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x145Bu; break;
        case 0x145Bu:
            vm->cpu.ip = 0x145Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x145Eu; break;
        case 0x145Eu:
            vm->cpu.ip = 0x145Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x1461u; break;
        case 0x1461u:
            vm->cpu.ip = 0x1461u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1464u; break;
        case 0x1464u:
            vm->cpu.ip = 0x1464u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1467u; break;
        case 0x1467u:
            vm->cpu.ip = 0x1467u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFECu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x146Au; break;
        case 0x146Au:
            vm->cpu.ip = 0x146Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x146Du; break;
        case 0x146Du:
            vm->cpu.ip = 0x146Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1470u; break;
        case 0x1470u:
            vm->cpu.ip = 0x1470u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE3u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1473u; break;
        case 0x1473u:
            vm->cpu.ip = 0x1473u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u)));
            pc = 0x1476u; break;
        case 0x1476u:
            vm->cpu.ip = 0x1476u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFDDu)));
            pc = 0x1479u; break;
        case 0x1479u:
            vm->cpu.ip = 0x1479u;
            pc = pr_cc_e(&vm->cpu) ? 0x147Eu : 0x147Bu; break;
        case 0x147Bu:
            vm->cpu.ip = 0x147Bu;
            pc = 0x131Du; break;
        case 0x147Eu:
            vm->cpu.ip = 0x147Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1480u; break;
        case 0x1480u:
            vm->cpu.ip = 0x1480u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1481u; break;
        case 0x1481u:
            vm->cpu.ip = 0x1481u;
            pr_vm_retf(vm, 0x0010u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0464_0d71(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0464u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0464_0d71(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
