#include "poolrad/batch16b_vm.h"

/* OVL_005E_0D23: canonical_seg=0x005E entry=0x0D23 reachable_end=0x0E52 (303 code B, 303 bound B) */
pr_vm_status pr_vm_body_ovl_005e_0d23(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0D23u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0D23u:
            vm->cpu.ip = 0x0D23u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0D24u; break;
        case 0x0D24u:
            vm->cpu.ip = 0x0D24u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0D26u; break;
        case 0x0D26u:
            vm->cpu.ip = 0x0D26u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x0D29u; break;
        case 0x0D29u:
            vm->cpu.ip = 0x0D29u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D30u; break;
        case 0x0D30u:
            vm->cpu.ip = 0x0D30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0113u))));
            pc = 0x0D35u; break;
        case 0x0D35u:
            vm->cpu.ip = 0x0D35u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D38u; break;
        case 0x0D38u:
            vm->cpu.ip = 0x0D38u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D3Bu; break;
        case 0x0D3Bu:
            vm->cpu.ip = 0x0D3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A1u))));
            pc = 0x0D40u; break;
        case 0x0D40u:
            vm->cpu.ip = 0x0D40u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D43u; break;
        case 0x0D43u:
            vm->cpu.ip = 0x0D43u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0113u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0D4Bu; break;
        case 0x0D4Bu:
            vm->cpu.ip = 0x0D4Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D4Eu; break;
        case 0x0D4Eu:
            vm->cpu.ip = 0x0D4Eu;
            st = pr_vm_call_far(vm, 0x0D53u, 0x00BAu, 0x2E03u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D53u:
            vm->cpu.ip = 0x0D53u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D55u; break;
        case 0x0D55u:
            vm->cpu.ip = 0x0D55u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D9Cu : 0x0D57u; break;
        case 0x0D57u:
            vm->cpu.ip = 0x0D57u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0D5Au; break;
        case 0x0D5Au:
            vm->cpu.ip = 0x0D5Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D5Du; break;
        case 0x0D5Du:
            vm->cpu.ip = 0x0D5Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x0D60u; break;
        case 0x0D60u:
            vm->cpu.ip = 0x0D60u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0D61u; break;
        case 0x0D61u:
            vm->cpu.ip = 0x0D61u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D62u; break;
        case 0x0D62u:
            vm->cpu.ip = 0x0D62u;
            st = pr_vm_call_far(vm, 0x0D67u, 0x00BAu, 0x2E8Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D67u:
            vm->cpu.ip = 0x0D67u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D69u; break;
        case 0x0D69u:
            vm->cpu.ip = 0x0D69u;
            pc = pr_cc_e(&vm->cpu) ? 0x0D9Cu : 0x0D6Bu; break;
        case 0x0D6Bu:
            vm->cpu.ip = 0x0D6Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x0D6Fu; break;
        case 0x0D6Fu:
            vm->cpu.ip = 0x0D6Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D72u; break;
        case 0x0D72u:
            vm->cpu.ip = 0x0D72u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x0D77u; break;
        case 0x0D77u:
            vm->cpu.ip = 0x0D77u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x0D7Bu; break;
        case 0x0D7Bu:
            vm->cpu.ip = 0x0D7Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0D7Du; break;
        case 0x0D7Du:
            vm->cpu.ip = 0x0D7Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0D7Fu; break;
        case 0x0D7Fu:
            vm->cpu.ip = 0x0D7Fu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0D81u; break;
        case 0x0D81u:
            vm->cpu.ip = 0x0D81u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0D83u; break;
        case 0x0D83u:
            vm->cpu.ip = 0x0D83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5587u))));
            pc = 0x0D87u; break;
        case 0x0D87u:
            vm->cpu.ip = 0x0D87u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D8Au; break;
        case 0x0D8Au:
            vm->cpu.ip = 0x0D8Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0D8Eu; break;
        case 0x0D8Eu:
            vm->cpu.ip = 0x0D8Eu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0D94u : 0x0D90u; break;
        case 0x0D90u:
            vm->cpu.ip = 0x0D90u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x02u));
            pc = 0x0D94u; break;
        case 0x0D94u:
            vm->cpu.ip = 0x0D94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0D97u; break;
        case 0x0D97u:
            vm->cpu.ip = 0x0D97u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D9Au; break;
        case 0x0D9Au:
            vm->cpu.ip = 0x0D9Au;
            pc = 0x0DA7u; break;
        case 0x0D9Cu:
            vm->cpu.ip = 0x0D9Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0D9Fu; break;
        case 0x0D9Fu:
            vm->cpu.ip = 0x0D9Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0113u))));
            pc = 0x0DA4u; break;
        case 0x0DA4u:
            vm->cpu.ip = 0x0DA4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DA7u; break;
        case 0x0DA7u:
            vm->cpu.ip = 0x0DA7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Du), (uint8_t)(0x00u));
            pc = 0x0DACu; break;
        case 0x0DACu:
            vm->cpu.ip = 0x0DACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x0DAEu; break;
        case 0x0DAEu:
            vm->cpu.ip = 0x0DAEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DAFu; break;
        case 0x0DAFu:
            vm->cpu.ip = 0x0DAFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0DB2u; break;
        case 0x0DB2u:
            vm->cpu.ip = 0x0DB2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0DB5u; break;
        case 0x0DB5u:
            vm->cpu.ip = 0x0DB5u;
            st = pr_vm_call_far(vm, 0x0DBAu, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DBAu:
            vm->cpu.ip = 0x0DBAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Au))));
            pc = 0x0DBDu; break;
        case 0x0DBDu:
            vm->cpu.ip = 0x0DBDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0DBEu; break;
        case 0x0DBEu:
            vm->cpu.ip = 0x0DBEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0DBFu; break;
        case 0x0DBFu:
            vm->cpu.ip = 0x0DBFu;
            st = pr_vm_call_near(vm, 0x0DC2u, 0x0E52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0DC2u:
            vm->cpu.ip = 0x0DC2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DC5u; break;
        case 0x0DC5u:
            vm->cpu.ip = 0x0DC5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0DC9u; break;
        case 0x0DC9u:
            vm->cpu.ip = 0x0DC9u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E03u : 0x0DCBu; break;
        case 0x0DCBu:
            vm->cpu.ip = 0x0DCBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0DCEu; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0DD1u; break;
        case 0x0DD1u:
            vm->cpu.ip = 0x0DD1u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E03u : 0x0DD3u; break;
        case 0x0DD3u:
            vm->cpu.ip = 0x0DD3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x0DD7u; break;
        case 0x0DD7u:
            vm->cpu.ip = 0x0DD7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0DDAu; break;
        case 0x0DDAu:
            vm->cpu.ip = 0x0DDAu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x0DDDu; break;
        case 0x0DDDu:
            vm->cpu.ip = 0x0DDDu;
            pc = pr_cc_e(&vm->cpu) ? 0x0DF5u : 0x0DDFu; break;
        case 0x0DDFu:
            vm->cpu.ip = 0x0DDFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0DE2u; break;
        case 0x0DE2u:
            vm->cpu.ip = 0x0DE2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0039u))));
            pc = 0x0DE6u; break;
        case 0x0DE6u:
            vm->cpu.ip = 0x0DE6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x0DE9u; break;
        case 0x0DE9u:
            vm->cpu.ip = 0x0DE9u;
            pc = pr_cc_be(&vm->cpu) ? 0x0DF5u : 0x0DEBu; break;
        case 0x0DEBu:
            vm->cpu.ip = 0x0DEBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x0DEEu; break;
        case 0x0DEEu:
            vm->cpu.ip = 0x0DEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0039u))));
            pc = 0x0DF2u; break;
        case 0x0DF2u:
            vm->cpu.ip = 0x0DF2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DF5u; break;
        case 0x0DF5u:
            vm->cpu.ip = 0x0DF5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0DF8u; break;
        case 0x0DF8u:
            vm->cpu.ip = 0x0DF8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu)));
            pc = 0x0DFBu; break;
        case 0x0DFBu:
            vm->cpu.ip = 0x0DFBu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0E03u : 0x0DFDu; break;
        case 0x0DFDu:
            vm->cpu.ip = 0x0DFDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0E00u; break;
        case 0x0E00u:
            vm->cpu.ip = 0x0E00u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E03u; break;
        case 0x0E03u:
            vm->cpu.ip = 0x0E03u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E06u; break;
        case 0x0E06u:
            vm->cpu.ip = 0x0E06u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0E0Bu; break;
        case 0x0E0Bu:
            vm->cpu.ip = 0x0E0Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E10u; break;
        case 0x0E10u:
            vm->cpu.ip = 0x0E10u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E41u : 0x0E12u; break;
        case 0x0E12u:
            vm->cpu.ip = 0x0E12u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0E15u; break;
        case 0x0E15u:
            vm->cpu.ip = 0x0E15u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0E18u; break;
        case 0x0E18u:
            vm->cpu.ip = 0x0E18u;
            pc = pr_cc_b(&vm->cpu) ? 0x0E41u : 0x0E1Au; break;
        case 0x0E1Au:
            vm->cpu.ip = 0x0E1Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E1Du; break;
        case 0x0E1Du:
            vm->cpu.ip = 0x0E1Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0E22u; break;
        case 0x0E22u:
            vm->cpu.ip = 0x0E22u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E27u; break;
        case 0x0E27u:
            vm->cpu.ip = 0x0E27u;
            pc = pr_cc_e(&vm->cpu) ? 0x0E4Cu : 0x0E29u; break;
        case 0x0E29u:
            vm->cpu.ip = 0x0E29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0E2Cu; break;
        case 0x0E2Cu:
            vm->cpu.ip = 0x0E2Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0E2Eu; break;
        case 0x0E2Eu:
            vm->cpu.ip = 0x0E2Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0E30u; break;
        case 0x0E30u:
            vm->cpu.ip = 0x0E30u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0E32u; break;
        case 0x0E32u:
            vm->cpu.ip = 0x0E32u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0E35u; break;
        case 0x0E35u:
            vm->cpu.ip = 0x0E35u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0E37u; break;
        case 0x0E37u:
            vm->cpu.ip = 0x0E37u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x0E39u; break;
        case 0x0E39u:
            vm->cpu.ip = 0x0E39u;
            pc = pr_cc_ge(&vm->cpu) ? 0x0E4Cu : 0x0E3Bu; break;
        case 0x0E3Bu:
            vm->cpu.ip = 0x0E3Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0E3Fu; break;
        case 0x0E3Fu:
            vm->cpu.ip = 0x0E3Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0E4Cu : 0x0E41u; break;
        case 0x0E41u:
            vm->cpu.ip = 0x0E41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0E44u; break;
        case 0x0E44u:
            vm->cpu.ip = 0x0E44u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0E47u; break;
        case 0x0E47u:
            vm->cpu.ip = 0x0E47u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0113u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0E4Cu; break;
        case 0x0E4Cu:
            vm->cpu.ip = 0x0E4Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0E4Eu; break;
        case 0x0E4Eu:
            vm->cpu.ip = 0x0E4Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0E4Fu; break;
        case 0x0E4Fu:
            vm->cpu.ip = 0x0E4Fu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_0d23(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_0d23(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
