#include "poolrad/batch16c_vm.h"

/* OVL_0077_1CEE: canonical_seg=0x0077 entry=0x1CEE reachable_end=0x1EC8 (474 code B, 612 bound B) */
pr_vm_status pr_vm_body_ovl_0077_1cee(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1CEEu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1CEEu:
            vm->cpu.ip = 0x1CEEu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1CEFu; break;
        case 0x1CEFu:
            vm->cpu.ip = 0x1CEFu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1CF1u; break;
        case 0x1CF1u:
            vm->cpu.ip = 0x1CF1u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0208u));
            pc = 0x1CF5u; break;
        case 0x1CF5u:
            vm->cpu.ip = 0x1CF5u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1CF7u; break;
        case 0x1CF7u:
            vm->cpu.ip = 0x1CF7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1CFAu; break;
        case 0x1CFAu:
            vm->cpu.ip = 0x1CFAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1CFDu; break;
        case 0x1CFDu:
            vm->cpu.ip = 0x1CFDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Au);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1D02u; break;
        case 0x1D02u:
            vm->cpu.ip = 0x1D02u;
            pc = pr_cc_be(&vm->cpu) ? 0x1D10u : 0x1D04u; break;
        case 0x1D04u:
            vm->cpu.ip = 0x1D04u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1D07u; break;
        case 0x1D07u:
            vm->cpu.ip = 0x1D07u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Au)));
            pc = 0x1D0Bu; break;
        case 0x1D0Bu:
            vm->cpu.ip = 0x1D0Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1D0Du; break;
        case 0x1D0Du:
            vm->cpu.ip = 0x1D0Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1D10u; break;
        case 0x1D10u:
            vm->cpu.ip = 0x1D10u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1D13u; break;
        case 0x1D13u:
            vm->cpu.ip = 0x1D13u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0039u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1D18u; break;
        case 0x1D18u:
            vm->cpu.ip = 0x1D18u;
            pc = pr_cc_be(&vm->cpu) ? 0x1D55u : 0x1D1Au; break;
        case 0x1D1Au:
            vm->cpu.ip = 0x1D1Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1D1Du; break;
        case 0x1D1Du:
            vm->cpu.ip = 0x1D1Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x49u); }
            pc = 0x1D22u; break;
        case 0x1D22u:
            vm->cpu.ip = 0x1D22u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D2Eu : 0x1D24u; break;
        case 0x1D24u:
            vm->cpu.ip = 0x1D24u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1D27u; break;
        case 0x1D27u:
            vm->cpu.ip = 0x1D27u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Cu); }
            pc = 0x1D2Cu; break;
        case 0x1D2Cu:
            vm->cpu.ip = 0x1D2Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x1D46u : 0x1D2Eu; break;
        case 0x1D2Eu:
            vm->cpu.ip = 0x1D2Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1D31u; break;
        case 0x1D31u:
            vm->cpu.ip = 0x1D31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0039u))));
            pc = 0x1D35u; break;
        case 0x1D35u:
            vm->cpu.ip = 0x1D35u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D37u; break;
        case 0x1D37u:
            vm->cpu.ip = 0x1D37u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D3Au; break;
        case 0x1D3Au:
            vm->cpu.ip = 0x1D3Au;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1D3Cu; break;
        case 0x1D3Cu:
            vm->cpu.ip = 0x1D3Cu;
            vm->cpu.cx = (uint16_t)(0x0014u);
            pc = 0x1D3Fu; break;
        case 0x1D3Fu:
            vm->cpu.ip = 0x1D3Fu;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1D41u; break;
        case 0x1D41u:
            vm->cpu.ip = 0x1D41u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1D44u; break;
        case 0x1D44u:
            vm->cpu.ip = 0x1D44u;
            pc = 0x1D55u; break;
        case 0x1D46u:
            vm->cpu.ip = 0x1D46u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1D49u; break;
        case 0x1D49u:
            vm->cpu.ip = 0x1D49u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0039u))));
            pc = 0x1D4Du; break;
        case 0x1D4Du:
            vm->cpu.ip = 0x1D4Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1D4Fu; break;
        case 0x1D4Fu:
            vm->cpu.ip = 0x1D4Fu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D52u; break;
        case 0x1D52u:
            vm->cpu.ip = 0x1D52u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1D55u; break;
        case 0x1D55u:
            vm->cpu.ip = 0x1D55u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4718u)));
            pc = 0x1D59u; break;
        case 0x1D59u:
            vm->cpu.ip = 0x1D59u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4716u)));
            pc = 0x1D5Du; break;
        case 0x1D5Du:
            vm->cpu.ip = 0x1D5Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1D60u; break;
        case 0x1D60u:
            vm->cpu.ip = 0x1D60u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1D63u; break;
        case 0x1D63u:
            vm->cpu.ip = 0x1D63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D65u; break;
        case 0x1D65u:
            vm->cpu.ip = 0x1D65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D66u; break;
        case 0x1D66u:
            vm->cpu.ip = 0x1D66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D68u; break;
        case 0x1D68u:
            vm->cpu.ip = 0x1D68u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D69u; break;
        case 0x1D69u:
            vm->cpu.ip = 0x1D69u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D6Bu; break;
        case 0x1D6Bu:
            vm->cpu.ip = 0x1D6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D6Cu; break;
        case 0x1D6Cu:
            vm->cpu.ip = 0x1D6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D6Eu; break;
        case 0x1D6Eu:
            vm->cpu.ip = 0x1D6Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D6Fu; break;
        case 0x1D6Fu:
            vm->cpu.ip = 0x1D6Fu;
            st = pr_vm_call_far(vm, 0x1D74u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D74u:
            vm->cpu.ip = 0x1D74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1D76u; break;
        case 0x1D76u:
            vm->cpu.ip = 0x1D76u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D77u; break;
        case 0x1D77u:
            vm->cpu.ip = 0x1D77u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x1D79u; break;
        case 0x1D79u:
            vm->cpu.ip = 0x1D79u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D7Au; break;
        case 0x1D7Au:
            vm->cpu.ip = 0x1D7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1D7Cu; break;
        case 0x1D7Cu:
            vm->cpu.ip = 0x1D7Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D7Du; break;
        case 0x1D7Du:
            vm->cpu.ip = 0x1D7Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1D7Fu; break;
        case 0x1D7Fu:
            vm->cpu.ip = 0x1D7Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D80u; break;
        case 0x1D80u:
            vm->cpu.ip = 0x1D80u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x1D82u; break;
        case 0x1D82u:
            vm->cpu.ip = 0x1D82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D83u; break;
        case 0x1D83u:
            vm->cpu.ip = 0x1D83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1D85u; break;
        case 0x1D85u:
            vm->cpu.ip = 0x1D85u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D86u; break;
        case 0x1D86u:
            vm->cpu.ip = 0x1D86u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF8u));
            pc = 0x1D8Au; break;
        case 0x1D8Au:
            vm->cpu.ip = 0x1D8Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D8Bu; break;
        case 0x1D8Bu:
            vm->cpu.ip = 0x1D8Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D8Cu; break;
        case 0x1D8Cu:
            vm->cpu.ip = 0x1D8Cu;
            vm->cpu.di = (uint16_t)(0x1C8Bu);
            pc = 0x1D8Fu; break;
        case 0x1D8Fu:
            vm->cpu.ip = 0x1D8Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D90u; break;
        case 0x1D90u:
            vm->cpu.ip = 0x1D90u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D91u; break;
        case 0x1D91u:
            vm->cpu.ip = 0x1D91u;
            st = pr_vm_call_far(vm, 0x1D96u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D96u:
            vm->cpu.ip = 0x1D96u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF8u));
            pc = 0x1D9Au; break;
        case 0x1D9Au:
            vm->cpu.ip = 0x1D9Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D9Bu; break;
        case 0x1D9Bu:
            vm->cpu.ip = 0x1D9Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D9Cu; break;
        case 0x1D9Cu:
            vm->cpu.ip = 0x1D9Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1D9Fu; break;
        case 0x1D9Fu:
            vm->cpu.ip = 0x1D9Fu;
            st = pr_vm_call_far(vm, 0x1DA4u, 0x00BAu, 0x1073u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DA4u:
            vm->cpu.ip = 0x1DA4u;
            st = pr_vm_call_far(vm, 0x1DA9u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DA9u:
            vm->cpu.ip = 0x1DA9u;
            vm->cpu.di = (uint16_t)(0x1C9Au);
            pc = 0x1DACu; break;
        case 0x1DACu:
            vm->cpu.ip = 0x1DACu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1DADu; break;
        case 0x1DADu:
            vm->cpu.ip = 0x1DADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DAEu; break;
        case 0x1DAEu:
            vm->cpu.ip = 0x1DAEu;
            st = pr_vm_call_far(vm, 0x1DB3u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DB3u:
            vm->cpu.ip = 0x1DB3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1DB6u; break;
        case 0x1DB6u:
            vm->cpu.ip = 0x1DB6u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1DB7u; break;
        case 0x1DB7u:
            vm->cpu.ip = 0x1DB7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DB8u; break;
        case 0x1DB8u:
            vm->cpu.ip = 0x1DB8u;
            st = pr_vm_call_far(vm, 0x1DBDu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DBDu:
            vm->cpu.ip = 0x1DBDu;
            st = pr_vm_call_far(vm, 0x1DC2u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DC2u:
            vm->cpu.ip = 0x1DC2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE9u));
            pc = 0x1DC5u; break;
        case 0x1DC5u:
            vm->cpu.ip = 0x1DC5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DC6u; break;
        case 0x1DC6u:
            vm->cpu.ip = 0x1DC6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DC7u; break;
        case 0x1DC7u:
            vm->cpu.ip = 0x1DC7u;
            vm->cpu.di = (uint16_t)(0x1CB1u);
            pc = 0x1DCAu; break;
        case 0x1DCAu:
            vm->cpu.ip = 0x1DCAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1DCBu; break;
        case 0x1DCBu:
            vm->cpu.ip = 0x1DCBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DCCu; break;
        case 0x1DCCu:
            vm->cpu.ip = 0x1DCCu;
            st = pr_vm_call_far(vm, 0x1DD1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DD1u:
            vm->cpu.ip = 0x1DD1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1DD3u; break;
        case 0x1DD3u:
            vm->cpu.ip = 0x1DD3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DD4u; break;
        case 0x1DD4u:
            vm->cpu.ip = 0x1DD4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1DD6u; break;
        case 0x1DD6u:
            vm->cpu.ip = 0x1DD6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DD7u; break;
        case 0x1DD7u:
            vm->cpu.ip = 0x1DD7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1DD9u; break;
        case 0x1DD9u:
            vm->cpu.ip = 0x1DD9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DDAu; break;
        case 0x1DDAu:
            vm->cpu.ip = 0x1DDAu;
            st = pr_vm_call_far(vm, 0x1DDFu, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DDFu:
            vm->cpu.ip = 0x1DDFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x1DE1u; break;
        case 0x1DE1u:
            vm->cpu.ip = 0x1DE1u;
            pc = pr_cc_e(&vm->cpu) ? 0x1DE6u : 0x1DE3u; break;
        case 0x1DE3u:
            vm->cpu.ip = 0x1DE3u;
            pc = 0x1EB1u; break;
        case 0x1DE6u:
            vm->cpu.ip = 0x1DE6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE3u));
            pc = 0x1DE9u; break;
        case 0x1DE9u:
            vm->cpu.ip = 0x1DE9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DEAu; break;
        case 0x1DEAu:
            vm->cpu.ip = 0x1DEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DEBu; break;
        case 0x1DEBu:
            vm->cpu.ip = 0x1DEBu;
            vm->cpu.di = (uint16_t)(0x1CC0u);
            pc = 0x1DEEu; break;
        case 0x1DEEu:
            vm->cpu.ip = 0x1DEEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1DEFu; break;
        case 0x1DEFu:
            vm->cpu.ip = 0x1DEFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DF0u; break;
        case 0x1DF0u:
            vm->cpu.ip = 0x1DF0u;
            st = pr_vm_call_far(vm, 0x1DF5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DF5u:
            vm->cpu.ip = 0x1DF5u;
            st = pr_vm_call_far(vm, 0x1DFAu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DFAu:
            vm->cpu.ip = 0x1DFAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1DFEu; break;
        case 0x1DFEu:
            vm->cpu.ip = 0x1DFEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E02u; break;
        case 0x1E02u:
            vm->cpu.ip = 0x1E02u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1E05u; break;
        case 0x1E05u:
            vm->cpu.ip = 0x1E05u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1E08u; break;
        case 0x1E08u:
            vm->cpu.ip = 0x1E08u;
            st = pr_vm_call_far(vm, 0x1E0Du, 0x00BAu, 0x1509u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E0Du:
            vm->cpu.ip = 0x1E0Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1E10u; break;
        case 0x1E10u:
            vm->cpu.ip = 0x1E10u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1E12u; break;
        case 0x1E12u:
            vm->cpu.ip = 0x1E12u;
            vm->cpu.cx = (uint16_t)(0x0005u);
            pc = 0x1E15u; break;
        case 0x1E15u:
            vm->cpu.ip = 0x1E15u;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1E17u; break;
        case 0x1E17u:
            vm->cpu.ip = 0x1E17u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1E1Au; break;
        case 0x1E1Au:
            vm->cpu.ip = 0x1E1Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1E1Du; break;
        case 0x1E1Du:
            vm->cpu.ip = 0x1E1Du;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1E1Fu; break;
        case 0x1E1Fu:
            vm->cpu.ip = 0x1E1Fu;
            vm->cpu.cx = (uint16_t)(0x0005u);
            pc = 0x1E22u; break;
        case 0x1E22u:
            vm->cpu.ip = 0x1E22u;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1E24u; break;
        case 0x1E24u:
            vm->cpu.ip = 0x1E24u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x1E25u; break;
        case 0x1E25u:
            vm->cpu.ip = 0x1E25u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x1E28u; break;
        case 0x1E28u:
            vm->cpu.ip = 0x1E28u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1E2Cu; break;
        case 0x1E2Cu:
            vm->cpu.ip = 0x1E2Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E30u; break;
        case 0x1E30u:
            vm->cpu.ip = 0x1E30u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1E33u; break;
        case 0x1E33u:
            vm->cpu.ip = 0x1E33u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x1E36u; break;
        case 0x1E36u:
            vm->cpu.ip = 0x1E36u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E37u; break;
        case 0x1E37u:
            vm->cpu.ip = 0x1E37u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x1E3Au; break;
        case 0x1E3Au:
            vm->cpu.ip = 0x1E3Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E3Bu; break;
        case 0x1E3Bu:
            vm->cpu.ip = 0x1E3Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E3Cu; break;
        case 0x1E3Cu:
            vm->cpu.ip = 0x1E3Cu;
            st = pr_vm_call_far(vm, 0x1E41u, 0x008Fu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E41u:
            vm->cpu.ip = 0x1E41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1E43u; break;
        case 0x1E43u:
            vm->cpu.ip = 0x1E43u;
            pc = pr_cc_e(&vm->cpu) ? 0x1E99u : 0x1E45u; break;
        case 0x1E45u:
            vm->cpu.ip = 0x1E45u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC1u));
            pc = 0x1E48u; break;
        case 0x1E48u:
            vm->cpu.ip = 0x1E48u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E49u; break;
        case 0x1E49u:
            vm->cpu.ip = 0x1E49u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E4Au; break;
        case 0x1E4Au:
            vm->cpu.ip = 0x1E4Au;
            vm->cpu.di = (uint16_t)(0x1CC6u);
            pc = 0x1E4Du; break;
        case 0x1E4Du:
            vm->cpu.ip = 0x1E4Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E4Eu; break;
        case 0x1E4Eu:
            vm->cpu.ip = 0x1E4Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E4Fu; break;
        case 0x1E4Fu:
            vm->cpu.ip = 0x1E4Fu;
            st = pr_vm_call_far(vm, 0x1E54u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E54u:
            vm->cpu.ip = 0x1E54u;
            st = pr_vm_call_far(vm, 0x1E59u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E59u:
            vm->cpu.ip = 0x1E59u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1E5Cu; break;
        case 0x1E5Cu:
            vm->cpu.ip = 0x1E5Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1E5Fu; break;
        case 0x1E5Fu:
            vm->cpu.ip = 0x1E5Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x1E6Fu : 0x1E61u; break;
        case 0x1E61u:
            vm->cpu.ip = 0x1E61u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1E64u; break;
        case 0x1E64u:
            vm->cpu.ip = 0x1E64u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E68u; break;
        case 0x1E68u:
            vm->cpu.ip = 0x1E68u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0090u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1E6Du; break;
        case 0x1E6Du:
            vm->cpu.ip = 0x1E6Du;
            pc = 0x1E8Bu; break;
        case 0x1E6Fu:
            vm->cpu.ip = 0x1E6Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1E72u; break;
        case 0x1E72u:
            vm->cpu.ip = 0x1E72u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E76u; break;
        case 0x1E76u:
            vm->cpu.ip = 0x1E76u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0090u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1E7Bu; break;
        case 0x1E7Bu:
            vm->cpu.ip = 0x1E7Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1E7Eu; break;
        case 0x1E7Eu:
            vm->cpu.ip = 0x1E7Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x1E81u; break;
        case 0x1E81u:
            vm->cpu.ip = 0x1E81u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1E83u; break;
        case 0x1E83u:
            vm->cpu.ip = 0x1E83u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6804u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1E87u; break;
        case 0x1E87u:
            vm->cpu.ip = 0x1E87u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6806u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_adc16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.dx))); }
            pc = 0x1E8Bu; break;
        case 0x1E8Bu:
            vm->cpu.ip = 0x1E8Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1E8Eu; break;
        case 0x1E8Eu:
            vm->cpu.ip = 0x1E8Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E92u; break;
        case 0x1E92u:
            vm->cpu.ip = 0x1E92u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x008Eu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1E97u; break;
        case 0x1E97u:
            vm->cpu.ip = 0x1E97u;
            pc = 0x1EB1u; break;
        case 0x1E99u:
            vm->cpu.ip = 0x1E99u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1E9Cu; break;
        case 0x1E9Cu:
            vm->cpu.ip = 0x1E9Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1EA0u; break;
        case 0x1EA0u:
            vm->cpu.ip = 0x1EA0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0090u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1EA5u; break;
        case 0x1EA5u:
            vm->cpu.ip = 0x1EA5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1EA8u; break;
        case 0x1EA8u:
            vm->cpu.ip = 0x1EA8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1EACu; break;
        case 0x1EACu:
            vm->cpu.ip = 0x1EACu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x008Eu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1EB1u; break;
        case 0x1EB1u:
            vm->cpu.ip = 0x1EB1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1EB3u; break;
        case 0x1EB3u:
            vm->cpu.ip = 0x1EB3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EB4u; break;
        case 0x1EB4u:
            vm->cpu.ip = 0x1EB4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x1EB6u; break;
        case 0x1EB6u:
            vm->cpu.ip = 0x1EB6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EB7u; break;
        case 0x1EB7u:
            vm->cpu.ip = 0x1EB7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1EB9u; break;
        case 0x1EB9u:
            vm->cpu.ip = 0x1EB9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EBAu; break;
        case 0x1EBAu:
            vm->cpu.ip = 0x1EBAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1EBCu; break;
        case 0x1EBCu:
            vm->cpu.ip = 0x1EBCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EBDu; break;
        case 0x1EBDu:
            vm->cpu.ip = 0x1EBDu;
            st = pr_vm_call_far(vm, 0x1EC2u, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1EC2u:
            vm->cpu.ip = 0x1EC2u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1EC4u; break;
        case 0x1EC4u:
            vm->cpu.ip = 0x1EC4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1EC5u; break;
        case 0x1EC5u:
            vm->cpu.ip = 0x1EC5u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_1cee(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0077u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0077_1cee(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
