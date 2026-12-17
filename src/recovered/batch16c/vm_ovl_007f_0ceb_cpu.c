#include "poolrad/batch16c_vm.h"

/* OVL_007F_0CEB: canonical_seg=0x007F entry=0x0CEB reachable_end=0x0F7E (659 code B, 659 bound B) */
pr_vm_status pr_vm_body_ovl_007f_0ceb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0CEBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0CECu; break;
        case 0x0CECu:
            vm->cpu.ip = 0x0CECu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0CEEu; break;
        case 0x0CEEu:
            vm->cpu.ip = 0x0CEEu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x021Au));
            pc = 0x0CF2u; break;
        case 0x0CF2u:
            vm->cpu.ip = 0x0CF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0CF4u; break;
        case 0x0CF4u:
            vm->cpu.ip = 0x0CF4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CF5u; break;
        case 0x0CF5u:
            vm->cpu.ip = 0x0CF5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0CF7u; break;
        case 0x0CF7u:
            vm->cpu.ip = 0x0CF7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CF8u; break;
        case 0x0CF8u:
            vm->cpu.ip = 0x0CF8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0CFAu; break;
        case 0x0CFAu:
            vm->cpu.ip = 0x0CFAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CFBu; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0CFDu; break;
        case 0x0CFDu:
            vm->cpu.ip = 0x0CFDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CFEu; break;
        case 0x0CFEu:
            vm->cpu.ip = 0x0CFEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D00u; break;
        case 0x0D00u:
            vm->cpu.ip = 0x0D00u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D01u; break;
        case 0x0D01u:
            vm->cpu.ip = 0x0D01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0D03u; break;
        case 0x0D03u:
            vm->cpu.ip = 0x0D03u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D04u; break;
        case 0x0D04u:
            vm->cpu.ip = 0x0D04u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE6u));
            pc = 0x0D08u; break;
        case 0x0D08u:
            vm->cpu.ip = 0x0D08u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D09u; break;
        case 0x0D09u:
            vm->cpu.ip = 0x0D09u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D0Au; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            vm->cpu.di = (uint16_t)(0x0CBAu);
            pc = 0x0D0Du; break;
        case 0x0D0Du:
            vm->cpu.ip = 0x0D0Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D0Eu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D0Fu; break;
        case 0x0D0Fu:
            vm->cpu.ip = 0x0D0Fu;
            st = pr_vm_call_far(vm, 0x0D14u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D14u:
            vm->cpu.ip = 0x0D14u;
            st = pr_vm_call_far(vm, 0x0D19u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D19u:
            vm->cpu.ip = 0x0D19u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0D1Bu; break;
        case 0x0D1Bu:
            vm->cpu.ip = 0x0D1Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x0D1Eu; break;
        case 0x0D1Eu:
            vm->cpu.ip = 0x0D1Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEE8u), (uint8_t)(0x01u));
            pc = 0x0D23u; break;
        case 0x0D23u:
            vm->cpu.ip = 0x0D23u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0D25u; break;
        case 0x0D25u:
            vm->cpu.ip = 0x0D25u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D28u; break;
        case 0x0D28u:
            vm->cpu.ip = 0x0D28u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0D2Bu; break;
        case 0x0D2Bu:
            vm->cpu.ip = 0x0D2Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D30u; break;
        case 0x0D30u:
            vm->cpu.ip = 0x0D30u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D33u; break;
        case 0x0D33u:
            vm->cpu.ip = 0x0D33u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x06u));
            pc = 0x0D37u; break;
        case 0x0D37u:
            vm->cpu.ip = 0x0D37u;
            pc = 0x0D3Cu; break;
        case 0x0D39u:
            vm->cpu.ip = 0x0D39u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0D3Cu; break;
        case 0x0D3Cu:
            vm->cpu.ip = 0x0D3Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0D3Fu; break;
        case 0x0D3Fu:
            vm->cpu.ip = 0x0D3Fu;
            pr_vm_cbw(vm);
            pc = 0x0D40u; break;
        case 0x0D40u:
            vm->cpu.ip = 0x0D40u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D42u; break;
        case 0x0D42u:
            vm->cpu.ip = 0x0D42u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0D44u; break;
        case 0x0D44u:
            vm->cpu.ip = 0x0D44u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0D46u; break;
        case 0x0D46u:
            vm->cpu.ip = 0x0D46u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F6u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0D4Bu; break;
        case 0x0D4Bu:
            vm->cpu.ip = 0x0D4Bu;
            pc = pr_cc_g(&vm->cpu) ? 0x0D5Cu : 0x0D4Du; break;
        case 0x0D4Du:
            vm->cpu.ip = 0x0D4Du;
            pc = pr_cc_ge(&vm->cpu) ? 0x0D52u : 0x0D4Fu; break;
        case 0x0D4Fu:
            vm->cpu.ip = 0x0D4Fu;
            pc = 0x0E1Cu; break;
        case 0x0D52u:
            vm->cpu.ip = 0x0D52u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F4u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0D57u; break;
        case 0x0D57u:
            vm->cpu.ip = 0x0D57u;
            pc = pr_cc_a(&vm->cpu) ? 0x0D5Cu : 0x0D59u; break;
        case 0x0D59u:
            vm->cpu.ip = 0x0D59u;
            pc = 0x0E1Cu; break;
        case 0x0D5Cu:
            vm->cpu.ip = 0x0D5Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0D5Fu; break;
        case 0x0D5Fu:
            vm->cpu.ip = 0x0D5Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0D62u; break;
        case 0x0D62u:
            vm->cpu.ip = 0x0D62u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0D65u; break;
        case 0x0D65u:
            vm->cpu.ip = 0x0D65u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D85u : 0x0D67u; break;
        case 0x0D67u:
            vm->cpu.ip = 0x0D67u;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x0D6Au; break;
        case 0x0D6Au:
            vm->cpu.ip = 0x0D6Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D6Bu; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            st = pr_vm_call_far(vm, 0x0D70u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D70u:
            vm->cpu.ip = 0x0D70u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D73u; break;
        case 0x0D73u:
            vm->cpu.ip = 0x0D73u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0D76u; break;
        case 0x0D76u:
            vm->cpu.ip = 0x0D76u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0D79u; break;
        case 0x0D79u:
            vm->cpu.ip = 0x0D79u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0D7Fu; break;
        case 0x0D7Fu:
            vm->cpu.ip = 0x0D7Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x0D83u; break;
        case 0x0D83u:
            vm->cpu.ip = 0x0D83u;
            pc = 0x0DB1u; break;
        case 0x0D85u:
            vm->cpu.ip = 0x0D85u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0D88u; break;
        case 0x0D88u:
            vm->cpu.ip = 0x0D88u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0D8Bu; break;
        case 0x0D8Bu:
            vm->cpu.ip = 0x0D8Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D8Eu; break;
        case 0x0D8Eu:
            vm->cpu.ip = 0x0D8Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0D91u; break;
        case 0x0D91u:
            vm->cpu.ip = 0x0D91u;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x0D94u; break;
        case 0x0D94u:
            vm->cpu.ip = 0x0D94u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D95u; break;
        case 0x0D95u:
            vm->cpu.ip = 0x0D95u;
            st = pr_vm_call_far(vm, 0x0D9Au, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0D9Du; break;
        case 0x0D9Du:
            vm->cpu.ip = 0x0D9Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0DA0u; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0DA3u; break;
        case 0x0DA3u:
            vm->cpu.ip = 0x0DA3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0DA6u; break;
        case 0x0DA6u:
            vm->cpu.ip = 0x0DA6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0DA9u; break;
        case 0x0DA9u:
            vm->cpu.ip = 0x0DA9u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0DADu; break;
        case 0x0DADu:
            vm->cpu.ip = 0x0DADu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x0DB1u; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DB4u; break;
        case 0x0DB4u:
            vm->cpu.ip = 0x0DB4u;
            pr_vm_cbw(vm);
            pc = 0x0DB5u; break;
        case 0x0DB5u:
            vm->cpu.ip = 0x0DB5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0DB7u; break;
        case 0x0DB7u:
            vm->cpu.ip = 0x0DB7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0DBBu; break;
        case 0x0DBBu:
            vm->cpu.ip = 0x0DBBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x67F6u)));
            pc = 0x0DBFu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x67F4u)));
            pc = 0x0DC3u; break;
        case 0x0DC3u:
            vm->cpu.ip = 0x0DC3u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0DC5u; break;
        case 0x0DC5u:
            vm->cpu.ip = 0x0DC5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0DCAu; break;
        case 0x0DCAu:
            vm->cpu.ip = 0x0DCAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DCBu; break;
        case 0x0DCBu:
            vm->cpu.ip = 0x0DCBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DCCu; break;
        case 0x0DCCu:
            vm->cpu.ip = 0x0DCCu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0DCFu; break;
        case 0x0DCFu:
            vm->cpu.ip = 0x0DCFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DD0u; break;
        case 0x0DD0u:
            vm->cpu.ip = 0x0DD0u;
            st = pr_vm_call_far(vm, 0x0DD5u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DD5u:
            vm->cpu.ip = 0x0DD5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDE7u));
            pc = 0x0DD9u; break;
        case 0x0DD9u:
            vm->cpu.ip = 0x0DD9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0DDAu; break;
        case 0x0DDAu:
            vm->cpu.ip = 0x0DDAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DDBu; break;
        case 0x0DDBu:
            vm->cpu.ip = 0x0DDBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0DDEu; break;
        case 0x0DDEu:
            vm->cpu.ip = 0x0DDEu;
            pr_vm_cbw(vm);
            pc = 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            vm->cpu.dx = (uint16_t)(0x000Bu);
            pc = 0x0DE2u; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0DE4u; break;
        case 0x0DE4u:
            vm->cpu.ip = 0x0DE4u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0DE6u; break;
        case 0x0DE6u:
            vm->cpu.ip = 0x0DE6u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0FFAu));
            pc = 0x0DEAu; break;
        case 0x0DEAu:
            vm->cpu.ip = 0x0DEAu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0DEBu; break;
        case 0x0DEBu:
            vm->cpu.ip = 0x0DEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DECu; break;
        case 0x0DECu:
            vm->cpu.ip = 0x0DECu;
            st = pr_vm_call_far(vm, 0x0DF1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DF1u:
            vm->cpu.ip = 0x0DF1u;
            vm->cpu.di = (uint16_t)(0x0CBBu);
            pc = 0x0DF4u; break;
        case 0x0DF4u:
            vm->cpu.ip = 0x0DF4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DF5u; break;
        case 0x0DF5u:
            vm->cpu.ip = 0x0DF5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0DF6u; break;
        case 0x0DF6u:
            vm->cpu.ip = 0x0DF6u;
            st = pr_vm_call_far(vm, 0x0DFBu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DFBu:
            vm->cpu.ip = 0x0DFBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0DFFu; break;
        case 0x0DFFu:
            vm->cpu.ip = 0x0DFFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E01u; break;
        case 0x0E01u:
            vm->cpu.ip = 0x0E01u;
            st = pr_vm_call_far(vm, 0x0E06u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E06u:
            vm->cpu.ip = 0x0E06u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0E09u; break;
        case 0x0E09u:
            vm->cpu.ip = 0x0E09u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0E0Au; break;
        case 0x0E0Au:
            vm->cpu.ip = 0x0E0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E0Bu; break;
        case 0x0E0Bu:
            vm->cpu.ip = 0x0E0Bu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0E0Eu; break;
        case 0x0E0Eu:
            vm->cpu.ip = 0x0E0Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E0Fu; break;
        case 0x0E0Fu:
            vm->cpu.ip = 0x0E0Fu;
            st = pr_vm_call_far(vm, 0x0E14u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E14u:
            vm->cpu.ip = 0x0E14u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0E17u; break;
        case 0x0E17u:
            vm->cpu.ip = 0x0E17u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x00u));
            pc = 0x0E1Cu; break;
        case 0x0E1Cu:
            vm->cpu.ip = 0x0E1Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E20u; break;
        case 0x0E20u:
            vm->cpu.ip = 0x0E20u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E25u : 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            pc = 0x0D39u; break;
        case 0x0E25u:
            vm->cpu.ip = 0x0E25u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0E28u; break;
        case 0x0E28u:
            vm->cpu.ip = 0x0E28u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0E2Bu; break;
        case 0x0E2Bu:
            vm->cpu.ip = 0x0E2Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E2Eu; break;
        case 0x0E2Eu:
            vm->cpu.ip = 0x0E2Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0E31u; break;
        case 0x0E31u:
            vm->cpu.ip = 0x0E31u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0E34u; break;
        case 0x0E34u:
            vm->cpu.ip = 0x0E34u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0E37u; break;
        case 0x0E37u:
            vm->cpu.ip = 0x0E37u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x0E3Au; break;
        case 0x0E3Au:
            vm->cpu.ip = 0x0E3Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x0E3Du; break;
        case 0x0E3Du:
            vm->cpu.ip = 0x0E3Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED3u));
            pc = 0x0E41u; break;
        case 0x0E41u:
            vm->cpu.ip = 0x0E41u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E42u; break;
        case 0x0E42u:
            vm->cpu.ip = 0x0E42u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E43u; break;
        case 0x0E43u:
            vm->cpu.ip = 0x0E43u;
            vm->cpu.di = (uint16_t)(0x0CBDu);
            pc = 0x0E46u; break;
        case 0x0E46u:
            vm->cpu.ip = 0x0E46u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E47u; break;
        case 0x0E47u:
            vm->cpu.ip = 0x0E47u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E48u; break;
        case 0x0E48u:
            vm->cpu.ip = 0x0E48u;
            st = pr_vm_call_far(vm, 0x0E4Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E4Du:
            vm->cpu.ip = 0x0E4Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED2u));
            pc = 0x0E51u; break;
        case 0x0E51u:
            vm->cpu.ip = 0x0E51u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E52u; break;
        case 0x0E52u:
            vm->cpu.ip = 0x0E52u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E53u; break;
        case 0x0E53u:
            vm->cpu.ip = 0x0E53u;
            vm->cpu.di = (uint16_t)(0x0CBAu);
            pc = 0x0E56u; break;
        case 0x0E56u:
            vm->cpu.ip = 0x0E56u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0E57u; break;
        case 0x0E57u:
            vm->cpu.ip = 0x0E57u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E58u; break;
        case 0x0E58u:
            vm->cpu.ip = 0x0E58u;
            st = pr_vm_call_far(vm, 0x0E5Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E5Du:
            vm->cpu.ip = 0x0E5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0E5Fu; break;
        case 0x0E5Fu:
            vm->cpu.ip = 0x0E5Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E60u; break;
        case 0x0E60u:
            vm->cpu.ip = 0x0E60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0E62u; break;
        case 0x0E62u:
            vm->cpu.ip = 0x0E62u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E63u; break;
        case 0x0E63u:
            vm->cpu.ip = 0x0E63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0E65u; break;
        case 0x0E65u:
            vm->cpu.ip = 0x0E65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E66u; break;
        case 0x0E66u:
            vm->cpu.ip = 0x0E66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0E68u; break;
        case 0x0E68u:
            vm->cpu.ip = 0x0E68u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E69u; break;
        case 0x0E69u:
            vm->cpu.ip = 0x0E69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0E6Bu; break;
        case 0x0E6Bu:
            vm->cpu.ip = 0x0E6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E6Cu; break;
        case 0x0E6Cu:
            vm->cpu.ip = 0x0E6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0E6Eu; break;
        case 0x0E6Eu:
            vm->cpu.ip = 0x0E6Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E6Fu; break;
        case 0x0E6Fu:
            vm->cpu.ip = 0x0E6Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0E71u; break;
        case 0x0E71u:
            vm->cpu.ip = 0x0E71u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E72u; break;
        case 0x0E72u:
            vm->cpu.ip = 0x0E72u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0E75u; break;
        case 0x0E75u:
            vm->cpu.ip = 0x0E75u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0E78u; break;
        case 0x0E78u:
            vm->cpu.ip = 0x0E78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0E7Au; break;
        case 0x0E7Au:
            vm->cpu.ip = 0x0E7Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0E7Bu; break;
        case 0x0E7Bu:
            vm->cpu.ip = 0x0E7Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE8u));
            pc = 0x0E7Fu; break;
        case 0x0E7Fu:
            vm->cpu.ip = 0x0E7Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E80u; break;
        case 0x0E80u:
            vm->cpu.ip = 0x0E80u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E81u; break;
        case 0x0E81u:
            vm->cpu.ip = 0x0E81u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFECu));
            pc = 0x0E84u; break;
        case 0x0E84u:
            vm->cpu.ip = 0x0E84u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E85u; break;
        case 0x0E85u:
            vm->cpu.ip = 0x0E85u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E86u; break;
        case 0x0E86u:
            vm->cpu.ip = 0x0E86u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x0E89u; break;
        case 0x0E89u:
            vm->cpu.ip = 0x0E89u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0E8Au; break;
        case 0x0E8Au:
            vm->cpu.ip = 0x0E8Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0E8Bu; break;
        case 0x0E8Bu:
            vm->cpu.ip = 0x0E8Bu;
            st = pr_vm_call_far(vm, 0x0E90u, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0E90u:
            vm->cpu.ip = 0x0E90u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEE7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E94u; break;
        case 0x0E94u:
            vm->cpu.ip = 0x0E94u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0E97u; break;
        case 0x0E97u:
            vm->cpu.ip = 0x0E97u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x0E9Au; break;
        case 0x0E9Au:
            vm->cpu.ip = 0x0E9Au;
            pc = pr_cc_e(&vm->cpu) ? 0x0EA3u : 0x0E9Cu; break;
        case 0x0E9Cu:
            vm->cpu.ip = 0x0E9Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEE7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0EA1u; break;
        case 0x0EA1u:
            vm->cpu.ip = 0x0EA1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0EABu : 0x0EA3u; break;
        case 0x0EA3u:
            vm->cpu.ip = 0x0EA3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEE9u), (uint8_t)(0x01u));
            pc = 0x0EA8u; break;
        case 0x0EA8u:
            vm->cpu.ip = 0x0EA8u;
            pc = 0x0F70u; break;
        case 0x0EABu:
            vm->cpu.ip = 0x0EABu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEE9u), (uint8_t)(0x00u));
            pc = 0x0EB0u; break;
        case 0x0EB0u:
            vm->cpu.ip = 0x0EB0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0EB3u; break;
        case 0x0EB3u:
            vm->cpu.ip = 0x0EB3u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0EB4u; break;
        case 0x0EB4u:
            vm->cpu.ip = 0x0EB4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EB5u; break;
        case 0x0EB5u:
            vm->cpu.ip = 0x0EB5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0EB9u; break;
        case 0x0EB9u:
            vm->cpu.ip = 0x0EB9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EBAu; break;
        case 0x0EBAu:
            vm->cpu.ip = 0x0EBAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EBBu; break;
        case 0x0EBBu:
            vm->cpu.ip = 0x0EBBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EBCu; break;
        case 0x0EBCu:
            vm->cpu.ip = 0x0EBCu;
            st = pr_vm_call_near(vm, 0x0EBFu, 0x0B93u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EBFu:
            vm->cpu.ip = 0x0EBFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0EC2u; break;
        case 0x0EC2u:
            vm->cpu.ip = 0x0EC2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDE7u));
            pc = 0x0EC6u; break;
        case 0x0EC6u:
            vm->cpu.ip = 0x0EC6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EC7u; break;
        case 0x0EC7u:
            vm->cpu.ip = 0x0EC7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EC8u; break;
        case 0x0EC8u:
            vm->cpu.ip = 0x0EC8u;
            vm->cpu.di = (uint16_t)(0x0CD1u);
            pc = 0x0ECBu; break;
        case 0x0ECBu:
            vm->cpu.ip = 0x0ECBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0ECCu; break;
        case 0x0ECCu:
            vm->cpu.ip = 0x0ECCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0ECDu; break;
        case 0x0ECDu:
            vm->cpu.ip = 0x0ECDu;
            st = pr_vm_call_far(vm, 0x0ED2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ED2u:
            vm->cpu.ip = 0x0ED2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0ED6u; break;
        case 0x0ED6u:
            vm->cpu.ip = 0x0ED6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0ED7u; break;
        case 0x0ED7u:
            vm->cpu.ip = 0x0ED7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0ED8u; break;
        case 0x0ED8u:
            vm->cpu.ip = 0x0ED8u;
            st = pr_vm_call_far(vm, 0x0EDDu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EDDu:
            vm->cpu.ip = 0x0EDDu;
            vm->cpu.di = (uint16_t)(0x0CDBu);
            pc = 0x0EE0u; break;
        case 0x0EE0u:
            vm->cpu.ip = 0x0EE0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0EE1u; break;
        case 0x0EE1u:
            vm->cpu.ip = 0x0EE1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EE2u; break;
        case 0x0EE2u:
            vm->cpu.ip = 0x0EE2u;
            st = pr_vm_call_far(vm, 0x0EE7u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EE7u:
            vm->cpu.ip = 0x0EE7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0EEBu; break;
        case 0x0EEBu:
            vm->cpu.ip = 0x0EEBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0EECu; break;
        case 0x0EECu:
            vm->cpu.ip = 0x0EECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0EEDu; break;
        case 0x0EEDu:
            vm->cpu.ip = 0x0EEDu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0EF0u; break;
        case 0x0EF0u:
            vm->cpu.ip = 0x0EF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0EF1u; break;
        case 0x0EF1u:
            vm->cpu.ip = 0x0EF1u;
            st = pr_vm_call_far(vm, 0x0EF6u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0EF6u:
            vm->cpu.ip = 0x0EF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0EF9u; break;
        case 0x0EF9u:
            vm->cpu.ip = 0x0EF9u;
            pr_vm_cbw(vm);
            pc = 0x0EFAu; break;
        case 0x0EFAu:
            vm->cpu.ip = 0x0EFAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0EFCu; break;
        case 0x0EFCu:
            vm->cpu.ip = 0x0EFCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0EFEu; break;
        case 0x0EFEu:
            vm->cpu.ip = 0x0EFEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0F00u; break;
        case 0x0F00u:
            vm->cpu.ip = 0x0F00u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x67F4u)));
            pc = 0x0F04u; break;
        case 0x0F04u:
            vm->cpu.ip = 0x0F04u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0F08u; break;
        case 0x0F08u:
            vm->cpu.ip = 0x0F08u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F09u; break;
        case 0x0F09u:
            vm->cpu.ip = 0x0F09u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F0Au; break;
        case 0x0F0Au:
            vm->cpu.ip = 0x0F0Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0F0Cu; break;
        case 0x0F0Cu:
            vm->cpu.ip = 0x0F0Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F0Du; break;
        case 0x0F0Du:
            vm->cpu.ip = 0x0F0Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F0Eu; break;
        case 0x0F0Eu:
            vm->cpu.ip = 0x0F0Eu;
            st = pr_vm_call_near(vm, 0x0F11u, 0x0294u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F11u:
            vm->cpu.ip = 0x0F11u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEEAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0F15u; break;
        case 0x0F15u:
            vm->cpu.ip = 0x0F15u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0F19u; break;
        case 0x0F19u:
            vm->cpu.ip = 0x0F19u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0F1Du; break;
        case 0x0F1Du:
            vm->cpu.ip = 0x0F1Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEEAu)));
            pc = 0x0F21u; break;
        case 0x0F21u:
            vm->cpu.ip = 0x0F21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0F24u; break;
        case 0x0F24u:
            vm->cpu.ip = 0x0F24u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0F25u; break;
        case 0x0F25u:
            vm->cpu.ip = 0x0F25u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0F26u; break;
        case 0x0F26u:
            vm->cpu.ip = 0x0F26u;
            st = pr_vm_call_near(vm, 0x0F29u, 0x0A88u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F29u:
            vm->cpu.ip = 0x0F29u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x0F2Cu; break;
        case 0x0F2Cu:
            vm->cpu.ip = 0x0F2Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0F2Du; break;
        case 0x0F2Du:
            vm->cpu.ip = 0x0F2Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0F2Eu; break;
        case 0x0F2Eu:
            vm->cpu.ip = 0x0F2Eu;
            st = pr_vm_call_far(vm, 0x0F33u, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0F33u:
            vm->cpu.ip = 0x0F33u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DC0u), (uint8_t)(0x00u));
            pc = 0x0F38u; break;
        case 0x0F38u:
            vm->cpu.ip = 0x0F38u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEE9u), (uint8_t)(0x01u));
            pc = 0x0F3Du; break;
        case 0x0F3Du:
            vm->cpu.ip = 0x0F3Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0F41u; break;
        case 0x0F41u:
            vm->cpu.ip = 0x0F41u;
            pc = 0x0F46u; break;
        case 0x0F43u:
            vm->cpu.ip = 0x0F43u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0F46u; break;
        case 0x0F46u:
            vm->cpu.ip = 0x0F46u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0F49u; break;
        case 0x0F49u:
            vm->cpu.ip = 0x0F49u;
            pr_vm_cbw(vm);
            pc = 0x0F4Au; break;
        case 0x0F4Au:
            vm->cpu.ip = 0x0F4Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0F4Cu; break;
        case 0x0F4Cu:
            vm->cpu.ip = 0x0F4Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0F4Eu; break;
        case 0x0F4Eu:
            vm->cpu.ip = 0x0F4Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0F50u; break;
        case 0x0F50u:
            vm->cpu.ip = 0x0F50u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F6u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0F55u; break;
        case 0x0F55u:
            vm->cpu.ip = 0x0F55u;
            pc = pr_cc_g(&vm->cpu) ? 0x0F60u : 0x0F57u; break;
        case 0x0F57u:
            vm->cpu.ip = 0x0F57u;
            pc = pr_cc_l(&vm->cpu) ? 0x0F6Au : 0x0F59u; break;
        case 0x0F59u:
            vm->cpu.ip = 0x0F59u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F4u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0F5Eu; break;
        case 0x0F5Eu:
            vm->cpu.ip = 0x0F5Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x0F6Au : 0x0F60u; break;
        case 0x0F60u:
            vm->cpu.ip = 0x0F60u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DC0u), (uint8_t)(0x01u));
            pc = 0x0F65u; break;
        case 0x0F65u:
            vm->cpu.ip = 0x0F65u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEE9u), (uint8_t)(0x00u));
            pc = 0x0F6Au; break;
        case 0x0F6Au:
            vm->cpu.ip = 0x0F6Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0F6Eu; break;
        case 0x0F6Eu:
            vm->cpu.ip = 0x0F6Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F43u : 0x0F70u; break;
        case 0x0F70u:
            vm->cpu.ip = 0x0F70u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEE9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0F75u; break;
        case 0x0F75u:
            vm->cpu.ip = 0x0F75u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0F7Au : 0x0F77u; break;
        case 0x0F77u:
            vm->cpu.ip = 0x0F77u;
            pc = 0x0D1Eu; break;
        case 0x0F7Au:
            vm->cpu.ip = 0x0F7Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0F7Cu; break;
        case 0x0F7Cu:
            vm->cpu.ip = 0x0F7Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0F7Du; break;
        case 0x0F7Du:
            vm->cpu.ip = 0x0F7Du;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007f_0ceb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x007Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_007f_0ceb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
