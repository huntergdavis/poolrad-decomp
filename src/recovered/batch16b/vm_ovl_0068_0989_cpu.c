#include "poolrad/batch16b_vm.h"

/* OVL_0068_0989: canonical_seg=0x0068 entry=0x0989 reachable_end=0x0D4C (963 code B, 996 bound B) */
pr_vm_status pr_vm_body_ovl_0068_0989(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0989u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0989u:
            vm->cpu.ip = 0x0989u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x098Au; break;
        case 0x098Au:
            vm->cpu.ip = 0x098Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x098Cu; break;
        case 0x098Cu:
            vm->cpu.ip = 0x098Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x003Cu));
            pc = 0x098Fu; break;
        case 0x098Fu:
            vm->cpu.ip = 0x098Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0993u; break;
        case 0x0993u:
            vm->cpu.ip = 0x0993u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0995u; break;
        case 0x0995u:
            vm->cpu.ip = 0x0995u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0592u), (uint16_t)(vm->cpu.ax));
            pc = 0x099Au; break;
        case 0x099Au:
            vm->cpu.ip = 0x099Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49FAu))));
            pc = 0x099Du; break;
        case 0x099Du:
            vm->cpu.ip = 0x099Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x099Fu; break;
        case 0x099Fu:
            vm->cpu.ip = 0x099Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x09A4u : 0x09A1u; break;
        case 0x09A1u:
            vm->cpu.ip = 0x09A1u;
            pc = 0x0BACu; break;
        case 0x09A4u:
            vm->cpu.ip = 0x09A4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x09A8u; break;
        case 0x09A8u:
            vm->cpu.ip = 0x09A8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCDu));
            pc = 0x09ABu; break;
        case 0x09ABu:
            vm->cpu.ip = 0x09ABu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09ACu; break;
        case 0x09ACu:
            vm->cpu.ip = 0x09ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09ADu; break;
        case 0x09ADu:
            vm->cpu.ip = 0x09ADu;
            vm->cpu.di = (uint16_t)(0x097Au);
            pc = 0x09B0u; break;
        case 0x09B0u:
            vm->cpu.ip = 0x09B0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09B1u; break;
        case 0x09B1u:
            vm->cpu.ip = 0x09B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09B2u; break;
        case 0x09B2u:
            vm->cpu.ip = 0x09B2u;
            st = pr_vm_call_far(vm, 0x09B7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09B7u:
            vm->cpu.ip = 0x09B7u;
            vm->cpu.di = (uint16_t)(0x04B6u);
            pc = 0x09BAu; break;
        case 0x09BAu:
            vm->cpu.ip = 0x09BAu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x09BBu; break;
        case 0x09BBu:
            vm->cpu.ip = 0x09BBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09BCu; break;
        case 0x09BCu:
            vm->cpu.ip = 0x09BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x09BEu; break;
        case 0x09BEu:
            vm->cpu.ip = 0x09BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09BFu; break;
        case 0x09BFu:
            vm->cpu.ip = 0x09BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x09C1u; break;
        case 0x09C1u:
            vm->cpu.ip = 0x09C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C2u; break;
        case 0x09C2u:
            vm->cpu.ip = 0x09C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x09C4u; break;
        case 0x09C4u:
            vm->cpu.ip = 0x09C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C5u; break;
        case 0x09C5u:
            vm->cpu.ip = 0x09C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x09C7u; break;
        case 0x09C7u:
            vm->cpu.ip = 0x09C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C8u; break;
        case 0x09C8u:
            vm->cpu.ip = 0x09C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x09CAu; break;
        case 0x09CAu:
            vm->cpu.ip = 0x09CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09CBu; break;
        case 0x09CBu:
            vm->cpu.ip = 0x09CBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x09CEu; break;
        case 0x09CEu:
            vm->cpu.ip = 0x09CEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09CFu; break;
        case 0x09CFu:
            vm->cpu.ip = 0x09CFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D0u; break;
        case 0x09D0u:
            vm->cpu.ip = 0x09D0u;
            st = pr_vm_call_far(vm, 0x09D5u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09D5u:
            vm->cpu.ip = 0x09D5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09D8u; break;
        case 0x09D8u:
            vm->cpu.ip = 0x09D8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09DCu; break;
        case 0x09DCu:
            vm->cpu.ip = 0x09DCu;
            pc = pr_cc_e(&vm->cpu) ? 0x09E1u : 0x09DEu; break;
        case 0x09DEu:
            vm->cpu.ip = 0x09DEu;
            pc = 0x0AAAu; break;
        case 0x09E1u:
            vm->cpu.ip = 0x09E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x09E4u; break;
        case 0x09E4u:
            vm->cpu.ip = 0x09E4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x41u);
            pc = 0x09E6u; break;
        case 0x09E6u:
            vm->cpu.ip = 0x09E6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A2Du : 0x09E8u; break;
        case 0x09E8u:
            vm->cpu.ip = 0x09E8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x09ECu; break;
        case 0x09ECu:
            vm->cpu.ip = 0x09ECu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01F6u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A14u : 0x09F4u; break;
        case 0x09F4u:
            vm->cpu.ip = 0x09F4u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AACu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09F9u; break;
        case 0x09F9u:
            vm->cpu.ip = 0x09F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x09FBu; break;
        case 0x09FBu:
            vm->cpu.ip = 0x09FBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x09FEu : 0x09FDu; break;
        case 0x09FDu:
            vm->cpu.ip = 0x09FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x09FEu; break;
        case 0x09FEu:
            vm->cpu.ip = 0x09FEu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AACu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0A04u; break;
        case 0x0A04u:
            vm->cpu.ip = 0x0A04u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A05u; break;
        case 0x0A05u:
            vm->cpu.ip = 0x0A05u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0A08u; break;
        case 0x0A08u:
            vm->cpu.ip = 0x0A08u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A09u; break;
        case 0x0A09u:
            vm->cpu.ip = 0x0A09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A0Du; break;
        case 0x0A0Du:
            vm->cpu.ip = 0x0A0Du;
            st = pr_vm_call_far(vm, 0x0A12u, 0x03D5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A12u:
            vm->cpu.ip = 0x0A12u;
            pc = 0x0A2Bu; break;
        case 0x0A14u:
            vm->cpu.ip = 0x0A14u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC5u));
            pc = 0x0A17u; break;
        case 0x0A17u:
            vm->cpu.ip = 0x0A17u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A18u; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A19u; break;
        case 0x0A19u:
            vm->cpu.ip = 0x0A19u;
            vm->cpu.di = (uint16_t)(0x097Bu);
            pc = 0x0A1Cu; break;
        case 0x0A1Cu:
            vm->cpu.ip = 0x0A1Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A1Du; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A1Eu; break;
        case 0x0A1Eu:
            vm->cpu.ip = 0x0A1Eu;
            st = pr_vm_call_far(vm, 0x0A23u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A23u:
            vm->cpu.ip = 0x0A23u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0A25u; break;
        case 0x0A25u:
            vm->cpu.ip = 0x0A25u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A26u; break;
        case 0x0A26u:
            vm->cpu.ip = 0x0A26u;
            st = pr_vm_call_far(vm, 0x0A2Bu, 0x0709u, 0x0D68u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A2Bu:
            vm->cpu.ip = 0x0A2Bu;
            pc = 0x0AA7u; break;
        case 0x0A2Du:
            vm->cpu.ip = 0x0A2Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x43u);
            pc = 0x0A2Fu; break;
        case 0x0A2Fu:
            vm->cpu.ip = 0x0A2Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A44u : 0x0A31u; break;
        case 0x0A31u:
            vm->cpu.ip = 0x0A31u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0A35u; break;
        case 0x0A35u:
            vm->cpu.ip = 0x0A35u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A3Bu; break;
        case 0x0A3Bu:
            vm->cpu.ip = 0x0A3Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A42u : 0x0A3Du; break;
        case 0x0A3Du:
            vm->cpu.ip = 0x0A3Du;
            st = pr_vm_call_far(vm, 0x0A42u, 0x0075u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A42u:
            vm->cpu.ip = 0x0A42u;
            pc = 0x0AA7u; break;
        case 0x0A44u:
            vm->cpu.ip = 0x0A44u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x0A46u; break;
        case 0x0A46u:
            vm->cpu.ip = 0x0A46u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A54u : 0x0A48u; break;
        case 0x0A48u:
            vm->cpu.ip = 0x0A48u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD2u));
            pc = 0x0A4Bu; break;
        case 0x0A4Bu:
            vm->cpu.ip = 0x0A4Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A4Cu; break;
        case 0x0A4Cu:
            vm->cpu.ip = 0x0A4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A4Du; break;
        case 0x0A4Du:
            vm->cpu.ip = 0x0A4Du;
            st = pr_vm_call_far(vm, 0x0A52u, 0x0085u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A52u:
            vm->cpu.ip = 0x0A52u;
            pc = 0x0AA7u; break;
        case 0x0A54u:
            vm->cpu.ip = 0x0A54u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x0A56u; break;
        case 0x0A56u:
            vm->cpu.ip = 0x0A56u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A5Eu : 0x0A58u; break;
        case 0x0A58u:
            vm->cpu.ip = 0x0A58u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0A5Cu; break;
        case 0x0A5Cu:
            vm->cpu.ip = 0x0A5Cu;
            pc = 0x0AA7u; break;
        case 0x0A5Eu:
            vm->cpu.ip = 0x0A5Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x0A60u; break;
        case 0x0A60u:
            vm->cpu.ip = 0x0A60u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A79u : 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0A66u; break;
        case 0x0A66u:
            vm->cpu.ip = 0x0A66u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u)));
            pc = 0x0A6Bu; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x0A6Eu; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0A72u; break;
        case 0x0A72u:
            vm->cpu.ip = 0x0A72u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A77u; break;
        case 0x0A77u:
            vm->cpu.ip = 0x0A77u;
            pc = 0x0AA7u; break;
        case 0x0A79u:
            vm->cpu.ip = 0x0A79u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Cu);
            pc = 0x0A7Bu; break;
        case 0x0A7Bu:
            vm->cpu.ip = 0x0A7Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0AA7u : 0x0A7Du; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0A81u; break;
        case 0x0A81u:
            vm->cpu.ip = 0x0A81u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u)));
            pc = 0x0A86u; break;
        case 0x0A86u:
            vm->cpu.ip = 0x0A86u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, 0x0002u));
            pc = 0x0A89u; break;
        case 0x0A89u:
            vm->cpu.ip = 0x0A89u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0A8Du; break;
        case 0x0A8Du:
            vm->cpu.ip = 0x0A8Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A92u; break;
        case 0x0A92u:
            vm->cpu.ip = 0x0A92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A95u; break;
        case 0x0A95u:
            vm->cpu.ip = 0x0A95u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0A97u; break;
        case 0x0A97u:
            vm->cpu.ip = 0x0A97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A98u; break;
        case 0x0A98u:
            vm->cpu.ip = 0x0A98u;
            st = pr_vm_call_far(vm, 0x0A9Du, 0x008Cu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A9Du:
            vm->cpu.ip = 0x0A9Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49E5u)));
            pc = 0x0AA0u; break;
        case 0x0AA0u:
            vm->cpu.ip = 0x0AA0u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49EDu), (uint16_t)(vm->cpu.ax));
            pc = 0x0AA3u; break;
        case 0x0AA3u:
            vm->cpu.ip = 0x0AA3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0AA7u; break;
        case 0x0AA7u:
            vm->cpu.ip = 0x0AA7u;
            pc = 0x0B9Bu; break;
        case 0x0AAAu:
            vm->cpu.ip = 0x0AAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0AADu; break;
        case 0x0AADu:
            vm->cpu.ip = 0x0AADu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x0AAFu; break;
        case 0x0AAFu:
            vm->cpu.ip = 0x0AAFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0ABCu : 0x0AB1u; break;
        case 0x0AB1u:
            vm->cpu.ip = 0x0AB1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AB2u; break;
        case 0x0AB2u:
            vm->cpu.ip = 0x0AB2u;
            st = pr_vm_call_near(vm, 0x0AB5u, 0x068Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AB5u:
            vm->cpu.ip = 0x0AB5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0AB9u; break;
        case 0x0AB9u:
            vm->cpu.ip = 0x0AB9u;
            pc = 0x0B9Bu; break;
        case 0x0ABCu:
            vm->cpu.ip = 0x0ABCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x0ABEu; break;
        case 0x0ABEu:
            vm->cpu.ip = 0x0ABEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0AFAu : 0x0AC0u; break;
        case 0x0AC0u:
            vm->cpu.ip = 0x0AC0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0AC3u; break;
        case 0x0AC3u:
            vm->cpu.ip = 0x0AC3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0AC5u; break;
        case 0x0AC5u:
            vm->cpu.ip = 0x0AC5u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x0AC8u; break;
        case 0x0AC8u:
            vm->cpu.ip = 0x0AC8u;
            pr_vm_cwd(vm);
            pc = 0x0AC9u; break;
        case 0x0AC9u:
            vm->cpu.ip = 0x0AC9u;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x0ACCu; break;
        case 0x0ACCu:
            vm->cpu.ip = 0x0ACCu;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0ACEu; break;
        case 0x0ACEu:
            vm->cpu.ip = 0x0ACEu;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0ACFu; break;
        case 0x0ACFu:
            vm->cpu.ip = 0x0ACFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AD2u; break;
        case 0x0AD2u:
            vm->cpu.ip = 0x0AD2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0AD5u; break;
        case 0x0AD5u:
            vm->cpu.ip = 0x0AD5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AD6u; break;
        case 0x0AD6u:
            vm->cpu.ip = 0x0AD6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0AD9u; break;
        case 0x0AD9u:
            vm->cpu.ip = 0x0AD9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ADAu; break;
        case 0x0ADAu:
            vm->cpu.ip = 0x0ADAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0ADDu; break;
        case 0x0ADDu:
            vm->cpu.ip = 0x0ADDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ADEu; break;
        case 0x0ADEu:
            vm->cpu.ip = 0x0ADEu;
            st = pr_vm_call_far(vm, 0x0AE3u, 0x03D5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AE3u:
            vm->cpu.ip = 0x0AE3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AB0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AE6u; break;
        case 0x0AE6u:
            vm->cpu.ip = 0x0AE6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0AE9u; break;
        case 0x0AE9u:
            vm->cpu.ip = 0x0AE9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AEAu; break;
        case 0x0AEAu:
            vm->cpu.ip = 0x0AEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0AEDu; break;
        case 0x0AEDu:
            vm->cpu.ip = 0x0AEDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AEEu; break;
        case 0x0AEEu:
            vm->cpu.ip = 0x0AEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0AF1u; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AF2u; break;
        case 0x0AF2u:
            vm->cpu.ip = 0x0AF2u;
            st = pr_vm_call_far(vm, 0x0AF7u, 0x03D5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AF7u:
            vm->cpu.ip = 0x0AF7u;
            pc = 0x0B9Bu; break;
        case 0x0AFAu:
            vm->cpu.ip = 0x0AFAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x0AFCu; break;
        case 0x0AFCu:
            vm->cpu.ip = 0x0AFCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B40u : 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0B01u; break;
        case 0x0B01u:
            vm->cpu.ip = 0x0B01u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B03u; break;
        case 0x0B03u:
            vm->cpu.ip = 0x0B03u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0006u));
            pc = 0x0B06u; break;
        case 0x0B06u:
            vm->cpu.ip = 0x0B06u;
            pr_vm_cwd(vm);
            pc = 0x0B07u; break;
        case 0x0B07u:
            vm->cpu.ip = 0x0B07u;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x0B0Au; break;
        case 0x0B0Au:
            vm->cpu.ip = 0x0B0Au;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0B0Cu; break;
        case 0x0B0Cu:
            vm->cpu.ip = 0x0B0Cu;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0B0Du; break;
        case 0x0B0Du:
            vm->cpu.ip = 0x0B0Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B10u; break;
        case 0x0B10u:
            vm->cpu.ip = 0x0B10u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2628u)));
            pc = 0x0B14u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            st = pr_vm_call_far(vm, 0x0B19u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B19u:
            vm->cpu.ip = 0x0B19u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0B1Cu; break;
        case 0x0B1Cu:
            vm->cpu.ip = 0x0B1Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B1Du; break;
        case 0x0B1Du:
            vm->cpu.ip = 0x0B1Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0B20u; break;
        case 0x0B20u:
            vm->cpu.ip = 0x0B20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B21u; break;
        case 0x0B21u:
            vm->cpu.ip = 0x0B21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0B24u; break;
        case 0x0B24u:
            vm->cpu.ip = 0x0B24u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B25u; break;
        case 0x0B25u:
            vm->cpu.ip = 0x0B25u;
            st = pr_vm_call_far(vm, 0x0B2Au, 0x03D5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B2Au:
            vm->cpu.ip = 0x0B2Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AB0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B2Du; break;
        case 0x0B2Du:
            vm->cpu.ip = 0x0B2Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0B30u; break;
        case 0x0B30u:
            vm->cpu.ip = 0x0B30u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B31u; break;
        case 0x0B31u:
            vm->cpu.ip = 0x0B31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0B34u; break;
        case 0x0B34u:
            vm->cpu.ip = 0x0B34u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B35u; break;
        case 0x0B35u:
            vm->cpu.ip = 0x0B35u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0B38u; break;
        case 0x0B38u:
            vm->cpu.ip = 0x0B38u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            st = pr_vm_call_far(vm, 0x0B3Eu, 0x03D5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B3Eu:
            vm->cpu.ip = 0x0B3Eu;
            pc = 0x0B9Bu; break;
        case 0x0B40u:
            vm->cpu.ip = 0x0B40u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x0B42u; break;
        case 0x0B42u:
            vm->cpu.ip = 0x0B42u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B85u : 0x0B44u; break;
        case 0x0B44u:
            vm->cpu.ip = 0x0B44u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0B47u; break;
        case 0x0B47u:
            vm->cpu.ip = 0x0B47u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B49u; break;
        case 0x0B49u:
            vm->cpu.ip = 0x0B49u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0B4Au; break;
        case 0x0B4Au:
            vm->cpu.ip = 0x0B4Au;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0B4Bu; break;
        case 0x0B4Bu:
            vm->cpu.ip = 0x0B4Bu;
            pr_vm_cwd(vm);
            pc = 0x0B4Cu; break;
        case 0x0B4Cu:
            vm->cpu.ip = 0x0B4Cu;
            vm->cpu.cx = (uint16_t)(0x0008u);
            pc = 0x0B4Fu; break;
        case 0x0B4Fu:
            vm->cpu.ip = 0x0B4Fu;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0B51u; break;
        case 0x0B51u:
            vm->cpu.ip = 0x0B51u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0B52u; break;
        case 0x0B52u:
            vm->cpu.ip = 0x0B52u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B55u; break;
        case 0x0B55u:
            vm->cpu.ip = 0x0B55u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2628u)));
            pc = 0x0B59u; break;
        case 0x0B59u:
            vm->cpu.ip = 0x0B59u;
            st = pr_vm_call_far(vm, 0x0B5Eu, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B5Eu:
            vm->cpu.ip = 0x0B5Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0B61u; break;
        case 0x0B61u:
            vm->cpu.ip = 0x0B61u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B62u; break;
        case 0x0B62u:
            vm->cpu.ip = 0x0B62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0B65u; break;
        case 0x0B65u:
            vm->cpu.ip = 0x0B65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B66u; break;
        case 0x0B66u:
            vm->cpu.ip = 0x0B66u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0B69u; break;
        case 0x0B69u:
            vm->cpu.ip = 0x0B69u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B6Au; break;
        case 0x0B6Au:
            vm->cpu.ip = 0x0B6Au;
            st = pr_vm_call_far(vm, 0x0B6Fu, 0x03D5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B6Fu:
            vm->cpu.ip = 0x0B6Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AB0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B72u; break;
        case 0x0B72u:
            vm->cpu.ip = 0x0B72u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0B75u; break;
        case 0x0B75u:
            vm->cpu.ip = 0x0B75u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B76u; break;
        case 0x0B76u:
            vm->cpu.ip = 0x0B76u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0B79u; break;
        case 0x0B79u:
            vm->cpu.ip = 0x0B79u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B7Au; break;
        case 0x0B7Au:
            vm->cpu.ip = 0x0B7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0B7Du; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B7Eu; break;
        case 0x0B7Eu:
            vm->cpu.ip = 0x0B7Eu;
            st = pr_vm_call_far(vm, 0x0B83u, 0x03D5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B83u:
            vm->cpu.ip = 0x0B83u;
            pc = 0x0B9Bu; break;
        case 0x0B85u:
            vm->cpu.ip = 0x0B85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0B88u; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B89u; break;
        case 0x0B89u:
            vm->cpu.ip = 0x0B89u;
            st = pr_vm_call_far(vm, 0x0B8Eu, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B8Eu:
            vm->cpu.ip = 0x0B8Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0B92u; break;
        case 0x0B92u:
            vm->cpu.ip = 0x0B92u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0B96u; break;
        case 0x0B96u:
            vm->cpu.ip = 0x0B96u;
            st = pr_vm_call_far(vm, 0x0B9Bu, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0B9Bu:
            vm->cpu.ip = 0x0B9Bu;
            st = pr_vm_call_far(vm, 0x0BA0u, 0x00BAu, 0x290Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BA0u:
            vm->cpu.ip = 0x0BA0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0BA4u; break;
        case 0x0BA4u:
            vm->cpu.ip = 0x0BA4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BA9u : 0x0BA6u; break;
        case 0x0BA6u:
            vm->cpu.ip = 0x0BA6u;
            pc = 0x09A8u; break;
        case 0x0BA9u:
            vm->cpu.ip = 0x0BA9u;
            pc = 0x0D1Cu; break;
        case 0x0BACu:
            vm->cpu.ip = 0x0BACu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0BB3u : 0x0BB0u; break;
        case 0x0BB0u:
            vm->cpu.ip = 0x0BB0u;
            pc = 0x0D1Cu; break;
        case 0x0BB3u:
            vm->cpu.ip = 0x0BB3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x0BB5u; break;
        case 0x0BB5u:
            vm->cpu.ip = 0x0BB5u;
            pc = pr_cc_be(&vm->cpu) ? 0x0BBAu : 0x0BB7u; break;
        case 0x0BB7u:
            vm->cpu.ip = 0x0BB7u;
            pc = 0x0D1Cu; break;
        case 0x0BBAu:
            vm->cpu.ip = 0x0BBAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x0BBFu; break;
        case 0x0BBFu:
            vm->cpu.ip = 0x0BBFu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0C14u : 0x0BC1u; break;
        case 0x0BC1u:
            vm->cpu.ip = 0x0BC1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC9u));
            pc = 0x0BC4u; break;
        case 0x0BC4u:
            vm->cpu.ip = 0x0BC4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BC5u; break;
        case 0x0BC5u:
            vm->cpu.ip = 0x0BC5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BC6u; break;
        case 0x0BC6u:
            vm->cpu.ip = 0x0BC6u;
            vm->cpu.di = (uint16_t)(0x0984u);
            pc = 0x0BC9u; break;
        case 0x0BC9u:
            vm->cpu.ip = 0x0BC9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BCAu; break;
        case 0x0BCAu:
            vm->cpu.ip = 0x0BCAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BCBu; break;
        case 0x0BCBu:
            vm->cpu.ip = 0x0BCBu;
            st = pr_vm_call_far(vm, 0x0BD0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BD0u:
            vm->cpu.ip = 0x0BD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0BD2u; break;
        case 0x0BD2u:
            vm->cpu.ip = 0x0BD2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BD3u; break;
        case 0x0BD3u:
            vm->cpu.ip = 0x0BD3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x0BD5u; break;
        case 0x0BD5u:
            vm->cpu.ip = 0x0BD5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            st = pr_vm_call_far(vm, 0x0BDBu, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC9u));
            pc = 0x0BDEu; break;
        case 0x0BDEu:
            vm->cpu.ip = 0x0BDEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BDFu; break;
        case 0x0BDFu:
            vm->cpu.ip = 0x0BDFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BE0u; break;
        case 0x0BE0u:
            vm->cpu.ip = 0x0BE0u;
            vm->cpu.di = (uint16_t)(0x0984u);
            pc = 0x0BE3u; break;
        case 0x0BE3u:
            vm->cpu.ip = 0x0BE3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BE4u; break;
        case 0x0BE4u:
            vm->cpu.ip = 0x0BE4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BE5u; break;
        case 0x0BE5u:
            vm->cpu.ip = 0x0BE5u;
            st = pr_vm_call_far(vm, 0x0BEAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0BECu; break;
        case 0x0BECu:
            vm->cpu.ip = 0x0BECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BEDu; break;
        case 0x0BEDu:
            vm->cpu.ip = 0x0BEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0BEFu; break;
        case 0x0BEFu:
            vm->cpu.ip = 0x0BEFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BF0u; break;
        case 0x0BF0u:
            vm->cpu.ip = 0x0BF0u;
            st = pr_vm_call_far(vm, 0x0BF5u, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BF5u:
            vm->cpu.ip = 0x0BF5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC9u));
            pc = 0x0BF8u; break;
        case 0x0BF8u:
            vm->cpu.ip = 0x0BF8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0BF9u; break;
        case 0x0BF9u:
            vm->cpu.ip = 0x0BF9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BFAu; break;
        case 0x0BFAu:
            vm->cpu.ip = 0x0BFAu;
            vm->cpu.di = (uint16_t)(0x0984u);
            pc = 0x0BFDu; break;
        case 0x0BFDu:
            vm->cpu.ip = 0x0BFDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BFEu; break;
        case 0x0BFEu:
            vm->cpu.ip = 0x0BFEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0BFFu; break;
        case 0x0BFFu:
            vm->cpu.ip = 0x0BFFu;
            st = pr_vm_call_far(vm, 0x0C04u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C04u:
            vm->cpu.ip = 0x0C04u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0C06u; break;
        case 0x0C06u:
            vm->cpu.ip = 0x0C06u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C07u; break;
        case 0x0C07u:
            vm->cpu.ip = 0x0C07u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x0C09u; break;
        case 0x0C09u:
            vm->cpu.ip = 0x0C09u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C0Au; break;
        case 0x0C0Au:
            vm->cpu.ip = 0x0C0Au;
            st = pr_vm_call_far(vm, 0x0C0Fu, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C0Fu:
            vm->cpu.ip = 0x0C0Fu;
            st = pr_vm_call_far(vm, 0x0C14u, 0x00BAu, 0x2B5Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C14u:
            vm->cpu.ip = 0x0C14u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0C18u; break;
        case 0x0C18u:
            vm->cpu.ip = 0x0C18u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCDu));
            pc = 0x0C1Bu; break;
        case 0x0C1Bu:
            vm->cpu.ip = 0x0C1Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C1Cu; break;
        case 0x0C1Cu:
            vm->cpu.ip = 0x0C1Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C1Du; break;
        case 0x0C1Du:
            vm->cpu.ip = 0x0C1Du;
            vm->cpu.di = (uint16_t)(0x097Au);
            pc = 0x0C20u; break;
        case 0x0C20u:
            vm->cpu.ip = 0x0C20u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C21u; break;
        case 0x0C21u:
            vm->cpu.ip = 0x0C21u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C22u; break;
        case 0x0C22u:
            vm->cpu.ip = 0x0C22u;
            st = pr_vm_call_far(vm, 0x0C27u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C27u:
            vm->cpu.ip = 0x0C27u;
            vm->cpu.di = (uint16_t)(0x04DFu);
            pc = 0x0C2Au; break;
        case 0x0C2Au:
            vm->cpu.ip = 0x0C2Au;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0C2Bu; break;
        case 0x0C2Bu:
            vm->cpu.ip = 0x0C2Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C2Cu; break;
        case 0x0C2Cu:
            vm->cpu.ip = 0x0C2Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0C2Eu; break;
        case 0x0C2Eu:
            vm->cpu.ip = 0x0C2Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C2Fu; break;
        case 0x0C2Fu:
            vm->cpu.ip = 0x0C2Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0C31u; break;
        case 0x0C31u:
            vm->cpu.ip = 0x0C31u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C32u; break;
        case 0x0C32u:
            vm->cpu.ip = 0x0C32u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0C34u; break;
        case 0x0C34u:
            vm->cpu.ip = 0x0C34u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C35u; break;
        case 0x0C35u:
            vm->cpu.ip = 0x0C35u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0C37u; break;
        case 0x0C37u:
            vm->cpu.ip = 0x0C37u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C38u; break;
        case 0x0C38u:
            vm->cpu.ip = 0x0C38u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0C3Au; break;
        case 0x0C3Au:
            vm->cpu.ip = 0x0C3Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C3Bu; break;
        case 0x0C3Bu:
            vm->cpu.ip = 0x0C3Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0C3Eu; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C3Fu; break;
        case 0x0C3Fu:
            vm->cpu.ip = 0x0C3Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C40u; break;
        case 0x0C40u:
            vm->cpu.ip = 0x0C40u;
            st = pr_vm_call_far(vm, 0x0C45u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C45u:
            vm->cpu.ip = 0x0C45u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C48u; break;
        case 0x0C48u:
            vm->cpu.ip = 0x0C48u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0C4Cu; break;
        case 0x0C4Cu:
            vm->cpu.ip = 0x0C4Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CC1u : 0x0C4Eu; break;
        case 0x0C4Eu:
            vm->cpu.ip = 0x0C4Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0C51u; break;
        case 0x0C51u:
            vm->cpu.ip = 0x0C51u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x43u);
            pc = 0x0C53u; break;
        case 0x0C53u:
            vm->cpu.ip = 0x0C53u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C5Cu : 0x0C55u; break;
        case 0x0C55u:
            vm->cpu.ip = 0x0C55u;
            st = pr_vm_call_far(vm, 0x0C5Au, 0x0075u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C5Au:
            vm->cpu.ip = 0x0C5Au;
            pc = 0x0CBFu; break;
        case 0x0C5Cu:
            vm->cpu.ip = 0x0C5Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x0C5Eu; break;
        case 0x0C5Eu:
            vm->cpu.ip = 0x0C5Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C6Cu : 0x0C60u; break;
        case 0x0C60u:
            vm->cpu.ip = 0x0C60u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD2u));
            pc = 0x0C63u; break;
        case 0x0C63u:
            vm->cpu.ip = 0x0C63u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C64u; break;
        case 0x0C64u:
            vm->cpu.ip = 0x0C64u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C65u; break;
        case 0x0C65u:
            vm->cpu.ip = 0x0C65u;
            st = pr_vm_call_far(vm, 0x0C6Au, 0x0085u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C6Au:
            vm->cpu.ip = 0x0C6Au;
            pc = 0x0CBFu; break;
        case 0x0C6Cu:
            vm->cpu.ip = 0x0C6Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x0C6Eu; break;
        case 0x0C6Eu:
            vm->cpu.ip = 0x0C6Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C76u : 0x0C70u; break;
        case 0x0C70u:
            vm->cpu.ip = 0x0C70u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            pc = 0x0CBFu; break;
        case 0x0C76u:
            vm->cpu.ip = 0x0C76u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x0C78u; break;
        case 0x0C78u:
            vm->cpu.ip = 0x0C78u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C91u : 0x0C7Au; break;
        case 0x0C7Au:
            vm->cpu.ip = 0x0C7Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0C7Eu; break;
        case 0x0C7Eu:
            vm->cpu.ip = 0x0C7Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u)));
            pc = 0x0C83u; break;
        case 0x0C83u:
            vm->cpu.ip = 0x0C83u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x0C86u; break;
        case 0x0C86u:
            vm->cpu.ip = 0x0C86u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0C8Au; break;
        case 0x0C8Au:
            vm->cpu.ip = 0x0C8Au;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u), (uint16_t)(vm->cpu.ax));
            pc = 0x0C8Fu; break;
        case 0x0C8Fu:
            vm->cpu.ip = 0x0C8Fu;
            pc = 0x0CBFu; break;
        case 0x0C91u:
            vm->cpu.ip = 0x0C91u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Cu);
            pc = 0x0C93u; break;
        case 0x0C93u:
            vm->cpu.ip = 0x0C93u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CBFu : 0x0C95u; break;
        case 0x0C95u:
            vm->cpu.ip = 0x0C95u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0C99u; break;
        case 0x0C99u:
            vm->cpu.ip = 0x0C99u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u)));
            pc = 0x0C9Eu; break;
        case 0x0C9Eu:
            vm->cpu.ip = 0x0C9Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, 0x0002u));
            pc = 0x0CA1u; break;
        case 0x0CA1u:
            vm->cpu.ip = 0x0CA1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0CA5u; break;
        case 0x0CA5u:
            vm->cpu.ip = 0x0CA5u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u), (uint16_t)(vm->cpu.ax));
            pc = 0x0CAAu; break;
        case 0x0CAAu:
            vm->cpu.ip = 0x0CAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0CACu; break;
        case 0x0CACu:
            vm->cpu.ip = 0x0CACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CADu; break;
        case 0x0CADu:
            vm->cpu.ip = 0x0CADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0CAFu; break;
        case 0x0CAFu:
            vm->cpu.ip = 0x0CAFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CB0u; break;
        case 0x0CB0u:
            vm->cpu.ip = 0x0CB0u;
            st = pr_vm_call_far(vm, 0x0CB5u, 0x008Cu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CB5u:
            vm->cpu.ip = 0x0CB5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x49E5u)));
            pc = 0x0CB8u; break;
        case 0x0CB8u:
            vm->cpu.ip = 0x0CB8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x49EDu), (uint16_t)(vm->cpu.ax));
            pc = 0x0CBBu; break;
        case 0x0CBBu:
            vm->cpu.ip = 0x0CBBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0CBFu; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            pc = 0x0D0Eu; break;
        case 0x0CC1u:
            vm->cpu.ip = 0x0CC1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0CC5u; break;
        case 0x0CC5u:
            vm->cpu.ip = 0x0CC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0CC8u; break;
        case 0x0CC8u:
            vm->cpu.ip = 0x0CC8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x0CCAu; break;
        case 0x0CCAu:
            vm->cpu.ip = 0x0CCAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CD3u : 0x0CCCu; break;
        case 0x0CCCu:
            vm->cpu.ip = 0x0CCCu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu), (uint8_t)(0x00u));
            pc = 0x0CD1u; break;
        case 0x0CD1u:
            vm->cpu.ip = 0x0CD1u;
            pc = 0x0D0Eu; break;
        case 0x0CD3u:
            vm->cpu.ip = 0x0CD3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x0CD5u; break;
        case 0x0CD5u:
            vm->cpu.ip = 0x0CD5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CDEu : 0x0CD7u; break;
        case 0x0CD7u:
            vm->cpu.ip = 0x0CD7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu), (uint8_t)(0x02u));
            pc = 0x0CDCu; break;
        case 0x0CDCu:
            vm->cpu.ip = 0x0CDCu;
            pc = 0x0D0Eu; break;
        case 0x0CDEu:
            vm->cpu.ip = 0x0CDEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x0CE0u; break;
        case 0x0CE0u:
            vm->cpu.ip = 0x0CE0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CE9u : 0x0CE2u; break;
        case 0x0CE2u:
            vm->cpu.ip = 0x0CE2u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu), (uint8_t)(0x04u));
            pc = 0x0CE7u; break;
        case 0x0CE7u:
            vm->cpu.ip = 0x0CE7u;
            pc = 0x0D0Eu; break;
        case 0x0CE9u:
            vm->cpu.ip = 0x0CE9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x0CEBu; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0CF4u : 0x0CEDu; break;
        case 0x0CEDu:
            vm->cpu.ip = 0x0CEDu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu), (uint8_t)(0x06u));
            pc = 0x0CF2u; break;
        case 0x0CF2u:
            vm->cpu.ip = 0x0CF2u;
            pc = 0x0D0Eu; break;
        case 0x0CF4u:
            vm->cpu.ip = 0x0CF4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0CF7u; break;
        case 0x0CF7u:
            vm->cpu.ip = 0x0CF7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CF8u; break;
        case 0x0CF8u:
            vm->cpu.ip = 0x0CF8u;
            st = pr_vm_call_far(vm, 0x0CFDu, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CFDu:
            vm->cpu.ip = 0x0CFDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0D01u; break;
        case 0x0D01u:
            vm->cpu.ip = 0x0D01u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0D05u; break;
        case 0x0D05u:
            vm->cpu.ip = 0x0D05u;
            st = pr_vm_call_far(vm, 0x0D0Au, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D0Au:
            vm->cpu.ip = 0x0D0Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0D0Eu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            st = pr_vm_call_far(vm, 0x0D13u, 0x00BAu, 0x290Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D13u:
            vm->cpu.ip = 0x0D13u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D17u; break;
        case 0x0D17u:
            vm->cpu.ip = 0x0D17u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D1Cu : 0x0D19u; break;
        case 0x0D19u:
            vm->cpu.ip = 0x0D19u;
            pc = 0x0C18u; break;
        case 0x0D1Cu:
            vm->cpu.ip = 0x0D1Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49FAu))));
            pc = 0x0D1Fu; break;
        case 0x0D1Fu:
            vm->cpu.ip = 0x0D1Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D22u; break;
        case 0x0D22u:
            vm->cpu.ip = 0x0D22u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0D27u; break;
        case 0x0D27u:
            vm->cpu.ip = 0x0D27u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0D3Fu : 0x0D29u; break;
        case 0x0D29u:
            vm->cpu.ip = 0x0D29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0D2Bu; break;
        case 0x0D2Bu:
            vm->cpu.ip = 0x0D2Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D2Cu; break;
        case 0x0D2Cu:
            vm->cpu.ip = 0x0D2Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0D2Eu; break;
        case 0x0D2Eu:
            vm->cpu.ip = 0x0D2Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D2Fu; break;
        case 0x0D2Fu:
            vm->cpu.ip = 0x0D2Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0D31u; break;
        case 0x0D31u:
            vm->cpu.ip = 0x0D31u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D32u; break;
        case 0x0D32u:
            vm->cpu.ip = 0x0D32u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0D34u; break;
        case 0x0D34u:
            vm->cpu.ip = 0x0D34u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D35u; break;
        case 0x0D35u:
            vm->cpu.ip = 0x0D35u;
            st = pr_vm_call_far(vm, 0x0D3Au, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D3Au:
            vm->cpu.ip = 0x0D3Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E4u), (uint8_t)(0x01u));
            pc = 0x0D3Fu; break;
        case 0x0D3Fu:
            vm->cpu.ip = 0x0D3Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0D42u; break;
        case 0x0D42u:
            vm->cpu.ip = 0x0D42u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0D45u; break;
        case 0x0D45u:
            vm->cpu.ip = 0x0D45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0D48u; break;
        case 0x0D48u:
            vm->cpu.ip = 0x0D48u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0D4Au; break;
        case 0x0D4Au:
            vm->cpu.ip = 0x0D4Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0D4Bu; break;
        case 0x0D4Bu:
            vm->cpu.ip = 0x0D4Bu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0068_0989(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0068u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0068_0989(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
