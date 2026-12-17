#include "poolrad/batch16b_vm.h"

/* OVL_0038_1CAD: canonical_seg=0x0038 entry=0x1CAD reachable_end=0x1E63 (438 code B, 458 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1cad(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1CADu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1CADu:
            vm->cpu.ip = 0x1CADu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1CAEu; break;
        case 0x1CAEu:
            vm->cpu.ip = 0x1CAEu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1CB0u; break;
        case 0x1CB0u:
            vm->cpu.ip = 0x1CB0u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0016u));
            pc = 0x1CB3u; break;
        case 0x1CB3u:
            vm->cpu.ip = 0x1CB3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1CB6u; break;
        case 0x1CB6u:
            vm->cpu.ip = 0x1CB6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1CBBu; break;
        case 0x1CBBu:
            vm->cpu.ip = 0x1CBBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x1CBFu; break;
        case 0x1CBFu:
            vm->cpu.ip = 0x1CBFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x1CC3u; break;
        case 0x1CC3u:
            vm->cpu.ip = 0x1CC3u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x1CC6u; break;
        case 0x1CC6u:
            vm->cpu.ip = 0x1CC6u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x1CCAu; break;
        case 0x1CCAu:
            vm->cpu.ip = 0x1CCAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1CCDu; break;
        case 0x1CCDu:
            vm->cpu.ip = 0x1CCDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1CD0u; break;
        case 0x1CD0u:
            vm->cpu.ip = 0x1CD0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x1CD3u; break;
        case 0x1CD3u:
            vm->cpu.ip = 0x1CD3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1CD4u; break;
        case 0x1CD4u:
            vm->cpu.ip = 0x1CD4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1CD5u; break;
        case 0x1CD5u:
            vm->cpu.ip = 0x1CD5u;
            vm->cpu.di = (uint16_t)(0x1C8Du);
            pc = 0x1CD8u; break;
        case 0x1CD8u:
            vm->cpu.ip = 0x1CD8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1CD9u; break;
        case 0x1CD9u:
            vm->cpu.ip = 0x1CD9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1CDAu; break;
        case 0x1CDAu:
            vm->cpu.ip = 0x1CDAu;
            st = pr_vm_call_far(vm, 0x1CDFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CDFu:
            vm->cpu.ip = 0x1CDFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1CE1u; break;
        case 0x1CE1u:
            vm->cpu.ip = 0x1CE1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CE2u; break;
        case 0x1CE2u:
            vm->cpu.ip = 0x1CE2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1CE4u; break;
        case 0x1CE4u:
            vm->cpu.ip = 0x1CE4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CE5u; break;
        case 0x1CE5u:
            vm->cpu.ip = 0x1CE5u;
            st = pr_vm_call_far(vm, 0x1CEAu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CEAu:
            vm->cpu.ip = 0x1CEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x1CECu; break;
        case 0x1CECu:
            vm->cpu.ip = 0x1CECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CEDu; break;
        case 0x1CEDu:
            vm->cpu.ip = 0x1CEDu;
            st = pr_vm_call_far(vm, 0x1CF2u, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CF2u:
            vm->cpu.ip = 0x1CF2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1CF5u; break;
        case 0x1CF5u:
            vm->cpu.ip = 0x1CF5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1CF8u; break;
        case 0x1CF8u:
            vm->cpu.ip = 0x1CF8u;
            st = pr_vm_call_far(vm, 0x1CFDu, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CFDu:
            vm->cpu.ip = 0x1CFDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CFEu; break;
        case 0x1CFEu:
            vm->cpu.ip = 0x1CFEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1D01u; break;
        case 0x1D01u:
            vm->cpu.ip = 0x1D01u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1D04u; break;
        case 0x1D04u:
            vm->cpu.ip = 0x1D04u;
            st = pr_vm_call_far(vm, 0x1D09u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D09u:
            vm->cpu.ip = 0x1D09u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D0Au; break;
        case 0x1D0Au:
            vm->cpu.ip = 0x1D0Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1D0Eu; break;
        case 0x1D0Eu:
            vm->cpu.ip = 0x1D0Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1D12u; break;
        case 0x1D12u:
            vm->cpu.ip = 0x1D12u;
            st = pr_vm_call_far(vm, 0x1D17u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D17u:
            vm->cpu.ip = 0x1D17u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D18u; break;
        case 0x1D18u:
            vm->cpu.ip = 0x1D18u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1D1Cu; break;
        case 0x1D1Cu:
            vm->cpu.ip = 0x1D1Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1D20u; break;
        case 0x1D20u:
            vm->cpu.ip = 0x1D20u;
            st = pr_vm_call_far(vm, 0x1D25u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D25u:
            vm->cpu.ip = 0x1D25u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D26u; break;
        case 0x1D26u:
            vm->cpu.ip = 0x1D26u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1D28u; break;
        case 0x1D28u:
            vm->cpu.ip = 0x1D28u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D29u; break;
        case 0x1D29u:
            vm->cpu.ip = 0x1D29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Du));
            pc = 0x1D2Bu; break;
        case 0x1D2Bu:
            vm->cpu.ip = 0x1D2Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D2Cu; break;
        case 0x1D2Cu:
            vm->cpu.ip = 0x1D2Cu;
            st = pr_vm_call_far(vm, 0x1D31u, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D31u:
            vm->cpu.ip = 0x1D31u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1D34u; break;
        case 0x1D34u:
            vm->cpu.ip = 0x1D34u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1D37u; break;
        case 0x1D37u:
            vm->cpu.ip = 0x1D37u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Fu));
            pc = 0x1D39u; break;
        case 0x1D39u:
            vm->cpu.ip = 0x1D39u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D3Au; break;
        case 0x1D3Au:
            vm->cpu.ip = 0x1D3Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x1D3Du; break;
        case 0x1D3Du:
            vm->cpu.ip = 0x1D3Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D3Eu; break;
        case 0x1D3Eu:
            vm->cpu.ip = 0x1D3Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D3Fu; break;
        case 0x1D3Fu:
            vm->cpu.ip = 0x1D3Fu;
            st = pr_vm_call_far(vm, 0x1D44u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D44u:
            vm->cpu.ip = 0x1D44u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1D46u; break;
        case 0x1D46u:
            vm->cpu.ip = 0x1D46u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D4Bu : 0x1D48u; break;
        case 0x1D48u:
            vm->cpu.ip = 0x1D48u;
            pc = 0x1E28u; break;
        case 0x1D4Bu:
            vm->cpu.ip = 0x1D4Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x1D4Fu; break;
        case 0x1D4Fu:
            vm->cpu.ip = 0x1D4Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1D53u; break;
        case 0x1D53u:
            vm->cpu.ip = 0x1D53u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1D58u; break;
        case 0x1D58u:
            vm->cpu.ip = 0x1D58u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x1D5Du; break;
        case 0x1D5Du:
            vm->cpu.ip = 0x1D5Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1D60u; break;
        case 0x1D60u:
            vm->cpu.ip = 0x1D60u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1D63u; break;
        case 0x1D63u:
            vm->cpu.ip = 0x1D63u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D66u; break;
        case 0x1D66u:
            vm->cpu.ip = 0x1D66u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1D69u; break;
        case 0x1D69u:
            vm->cpu.ip = 0x1D69u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D6Eu : 0x1D6Bu; break;
        case 0x1D6Bu:
            vm->cpu.ip = 0x1D6Bu;
            pc = 0x1E28u; break;
        case 0x1D6Eu:
            vm->cpu.ip = 0x1D6Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1D72u; break;
        case 0x1D72u:
            vm->cpu.ip = 0x1D72u;
            pc = pr_cc_e(&vm->cpu) ? 0x1D77u : 0x1D74u; break;
        case 0x1D74u:
            vm->cpu.ip = 0x1D74u;
            pc = 0x1E28u; break;
        case 0x1D77u:
            vm->cpu.ip = 0x1D77u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D7Au; break;
        case 0x1D7Au:
            vm->cpu.ip = 0x1D7Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0034u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1D7Fu; break;
        case 0x1D7Fu:
            vm->cpu.ip = 0x1D7Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D84u : 0x1D81u; break;
        case 0x1D81u:
            vm->cpu.ip = 0x1D81u;
            pc = 0x1E14u; break;
        case 0x1D84u:
            vm->cpu.ip = 0x1D84u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D87u; break;
        case 0x1D87u:
            vm->cpu.ip = 0x1D87u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x76u); }
            pc = 0x1D8Cu; break;
        case 0x1D8Cu:
            vm->cpu.ip = 0x1D8Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x1DA2u : 0x1D8Eu; break;
        case 0x1D8Eu:
            vm->cpu.ip = 0x1D8Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D91u; break;
        case 0x1D91u:
            vm->cpu.ip = 0x1D91u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0030u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x76u); }
            pc = 0x1D96u; break;
        case 0x1D96u:
            vm->cpu.ip = 0x1D96u;
            pc = pr_cc_e(&vm->cpu) ? 0x1DA2u : 0x1D98u; break;
        case 0x1D98u:
            vm->cpu.ip = 0x1D98u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1D9Bu; break;
        case 0x1D9Bu:
            vm->cpu.ip = 0x1D9Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0031u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x76u); }
            pc = 0x1DA0u; break;
        case 0x1DA0u:
            vm->cpu.ip = 0x1DA0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E14u : 0x1DA2u; break;
        case 0x1DA2u:
            vm->cpu.ip = 0x1DA2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1DA6u; break;
        case 0x1DA6u:
            vm->cpu.ip = 0x1DA6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1DAAu; break;
        case 0x1DAAu:
            vm->cpu.ip = 0x1DAAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEAu));
            pc = 0x1DADu; break;
        case 0x1DADu:
            vm->cpu.ip = 0x1DADu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DAEu; break;
        case 0x1DAEu:
            vm->cpu.ip = 0x1DAEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DAFu; break;
        case 0x1DAFu:
            vm->cpu.ip = 0x1DAFu;
            vm->cpu.di = (uint16_t)(0x1C96u);
            pc = 0x1DB2u; break;
        case 0x1DB2u:
            vm->cpu.ip = 0x1DB2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1DB3u; break;
        case 0x1DB3u:
            vm->cpu.ip = 0x1DB3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DB4u; break;
        case 0x1DB4u:
            vm->cpu.ip = 0x1DB4u;
            st = pr_vm_call_far(vm, 0x1DB9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DB9u:
            vm->cpu.ip = 0x1DB9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x1DBBu; break;
        case 0x1DBBu:
            vm->cpu.ip = 0x1DBBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DBCu; break;
        case 0x1DBCu:
            vm->cpu.ip = 0x1DBCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1DBEu; break;
        case 0x1DBEu:
            vm->cpu.ip = 0x1DBEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DBFu; break;
        case 0x1DBFu:
            vm->cpu.ip = 0x1DBFu;
            st = pr_vm_call_far(vm, 0x1DC4u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DC4u:
            vm->cpu.ip = 0x1DC4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1DC8u; break;
        case 0x1DC8u:
            vm->cpu.ip = 0x1DC8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1DCCu; break;
        case 0x1DCCu:
            vm->cpu.ip = 0x1DCCu;
            st = pr_vm_call_far(vm, 0x1DD1u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DD1u:
            vm->cpu.ip = 0x1DD1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DD2u; break;
        case 0x1DD2u:
            vm->cpu.ip = 0x1DD2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1DD6u; break;
        case 0x1DD6u:
            vm->cpu.ip = 0x1DD6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1DDAu; break;
        case 0x1DDAu:
            vm->cpu.ip = 0x1DDAu;
            st = pr_vm_call_far(vm, 0x1DDFu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DDFu:
            vm->cpu.ip = 0x1DDFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DE0u; break;
        case 0x1DE0u:
            vm->cpu.ip = 0x1DE0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1DE3u; break;
        case 0x1DE3u:
            vm->cpu.ip = 0x1DE3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1DE6u; break;
        case 0x1DE6u:
            vm->cpu.ip = 0x1DE6u;
            st = pr_vm_call_far(vm, 0x1DEBu, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DEBu:
            vm->cpu.ip = 0x1DEBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DECu; break;
        case 0x1DECu:
            vm->cpu.ip = 0x1DECu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1DEFu; break;
        case 0x1DEFu:
            vm->cpu.ip = 0x1DEFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1DF2u; break;
        case 0x1DF2u:
            vm->cpu.ip = 0x1DF2u;
            st = pr_vm_call_far(vm, 0x1DF7u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DF7u:
            vm->cpu.ip = 0x1DF7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DF8u; break;
        case 0x1DF8u:
            vm->cpu.ip = 0x1DF8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1DFAu; break;
        case 0x1DFAu:
            vm->cpu.ip = 0x1DFAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DFBu; break;
        case 0x1DFBu:
            vm->cpu.ip = 0x1DFBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Du));
            pc = 0x1DFDu; break;
        case 0x1DFDu:
            vm->cpu.ip = 0x1DFDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DFEu; break;
        case 0x1DFEu:
            vm->cpu.ip = 0x1DFEu;
            st = pr_vm_call_far(vm, 0x1E03u, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E03u:
            vm->cpu.ip = 0x1E03u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x1E07u; break;
        case 0x1E07u:
            vm->cpu.ip = 0x1E07u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1E0Au; break;
        case 0x1E0Au:
            vm->cpu.ip = 0x1E0Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1E0Du; break;
        case 0x1E0Du:
            vm->cpu.ip = 0x1E0Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E10u; break;
        case 0x1E10u:
            vm->cpu.ip = 0x1E10u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x1E14u; break;
        case 0x1E14u:
            vm->cpu.ip = 0x1E14u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1E17u; break;
        case 0x1E17u:
            vm->cpu.ip = 0x1E17u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x1E1Bu; break;
        case 0x1E1Bu:
            vm->cpu.ip = 0x1E1Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x1E1Fu; break;
        case 0x1E1Fu:
            vm->cpu.ip = 0x1E1Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1E22u; break;
        case 0x1E22u:
            vm->cpu.ip = 0x1E22u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1E25u; break;
        case 0x1E25u:
            vm->cpu.ip = 0x1E25u;
            pc = 0x1D63u; break;
        case 0x1E28u:
            vm->cpu.ip = 0x1E28u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1E2Cu; break;
        case 0x1E2Cu:
            vm->cpu.ip = 0x1E2Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1E30u; break;
        case 0x1E30u:
            vm->cpu.ip = 0x1E30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1E32u; break;
        case 0x1E32u:
            vm->cpu.ip = 0x1E32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E33u; break;
        case 0x1E33u:
            vm->cpu.ip = 0x1E33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1E35u; break;
        case 0x1E35u:
            vm->cpu.ip = 0x1E35u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E36u; break;
        case 0x1E36u:
            vm->cpu.ip = 0x1E36u;
            st = pr_vm_call_far(vm, 0x1E3Bu, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E3Bu:
            vm->cpu.ip = 0x1E3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1E3Du; break;
        case 0x1E3Du:
            vm->cpu.ip = 0x1E3Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E5Du : 0x1E3Fu; break;
        case 0x1E3Fu:
            vm->cpu.ip = 0x1E3Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1E43u; break;
        case 0x1E43u:
            vm->cpu.ip = 0x1E43u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1E47u; break;
        case 0x1E47u:
            vm->cpu.ip = 0x1E47u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x1E49u; break;
        case 0x1E49u:
            vm->cpu.ip = 0x1E49u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E4Au; break;
        case 0x1E4Au:
            vm->cpu.ip = 0x1E4Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x1E4Du; break;
        case 0x1E4Du:
            vm->cpu.ip = 0x1E4Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1E4Eu; break;
        case 0x1E4Eu:
            vm->cpu.ip = 0x1E4Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E4Fu; break;
        case 0x1E4Fu:
            vm->cpu.ip = 0x1E4Fu;
            vm->cpu.di = (uint16_t)(0x1CA3u);
            pc = 0x1E52u; break;
        case 0x1E52u:
            vm->cpu.ip = 0x1E52u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E53u; break;
        case 0x1E53u:
            vm->cpu.ip = 0x1E53u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1E54u; break;
        case 0x1E54u:
            vm->cpu.ip = 0x1E54u;
            st = pr_vm_call_far(vm, 0x1E59u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E59u:
            vm->cpu.ip = 0x1E59u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1E5Au; break;
        case 0x1E5Au:
            vm->cpu.ip = 0x1E5Au;
            st = pr_vm_call_near(vm, 0x1E5Du, 0x0058u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E5Du:
            vm->cpu.ip = 0x1E5Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1E5Fu; break;
        case 0x1E5Fu:
            vm->cpu.ip = 0x1E5Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1E60u; break;
        case 0x1E60u:
            vm->cpu.ip = 0x1E60u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1cad(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_1cad(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
