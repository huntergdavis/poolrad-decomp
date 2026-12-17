#include "poolrad/batch16a_vm.h"

/* OVL_001C_0C74: canonical_seg=0x001C entry=0x0C74 reachable_end=0x0DEF (379 code B, 379 bound B) */
pr_vm_status pr_vm_body_ovl_001c_0c74(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0C74u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0C75u; break;
        case 0x0C75u:
            vm->cpu.ip = 0x0C75u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0C77u; break;
        case 0x0C77u:
            vm->cpu.ip = 0x0C77u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x0C7Au; break;
        case 0x0C7Au:
            vm->cpu.ip = 0x0C7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0C7Cu; break;
        case 0x0C7Cu:
            vm->cpu.ip = 0x0C7Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C7Du; break;
        case 0x0C7Du:
            vm->cpu.ip = 0x0C7Du;
            st = pr_vm_call_far(vm, 0x0C82u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C82u:
            vm->cpu.ip = 0x0C82u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4431u), (uint8_t)(0x01u));
            pc = 0x0C87u; break;
        case 0x0C87u:
            vm->cpu.ip = 0x0C87u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x01u));
            pc = 0x0C8Bu; break;
        case 0x0C8Bu:
            vm->cpu.ip = 0x0C8Bu;
            pc = 0x0C90u; break;
        case 0x0C8Du:
            vm->cpu.ip = 0x0C8Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0C90u; break;
        case 0x0C90u:
            vm->cpu.ip = 0x0C90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0C93u; break;
        case 0x0C93u:
            vm->cpu.ip = 0x0C93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C94u; break;
        case 0x0C94u:
            vm->cpu.ip = 0x0C94u;
            st = pr_vm_call_far(vm, 0x0C99u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C99u:
            vm->cpu.ip = 0x0C99u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C9Bu; break;
        case 0x0C9Bu:
            vm->cpu.ip = 0x0C9Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0C9Eu; break;
        case 0x0C9Eu:
            vm->cpu.ip = 0x0C9Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0CA0u; break;
        case 0x0CA0u:
            vm->cpu.ip = 0x0CA0u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0CA2u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFFCu), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0CA5u; break;
        case 0x0CA5u:
            vm->cpu.ip = 0x0CA5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0CA9u; break;
        case 0x0CA9u:
            vm->cpu.ip = 0x0CA9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C8Du : 0x0CABu; break;
        case 0x0CABu:
            vm->cpu.ip = 0x0CABu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6F7Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x21u); }
            pc = 0x0CB0u; break;
        case 0x0CB0u:
            vm->cpu.ip = 0x0CB0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D20u : 0x0CB2u; break;
        case 0x0CB2u:
            vm->cpu.ip = 0x0CB2u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4434u), (uint8_t)(0x01u));
            pc = 0x0CB7u; break;
        case 0x0CB7u:
            vm->cpu.ip = 0x0CB7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x0CBBu; break;
        case 0x0CBBu:
            vm->cpu.ip = 0x0CBBu;
            pc = pr_cc_e(&vm->cpu) ? 0x0CF1u : 0x0CBDu; break;
        case 0x0CBDu:
            vm->cpu.ip = 0x0CBDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0CC1u; break;
        case 0x0CC1u:
            vm->cpu.ip = 0x0CC1u;
            pc = pr_cc_e(&vm->cpu) ? 0x0CF1u : 0x0CC3u; break;
        case 0x0CC3u:
            vm->cpu.ip = 0x0CC3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0CC7u; break;
        case 0x0CC7u:
            vm->cpu.ip = 0x0CC7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0CCDu; break;
        case 0x0CCDu:
            vm->cpu.ip = 0x0CCDu;
            pc = pr_cc_e(&vm->cpu) ? 0x0CF1u : 0x0CCFu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0CD2u; break;
        case 0x0CD2u:
            vm->cpu.ip = 0x0CD2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0CD4u; break;
        case 0x0CD4u:
            vm->cpu.ip = 0x0CD4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0CD8u; break;
        case 0x0CD8u:
            vm->cpu.ip = 0x0CD8u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x018Au), (uint16_t)(vm->cpu.ax));
            pc = 0x0CDDu; break;
        case 0x0CDDu:
            vm->cpu.ip = 0x0CDDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0CE0u; break;
        case 0x0CE0u:
            vm->cpu.ip = 0x0CE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CE1u; break;
        case 0x0CE1u:
            vm->cpu.ip = 0x0CE1u;
            st = pr_vm_call_far(vm, 0x0CE6u, 0x03D5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CE6u:
            vm->cpu.ip = 0x0CE6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0CEAu; break;
        case 0x0CEAu:
            vm->cpu.ip = 0x0CEAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0CECu; break;
        case 0x0CECu:
            vm->cpu.ip = 0x0CECu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0592u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CF1u; break;
        case 0x0CF1u:
            vm->cpu.ip = 0x0CF1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x0CF5u; break;
        case 0x0CF5u:
            vm->cpu.ip = 0x0CF5u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D1Du : 0x0CF7u; break;
        case 0x0CF7u:
            vm->cpu.ip = 0x0CF7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0CFBu; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0D01u; break;
        case 0x0D01u:
            vm->cpu.ip = 0x0D01u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D1Du : 0x0D03u; break;
        case 0x0D03u:
            vm->cpu.ip = 0x0D03u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x0D06u; break;
        case 0x0D06u:
            vm->cpu.ip = 0x0D06u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D07u; break;
        case 0x0D07u:
            vm->cpu.ip = 0x0D07u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D08u; break;
        case 0x0D08u:
            vm->cpu.ip = 0x0D08u;
            vm->cpu.di = (uint16_t)(0x0C6Du);
            pc = 0x0D0Bu; break;
        case 0x0D0Bu:
            vm->cpu.ip = 0x0D0Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D0Cu; break;
        case 0x0D0Cu:
            vm->cpu.ip = 0x0D0Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D0Du; break;
        case 0x0D0Du:
            vm->cpu.ip = 0x0D0Du;
            st = pr_vm_call_far(vm, 0x0D12u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D12u:
            vm->cpu.ip = 0x0D12u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D14u; break;
        case 0x0D14u:
            vm->cpu.ip = 0x0D14u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D15u; break;
        case 0x0D15u:
            vm->cpu.ip = 0x0D15u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x28u));
            pc = 0x0D17u; break;
        case 0x0D17u:
            vm->cpu.ip = 0x0D17u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D18u; break;
        case 0x0D18u:
            vm->cpu.ip = 0x0D18u;
            st = pr_vm_call_far(vm, 0x0D1Du, 0x03E9u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D1Du:
            vm->cpu.ip = 0x0D1Du;
            pc = 0x0DBFu; break;
        case 0x0D20u:
            vm->cpu.ip = 0x0D20u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4433u), (uint8_t)(0x01u));
            pc = 0x0D25u; break;
        case 0x0D25u:
            vm->cpu.ip = 0x0D25u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0D29u; break;
        case 0x0D29u:
            vm->cpu.ip = 0x0D29u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D39u : 0x0D2Bu; break;
        case 0x0D2Bu:
            vm->cpu.ip = 0x0D2Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D2Eu; break;
        case 0x0D2Eu:
            vm->cpu.ip = 0x0D2Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D30u; break;
        case 0x0D30u:
            vm->cpu.ip = 0x0D30u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D31u; break;
        case 0x0D31u:
            vm->cpu.ip = 0x0D31u;
            st = pr_vm_call_far(vm, 0x0D36u, 0x03D5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D36u:
            vm->cpu.ip = 0x0D36u;
            pc = 0x0DBFu; break;
        case 0x0D39u:
            vm->cpu.ip = 0x0D39u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0D3Du; break;
        case 0x0D3Du:
            vm->cpu.ip = 0x0D3Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0D43u; break;
        case 0x0D43u:
            vm->cpu.ip = 0x0D43u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D6Bu : 0x0D45u; break;
        case 0x0D45u:
            vm->cpu.ip = 0x0D45u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0D49u; break;
        case 0x0D49u:
            vm->cpu.ip = 0x0D49u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01D0u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0D4Fu; break;
        case 0x0D4Fu:
            vm->cpu.ip = 0x0D4Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0D6Bu : 0x0D51u; break;
        case 0x0D51u:
            vm->cpu.ip = 0x0D51u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0D54u; break;
        case 0x0D54u:
            vm->cpu.ip = 0x0D54u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D55u; break;
        case 0x0D55u:
            vm->cpu.ip = 0x0D55u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D57u; break;
        case 0x0D57u:
            vm->cpu.ip = 0x0D57u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D58u; break;
        case 0x0D58u:
            vm->cpu.ip = 0x0D58u;
            st = pr_vm_call_far(vm, 0x0D5Du, 0x03D5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D5Du:
            vm->cpu.ip = 0x0D5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0D60u; break;
        case 0x0D60u:
            vm->cpu.ip = 0x0D60u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D61u; break;
        case 0x0D61u:
            vm->cpu.ip = 0x0D61u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0D63u; break;
        case 0x0D63u:
            vm->cpu.ip = 0x0D63u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D64u; break;
        case 0x0D64u:
            vm->cpu.ip = 0x0D64u;
            st = pr_vm_call_far(vm, 0x0D69u, 0x03D5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D69u:
            vm->cpu.ip = 0x0D69u;
            pc = 0x0DBFu; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x01u));
            pc = 0x0D6Fu; break;
        case 0x0D6Fu:
            vm->cpu.ip = 0x0D6Fu;
            pc = 0x0D74u; break;
        case 0x0D71u:
            vm->cpu.ip = 0x0D71u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0D74u; break;
        case 0x0D74u:
            vm->cpu.ip = 0x0D74u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0D77u; break;
        case 0x0D77u:
            vm->cpu.ip = 0x0D77u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D79u; break;
        case 0x0D79u:
            vm->cpu.ip = 0x0D79u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x0D7Fu; break;
        case 0x0D7Fu:
            vm->cpu.ip = 0x0D7Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0D97u : 0x0D81u; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0D84u; break;
        case 0x0D84u:
            vm->cpu.ip = 0x0D84u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D86u; break;
        case 0x0D86u:
            vm->cpu.ip = 0x0D86u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D88u; break;
        case 0x0D88u:
            vm->cpu.ip = 0x0D88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFFCu))));
            pc = 0x0D8Bu; break;
        case 0x0D8Bu:
            vm->cpu.ip = 0x0D8Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D8Cu; break;
        case 0x0D8Cu:
            vm->cpu.ip = 0x0D8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0D8Fu; break;
        case 0x0D8Fu:
            vm->cpu.ip = 0x0D8Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D90u; break;
        case 0x0D90u:
            vm->cpu.ip = 0x0D90u;
            st = pr_vm_call_far(vm, 0x0D95u, 0x03D5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D95u:
            vm->cpu.ip = 0x0D95u;
            pc = 0x0DB9u; break;
        case 0x0D97u:
            vm->cpu.ip = 0x0D97u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0D9Au; break;
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D9Cu; break;
        case 0x0D9Cu:
            vm->cpu.ip = 0x0D9Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D9Eu; break;
        case 0x0D9Eu:
            vm->cpu.ip = 0x0D9Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0DA0u; break;
        case 0x0DA0u:
            vm->cpu.ip = 0x0DA0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0DA2u; break;
        case 0x0DA2u:
            vm->cpu.ip = 0x0DA2u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AAEu), (uint16_t)(0xFFFFu));
            pc = 0x0DA8u; break;
        case 0x0DA8u:
            vm->cpu.ip = 0x0DA8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0DABu; break;
        case 0x0DABu:
            vm->cpu.ip = 0x0DABu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0DADu; break;
        case 0x0DADu:
            vm->cpu.ip = 0x0DADu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0DAFu; break;
        case 0x0DAFu:
            vm->cpu.ip = 0x0DAFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0DB1u; break;
        case 0x0DB1u:
            vm->cpu.ip = 0x0DB1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0DB3u; break;
        case 0x0DB3u:
            vm->cpu.ip = 0x0DB3u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AB0u), (uint16_t)(0xFFFFu));
            pc = 0x0DB9u; break;
        case 0x0DB9u:
            vm->cpu.ip = 0x0DB9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0DBDu; break;
        case 0x0DBDu:
            vm->cpu.ip = 0x0DBDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D71u : 0x0DBFu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4432u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DC4u; break;
        case 0x0DC4u:
            vm->cpu.ip = 0x0DC4u;
            pc = pr_cc_e(&vm->cpu) ? 0x0DEBu : 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4433u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DCBu; break;
        case 0x0DCBu:
            vm->cpu.ip = 0x0DCBu;
            pc = pr_cc_e(&vm->cpu) ? 0x0DEBu : 0x0DCDu; break;
        case 0x0DCDu:
            vm->cpu.ip = 0x0DCDu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4434u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DD2u; break;
        case 0x0DD2u:
            vm->cpu.ip = 0x0DD2u;
            pc = pr_cc_e(&vm->cpu) ? 0x0DEBu : 0x0DD4u; break;
        case 0x0DD4u:
            vm->cpu.ip = 0x0DD4u;
            st = pr_vm_call_far(vm, 0x0DD9u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DD9u:
            vm->cpu.ip = 0x0DD9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0DE1u; break;
        case 0x0DE1u:
            vm->cpu.ip = 0x0DE1u;
            st = pr_vm_call_far(vm, 0x0DE6u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DE6u:
            vm->cpu.ip = 0x0DE6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4432u), (uint8_t)(0x00u));
            pc = 0x0DEBu; break;
        case 0x0DEBu:
            vm->cpu.ip = 0x0DEBu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0DEDu; break;
        case 0x0DEDu:
            vm->cpu.ip = 0x0DEDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0DEEu; break;
        case 0x0DEEu:
            vm->cpu.ip = 0x0DEEu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_0c74(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_0c74(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
