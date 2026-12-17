#include "poolrad/batch16a_vm.h"

/* OVL_001C_19B0: canonical_seg=0x001C entry=0x19B0 reachable_end=0x1DB1 (1025 code B, 1025 bound B) */
pr_vm_status pr_vm_body_ovl_001c_19b0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x19B0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x19B0u:
            vm->cpu.ip = 0x19B0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x19B1u; break;
        case 0x19B1u:
            vm->cpu.ip = 0x19B1u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x19B3u; break;
        case 0x19B3u:
            vm->cpu.ip = 0x19B3u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0174u));
            pc = 0x19B7u; break;
        case 0x19B7u:
            vm->cpu.ip = 0x19B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x19B9u; break;
        case 0x19B9u:
            vm->cpu.ip = 0x19B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19BAu; break;
        case 0x19BAu:
            vm->cpu.ip = 0x19BAu;
            st = pr_vm_call_far(vm, 0x19BFu, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19BFu:
            vm->cpu.ip = 0x19BFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x19C3u; break;
        case 0x19C3u:
            vm->cpu.ip = 0x19C3u;
            pc = 0x19C8u; break;
        case 0x19C5u:
            vm->cpu.ip = 0x19C5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x19C8u; break;
        case 0x19C8u:
            vm->cpu.ip = 0x19C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x19CBu; break;
        case 0x19CBu:
            vm->cpu.ip = 0x19CBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x19CDu; break;
        case 0x19CDu:
            vm->cpu.ip = 0x19CDu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x19CEu; break;
        case 0x19CEu:
            vm->cpu.ip = 0x19CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19CFu; break;
        case 0x19CFu:
            vm->cpu.ip = 0x19CFu;
            st = pr_vm_call_far(vm, 0x19D4u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19D4u:
            vm->cpu.ip = 0x19D4u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x19D6u; break;
        case 0x19D6u:
            vm->cpu.ip = 0x19D6u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x19D8u; break;
        case 0x19D8u:
            vm->cpu.ip = 0x19D8u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x19DAu; break;
        case 0x19DAu:
            vm->cpu.ip = 0x19DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x19DDu; break;
        case 0x19DDu:
            vm->cpu.ip = 0x19DDu;
            pr_vm_cbw(vm);
            pc = 0x19DEu; break;
        case 0x19DEu:
            vm->cpu.ip = 0x19DEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x19E0u; break;
        case 0x19E0u:
            vm->cpu.ip = 0x19E0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x19E2u; break;
        case 0x19E2u:
            vm->cpu.ip = 0x19E2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x19E4u; break;
        case 0x19E4u:
            vm->cpu.ip = 0x19E4u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x67F4u), (uint16_t)(vm->cpu.cx));
            pc = 0x19E8u; break;
        case 0x19E8u:
            vm->cpu.ip = 0x19E8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x67F6u), (uint16_t)(vm->cpu.bx));
            pc = 0x19ECu; break;
        case 0x19ECu:
            vm->cpu.ip = 0x19ECu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x19F0u; break;
        case 0x19F0u:
            vm->cpu.ip = 0x19F0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x19C5u : 0x19F2u; break;
        case 0x19F2u:
            vm->cpu.ip = 0x19F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x19F4u; break;
        case 0x19F4u:
            vm->cpu.ip = 0x19F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19F5u; break;
        case 0x19F5u:
            vm->cpu.ip = 0x19F5u;
            st = pr_vm_call_far(vm, 0x19FAu, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19FAu:
            vm->cpu.ip = 0x19FAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x19FDu; break;
        case 0x19FDu:
            vm->cpu.ip = 0x19FDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x1A01u; break;
        case 0x1A01u:
            vm->cpu.ip = 0x1A01u;
            pc = pr_cc_b(&vm->cpu) ? 0x1A06u : 0x1A03u; break;
        case 0x1A03u:
            vm->cpu.ip = 0x1A03u;
            pc = 0x1B37u; break;
        case 0x1A06u:
            vm->cpu.ip = 0x1A06u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x1A09u; break;
        case 0x1A09u:
            vm->cpu.ip = 0x1A09u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1A0Bu; break;
        case 0x1A0Bu:
            vm->cpu.ip = 0x1A0Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1A0Du; break;
        case 0x1A0Du:
            vm->cpu.ip = 0x1A0Du;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1A0Eu; break;
        case 0x1A0Eu:
            vm->cpu.ip = 0x1A0Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A0Fu; break;
        case 0x1A0Fu:
            vm->cpu.ip = 0x1A0Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1A11u; break;
        case 0x1A11u:
            vm->cpu.ip = 0x1A11u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A12u; break;
        case 0x1A12u:
            vm->cpu.ip = 0x1A12u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF95u));
            pc = 0x1A15u; break;
        case 0x1A15u:
            vm->cpu.ip = 0x1A15u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A16u; break;
        case 0x1A16u:
            vm->cpu.ip = 0x1A16u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A17u; break;
        case 0x1A17u:
            vm->cpu.ip = 0x1A17u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x1A1Au; break;
        case 0x1A1Au:
            vm->cpu.ip = 0x1A1Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A1Bu; break;
        case 0x1A1Bu:
            vm->cpu.ip = 0x1A1Bu;
            st = pr_vm_call_far(vm, 0x1A20u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A20u:
            vm->cpu.ip = 0x1A20u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE91u));
            pc = 0x1A24u; break;
        case 0x1A24u:
            vm->cpu.ip = 0x1A24u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A25u; break;
        case 0x1A25u:
            vm->cpu.ip = 0x1A25u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A26u; break;
        case 0x1A26u:
            vm->cpu.ip = 0x1A26u;
            vm->cpu.di = (uint16_t)(0x198Du);
            pc = 0x1A29u; break;
        case 0x1A29u:
            vm->cpu.ip = 0x1A29u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A2Au; break;
        case 0x1A2Au:
            vm->cpu.ip = 0x1A2Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A2Bu; break;
        case 0x1A2Bu:
            vm->cpu.ip = 0x1A2Bu;
            st = pr_vm_call_far(vm, 0x1A30u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A30u:
            vm->cpu.ip = 0x1A30u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF95u));
            pc = 0x1A33u; break;
        case 0x1A33u:
            vm->cpu.ip = 0x1A33u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A34u; break;
        case 0x1A34u:
            vm->cpu.ip = 0x1A34u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A35u; break;
        case 0x1A35u:
            vm->cpu.ip = 0x1A35u;
            st = pr_vm_call_far(vm, 0x1A3Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A3Au:
            vm->cpu.ip = 0x1A3Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE8Cu));
            pc = 0x1A3Eu; break;
        case 0x1A3Eu:
            vm->cpu.ip = 0x1A3Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A3Fu; break;
        case 0x1A3Fu:
            vm->cpu.ip = 0x1A3Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A40u; break;
        case 0x1A40u:
            vm->cpu.ip = 0x1A40u;
            vm->cpu.di = (uint16_t)(0x1992u);
            pc = 0x1A43u; break;
        case 0x1A43u:
            vm->cpu.ip = 0x1A43u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A44u; break;
        case 0x1A44u:
            vm->cpu.ip = 0x1A44u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A45u; break;
        case 0x1A45u:
            vm->cpu.ip = 0x1A45u;
            st = pr_vm_call_far(vm, 0x1A4Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A4Au:
            vm->cpu.ip = 0x1A4Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1A4Du; break;
        case 0x1A4Du:
            vm->cpu.ip = 0x1A4Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A4Eu; break;
        case 0x1A4Eu:
            vm->cpu.ip = 0x1A4Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF97u));
            pc = 0x1A51u; break;
        case 0x1A51u:
            vm->cpu.ip = 0x1A51u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A52u; break;
        case 0x1A52u:
            vm->cpu.ip = 0x1A52u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A53u; break;
        case 0x1A53u:
            vm->cpu.ip = 0x1A53u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF91u));
            pc = 0x1A56u; break;
        case 0x1A56u:
            vm->cpu.ip = 0x1A56u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A57u; break;
        case 0x1A57u:
            vm->cpu.ip = 0x1A57u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A58u; break;
        case 0x1A58u:
            vm->cpu.ip = 0x1A58u;
            st = pr_vm_call_far(vm, 0x1A5Du, 0x0802u, 0x0716u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A5Du:
            vm->cpu.ip = 0x1A5Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF97u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1A61u; break;
        case 0x1A61u:
            vm->cpu.ip = 0x1A61u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A80u : 0x1A63u; break;
        case 0x1A63u:
            vm->cpu.ip = 0x1A63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1A65u; break;
        case 0x1A65u:
            vm->cpu.ip = 0x1A65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A66u; break;
        case 0x1A66u:
            vm->cpu.ip = 0x1A66u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF78u));
            pc = 0x1A6Au; break;
        case 0x1A6Au:
            vm->cpu.ip = 0x1A6Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A6Bu; break;
        case 0x1A6Bu:
            vm->cpu.ip = 0x1A6Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A6Cu; break;
        case 0x1A6Cu:
            vm->cpu.ip = 0x1A6Cu;
            vm->cpu.di = (uint16_t)(0x1997u);
            pc = 0x1A6Fu; break;
        case 0x1A6Fu:
            vm->cpu.ip = 0x1A6Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A70u; break;
        case 0x1A70u:
            vm->cpu.ip = 0x1A70u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A71u; break;
        case 0x1A71u:
            vm->cpu.ip = 0x1A71u;
            st = pr_vm_call_far(vm, 0x1A76u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A76u:
            vm->cpu.ip = 0x1A76u;
            st = pr_vm_call_far(vm, 0x1A7Bu, 0x0709u, 0x0BF5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A7Bu:
            vm->cpu.ip = 0x1A7Bu;
            st = pr_vm_call_far(vm, 0x1A80u, 0x0899u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A80u:
            vm->cpu.ip = 0x1A80u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1A82u; break;
        case 0x1A82u:
            vm->cpu.ip = 0x1A82u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF99u), (uint16_t)(vm->cpu.ax));
            pc = 0x1A85u; break;
        case 0x1A85u:
            vm->cpu.ip = 0x1A85u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF99u)));
            pc = 0x1A88u; break;
        case 0x1A88u:
            vm->cpu.ip = 0x1A88u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF91u)));
            pc = 0x1A8Bu; break;
        case 0x1A8Bu:
            vm->cpu.ip = 0x1A8Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1A8Du; break;
        case 0x1A8Du:
            vm->cpu.ip = 0x1A8Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1A8Eu; break;
        case 0x1A8Eu:
            vm->cpu.ip = 0x1A8Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A8Fu; break;
        case 0x1A8Fu:
            vm->cpu.ip = 0x1A8Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA7u));
            pc = 0x1A92u; break;
        case 0x1A92u:
            vm->cpu.ip = 0x1A92u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A93u; break;
        case 0x1A93u:
            vm->cpu.ip = 0x1A93u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A94u; break;
        case 0x1A94u:
            vm->cpu.ip = 0x1A94u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1A97u; break;
        case 0x1A97u:
            vm->cpu.ip = 0x1A97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A98u; break;
        case 0x1A98u:
            vm->cpu.ip = 0x1A98u;
            st = pr_vm_call_far(vm, 0x1A9Du, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A9Du:
            vm->cpu.ip = 0x1A9Du;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1A9Fu; break;
        case 0x1A9Fu:
            vm->cpu.ip = 0x1A9Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD1u), (uint16_t)(vm->cpu.ax));
            pc = 0x1AA2u; break;
        case 0x1AA2u:
            vm->cpu.ip = 0x1AA2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u), (uint16_t)(vm->cpu.ax));
            pc = 0x1AA5u; break;
        case 0x1AA5u:
            vm->cpu.ip = 0x1AA5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF99u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x003Fu))); }
            pc = 0x1AA9u; break;
        case 0x1AA9u:
            vm->cpu.ip = 0x1AA9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1AACu; break;
        case 0x1AACu:
            vm->cpu.ip = 0x1AACu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u))));
            pc = 0x1AB0u; break;
        case 0x1AB0u:
            vm->cpu.ip = 0x1AB0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1AD8u : 0x1AB2u; break;
        case 0x1AB2u:
            vm->cpu.ip = 0x1AB2u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1AB5u; break;
        case 0x1AB5u:
            vm->cpu.ip = 0x1AB5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AB6u; break;
        case 0x1AB6u:
            vm->cpu.ip = 0x1AB6u;
            st = pr_vm_call_far(vm, 0x1ABBu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ABBu:
            vm->cpu.ip = 0x1ABBu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6810u), (uint16_t)(vm->cpu.ax));
            pc = 0x1ABEu; break;
        case 0x1ABEu:
            vm->cpu.ip = 0x1ABEu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6812u), (uint16_t)(vm->cpu.dx));
            pc = 0x1AC2u; break;
        case 0x1AC2u:
            vm->cpu.ip = 0x1AC2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA7u));
            pc = 0x1AC5u; break;
        case 0x1AC5u:
            vm->cpu.ip = 0x1AC5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AC6u; break;
        case 0x1AC6u:
            vm->cpu.ip = 0x1AC6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AC7u; break;
        case 0x1AC7u:
            vm->cpu.ip = 0x1AC7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1ACBu; break;
        case 0x1ACBu:
            vm->cpu.ip = 0x1ACBu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1ACCu; break;
        case 0x1ACCu:
            vm->cpu.ip = 0x1ACCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1ACDu; break;
        case 0x1ACDu:
            vm->cpu.ip = 0x1ACDu;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1AD0u; break;
        case 0x1AD0u:
            vm->cpu.ip = 0x1AD0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AD1u; break;
        case 0x1AD1u:
            vm->cpu.ip = 0x1AD1u;
            st = pr_vm_call_far(vm, 0x1AD6u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AD6u:
            vm->cpu.ip = 0x1AD6u;
            pc = 0x1B1Bu; break;
        case 0x1AD8u:
            vm->cpu.ip = 0x1AD8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1ADBu; break;
        case 0x1ADBu:
            vm->cpu.ip = 0x1ADBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x1ADFu; break;
        case 0x1ADFu:
            vm->cpu.ip = 0x1ADFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA3u), (uint16_t)(vm->cpu.ax));
            pc = 0x1AE2u; break;
        case 0x1AE2u:
            vm->cpu.ip = 0x1AE2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA5u), (uint16_t)(vm->cpu.dx));
            pc = 0x1AE5u; break;
        case 0x1AE5u:
            vm->cpu.ip = 0x1AE5u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1AE8u; break;
        case 0x1AE8u:
            vm->cpu.ip = 0x1AE8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AE9u; break;
        case 0x1AE9u:
            vm->cpu.ip = 0x1AE9u;
            st = pr_vm_call_far(vm, 0x1AEEu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AEEu:
            vm->cpu.ip = 0x1AEEu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6810u), (uint16_t)(vm->cpu.ax));
            pc = 0x1AF1u; break;
        case 0x1AF1u:
            vm->cpu.ip = 0x1AF1u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6812u), (uint16_t)(vm->cpu.dx));
            pc = 0x1AF5u; break;
        case 0x1AF5u:
            vm->cpu.ip = 0x1AF5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA7u));
            pc = 0x1AF8u; break;
        case 0x1AF8u:
            vm->cpu.ip = 0x1AF8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AF9u; break;
        case 0x1AF9u:
            vm->cpu.ip = 0x1AF9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AFAu; break;
        case 0x1AFAu:
            vm->cpu.ip = 0x1AFAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1AFEu; break;
        case 0x1AFEu:
            vm->cpu.ip = 0x1AFEu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1AFFu; break;
        case 0x1AFFu:
            vm->cpu.ip = 0x1AFFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B00u; break;
        case 0x1B00u:
            vm->cpu.ip = 0x1B00u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1B03u; break;
        case 0x1B03u:
            vm->cpu.ip = 0x1B03u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B04u; break;
        case 0x1B04u:
            vm->cpu.ip = 0x1B04u;
            st = pr_vm_call_far(vm, 0x1B09u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B09u:
            vm->cpu.ip = 0x1B09u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA3u)));
            pc = 0x1B0Cu; break;
        case 0x1B0Cu:
            vm->cpu.ip = 0x1B0Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA5u)));
            pc = 0x1B0Fu; break;
        case 0x1B0Fu:
            vm->cpu.ip = 0x1B0Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1B13u; break;
        case 0x1B13u:
            vm->cpu.ip = 0x1B13u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1B17u; break;
        case 0x1B17u:
            vm->cpu.ip = 0x1B17u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x1B1Bu; break;
        case 0x1B1Bu:
            vm->cpu.ip = 0x1B1Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF99u)));
            pc = 0x1B1Eu; break;
        case 0x1B1Eu:
            vm->cpu.ip = 0x1B1Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF97u)));
            pc = 0x1B21u; break;
        case 0x1B21u:
            vm->cpu.ip = 0x1B21u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1B26u : 0x1B23u; break;
        case 0x1B23u:
            vm->cpu.ip = 0x1B23u;
            pc = 0x1A85u; break;
        case 0x1B26u:
            vm->cpu.ip = 0x1B26u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF93u)));
            pc = 0x1B29u; break;
        case 0x1B29u:
            vm->cpu.ip = 0x1B29u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF91u)));
            pc = 0x1B2Cu; break;
        case 0x1B2Cu:
            vm->cpu.ip = 0x1B2Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF97u)));
            pc = 0x1B2Fu; break;
        case 0x1B2Fu:
            vm->cpu.ip = 0x1B2Fu;
            st = pr_vm_call_far(vm, 0x1B34u, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B34u:
            vm->cpu.ip = 0x1B34u;
            pc = 0x1DADu; break;
        case 0x1B37u:
            vm->cpu.ip = 0x1B37u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x1B3Bu; break;
        case 0x1B3Bu:
            vm->cpu.ip = 0x1B3Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B40u : 0x1B3Du; break;
        case 0x1B3Du:
            vm->cpu.ip = 0x1B3Du;
            pc = 0x1DADu; break;
        case 0x1B40u:
            vm->cpu.ip = 0x1B40u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1B43u; break;
        case 0x1B43u:
            vm->cpu.ip = 0x1B43u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1B45u; break;
        case 0x1B45u:
            vm->cpu.ip = 0x1B45u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0080u));
            pc = 0x1B48u; break;
        case 0x1B48u:
            vm->cpu.ip = 0x1B48u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B4Bu; break;
        case 0x1B4Bu:
            vm->cpu.ip = 0x1B4Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1B4Eu; break;
        case 0x1B4Eu:
            vm->cpu.ip = 0x1B4Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF90u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B51u; break;
        case 0x1B51u:
            vm->cpu.ip = 0x1B51u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B53u; break;
        case 0x1B53u:
            vm->cpu.ip = 0x1B53u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF90u)));
            pc = 0x1B56u; break;
        case 0x1B56u:
            vm->cpu.ip = 0x1B56u;
            pc = pr_cc_be(&vm->cpu) ? 0x1B5Bu : 0x1B58u; break;
        case 0x1B58u:
            vm->cpu.ip = 0x1B58u;
            pc = 0x1D66u; break;
        case 0x1B5Bu:
            vm->cpu.ip = 0x1B5Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B5Eu; break;
        case 0x1B5Eu:
            vm->cpu.ip = 0x1B5Eu;
            pc = 0x1B63u; break;
        case 0x1B60u:
            vm->cpu.ip = 0x1B60u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1B63u; break;
        case 0x1B63u:
            vm->cpu.ip = 0x1B63u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B65u; break;
        case 0x1B65u:
            vm->cpu.ip = 0x1B65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B66u; break;
        case 0x1B66u:
            vm->cpu.ip = 0x1B66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x1B68u; break;
        case 0x1B68u:
            vm->cpu.ip = 0x1B68u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B69u; break;
        case 0x1B69u:
            vm->cpu.ip = 0x1B69u;
            st = pr_vm_call_far(vm, 0x1B6Eu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B6Eu:
            vm->cpu.ip = 0x1B6Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B71u; break;
        case 0x1B71u:
            vm->cpu.ip = 0x1B71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du))));
            pc = 0x1B74u; break;
        case 0x1B74u:
            vm->cpu.ip = 0x1B74u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1B76u; break;
        case 0x1B76u:
            vm->cpu.ip = 0x1B76u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1B7Bu : 0x1B78u; break;
        case 0x1B78u:
            vm->cpu.ip = 0x1B78u;
            pc = 0x1C35u; break;
        case 0x1B7Bu:
            vm->cpu.ip = 0x1B7Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Cu);
            pc = 0x1B7Du; break;
        case 0x1B7Du:
            vm->cpu.ip = 0x1B7Du;
            pc = pr_cc_be(&vm->cpu) ? 0x1B82u : 0x1B7Fu; break;
        case 0x1B7Fu:
            vm->cpu.ip = 0x1B7Fu;
            pc = 0x1C35u; break;
        case 0x1B82u:
            vm->cpu.ip = 0x1B82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B84u; break;
        case 0x1B84u:
            vm->cpu.ip = 0x1B84u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B85u; break;
        case 0x1B85u:
            vm->cpu.ip = 0x1B85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x1B87u; break;
        case 0x1B87u:
            vm->cpu.ip = 0x1B87u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B88u; break;
        case 0x1B88u:
            vm->cpu.ip = 0x1B88u;
            st = pr_vm_call_far(vm, 0x1B8Du, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B8Du:
            vm->cpu.ip = 0x1B8Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1B90u; break;
        case 0x1B90u:
            vm->cpu.ip = 0x1B90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Cu))));
            pc = 0x1B93u; break;
        case 0x1B93u:
            vm->cpu.ip = 0x1B93u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1B95u; break;
        case 0x1B95u:
            vm->cpu.ip = 0x1B95u;
            pc = pr_cc_b(&vm->cpu) ? 0x1B9Bu : 0x1B97u; break;
        case 0x1B97u:
            vm->cpu.ip = 0x1B97u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Fu);
            pc = 0x1B99u; break;
        case 0x1B99u:
            vm->cpu.ip = 0x1B99u;
            pc = pr_cc_be(&vm->cpu) ? 0x1BA3u : 0x1B9Bu; break;
        case 0x1B9Bu:
            vm->cpu.ip = 0x1B9Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x1B9Du; break;
        case 0x1B9Du:
            vm->cpu.ip = 0x1B9Du;
            pc = pr_cc_b(&vm->cpu) ? 0x1BB7u : 0x1B9Fu; break;
        case 0x1B9Fu:
            vm->cpu.ip = 0x1B9Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Bu);
            pc = 0x1BA1u; break;
        case 0x1BA1u:
            vm->cpu.ip = 0x1BA1u;
            pc = pr_cc_a(&vm->cpu) ? 0x1BB7u : 0x1BA3u; break;
        case 0x1BA3u:
            vm->cpu.ip = 0x1BA3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF9Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x2Du); }
            pc = 0x1BA7u; break;
        case 0x1BA7u:
            vm->cpu.ip = 0x1BA7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BAFu : 0x1BA9u; break;
        case 0x1BA9u:
            vm->cpu.ip = 0x1BA9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x3Bu));
            pc = 0x1BADu; break;
        case 0x1BADu:
            vm->cpu.ip = 0x1BADu;
            pc = 0x1BB5u; break;
        case 0x1BAFu:
            vm->cpu.ip = 0x1BAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Cu))));
            pc = 0x1BB2u; break;
        case 0x1BB2u:
            vm->cpu.ip = 0x1BB2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1BB5u; break;
        case 0x1BB5u:
            vm->cpu.ip = 0x1BB5u;
            pc = 0x1C32u; break;
        case 0x1BB7u:
            vm->cpu.ip = 0x1BB7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Cu);
            pc = 0x1BB9u; break;
        case 0x1BB9u:
            vm->cpu.ip = 0x1BB9u;
            pc = pr_cc_b(&vm->cpu) ? 0x1C0Au : 0x1BBBu; break;
        case 0x1BBBu:
            vm->cpu.ip = 0x1BBBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Au);
            pc = 0x1BBDu; break;
        case 0x1BBDu:
            vm->cpu.ip = 0x1BBDu;
            pc = pr_cc_a(&vm->cpu) ? 0x1C0Au : 0x1BBFu; break;
        case 0x1BBFu:
            vm->cpu.ip = 0x1BBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1BC1u; break;
        case 0x1BC1u:
            vm->cpu.ip = 0x1BC1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BC2u; break;
        case 0x1BC2u:
            vm->cpu.ip = 0x1BC2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1BC4u; break;
        case 0x1BC4u:
            vm->cpu.ip = 0x1BC4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BC5u; break;
        case 0x1BC5u:
            vm->cpu.ip = 0x1BC5u;
            st = pr_vm_call_far(vm, 0x1BCAu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BCAu:
            vm->cpu.ip = 0x1BCAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1BCDu; break;
        case 0x1BCDu:
            vm->cpu.ip = 0x1BCDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Cu))));
            pc = 0x1BD0u; break;
        case 0x1BD0u:
            vm->cpu.ip = 0x1BD0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1BD2u; break;
        case 0x1BD2u:
            vm->cpu.ip = 0x1BD2u;
            pc = pr_cc_b(&vm->cpu) ? 0x1BDEu : 0x1BD4u; break;
        case 0x1BD4u:
            vm->cpu.ip = 0x1BD4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1BD6u; break;
        case 0x1BD6u:
            vm->cpu.ip = 0x1BD6u;
            pc = pr_cc_a(&vm->cpu) ? 0x1BDEu : 0x1BD8u; break;
        case 0x1BD8u:
            vm->cpu.ip = 0x1BD8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x24u));
            pc = 0x1BDCu; break;
        case 0x1BDCu:
            vm->cpu.ip = 0x1BDCu;
            pc = 0x1C08u; break;
        case 0x1BDEu:
            vm->cpu.ip = 0x1BDEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x1BE0u; break;
        case 0x1BE0u:
            vm->cpu.ip = 0x1BE0u;
            pc = pr_cc_b(&vm->cpu) ? 0x1BECu : 0x1BE2u; break;
        case 0x1BE2u:
            vm->cpu.ip = 0x1BE2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x1BE4u; break;
        case 0x1BE4u:
            vm->cpu.ip = 0x1BE4u;
            pc = pr_cc_a(&vm->cpu) ? 0x1BECu : 0x1BE6u; break;
        case 0x1BE6u:
            vm->cpu.ip = 0x1BE6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x23u));
            pc = 0x1BEAu; break;
        case 0x1BEAu:
            vm->cpu.ip = 0x1BEAu;
            pc = 0x1C08u; break;
        case 0x1BECu:
            vm->cpu.ip = 0x1BECu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x1BEEu; break;
        case 0x1BEEu:
            vm->cpu.ip = 0x1BEEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1BF6u : 0x1BF0u; break;
        case 0x1BF0u:
            vm->cpu.ip = 0x1BF0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x22u));
            pc = 0x1BF4u; break;
        case 0x1BF4u:
            vm->cpu.ip = 0x1BF4u;
            pc = 0x1C08u; break;
        case 0x1BF6u:
            vm->cpu.ip = 0x1BF6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x1BF8u; break;
        case 0x1BF8u:
            vm->cpu.ip = 0x1BF8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C00u : 0x1BFAu; break;
        case 0x1BFAu:
            vm->cpu.ip = 0x1BFAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x25u));
            pc = 0x1BFEu; break;
        case 0x1BFEu:
            vm->cpu.ip = 0x1BFEu;
            pc = 0x1C08u; break;
        case 0x1C00u:
            vm->cpu.ip = 0x1C00u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Au);
            pc = 0x1C02u; break;
        case 0x1C02u:
            vm->cpu.ip = 0x1C02u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C08u : 0x1C04u; break;
        case 0x1C04u:
            vm->cpu.ip = 0x1C04u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x26u));
            pc = 0x1C08u; break;
        case 0x1C08u:
            vm->cpu.ip = 0x1C08u;
            pc = 0x1C32u; break;
        case 0x1C0Au:
            vm->cpu.ip = 0x1C0Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Bu);
            pc = 0x1C0Cu; break;
        case 0x1C0Cu:
            vm->cpu.ip = 0x1C0Cu;
            pc = pr_cc_b(&vm->cpu) ? 0x1C18u : 0x1C0Eu; break;
        case 0x1C0Eu:
            vm->cpu.ip = 0x1C0Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Eu);
            pc = 0x1C10u; break;
        case 0x1C10u:
            vm->cpu.ip = 0x1C10u;
            pc = pr_cc_a(&vm->cpu) ? 0x1C18u : 0x1C12u; break;
        case 0x1C12u:
            vm->cpu.ip = 0x1C12u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x49u));
            pc = 0x1C16u; break;
        case 0x1C16u:
            vm->cpu.ip = 0x1C16u;
            pc = 0x1C32u; break;
        case 0x1C18u:
            vm->cpu.ip = 0x1C18u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Fu);
            pc = 0x1C1Au; break;
        case 0x1C1Au:
            vm->cpu.ip = 0x1C1Au;
            pc = pr_cc_b(&vm->cpu) ? 0x1C26u : 0x1C1Cu; break;
        case 0x1C1Cu:
            vm->cpu.ip = 0x1C1Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x61u);
            pc = 0x1C1Eu; break;
        case 0x1C1Eu:
            vm->cpu.ip = 0x1C1Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x1C26u : 0x1C20u; break;
        case 0x1C20u:
            vm->cpu.ip = 0x1C20u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x5Du));
            pc = 0x1C24u; break;
        case 0x1C24u:
            vm->cpu.ip = 0x1C24u;
            pc = 0x1C32u; break;
        case 0x1C26u:
            vm->cpu.ip = 0x1C26u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x62u);
            pc = 0x1C28u; break;
        case 0x1C28u:
            vm->cpu.ip = 0x1C28u;
            pc = pr_cc_b(&vm->cpu) ? 0x1C32u : 0x1C2Au; break;
        case 0x1C2Au:
            vm->cpu.ip = 0x1C2Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x64u);
            pc = 0x1C2Cu; break;
        case 0x1C2Cu:
            vm->cpu.ip = 0x1C2Cu;
            pc = pr_cc_a(&vm->cpu) ? 0x1C32u : 0x1C2Eu; break;
        case 0x1C2Eu:
            vm->cpu.ip = 0x1C2Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x4Du));
            pc = 0x1C32u; break;
        case 0x1C32u:
            vm->cpu.ip = 0x1C32u;
            pc = 0x1CCDu; break;
        case 0x1C35u:
            vm->cpu.ip = 0x1C35u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Du);
            pc = 0x1C37u; break;
        case 0x1C37u:
            vm->cpu.ip = 0x1C37u;
            pc = pr_cc_b(&vm->cpu) ? 0x1C44u : 0x1C39u; break;
        case 0x1C39u:
            vm->cpu.ip = 0x1C39u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x55u);
            pc = 0x1C3Bu; break;
        case 0x1C3Bu:
            vm->cpu.ip = 0x1C3Bu;
            pc = pr_cc_a(&vm->cpu) ? 0x1C44u : 0x1C3Du; break;
        case 0x1C3Du:
            vm->cpu.ip = 0x1C3Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x3Du));
            pc = 0x1C41u; break;
        case 0x1C41u:
            vm->cpu.ip = 0x1C41u;
            pc = 0x1CCDu; break;
        case 0x1C44u:
            vm->cpu.ip = 0x1C44u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x1C46u; break;
        case 0x1C46u:
            vm->cpu.ip = 0x1C46u;
            pc = pr_cc_b(&vm->cpu) ? 0x1C52u : 0x1C48u; break;
        case 0x1C48u:
            vm->cpu.ip = 0x1C48u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Cu);
            pc = 0x1C4Au; break;
        case 0x1C4Au:
            vm->cpu.ip = 0x1C4Au;
            pc = pr_cc_a(&vm->cpu) ? 0x1C52u : 0x1C4Cu; break;
        case 0x1C4Cu:
            vm->cpu.ip = 0x1C4Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x3Eu));
            pc = 0x1C50u; break;
        case 0x1C50u:
            vm->cpu.ip = 0x1C50u;
            pc = 0x1CCDu; break;
        case 0x1C52u:
            vm->cpu.ip = 0x1C52u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Bu);
            pc = 0x1C54u; break;
        case 0x1C54u:
            vm->cpu.ip = 0x1C54u;
            pc = pr_cc_b(&vm->cpu) ? 0x1CC1u : 0x1C56u; break;
        case 0x1C56u:
            vm->cpu.ip = 0x1C56u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x62u);
            pc = 0x1C58u; break;
        case 0x1C58u:
            vm->cpu.ip = 0x1C58u;
            pc = pr_cc_a(&vm->cpu) ? 0x1CC1u : 0x1C5Au; break;
        case 0x1C5Au:
            vm->cpu.ip = 0x1C5Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1C5Cu; break;
        case 0x1C5Cu:
            vm->cpu.ip = 0x1C5Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C5Du; break;
        case 0x1C5Du:
            vm->cpu.ip = 0x1C5Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x10u));
            pc = 0x1C5Fu; break;
        case 0x1C5Fu:
            vm->cpu.ip = 0x1C5Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C60u; break;
        case 0x1C60u:
            vm->cpu.ip = 0x1C60u;
            st = pr_vm_call_far(vm, 0x1C65u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C65u:
            vm->cpu.ip = 0x1C65u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Eu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C68u; break;
        case 0x1C68u:
            vm->cpu.ip = 0x1C68u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Eu))));
            pc = 0x1C6Bu; break;
        case 0x1C6Bu:
            vm->cpu.ip = 0x1C6Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1C6Du; break;
        case 0x1C6Du:
            vm->cpu.ip = 0x1C6Du;
            pc = pr_cc_b(&vm->cpu) ? 0x1C79u : 0x1C6Fu; break;
        case 0x1C6Fu:
            vm->cpu.ip = 0x1C6Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x1C71u; break;
        case 0x1C71u:
            vm->cpu.ip = 0x1C71u;
            pc = pr_cc_a(&vm->cpu) ? 0x1C79u : 0x1C73u; break;
        case 0x1C73u:
            vm->cpu.ip = 0x1C73u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x47u));
            pc = 0x1C77u; break;
        case 0x1C77u:
            vm->cpu.ip = 0x1C77u;
            pc = 0x1CBFu; break;
        case 0x1C79u:
            vm->cpu.ip = 0x1C79u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x1C7Bu; break;
        case 0x1C7Bu:
            vm->cpu.ip = 0x1C7Bu;
            pc = pr_cc_b(&vm->cpu) ? 0x1C87u : 0x1C7Du; break;
        case 0x1C7Du:
            vm->cpu.ip = 0x1C7Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x1C7Fu; break;
        case 0x1C7Fu:
            vm->cpu.ip = 0x1C7Fu;
            pc = pr_cc_a(&vm->cpu) ? 0x1C87u : 0x1C81u; break;
        case 0x1C81u:
            vm->cpu.ip = 0x1C81u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x46u));
            pc = 0x1C85u; break;
        case 0x1C85u:
            vm->cpu.ip = 0x1C85u;
            pc = 0x1CBFu; break;
        case 0x1C87u:
            vm->cpu.ip = 0x1C87u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Au);
            pc = 0x1C89u; break;
        case 0x1C89u:
            vm->cpu.ip = 0x1C89u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C91u : 0x1C8Bu; break;
        case 0x1C8Bu:
            vm->cpu.ip = 0x1C8Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x54u));
            pc = 0x1C8Fu; break;
        case 0x1C8Fu:
            vm->cpu.ip = 0x1C8Fu;
            pc = 0x1CBFu; break;
        case 0x1C91u:
            vm->cpu.ip = 0x1C91u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Bu);
            pc = 0x1C93u; break;
        case 0x1C93u:
            vm->cpu.ip = 0x1C93u;
            pc = pr_cc_e(&vm->cpu) ? 0x1C99u : 0x1C95u; break;
        case 0x1C95u:
            vm->cpu.ip = 0x1C95u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Cu);
            pc = 0x1C97u; break;
        case 0x1C97u:
            vm->cpu.ip = 0x1C97u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C9Fu : 0x1C99u; break;
        case 0x1C99u:
            vm->cpu.ip = 0x1C99u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x4Eu));
            pc = 0x1C9Du; break;
        case 0x1C9Du:
            vm->cpu.ip = 0x1C9Du;
            pc = 0x1CBFu; break;
        case 0x1C9Fu:
            vm->cpu.ip = 0x1C9Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x1CA1u; break;
        case 0x1CA1u:
            vm->cpu.ip = 0x1CA1u;
            pc = pr_cc_e(&vm->cpu) ? 0x1CA7u : 0x1CA3u; break;
        case 0x1CA3u:
            vm->cpu.ip = 0x1CA3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Eu);
            pc = 0x1CA5u; break;
        case 0x1CA5u:
            vm->cpu.ip = 0x1CA5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CADu : 0x1CA7u; break;
        case 0x1CA7u:
            vm->cpu.ip = 0x1CA7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x4Fu));
            pc = 0x1CABu; break;
        case 0x1CABu:
            vm->cpu.ip = 0x1CABu;
            pc = 0x1CBFu; break;
        case 0x1CADu:
            vm->cpu.ip = 0x1CADu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Fu);
            pc = 0x1CAFu; break;
        case 0x1CAFu:
            vm->cpu.ip = 0x1CAFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CB7u : 0x1CB1u; break;
        case 0x1CB1u:
            vm->cpu.ip = 0x1CB1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x5Cu));
            pc = 0x1CB5u; break;
        case 0x1CB5u:
            vm->cpu.ip = 0x1CB5u;
            pc = 0x1CBFu; break;
        case 0x1CB7u:
            vm->cpu.ip = 0x1CB7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x1CB9u; break;
        case 0x1CB9u:
            vm->cpu.ip = 0x1CB9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CBFu : 0x1CBBu; break;
        case 0x1CBBu:
            vm->cpu.ip = 0x1CBBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x43u));
            pc = 0x1CBFu; break;
        case 0x1CBFu:
            vm->cpu.ip = 0x1CBFu;
            pc = 0x1CCDu; break;
        case 0x1CC1u:
            vm->cpu.ip = 0x1CC1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x63u);
            pc = 0x1CC3u; break;
        case 0x1CC3u:
            vm->cpu.ip = 0x1CC3u;
            pc = pr_cc_e(&vm->cpu) ? 0x1CC9u : 0x1CC5u; break;
        case 0x1CC5u:
            vm->cpu.ip = 0x1CC5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x64u);
            pc = 0x1CC7u; break;
        case 0x1CC7u:
            vm->cpu.ip = 0x1CC7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CCDu : 0x1CC9u; break;
        case 0x1CC9u:
            vm->cpu.ip = 0x1CC9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(0x45u));
            pc = 0x1CCDu; break;
        case 0x1CCDu:
            vm->cpu.ip = 0x1CCDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu))));
            pc = 0x1CD0u; break;
        case 0x1CD0u:
            vm->cpu.ip = 0x1CD0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CD1u; break;
        case 0x1CD1u:
            vm->cpu.ip = 0x1CD1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA7u));
            pc = 0x1CD4u; break;
        case 0x1CD4u:
            vm->cpu.ip = 0x1CD4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1CD5u; break;
        case 0x1CD5u:
            vm->cpu.ip = 0x1CD5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1CD6u; break;
        case 0x1CD6u:
            vm->cpu.ip = 0x1CD6u;
            st = pr_vm_call_far(vm, 0x1CDBu, 0x008Fu, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CDBu:
            vm->cpu.ip = 0x1CDBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1CDEu; break;
        case 0x1CDEu:
            vm->cpu.ip = 0x1CDEu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u))));
            pc = 0x1CE2u; break;
        case 0x1CE2u:
            vm->cpu.ip = 0x1CE2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D18u : 0x1CE4u; break;
        case 0x1CE4u:
            vm->cpu.ip = 0x1CE4u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1CE7u; break;
        case 0x1CE7u:
            vm->cpu.ip = 0x1CE7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CE8u; break;
        case 0x1CE8u:
            vm->cpu.ip = 0x1CE8u;
            st = pr_vm_call_far(vm, 0x1CEDu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CEDu:
            vm->cpu.ip = 0x1CEDu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6810u), (uint16_t)(vm->cpu.ax));
            pc = 0x1CF0u; break;
        case 0x1CF0u:
            vm->cpu.ip = 0x1CF0u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6812u), (uint16_t)(vm->cpu.dx));
            pc = 0x1CF4u; break;
        case 0x1CF4u:
            vm->cpu.ip = 0x1CF4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA7u));
            pc = 0x1CF7u; break;
        case 0x1CF7u:
            vm->cpu.ip = 0x1CF7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1CF8u; break;
        case 0x1CF8u:
            vm->cpu.ip = 0x1CF8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1CF9u; break;
        case 0x1CF9u:
            vm->cpu.ip = 0x1CF9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1CFDu; break;
        case 0x1CFDu:
            vm->cpu.ip = 0x1CFDu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1CFEu; break;
        case 0x1CFEu:
            vm->cpu.ip = 0x1CFEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1CFFu; break;
        case 0x1CFFu:
            vm->cpu.ip = 0x1CFFu;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1D02u; break;
        case 0x1D02u:
            vm->cpu.ip = 0x1D02u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D03u; break;
        case 0x1D03u:
            vm->cpu.ip = 0x1D03u;
            st = pr_vm_call_far(vm, 0x1D08u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D08u:
            vm->cpu.ip = 0x1D08u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1D0Cu; break;
        case 0x1D0Cu:
            vm->cpu.ip = 0x1D0Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1D0Eu; break;
        case 0x1D0Eu:
            vm->cpu.ip = 0x1D0Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1D12u; break;
        case 0x1D12u:
            vm->cpu.ip = 0x1D12u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x1D16u; break;
        case 0x1D16u:
            vm->cpu.ip = 0x1D16u;
            pc = 0x1D5Bu; break;
        case 0x1D18u:
            vm->cpu.ip = 0x1D18u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1D1Bu; break;
        case 0x1D1Bu:
            vm->cpu.ip = 0x1D1Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x1D1Fu; break;
        case 0x1D1Fu:
            vm->cpu.ip = 0x1D1Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA3u), (uint16_t)(vm->cpu.ax));
            pc = 0x1D22u; break;
        case 0x1D22u:
            vm->cpu.ip = 0x1D22u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA5u), (uint16_t)(vm->cpu.dx));
            pc = 0x1D25u; break;
        case 0x1D25u:
            vm->cpu.ip = 0x1D25u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1D28u; break;
        case 0x1D28u:
            vm->cpu.ip = 0x1D28u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D29u; break;
        case 0x1D29u:
            vm->cpu.ip = 0x1D29u;
            st = pr_vm_call_far(vm, 0x1D2Eu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D2Eu:
            vm->cpu.ip = 0x1D2Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6810u), (uint16_t)(vm->cpu.ax));
            pc = 0x1D31u; break;
        case 0x1D31u:
            vm->cpu.ip = 0x1D31u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6812u), (uint16_t)(vm->cpu.dx));
            pc = 0x1D35u; break;
        case 0x1D35u:
            vm->cpu.ip = 0x1D35u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA7u));
            pc = 0x1D38u; break;
        case 0x1D38u:
            vm->cpu.ip = 0x1D38u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D39u; break;
        case 0x1D39u:
            vm->cpu.ip = 0x1D39u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D3Au; break;
        case 0x1D3Au:
            vm->cpu.ip = 0x1D3Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1D3Eu; break;
        case 0x1D3Eu:
            vm->cpu.ip = 0x1D3Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1D3Fu; break;
        case 0x1D3Fu:
            vm->cpu.ip = 0x1D3Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D40u; break;
        case 0x1D40u:
            vm->cpu.ip = 0x1D40u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1D43u; break;
        case 0x1D43u:
            vm->cpu.ip = 0x1D43u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D44u; break;
        case 0x1D44u:
            vm->cpu.ip = 0x1D44u;
            st = pr_vm_call_far(vm, 0x1D49u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D49u:
            vm->cpu.ip = 0x1D49u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA3u)));
            pc = 0x1D4Cu; break;
        case 0x1D4Cu:
            vm->cpu.ip = 0x1D4Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA5u)));
            pc = 0x1D4Fu; break;
        case 0x1D4Fu:
            vm->cpu.ip = 0x1D4Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1D53u; break;
        case 0x1D53u:
            vm->cpu.ip = 0x1D53u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1D57u; break;
        case 0x1D57u:
            vm->cpu.ip = 0x1D57u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x1D5Bu; break;
        case 0x1D5Bu:
            vm->cpu.ip = 0x1D5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1D5Eu; break;
        case 0x1D5Eu:
            vm->cpu.ip = 0x1D5Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF90u)));
            pc = 0x1D61u; break;
        case 0x1D61u:
            vm->cpu.ip = 0x1D61u;
            pc = pr_cc_e(&vm->cpu) ? 0x1D66u : 0x1D63u; break;
        case 0x1D63u:
            vm->cpu.ip = 0x1D63u;
            pc = 0x1B60u; break;
        case 0x1D66u:
            vm->cpu.ip = 0x1D66u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x1D69u; break;
        case 0x1D69u:
            vm->cpu.ip = 0x1D69u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x1D6Du; break;
        case 0x1D6Du:
            vm->cpu.ip = 0x1D6Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x1D70u; break;
        case 0x1D70u:
            vm->cpu.ip = 0x1D70u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA1u), (uint16_t)(vm->cpu.dx));
            pc = 0x1D73u; break;
        case 0x1D73u:
            vm->cpu.ip = 0x1D73u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu)));
            pc = 0x1D76u; break;
        case 0x1D76u:
            vm->cpu.ip = 0x1D76u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA1u))));
            pc = 0x1D79u; break;
        case 0x1D79u:
            vm->cpu.ip = 0x1D79u;
            pc = pr_cc_e(&vm->cpu) ? 0x1DADu : 0x1D7Bu; break;
        case 0x1D7Bu:
            vm->cpu.ip = 0x1D7Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1D7Fu; break;
        case 0x1D7Fu:
            vm->cpu.ip = 0x1D7Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1D83u; break;
        case 0x1D83u:
            vm->cpu.ip = 0x1D83u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA1u)));
            pc = 0x1D86u; break;
        case 0x1D86u:
            vm->cpu.ip = 0x1D86u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu)));
            pc = 0x1D89u; break;
        case 0x1D89u:
            vm->cpu.ip = 0x1D89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D8Bu; break;
        case 0x1D8Bu:
            vm->cpu.ip = 0x1D8Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D8Cu; break;
        case 0x1D8Cu:
            vm->cpu.ip = 0x1D8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D8Eu; break;
        case 0x1D8Eu:
            vm->cpu.ip = 0x1D8Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D8Fu; break;
        case 0x1D8Fu:
            vm->cpu.ip = 0x1D8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D91u; break;
        case 0x1D91u:
            vm->cpu.ip = 0x1D91u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D92u; break;
        case 0x1D92u:
            vm->cpu.ip = 0x1D92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1D94u; break;
        case 0x1D94u:
            vm->cpu.ip = 0x1D94u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D95u; break;
        case 0x1D95u:
            vm->cpu.ip = 0x1D95u;
            st = pr_vm_call_far(vm, 0x1D9Au, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D9Au:
            vm->cpu.ip = 0x1D9Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu)));
            pc = 0x1D9Du; break;
        case 0x1D9Du:
            vm->cpu.ip = 0x1D9Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x1DA1u; break;
        case 0x1DA1u:
            vm->cpu.ip = 0x1DA1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x1DA5u; break;
        case 0x1DA5u:
            vm->cpu.ip = 0x1DA5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x1DA8u; break;
        case 0x1DA8u:
            vm->cpu.ip = 0x1DA8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA1u), (uint16_t)(vm->cpu.dx));
            pc = 0x1DABu; break;
        case 0x1DABu:
            vm->cpu.ip = 0x1DABu;
            pc = 0x1D73u; break;
        case 0x1DADu:
            vm->cpu.ip = 0x1DADu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1DAFu; break;
        case 0x1DAFu:
            vm->cpu.ip = 0x1DAFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1DB0u; break;
        case 0x1DB0u:
            vm->cpu.ip = 0x1DB0u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_19b0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_19b0(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
