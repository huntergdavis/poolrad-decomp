#include "poolrad/batch15b_vm.h"

/* RES_00BA_0282: canonical_seg=0x00BA entry=0x0282 reachable_end=0x03A0 (286 code B, 286 bound B) */
pr_vm_status pr_vm_body_res_00ba_0282(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0282u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0282u:
            vm->cpu.ip = 0x0282u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0283u; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0285u; break;
        case 0x0285u:
            vm->cpu.ip = 0x0285u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x0288u; break;
        case 0x0288u:
            vm->cpu.ip = 0x0288u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x028Bu; break;
        case 0x028Bu:
            vm->cpu.ip = 0x028Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x028Fu; break;
        case 0x028Fu:
            vm->cpu.ip = 0x028Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0291u; break;
        case 0x0291u:
            vm->cpu.ip = 0x0291u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0293u; break;
        case 0x0293u:
            vm->cpu.ip = 0x0293u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0295u; break;
        case 0x0295u:
            vm->cpu.ip = 0x0295u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0297u; break;
        case 0x0297u:
            vm->cpu.ip = 0x0297u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5588u))));
            pc = 0x029Bu; break;
        case 0x029Bu:
            vm->cpu.ip = 0x029Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x02A2u; break;
        case 0x02A2u:
            vm->cpu.ip = 0x02A2u;
            pc = pr_cc_a(&vm->cpu) ? 0x02A7u : 0x02A4u; break;
        case 0x02A4u:
            vm->cpu.ip = 0x02A4u;
            pc = 0x039Au; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x02AAu; break;
        case 0x02AAu:
            vm->cpu.ip = 0x02AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x02ACu; break;
        case 0x02ACu:
            vm->cpu.ip = 0x02ACu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x02AFu; break;
        case 0x02AFu:
            vm->cpu.ip = 0x02AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x02B2u; break;
        case 0x02B2u:
            vm->cpu.ip = 0x02B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x02B6u; break;
        case 0x02B6u:
            vm->cpu.ip = 0x02B6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02B8u; break;
        case 0x02B8u:
            vm->cpu.ip = 0x02B8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02BAu; break;
        case 0x02BAu:
            vm->cpu.ip = 0x02BAu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x02BCu; break;
        case 0x02BCu:
            vm->cpu.ip = 0x02BCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x02BEu; break;
        case 0x02BEu:
            vm->cpu.ip = 0x02BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5582u))));
            pc = 0x02C2u; break;
        case 0x02C2u:
            vm->cpu.ip = 0x02C2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x02C5u; break;
        case 0x02C5u:
            vm->cpu.ip = 0x02C5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x02C9u; break;
        case 0x02C9u:
            vm->cpu.ip = 0x02C9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x02E6u : 0x02CBu; break;
        case 0x02CBu:
            vm->cpu.ip = 0x02CBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x02CEu; break;
        case 0x02CEu:
            vm->cpu.ip = 0x02CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x02D2u; break;
        case 0x02D2u:
            vm->cpu.ip = 0x02D2u;
            pr_vm_cbw(vm);
            pc = 0x02D3u; break;
        case 0x02D3u:
            vm->cpu.ip = 0x02D3u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x02D5u; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02DAu; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x02DCu; break;
        case 0x02DCu:
            vm->cpu.ip = 0x02DCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x02DFu; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x02E3u; break;
        case 0x02E3u:
            vm->cpu.ip = 0x02E3u;
            pc = 0x039Au; break;
        case 0x02E6u:
            vm->cpu.ip = 0x02E6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x02EAu; break;
        case 0x02EAu:
            vm->cpu.ip = 0x02EAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x034Cu : 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x09u); }
            pc = 0x02F0u; break;
        case 0x02F0u:
            vm->cpu.ip = 0x02F0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0312u : 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x02F5u; break;
        case 0x02F5u:
            vm->cpu.ip = 0x02F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x02F9u; break;
        case 0x02F9u:
            vm->cpu.ip = 0x02F9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x02FCu; break;
        case 0x02FCu:
            vm->cpu.ip = 0x02FCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u)));
            pc = 0x0300u; break;
        case 0x0300u:
            vm->cpu.ip = 0x0300u;
            pc = pr_cc_le(&vm->cpu) ? 0x0310u : 0x0302u; break;
        case 0x0302u:
            vm->cpu.ip = 0x0302u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0305u; break;
        case 0x0305u:
            vm->cpu.ip = 0x0305u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x0309u; break;
        case 0x0309u:
            vm->cpu.ip = 0x0309u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x030Cu; break;
        case 0x030Cu:
            vm->cpu.ip = 0x030Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0310u; break;
        case 0x0310u:
            vm->cpu.ip = 0x0310u;
            pc = 0x032Du; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0315u; break;
        case 0x0315u:
            vm->cpu.ip = 0x0315u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x0319u; break;
        case 0x0319u:
            vm->cpu.ip = 0x0319u;
            pr_vm_cbw(vm);
            pc = 0x031Au; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x031Cu; break;
        case 0x031Cu:
            vm->cpu.ip = 0x031Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x031Fu; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x0323u; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            pr_vm_cbw(vm);
            pc = 0x0324u; break;
        case 0x0324u:
            vm->cpu.ip = 0x0324u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0326u; break;
        case 0x0326u:
            vm->cpu.ip = 0x0326u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0329u; break;
        case 0x0329u:
            vm->cpu.ip = 0x0329u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x032Du; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0330u; break;
        case 0x0330u:
            vm->cpu.ip = 0x0330u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0033u))));
            pc = 0x0334u; break;
        case 0x0334u:
            vm->cpu.ip = 0x0334u;
            pr_vm_cbw(vm);
            pc = 0x0335u; break;
        case 0x0335u:
            vm->cpu.ip = 0x0335u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0337u; break;
        case 0x0337u:
            vm->cpu.ip = 0x0337u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x033Au; break;
        case 0x033Au:
            vm->cpu.ip = 0x033Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0101u))));
            pc = 0x033Fu; break;
        case 0x033Fu:
            vm->cpu.ip = 0x033Fu;
            pr_vm_cbw(vm);
            pc = 0x0340u; break;
        case 0x0340u:
            vm->cpu.ip = 0x0340u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0342u; break;
        case 0x0342u:
            vm->cpu.ip = 0x0342u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x0345u; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0101u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            pc = 0x039Au; break;
        case 0x034Cu:
            vm->cpu.ip = 0x034Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x034Fu; break;
        case 0x034Fu:
            vm->cpu.ip = 0x034Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u))));
            pc = 0x0353u; break;
        case 0x0353u:
            vm->cpu.ip = 0x0353u;
            pr_vm_cbw(vm);
            pc = 0x0354u; break;
        case 0x0354u:
            vm->cpu.ip = 0x0354u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0356u; break;
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0359u; break;
        case 0x0359u:
            vm->cpu.ip = 0x0359u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x035Du; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            pr_vm_cbw(vm);
            pc = 0x035Eu; break;
        case 0x035Eu:
            vm->cpu.ip = 0x035Eu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0360u; break;
        case 0x0360u:
            vm->cpu.ip = 0x0360u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0365u; break;
        case 0x0365u:
            vm->cpu.ip = 0x0365u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0367u; break;
        case 0x0367u:
            vm->cpu.ip = 0x0367u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            pc = pr_cc_le(&vm->cpu) ? 0x039Au : 0x036Bu; break;
        case 0x036Bu:
            vm->cpu.ip = 0x036Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x036Eu; break;
        case 0x036Eu:
            vm->cpu.ip = 0x036Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x0372u; break;
        case 0x0372u:
            vm->cpu.ip = 0x0372u;
            pr_vm_cbw(vm);
            pc = 0x0373u; break;
        case 0x0373u:
            vm->cpu.ip = 0x0373u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0375u; break;
        case 0x0375u:
            vm->cpu.ip = 0x0375u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x037Au; break;
        case 0x037Au:
            vm->cpu.ip = 0x037Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x037Cu; break;
        case 0x037Cu:
            vm->cpu.ip = 0x037Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0383u; break;
        case 0x0383u:
            vm->cpu.ip = 0x0383u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0386u; break;
        case 0x0386u:
            vm->cpu.ip = 0x0386u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            pc = pr_cc_le(&vm->cpu) ? 0x039Au : 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0391u; break;
        case 0x0391u:
            vm->cpu.ip = 0x0391u;
            pc = pr_cc_ne(&vm->cpu) ? 0x039Au : 0x0393u; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0396u; break;
        case 0x0396u:
            vm->cpu.ip = 0x0396u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x039Au; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x039Cu; break;
        case 0x039Cu:
            vm->cpu.ip = 0x039Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            pr_vm_retf(vm, 0x0010u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_0282(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_0282(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
