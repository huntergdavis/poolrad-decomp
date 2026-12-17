#include "poolrad/batch16c_vm.h"

/* OVL_007F_19B2: canonical_seg=0x007F entry=0x19B2 reachable_end=0x2256 (2212 code B, 2212 bound B) */
pr_vm_status pr_vm_body_ovl_007f_19b2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x19B2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x19B2u:
            vm->cpu.ip = 0x19B2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x19B3u; break;
        case 0x19B3u:
            vm->cpu.ip = 0x19B3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x19B5u; break;
        case 0x19B5u:
            vm->cpu.ip = 0x19B5u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x01B6u));
            pc = 0x19B9u; break;
        case 0x19B9u:
            vm->cpu.ip = 0x19B9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x19BCu; break;
        case 0x19BCu:
            vm->cpu.ip = 0x19BCu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x19C0u; break;
        case 0x19C0u:
            vm->cpu.ip = 0x19C0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x19C4u; break;
        case 0x19C4u:
            vm->cpu.ip = 0x19C4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0092u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x19CAu; break;
        case 0x19CAu:
            vm->cpu.ip = 0x19CAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x19F7u : 0x19CCu; break;
        case 0x19CCu:
            vm->cpu.ip = 0x19CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x19D0u; break;
        case 0x19D0u:
            vm->cpu.ip = 0x19D0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0094u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x19D6u; break;
        case 0x19D6u:
            vm->cpu.ip = 0x19D6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x19F7u : 0x19D8u; break;
        case 0x19D8u:
            vm->cpu.ip = 0x19D8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF38u));
            pc = 0x19DCu; break;
        case 0x19DCu:
            vm->cpu.ip = 0x19DCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x19DDu; break;
        case 0x19DDu:
            vm->cpu.ip = 0x19DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19DEu; break;
        case 0x19DEu:
            vm->cpu.ip = 0x19DEu;
            vm->cpu.di = (uint16_t)(0x18E0u);
            pc = 0x19E1u; break;
        case 0x19E1u:
            vm->cpu.ip = 0x19E1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19E2u; break;
        case 0x19E2u:
            vm->cpu.ip = 0x19E2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19E3u; break;
        case 0x19E3u:
            vm->cpu.ip = 0x19E3u;
            st = pr_vm_call_far(vm, 0x19E8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19E8u:
            vm->cpu.ip = 0x19E8u;
            st = pr_vm_call_far(vm, 0x19EDu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19EDu:
            vm->cpu.ip = 0x19EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x19F0u; break;
        case 0x19F0u:
            vm->cpu.ip = 0x19F0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x19F4u; break;
        case 0x19F4u:
            vm->cpu.ip = 0x19F4u;
            pc = 0x2250u; break;
        case 0x19F7u:
            vm->cpu.ip = 0x19F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x19FBu; break;
        case 0x19FBu:
            vm->cpu.ip = 0x19FBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0092u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1A01u; break;
        case 0x1A01u:
            vm->cpu.ip = 0x1A01u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A17u : 0x1A03u; break;
        case 0x1A03u:
            vm->cpu.ip = 0x1A03u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1A07u; break;
        case 0x1A07u:
            vm->cpu.ip = 0x1A07u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0094u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1A0Du; break;
        case 0x1A0Du:
            vm->cpu.ip = 0x1A0Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A17u : 0x1A0Fu; break;
        case 0x1A0Fu:
            vm->cpu.ip = 0x1A0Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Du), (uint8_t)(0x01u));
            pc = 0x1A14u; break;
        case 0x1A14u:
            vm->cpu.ip = 0x1A14u;
            pc = 0x2246u; break;
        case 0x1A17u:
            vm->cpu.ip = 0x1A17u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Du), (uint8_t)(0x00u));
            pc = 0x1A1Cu; break;
        case 0x1A1Cu:
            vm->cpu.ip = 0x1A1Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1A20u; break;
        case 0x1A20u:
            vm->cpu.ip = 0x1A20u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0092u)));
            pc = 0x1A25u; break;
        case 0x1A25u:
            vm->cpu.ip = 0x1A25u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1A27u; break;
        case 0x1A27u:
            vm->cpu.ip = 0x1A27u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1A28u; break;
        case 0x1A28u:
            vm->cpu.ip = 0x1A28u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A29u; break;
        case 0x1A29u:
            vm->cpu.ip = 0x1A29u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1A2Bu; break;
        case 0x1A2Bu:
            vm->cpu.ip = 0x1A2Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A2Cu; break;
        case 0x1A2Cu:
            vm->cpu.ip = 0x1A2Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1A2Fu; break;
        case 0x1A2Fu:
            vm->cpu.ip = 0x1A2Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A30u; break;
        case 0x1A30u:
            vm->cpu.ip = 0x1A30u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A31u; break;
        case 0x1A31u:
            vm->cpu.ip = 0x1A31u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1A34u; break;
        case 0x1A34u:
            vm->cpu.ip = 0x1A34u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A35u; break;
        case 0x1A35u:
            vm->cpu.ip = 0x1A35u;
            st = pr_vm_call_far(vm, 0x1A3Au, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A3Au:
            vm->cpu.ip = 0x1A3Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1A3Eu; break;
        case 0x1A3Eu:
            vm->cpu.ip = 0x1A3Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0094u)));
            pc = 0x1A43u; break;
        case 0x1A43u:
            vm->cpu.ip = 0x1A43u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1A45u; break;
        case 0x1A45u:
            vm->cpu.ip = 0x1A45u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1A46u; break;
        case 0x1A46u:
            vm->cpu.ip = 0x1A46u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A47u; break;
        case 0x1A47u:
            vm->cpu.ip = 0x1A47u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1A49u; break;
        case 0x1A49u:
            vm->cpu.ip = 0x1A49u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A4Au; break;
        case 0x1A4Au:
            vm->cpu.ip = 0x1A4Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x1A4Du; break;
        case 0x1A4Du:
            vm->cpu.ip = 0x1A4Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A4Eu; break;
        case 0x1A4Eu:
            vm->cpu.ip = 0x1A4Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A4Fu; break;
        case 0x1A4Fu:
            vm->cpu.ip = 0x1A4Fu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1A52u; break;
        case 0x1A52u:
            vm->cpu.ip = 0x1A52u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A53u; break;
        case 0x1A53u:
            vm->cpu.ip = 0x1A53u;
            st = pr_vm_call_far(vm, 0x1A58u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A58u:
            vm->cpu.ip = 0x1A58u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1A5Cu; break;
        case 0x1A5Cu:
            vm->cpu.ip = 0x1A5Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0092u)));
            pc = 0x1A61u; break;
        case 0x1A61u:
            vm->cpu.ip = 0x1A61u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0000u);
            pc = 0x1A64u; break;
        case 0x1A64u:
            vm->cpu.ip = 0x1A64u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A6Cu : 0x1A66u; break;
        case 0x1A66u:
            vm->cpu.ip = 0x1A66u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD7u), (uint8_t)(0x00u));
            pc = 0x1A6Au; break;
        case 0x1A6Au:
            vm->cpu.ip = 0x1A6Au;
            pc = 0x1AC3u; break;
        case 0x1A6Cu:
            vm->cpu.ip = 0x1A6Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0001u);
            pc = 0x1A6Fu; break;
        case 0x1A6Fu:
            vm->cpu.ip = 0x1A6Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A9Bu : 0x1A71u; break;
        case 0x1A71u:
            vm->cpu.ip = 0x1A71u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE4Bu));
            pc = 0x1A75u; break;
        case 0x1A75u:
            vm->cpu.ip = 0x1A75u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A76u; break;
        case 0x1A76u:
            vm->cpu.ip = 0x1A76u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A77u; break;
        case 0x1A77u:
            vm->cpu.ip = 0x1A77u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1A7Au; break;
        case 0x1A7Au:
            vm->cpu.ip = 0x1A7Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A7Bu; break;
        case 0x1A7Bu:
            vm->cpu.ip = 0x1A7Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A7Cu; break;
        case 0x1A7Cu:
            vm->cpu.ip = 0x1A7Cu;
            st = pr_vm_call_far(vm, 0x1A81u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A81u:
            vm->cpu.ip = 0x1A81u;
            vm->cpu.di = (uint16_t)(0x18F3u);
            pc = 0x1A84u; break;
        case 0x1A84u:
            vm->cpu.ip = 0x1A84u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A85u; break;
        case 0x1A85u:
            vm->cpu.ip = 0x1A85u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A86u; break;
        case 0x1A86u:
            vm->cpu.ip = 0x1A86u;
            st = pr_vm_call_far(vm, 0x1A8Bu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A8Bu:
            vm->cpu.ip = 0x1A8Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1A8Eu; break;
        case 0x1A8Eu:
            vm->cpu.ip = 0x1A8Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A8Fu; break;
        case 0x1A8Fu:
            vm->cpu.ip = 0x1A8Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A90u; break;
        case 0x1A90u:
            vm->cpu.ip = 0x1A90u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1A93u; break;
        case 0x1A93u:
            vm->cpu.ip = 0x1A93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A94u; break;
        case 0x1A94u:
            vm->cpu.ip = 0x1A94u;
            st = pr_vm_call_far(vm, 0x1A99u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A99u:
            vm->cpu.ip = 0x1A99u;
            pc = 0x1AC3u; break;
        case 0x1A9Bu:
            vm->cpu.ip = 0x1A9Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE4Bu));
            pc = 0x1A9Fu; break;
        case 0x1A9Fu:
            vm->cpu.ip = 0x1A9Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AA0u; break;
        case 0x1AA0u:
            vm->cpu.ip = 0x1AA0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AA1u; break;
        case 0x1AA1u:
            vm->cpu.ip = 0x1AA1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1AA4u; break;
        case 0x1AA4u:
            vm->cpu.ip = 0x1AA4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AA5u; break;
        case 0x1AA5u:
            vm->cpu.ip = 0x1AA5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AA6u; break;
        case 0x1AA6u:
            vm->cpu.ip = 0x1AA6u;
            st = pr_vm_call_far(vm, 0x1AABu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AABu:
            vm->cpu.ip = 0x1AABu;
            vm->cpu.di = (uint16_t)(0x18F8u);
            pc = 0x1AAEu; break;
        case 0x1AAEu:
            vm->cpu.ip = 0x1AAEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AAFu; break;
        case 0x1AAFu:
            vm->cpu.ip = 0x1AAFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AB0u; break;
        case 0x1AB0u:
            vm->cpu.ip = 0x1AB0u;
            st = pr_vm_call_far(vm, 0x1AB5u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AB5u:
            vm->cpu.ip = 0x1AB5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1AB8u; break;
        case 0x1AB8u:
            vm->cpu.ip = 0x1AB8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AB9u; break;
        case 0x1AB9u:
            vm->cpu.ip = 0x1AB9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1ABAu; break;
        case 0x1ABAu:
            vm->cpu.ip = 0x1ABAu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1ABDu; break;
        case 0x1ABDu:
            vm->cpu.ip = 0x1ABDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1ABEu; break;
        case 0x1ABEu:
            vm->cpu.ip = 0x1ABEu;
            st = pr_vm_call_far(vm, 0x1AC3u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AC3u:
            vm->cpu.ip = 0x1AC3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1AC7u; break;
        case 0x1AC7u:
            vm->cpu.ip = 0x1AC7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0094u)));
            pc = 0x1ACCu; break;
        case 0x1ACCu:
            vm->cpu.ip = 0x1ACCu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0000u);
            pc = 0x1ACFu; break;
        case 0x1ACFu:
            vm->cpu.ip = 0x1ACFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1AD7u : 0x1AD1u; break;
        case 0x1AD1u:
            vm->cpu.ip = 0x1AD1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFAEu), (uint8_t)(0x00u));
            pc = 0x1AD5u; break;
        case 0x1AD5u:
            vm->cpu.ip = 0x1AD5u;
            pc = 0x1B2Eu; break;
        case 0x1AD7u:
            vm->cpu.ip = 0x1AD7u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0001u);
            pc = 0x1ADAu; break;
        case 0x1ADAu:
            vm->cpu.ip = 0x1ADAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1B06u : 0x1ADCu; break;
        case 0x1ADCu:
            vm->cpu.ip = 0x1ADCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE4Bu));
            pc = 0x1AE0u; break;
        case 0x1AE0u:
            vm->cpu.ip = 0x1AE0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AE1u; break;
        case 0x1AE1u:
            vm->cpu.ip = 0x1AE1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AE2u; break;
        case 0x1AE2u:
            vm->cpu.ip = 0x1AE2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x1AE5u; break;
        case 0x1AE5u:
            vm->cpu.ip = 0x1AE5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AE6u; break;
        case 0x1AE6u:
            vm->cpu.ip = 0x1AE6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AE7u; break;
        case 0x1AE7u:
            vm->cpu.ip = 0x1AE7u;
            st = pr_vm_call_far(vm, 0x1AECu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AECu:
            vm->cpu.ip = 0x1AECu;
            vm->cpu.di = (uint16_t)(0x18FEu);
            pc = 0x1AEFu; break;
        case 0x1AEFu:
            vm->cpu.ip = 0x1AEFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AF0u; break;
        case 0x1AF0u:
            vm->cpu.ip = 0x1AF0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AF1u; break;
        case 0x1AF1u:
            vm->cpu.ip = 0x1AF1u;
            st = pr_vm_call_far(vm, 0x1AF6u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AF6u:
            vm->cpu.ip = 0x1AF6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x1AF9u; break;
        case 0x1AF9u:
            vm->cpu.ip = 0x1AF9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AFAu; break;
        case 0x1AFAu:
            vm->cpu.ip = 0x1AFAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AFBu; break;
        case 0x1AFBu:
            vm->cpu.ip = 0x1AFBu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1AFEu; break;
        case 0x1AFEu:
            vm->cpu.ip = 0x1AFEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1AFFu; break;
        case 0x1AFFu:
            vm->cpu.ip = 0x1AFFu;
            st = pr_vm_call_far(vm, 0x1B04u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B04u:
            vm->cpu.ip = 0x1B04u;
            pc = 0x1B2Eu; break;
        case 0x1B06u:
            vm->cpu.ip = 0x1B06u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE4Bu));
            pc = 0x1B0Au; break;
        case 0x1B0Au:
            vm->cpu.ip = 0x1B0Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B0Bu; break;
        case 0x1B0Bu:
            vm->cpu.ip = 0x1B0Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B0Cu; break;
        case 0x1B0Cu:
            vm->cpu.ip = 0x1B0Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x1B0Fu; break;
        case 0x1B0Fu:
            vm->cpu.ip = 0x1B0Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B10u; break;
        case 0x1B10u:
            vm->cpu.ip = 0x1B10u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B11u; break;
        case 0x1B11u:
            vm->cpu.ip = 0x1B11u;
            st = pr_vm_call_far(vm, 0x1B16u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B16u:
            vm->cpu.ip = 0x1B16u;
            vm->cpu.di = (uint16_t)(0x1910u);
            pc = 0x1B19u; break;
        case 0x1B19u:
            vm->cpu.ip = 0x1B19u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B1Au; break;
        case 0x1B1Au:
            vm->cpu.ip = 0x1B1Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B1Bu; break;
        case 0x1B1Bu:
            vm->cpu.ip = 0x1B1Bu;
            st = pr_vm_call_far(vm, 0x1B20u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B20u:
            vm->cpu.ip = 0x1B20u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x1B23u; break;
        case 0x1B23u:
            vm->cpu.ip = 0x1B23u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B24u; break;
        case 0x1B24u:
            vm->cpu.ip = 0x1B24u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B25u; break;
        case 0x1B25u:
            vm->cpu.ip = 0x1B25u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1B28u; break;
        case 0x1B28u:
            vm->cpu.ip = 0x1B28u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B29u; break;
        case 0x1B29u:
            vm->cpu.ip = 0x1B29u;
            st = pr_vm_call_far(vm, 0x1B2Eu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B2Eu:
            vm->cpu.ip = 0x1B2Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B30u; break;
        case 0x1B30u:
            vm->cpu.ip = 0x1B30u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B31u; break;
        case 0x1B31u:
            vm->cpu.ip = 0x1B31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B33u; break;
        case 0x1B33u:
            vm->cpu.ip = 0x1B33u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B34u; break;
        case 0x1B34u:
            vm->cpu.ip = 0x1B34u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x1B36u; break;
        case 0x1B36u:
            vm->cpu.ip = 0x1B36u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B37u; break;
        case 0x1B37u:
            vm->cpu.ip = 0x1B37u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1B39u; break;
        case 0x1B39u:
            vm->cpu.ip = 0x1B39u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B3Au; break;
        case 0x1B3Au:
            vm->cpu.ip = 0x1B3Au;
            st = pr_vm_call_far(vm, 0x1B3Fu, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B3Fu:
            vm->cpu.ip = 0x1B3Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1B43u; break;
        case 0x1B43u:
            vm->cpu.ip = 0x1B43u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1B47u; break;
        case 0x1B47u:
            vm->cpu.ip = 0x1B47u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B49u; break;
        case 0x1B49u:
            vm->cpu.ip = 0x1B49u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B4Au; break;
        case 0x1B4Au:
            vm->cpu.ip = 0x1B4Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B4Cu; break;
        case 0x1B4Cu:
            vm->cpu.ip = 0x1B4Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B4Du; break;
        case 0x1B4Du:
            vm->cpu.ip = 0x1B4Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1B4Fu; break;
        case 0x1B4Fu:
            vm->cpu.ip = 0x1B4Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B50u; break;
        case 0x1B50u:
            vm->cpu.ip = 0x1B50u;
            st = pr_vm_call_far(vm, 0x1B55u, 0x00BAu, 0x1816u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B55u:
            vm->cpu.ip = 0x1B55u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B57u; break;
        case 0x1B57u:
            vm->cpu.ip = 0x1B57u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B58u; break;
        case 0x1B58u:
            vm->cpu.ip = 0x1B58u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x1B5Au; break;
        case 0x1B5Au:
            vm->cpu.ip = 0x1B5Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B5Bu; break;
        case 0x1B5Bu:
            vm->cpu.ip = 0x1B5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1B5Du; break;
        case 0x1B5Du:
            vm->cpu.ip = 0x1B5Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B5Eu; break;
        case 0x1B5Eu:
            vm->cpu.ip = 0x1B5Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF2Cu));
            pc = 0x1B62u; break;
        case 0x1B62u:
            vm->cpu.ip = 0x1B62u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B63u; break;
        case 0x1B63u:
            vm->cpu.ip = 0x1B63u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B64u; break;
        case 0x1B64u:
            vm->cpu.ip = 0x1B64u;
            vm->cpu.di = (uint16_t)(0x1923u);
            pc = 0x1B67u; break;
        case 0x1B67u:
            vm->cpu.ip = 0x1B67u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B68u; break;
        case 0x1B68u:
            vm->cpu.ip = 0x1B68u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B69u; break;
        case 0x1B69u:
            vm->cpu.ip = 0x1B69u;
            st = pr_vm_call_far(vm, 0x1B6Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B6Eu:
            vm->cpu.ip = 0x1B6Eu;
            st = pr_vm_call_far(vm, 0x1B73u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B73u:
            vm->cpu.ip = 0x1B73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B75u; break;
        case 0x1B75u:
            vm->cpu.ip = 0x1B75u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B76u; break;
        case 0x1B76u:
            vm->cpu.ip = 0x1B76u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x1B78u; break;
        case 0x1B78u:
            vm->cpu.ip = 0x1B78u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B79u; break;
        case 0x1B79u:
            vm->cpu.ip = 0x1B79u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1B7Bu; break;
        case 0x1B7Bu:
            vm->cpu.ip = 0x1B7Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B7Cu; break;
        case 0x1B7Cu:
            vm->cpu.ip = 0x1B7Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1B7Fu; break;
        case 0x1B7Fu:
            vm->cpu.ip = 0x1B7Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B80u; break;
        case 0x1B80u:
            vm->cpu.ip = 0x1B80u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B81u; break;
        case 0x1B81u:
            vm->cpu.ip = 0x1B81u;
            st = pr_vm_call_far(vm, 0x1B86u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B86u:
            vm->cpu.ip = 0x1B86u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B88u; break;
        case 0x1B88u:
            vm->cpu.ip = 0x1B88u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B89u; break;
        case 0x1B89u:
            vm->cpu.ip = 0x1B89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1B8Bu; break;
        case 0x1B8Bu:
            vm->cpu.ip = 0x1B8Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B8Cu; break;
        case 0x1B8Cu:
            vm->cpu.ip = 0x1B8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1B8Eu; break;
        case 0x1B8Eu:
            vm->cpu.ip = 0x1B8Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B8Fu; break;
        case 0x1B8Fu:
            vm->cpu.ip = 0x1B8Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x1B92u; break;
        case 0x1B92u:
            vm->cpu.ip = 0x1B92u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B93u; break;
        case 0x1B93u:
            vm->cpu.ip = 0x1B93u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B94u; break;
        case 0x1B94u:
            vm->cpu.ip = 0x1B94u;
            st = pr_vm_call_far(vm, 0x1B99u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B99u:
            vm->cpu.ip = 0x1B99u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF84u), (uint8_t)(0x00u));
            pc = 0x1B9Du; break;
        case 0x1B9Du:
            vm->cpu.ip = 0x1B9Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1BA1u; break;
        case 0x1BA1u:
            vm->cpu.ip = 0x1BA1u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0092u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1BA7u; break;
        case 0x1BA7u:
            vm->cpu.ip = 0x1BA7u;
            pc = pr_cc_e(&vm->cpu) ? 0x1BBCu : 0x1BA9u; break;
        case 0x1BA9u:
            vm->cpu.ip = 0x1BA9u;
            vm->cpu.di = (uint16_t)(0x1942u);
            pc = 0x1BACu; break;
        case 0x1BACu:
            vm->cpu.ip = 0x1BACu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1BADu; break;
        case 0x1BADu:
            vm->cpu.ip = 0x1BADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BAEu; break;
        case 0x1BAEu:
            vm->cpu.ip = 0x1BAEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF84u));
            pc = 0x1BB1u; break;
        case 0x1BB1u:
            vm->cpu.ip = 0x1BB1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1BB2u; break;
        case 0x1BB2u:
            vm->cpu.ip = 0x1BB2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BB3u; break;
        case 0x1BB3u:
            vm->cpu.ip = 0x1BB3u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1BB6u; break;
        case 0x1BB6u:
            vm->cpu.ip = 0x1BB6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BB7u; break;
        case 0x1BB7u:
            vm->cpu.ip = 0x1BB7u;
            st = pr_vm_call_far(vm, 0x1BBCu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BBCu:
            vm->cpu.ip = 0x1BBCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1BC0u; break;
        case 0x1BC0u:
            vm->cpu.ip = 0x1BC0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0094u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1BC6u; break;
        case 0x1BC6u:
            vm->cpu.ip = 0x1BC6u;
            pc = pr_cc_e(&vm->cpu) ? 0x1BF0u : 0x1BC8u; break;
        case 0x1BC8u:
            vm->cpu.ip = 0x1BC8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE4Bu));
            pc = 0x1BCCu; break;
        case 0x1BCCu:
            vm->cpu.ip = 0x1BCCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1BCDu; break;
        case 0x1BCDu:
            vm->cpu.ip = 0x1BCDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BCEu; break;
        case 0x1BCEu:
            vm->cpu.ip = 0x1BCEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF84u));
            pc = 0x1BD1u; break;
        case 0x1BD1u:
            vm->cpu.ip = 0x1BD1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1BD2u; break;
        case 0x1BD2u:
            vm->cpu.ip = 0x1BD2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BD3u; break;
        case 0x1BD3u:
            vm->cpu.ip = 0x1BD3u;
            st = pr_vm_call_far(vm, 0x1BD8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BD8u:
            vm->cpu.ip = 0x1BD8u;
            vm->cpu.di = (uint16_t)(0x1949u);
            pc = 0x1BDBu; break;
        case 0x1BDBu:
            vm->cpu.ip = 0x1BDBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1BDCu; break;
        case 0x1BDCu:
            vm->cpu.ip = 0x1BDCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BDDu; break;
        case 0x1BDDu:
            vm->cpu.ip = 0x1BDDu;
            st = pr_vm_call_far(vm, 0x1BE2u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BE2u:
            vm->cpu.ip = 0x1BE2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF84u));
            pc = 0x1BE5u; break;
        case 0x1BE5u:
            vm->cpu.ip = 0x1BE5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1BE6u; break;
        case 0x1BE6u:
            vm->cpu.ip = 0x1BE6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BE7u; break;
        case 0x1BE7u:
            vm->cpu.ip = 0x1BE7u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1BEAu; break;
        case 0x1BEAu:
            vm->cpu.ip = 0x1BEAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BEBu; break;
        case 0x1BEBu:
            vm->cpu.ip = 0x1BEBu;
            st = pr_vm_call_far(vm, 0x1BF0u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BF0u:
            vm->cpu.ip = 0x1BF0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE4Bu));
            pc = 0x1BF4u; break;
        case 0x1BF4u:
            vm->cpu.ip = 0x1BF4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1BF5u; break;
        case 0x1BF5u:
            vm->cpu.ip = 0x1BF5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BF6u; break;
        case 0x1BF6u:
            vm->cpu.ip = 0x1BF6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF84u));
            pc = 0x1BF9u; break;
        case 0x1BF9u:
            vm->cpu.ip = 0x1BF9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1BFAu; break;
        case 0x1BFAu:
            vm->cpu.ip = 0x1BFAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BFBu; break;
        case 0x1BFBu:
            vm->cpu.ip = 0x1BFBu;
            st = pr_vm_call_far(vm, 0x1C00u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C00u:
            vm->cpu.ip = 0x1C00u;
            vm->cpu.di = (uint16_t)(0x1953u);
            pc = 0x1C03u; break;
        case 0x1C03u:
            vm->cpu.ip = 0x1C03u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1C04u; break;
        case 0x1C04u:
            vm->cpu.ip = 0x1C04u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C05u; break;
        case 0x1C05u:
            vm->cpu.ip = 0x1C05u;
            st = pr_vm_call_far(vm, 0x1C0Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C0Au:
            vm->cpu.ip = 0x1C0Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF84u));
            pc = 0x1C0Du; break;
        case 0x1C0Du:
            vm->cpu.ip = 0x1C0Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1C0Eu; break;
        case 0x1C0Eu:
            vm->cpu.ip = 0x1C0Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C0Fu; break;
        case 0x1C0Fu:
            vm->cpu.ip = 0x1C0Fu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1C12u; break;
        case 0x1C12u:
            vm->cpu.ip = 0x1C12u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C13u; break;
        case 0x1C13u:
            vm->cpu.ip = 0x1C13u;
            st = pr_vm_call_far(vm, 0x1C18u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C18u:
            vm->cpu.ip = 0x1C18u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF3Fu));
            pc = 0x1C1Cu; break;
        case 0x1C1Cu:
            vm->cpu.ip = 0x1C1Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1C1Du; break;
        case 0x1C1Du:
            vm->cpu.ip = 0x1C1Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C1Eu; break;
        case 0x1C1Eu:
            vm->cpu.ip = 0x1C1Eu;
            vm->cpu.di = (uint16_t)(0x1959u);
            pc = 0x1C21u; break;
        case 0x1C21u:
            vm->cpu.ip = 0x1C21u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1C22u; break;
        case 0x1C22u:
            vm->cpu.ip = 0x1C22u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C23u; break;
        case 0x1C23u:
            vm->cpu.ip = 0x1C23u;
            st = pr_vm_call_far(vm, 0x1C28u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C28u:
            vm->cpu.ip = 0x1C28u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF84u));
            pc = 0x1C2Bu; break;
        case 0x1C2Bu:
            vm->cpu.ip = 0x1C2Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1C2Cu; break;
        case 0x1C2Cu:
            vm->cpu.ip = 0x1C2Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C2Du; break;
        case 0x1C2Du:
            vm->cpu.ip = 0x1C2Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1C2Fu; break;
        case 0x1C2Fu:
            vm->cpu.ip = 0x1C2Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C30u; break;
        case 0x1C30u:
            vm->cpu.ip = 0x1C30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1C32u; break;
        case 0x1C32u:
            vm->cpu.ip = 0x1C32u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C33u; break;
        case 0x1C33u:
            vm->cpu.ip = 0x1C33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1C35u; break;
        case 0x1C35u:
            vm->cpu.ip = 0x1C35u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C36u; break;
        case 0x1C36u:
            vm->cpu.ip = 0x1C36u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1C38u; break;
        case 0x1C38u:
            vm->cpu.ip = 0x1C38u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C39u; break;
        case 0x1C39u:
            vm->cpu.ip = 0x1C39u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1C3Bu; break;
        case 0x1C3Bu:
            vm->cpu.ip = 0x1C3Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C3Cu; break;
        case 0x1C3Cu:
            vm->cpu.ip = 0x1C3Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Cu));
            pc = 0x1C40u; break;
        case 0x1C40u:
            vm->cpu.ip = 0x1C40u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1C41u; break;
        case 0x1C41u:
            vm->cpu.ip = 0x1C41u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1C42u; break;
        case 0x1C42u:
            vm->cpu.ip = 0x1C42u;
            st = pr_vm_call_far(vm, 0x1C47u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C47u:
            vm->cpu.ip = 0x1C47u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFADu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C4Au; break;
        case 0x1C4Au:
            vm->cpu.ip = 0x1C4Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFADu))));
            pc = 0x1C4Du; break;
        case 0x1C4Du:
            vm->cpu.ip = 0x1C4Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x1C4Fu; break;
        case 0x1C4Fu:
            vm->cpu.ip = 0x1C4Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x1C54u : 0x1C51u; break;
        case 0x1C51u:
            vm->cpu.ip = 0x1C51u;
            pc = 0x1EDAu; break;
        case 0x1C54u:
            vm->cpu.ip = 0x1C54u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1C58u; break;
        case 0x1C58u:
            vm->cpu.ip = 0x1C58u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0092u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1C5Eu; break;
        case 0x1C5Eu:
            vm->cpu.ip = 0x1C5Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1C63u : 0x1C60u; break;
        case 0x1C60u:
            vm->cpu.ip = 0x1C60u;
            pc = 0x1ED7u; break;
        case 0x1C63u:
            vm->cpu.ip = 0x1C63u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1C67u; break;
        case 0x1C67u:
            vm->cpu.ip = 0x1C67u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0092u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1C6Cu; break;
        case 0x1C6Cu:
            vm->cpu.ip = 0x1C6Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1C6Eu; break;
        case 0x1C6Eu:
            vm->cpu.ip = 0x1C6Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C6Fu; break;
        case 0x1C6Fu:
            vm->cpu.ip = 0x1C6Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x1C71u; break;
        case 0x1C71u:
            vm->cpu.ip = 0x1C71u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C72u; break;
        case 0x1C72u:
            vm->cpu.ip = 0x1C72u;
            st = pr_vm_call_far(vm, 0x1C77u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C77u:
            vm->cpu.ip = 0x1C77u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF5Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1C7Bu; break;
        case 0x1C7Bu:
            vm->cpu.ip = 0x1C7Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF5Au))));
            pc = 0x1C7Fu; break;
        case 0x1C7Fu:
            vm->cpu.ip = 0x1C7Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1C81u; break;
        case 0x1C81u:
            vm->cpu.ip = 0x1C81u;
            pc = pr_cc_b(&vm->cpu) ? 0x1C8Fu : 0x1C83u; break;
        case 0x1C83u:
            vm->cpu.ip = 0x1C83u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x1C85u; break;
        case 0x1C85u:
            vm->cpu.ip = 0x1C85u;
            pc = pr_cc_a(&vm->cpu) ? 0x1C8Fu : 0x1C87u; break;
        case 0x1C87u:
            vm->cpu.ip = 0x1C87u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(0x000Au));
            pc = 0x1C8Du; break;
        case 0x1C8Du:
            vm->cpu.ip = 0x1C8Du;
            pc = 0x1CD9u; break;
        case 0x1C8Fu:
            vm->cpu.ip = 0x1C8Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Au);
            pc = 0x1C91u; break;
        case 0x1C91u:
            vm->cpu.ip = 0x1C91u;
            pc = pr_cc_b(&vm->cpu) ? 0x1C9Fu : 0x1C93u; break;
        case 0x1C93u:
            vm->cpu.ip = 0x1C93u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x1C95u; break;
        case 0x1C95u:
            vm->cpu.ip = 0x1C95u;
            pc = pr_cc_a(&vm->cpu) ? 0x1C9Fu : 0x1C97u; break;
        case 0x1C97u:
            vm->cpu.ip = 0x1C97u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(0x0032u));
            pc = 0x1C9Du; break;
        case 0x1C9Du:
            vm->cpu.ip = 0x1C9Du;
            pc = 0x1CD9u; break;
        case 0x1C9Fu:
            vm->cpu.ip = 0x1C9Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x33u);
            pc = 0x1CA1u; break;
        case 0x1CA1u:
            vm->cpu.ip = 0x1CA1u;
            pc = pr_cc_b(&vm->cpu) ? 0x1CAFu : 0x1CA3u; break;
        case 0x1CA3u:
            vm->cpu.ip = 0x1CA3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x46u);
            pc = 0x1CA5u; break;
        case 0x1CA5u:
            vm->cpu.ip = 0x1CA5u;
            pc = pr_cc_a(&vm->cpu) ? 0x1CAFu : 0x1CA7u; break;
        case 0x1CA7u:
            vm->cpu.ip = 0x1CA7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(0x0064u));
            pc = 0x1CADu; break;
        case 0x1CADu:
            vm->cpu.ip = 0x1CADu;
            pc = 0x1CD9u; break;
        case 0x1CAFu:
            vm->cpu.ip = 0x1CAFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x1CB1u; break;
        case 0x1CB1u:
            vm->cpu.ip = 0x1CB1u;
            pc = pr_cc_b(&vm->cpu) ? 0x1CBFu : 0x1CB3u; break;
        case 0x1CB3u:
            vm->cpu.ip = 0x1CB3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Au);
            pc = 0x1CB5u; break;
        case 0x1CB5u:
            vm->cpu.ip = 0x1CB5u;
            pc = pr_cc_a(&vm->cpu) ? 0x1CBFu : 0x1CB7u; break;
        case 0x1CB7u:
            vm->cpu.ip = 0x1CB7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(0x01F4u));
            pc = 0x1CBDu; break;
        case 0x1CBDu:
            vm->cpu.ip = 0x1CBDu;
            pc = 0x1CD9u; break;
        case 0x1CBFu:
            vm->cpu.ip = 0x1CBFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Bu);
            pc = 0x1CC1u; break;
        case 0x1CC1u:
            vm->cpu.ip = 0x1CC1u;
            pc = pr_cc_b(&vm->cpu) ? 0x1CCFu : 0x1CC3u; break;
        case 0x1CC3u:
            vm->cpu.ip = 0x1CC3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x63u);
            pc = 0x1CC5u; break;
        case 0x1CC5u:
            vm->cpu.ip = 0x1CC5u;
            pc = pr_cc_a(&vm->cpu) ? 0x1CCFu : 0x1CC7u; break;
        case 0x1CC7u:
            vm->cpu.ip = 0x1CC7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(0x03E8u));
            pc = 0x1CCDu; break;
        case 0x1CCDu:
            vm->cpu.ip = 0x1CCDu;
            pc = 0x1CD9u; break;
        case 0x1CCFu:
            vm->cpu.ip = 0x1CCFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x64u);
            pc = 0x1CD1u; break;
        case 0x1CD1u:
            vm->cpu.ip = 0x1CD1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1CD9u : 0x1CD3u; break;
        case 0x1CD3u:
            vm->cpu.ip = 0x1CD3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(0x1388u));
            pc = 0x1CD9u; break;
        case 0x1CD9u:
            vm->cpu.ip = 0x1CD9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u)));
            pc = 0x1CDDu; break;
        case 0x1CDDu:
            vm->cpu.ip = 0x1CDDu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1CDFu; break;
        case 0x1CDFu:
            vm->cpu.ip = 0x1CDFu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1CE0u; break;
        case 0x1CE0u:
            vm->cpu.ip = 0x1CE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CE1u; break;
        case 0x1CE1u:
            vm->cpu.ip = 0x1CE1u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1CE3u; break;
        case 0x1CE3u:
            vm->cpu.ip = 0x1CE3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CE4u; break;
        case 0x1CE4u:
            vm->cpu.ip = 0x1CE4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1CE7u; break;
        case 0x1CE7u:
            vm->cpu.ip = 0x1CE7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1CE8u; break;
        case 0x1CE8u:
            vm->cpu.ip = 0x1CE8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1CE9u; break;
        case 0x1CE9u:
            vm->cpu.ip = 0x1CE9u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1CECu; break;
        case 0x1CECu:
            vm->cpu.ip = 0x1CECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CEDu; break;
        case 0x1CEDu:
            vm->cpu.ip = 0x1CEDu;
            st = pr_vm_call_far(vm, 0x1CF2u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CF2u:
            vm->cpu.ip = 0x1CF2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE4Bu));
            pc = 0x1CF6u; break;
        case 0x1CF6u:
            vm->cpu.ip = 0x1CF6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1CF7u; break;
        case 0x1CF7u:
            vm->cpu.ip = 0x1CF7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1CF8u; break;
        case 0x1CF8u:
            vm->cpu.ip = 0x1CF8u;
            vm->cpu.di = (uint16_t)(0x1965u);
            pc = 0x1CFBu; break;
        case 0x1CFBu:
            vm->cpu.ip = 0x1CFBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1CFCu; break;
        case 0x1CFCu:
            vm->cpu.ip = 0x1CFCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1CFDu; break;
        case 0x1CFDu:
            vm->cpu.ip = 0x1CFDu;
            st = pr_vm_call_far(vm, 0x1D02u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D02u:
            vm->cpu.ip = 0x1D02u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1D05u; break;
        case 0x1D05u:
            vm->cpu.ip = 0x1D05u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D06u; break;
        case 0x1D06u:
            vm->cpu.ip = 0x1D06u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D07u; break;
        case 0x1D07u:
            vm->cpu.ip = 0x1D07u;
            st = pr_vm_call_far(vm, 0x1D0Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D0Cu:
            vm->cpu.ip = 0x1D0Cu;
            vm->cpu.di = (uint16_t)(0x197Bu);
            pc = 0x1D0Fu; break;
        case 0x1D0Fu:
            vm->cpu.ip = 0x1D0Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D10u; break;
        case 0x1D10u:
            vm->cpu.ip = 0x1D10u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D11u; break;
        case 0x1D11u:
            vm->cpu.ip = 0x1D11u;
            st = pr_vm_call_far(vm, 0x1D16u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D16u:
            vm->cpu.ip = 0x1D16u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1D19u; break;
        case 0x1D19u:
            vm->cpu.ip = 0x1D19u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D1Au; break;
        case 0x1D1Au:
            vm->cpu.ip = 0x1D1Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D1Bu; break;
        case 0x1D1Bu:
            vm->cpu.ip = 0x1D1Bu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1D1Eu; break;
        case 0x1D1Eu:
            vm->cpu.ip = 0x1D1Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D1Fu; break;
        case 0x1D1Fu:
            vm->cpu.ip = 0x1D1Fu;
            st = pr_vm_call_far(vm, 0x1D24u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D24u:
            vm->cpu.ip = 0x1D24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1D26u; break;
        case 0x1D26u:
            vm->cpu.ip = 0x1D26u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D27u; break;
        case 0x1D27u:
            vm->cpu.ip = 0x1D27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x1D29u; break;
        case 0x1D29u:
            vm->cpu.ip = 0x1D29u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D2Au; break;
        case 0x1D2Au:
            vm->cpu.ip = 0x1D2Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1D2Cu; break;
        case 0x1D2Cu:
            vm->cpu.ip = 0x1D2Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D2Du; break;
        case 0x1D2Du:
            vm->cpu.ip = 0x1D2Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1D30u; break;
        case 0x1D30u:
            vm->cpu.ip = 0x1D30u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D31u; break;
        case 0x1D31u:
            vm->cpu.ip = 0x1D31u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D32u; break;
        case 0x1D32u:
            vm->cpu.ip = 0x1D32u;
            st = pr_vm_call_far(vm, 0x1D37u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D37u:
            vm->cpu.ip = 0x1D37u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1D3Bu; break;
        case 0x1D3Bu:
            vm->cpu.ip = 0x1D3Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1D3Fu; break;
        case 0x1D3Fu:
            vm->cpu.ip = 0x1D3Fu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x1D42u; break;
        case 0x1D42u:
            vm->cpu.ip = 0x1D42u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D43u; break;
        case 0x1D43u:
            vm->cpu.ip = 0x1D43u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF56u));
            pc = 0x1D47u; break;
        case 0x1D47u:
            vm->cpu.ip = 0x1D47u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D48u; break;
        case 0x1D48u:
            vm->cpu.ip = 0x1D48u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D49u; break;
        case 0x1D49u:
            vm->cpu.ip = 0x1D49u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D4Au; break;
        case 0x1D4Au:
            vm->cpu.ip = 0x1D4Au;
            st = pr_vm_call_near(vm, 0x1D4Du, 0x0054u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D4Du:
            vm->cpu.ip = 0x1D4Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1D4Fu; break;
        case 0x1D4Fu:
            vm->cpu.ip = 0x1D4Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1D5Du : 0x1D51u; break;
        case 0x1D51u:
            vm->cpu.ip = 0x1D51u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1D55u; break;
        case 0x1D55u:
            vm->cpu.ip = 0x1D55u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00C7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x10u); }
            pc = 0x1D5Bu; break;
        case 0x1D5Bu:
            vm->cpu.ip = 0x1D5Bu;
            pc = pr_cc_b(&vm->cpu) ? 0x1D78u : 0x1D5Du; break;
        case 0x1D5Du:
            vm->cpu.ip = 0x1D5Du;
            vm->cpu.di = (uint16_t)(0x1980u);
            pc = 0x1D60u; break;
        case 0x1D60u:
            vm->cpu.ip = 0x1D60u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D61u; break;
        case 0x1D61u:
            vm->cpu.ip = 0x1D61u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D62u; break;
        case 0x1D62u:
            vm->cpu.ip = 0x1D62u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF5Bu));
            pc = 0x1D66u; break;
        case 0x1D66u:
            vm->cpu.ip = 0x1D66u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D67u; break;
        case 0x1D67u:
            vm->cpu.ip = 0x1D67u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D68u; break;
        case 0x1D68u:
            vm->cpu.ip = 0x1D68u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1D6Bu; break;
        case 0x1D6Bu:
            vm->cpu.ip = 0x1D6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D6Cu; break;
        case 0x1D6Cu:
            vm->cpu.ip = 0x1D6Cu;
            st = pr_vm_call_far(vm, 0x1D71u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D71u:
            vm->cpu.ip = 0x1D71u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Bu), (uint8_t)(0x01u));
            pc = 0x1D76u; break;
        case 0x1D76u:
            vm->cpu.ip = 0x1D76u;
            pc = 0x1D91u; break;
        case 0x1D78u:
            vm->cpu.ip = 0x1D78u;
            vm->cpu.di = (uint16_t)(0x1985u);
            pc = 0x1D7Bu; break;
        case 0x1D7Bu:
            vm->cpu.ip = 0x1D7Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D7Cu; break;
        case 0x1D7Cu:
            vm->cpu.ip = 0x1D7Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D7Du; break;
        case 0x1D7Du:
            vm->cpu.ip = 0x1D7Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF5Bu));
            pc = 0x1D81u; break;
        case 0x1D81u:
            vm->cpu.ip = 0x1D81u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D82u; break;
        case 0x1D82u:
            vm->cpu.ip = 0x1D82u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D83u; break;
        case 0x1D83u:
            vm->cpu.ip = 0x1D83u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1D86u; break;
        case 0x1D86u:
            vm->cpu.ip = 0x1D86u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1D87u; break;
        case 0x1D87u:
            vm->cpu.ip = 0x1D87u;
            st = pr_vm_call_far(vm, 0x1D8Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1D8Cu:
            vm->cpu.ip = 0x1D8Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Bu), (uint8_t)(0x00u));
            pc = 0x1D91u; break;
        case 0x1D91u:
            vm->cpu.ip = 0x1D91u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF40u));
            pc = 0x1D95u; break;
        case 0x1D95u:
            vm->cpu.ip = 0x1D95u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1D96u; break;
        case 0x1D96u:
            vm->cpu.ip = 0x1D96u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D97u; break;
        case 0x1D97u:
            vm->cpu.ip = 0x1D97u;
            vm->cpu.di = (uint16_t)(0x198Fu);
            pc = 0x1D9Au; break;
        case 0x1D9Au:
            vm->cpu.ip = 0x1D9Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1D9Bu; break;
        case 0x1D9Bu:
            vm->cpu.ip = 0x1D9Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1D9Cu; break;
        case 0x1D9Cu:
            vm->cpu.ip = 0x1D9Cu;
            st = pr_vm_call_far(vm, 0x1DA1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DA1u:
            vm->cpu.ip = 0x1DA1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF5Bu));
            pc = 0x1DA5u; break;
        case 0x1DA5u:
            vm->cpu.ip = 0x1DA5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DA6u; break;
        case 0x1DA6u:
            vm->cpu.ip = 0x1DA6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DA7u; break;
        case 0x1DA7u:
            vm->cpu.ip = 0x1DA7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1DA9u; break;
        case 0x1DA9u:
            vm->cpu.ip = 0x1DA9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DAAu; break;
        case 0x1DAAu:
            vm->cpu.ip = 0x1DAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1DACu; break;
        case 0x1DACu:
            vm->cpu.ip = 0x1DACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DADu; break;
        case 0x1DADu:
            vm->cpu.ip = 0x1DADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1DAFu; break;
        case 0x1DAFu:
            vm->cpu.ip = 0x1DAFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DB0u; break;
        case 0x1DB0u:
            vm->cpu.ip = 0x1DB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1DB2u; break;
        case 0x1DB2u:
            vm->cpu.ip = 0x1DB2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DB3u; break;
        case 0x1DB3u:
            vm->cpu.ip = 0x1DB3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1DB5u; break;
        case 0x1DB5u:
            vm->cpu.ip = 0x1DB5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DB6u; break;
        case 0x1DB6u:
            vm->cpu.ip = 0x1DB6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Cu));
            pc = 0x1DBAu; break;
        case 0x1DBAu:
            vm->cpu.ip = 0x1DBAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1DBBu; break;
        case 0x1DBBu:
            vm->cpu.ip = 0x1DBBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DBCu; break;
        case 0x1DBCu:
            vm->cpu.ip = 0x1DBCu;
            st = pr_vm_call_far(vm, 0x1DC1u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DC1u:
            vm->cpu.ip = 0x1DC1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFADu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DC4u; break;
        case 0x1DC4u:
            vm->cpu.ip = 0x1DC4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFADu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x4Bu); }
            pc = 0x1DC8u; break;
        case 0x1DC8u:
            vm->cpu.ip = 0x1DC8u;
            pc = pr_cc_e(&vm->cpu) ? 0x1DCDu : 0x1DCAu; break;
        case 0x1DCAu:
            vm->cpu.ip = 0x1DCAu;
            pc = 0x1EC0u; break;
        case 0x1DCDu:
            vm->cpu.ip = 0x1DCDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF4Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1DD2u; break;
        case 0x1DD2u:
            vm->cpu.ip = 0x1DD2u;
            pc = pr_cc_e(&vm->cpu) ? 0x1DD7u : 0x1DD4u; break;
        case 0x1DD4u:
            vm->cpu.ip = 0x1DD4u;
            pc = 0x1EC0u; break;
        case 0x1DD7u:
            vm->cpu.ip = 0x1DD7u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1DDAu; break;
        case 0x1DDAu:
            vm->cpu.ip = 0x1DDAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DDBu; break;
        case 0x1DDBu:
            vm->cpu.ip = 0x1DDBu;
            st = pr_vm_call_far(vm, 0x1DE0u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DE0u:
            vm->cpu.ip = 0x1DE0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu), (uint16_t)(vm->cpu.ax));
            pc = 0x1DE4u; break;
        case 0x1DE4u:
            vm->cpu.ip = 0x1DE4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF50u), (uint16_t)(vm->cpu.dx));
            pc = 0x1DE8u; break;
        case 0x1DE8u:
            vm->cpu.ip = 0x1DE8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1DECu; break;
        case 0x1DECu:
            vm->cpu.ip = 0x1DECu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1DEDu; break;
        case 0x1DEDu:
            vm->cpu.ip = 0x1DEDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1DEEu; break;
        case 0x1DEEu:
            vm->cpu.ip = 0x1DEEu;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x1DF1u; break;
        case 0x1DF1u:
            vm->cpu.ip = 0x1DF1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DF2u; break;
        case 0x1DF2u:
            vm->cpu.ip = 0x1DF2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1DF4u; break;
        case 0x1DF4u:
            vm->cpu.ip = 0x1DF4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DF5u; break;
        case 0x1DF5u:
            vm->cpu.ip = 0x1DF5u;
            st = pr_vm_call_far(vm, 0x1DFAu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DFAu:
            vm->cpu.ip = 0x1DFAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1DFEu; break;
        case 0x1DFEu:
            vm->cpu.ip = 0x1DFEu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1E00u; break;
        case 0x1E00u:
            vm->cpu.ip = 0x1E00u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1E04u; break;
        case 0x1E04u:
            vm->cpu.ip = 0x1E04u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x1E08u; break;
        case 0x1E08u:
            vm->cpu.ip = 0x1E08u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1E0Cu; break;
        case 0x1E0Cu:
            vm->cpu.ip = 0x1E0Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0034u), (uint8_t)(0x00u));
            pc = 0x1E11u; break;
        case 0x1E11u:
            vm->cpu.ip = 0x1E11u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1E15u; break;
        case 0x1E15u:
            vm->cpu.ip = 0x1E15u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0031u), (uint8_t)(0x65u));
            pc = 0x1E1Au; break;
        case 0x1E1Au:
            vm->cpu.ip = 0x1E1Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1E1Eu; break;
        case 0x1E1Eu:
            vm->cpu.ip = 0x1E1Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint8_t)(0x00u));
            pc = 0x1E23u; break;
        case 0x1E23u:
            vm->cpu.ip = 0x1E23u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1E27u; break;
        case 0x1E27u:
            vm->cpu.ip = 0x1E27u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu), (uint8_t)(0x00u));
            pc = 0x1E2Cu; break;
        case 0x1E2Cu:
            vm->cpu.ip = 0x1E2Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1E30u; break;
        case 0x1E30u:
            vm->cpu.ip = 0x1E30u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu), (uint8_t)(0x46u));
            pc = 0x1E35u; break;
        case 0x1E35u:
            vm->cpu.ip = 0x1E35u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u)));
            pc = 0x1E39u; break;
        case 0x1E39u:
            vm->cpu.ip = 0x1E39u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1E3Du; break;
        case 0x1E3Du:
            vm->cpu.ip = 0x1E3Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1E41u; break;
        case 0x1E41u:
            vm->cpu.ip = 0x1E41u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1E45u; break;
        case 0x1E45u:
            vm->cpu.ip = 0x1E45u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0037u), (uint16_t)(0x0001u));
            pc = 0x1E4Bu; break;
        case 0x1E4Bu:
            vm->cpu.ip = 0x1E4Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1E4Fu; break;
        case 0x1E4Fu:
            vm->cpu.ip = 0x1E4Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0035u), (uint8_t)(0x00u));
            pc = 0x1E54u; break;
        case 0x1E54u:
            vm->cpu.ip = 0x1E54u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E58u; break;
        case 0x1E58u:
            vm->cpu.ip = 0x1E58u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1E5Du; break;
        case 0x1E5Du:
            vm->cpu.ip = 0x1E5Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x1E62u; break;
        case 0x1E62u:
            vm->cpu.ip = 0x1E62u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E66u; break;
        case 0x1E66u:
            vm->cpu.ip = 0x1E66u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF54u), (uint16_t)(vm->cpu.dx));
            pc = 0x1E6Au; break;
        case 0x1E6Au:
            vm->cpu.ip = 0x1E6Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u)));
            pc = 0x1E6Eu; break;
        case 0x1E6Eu:
            vm->cpu.ip = 0x1E6Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF54u))));
            pc = 0x1E72u; break;
        case 0x1E72u:
            vm->cpu.ip = 0x1E72u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E86u : 0x1E74u; break;
        case 0x1E74u:
            vm->cpu.ip = 0x1E74u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1E78u; break;
        case 0x1E78u:
            vm->cpu.ip = 0x1E78u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF50u)));
            pc = 0x1E7Cu; break;
        case 0x1E7Cu:
            vm->cpu.ip = 0x1E7Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E80u; break;
        case 0x1E80u:
            vm->cpu.ip = 0x1E80u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF54u), (uint16_t)(vm->cpu.dx));
            pc = 0x1E84u; break;
        case 0x1E84u:
            vm->cpu.ip = 0x1E84u;
            pc = 0x1EBEu; break;
        case 0x1E86u:
            vm->cpu.ip = 0x1E86u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u)));
            pc = 0x1E8Au; break;
        case 0x1E8Au:
            vm->cpu.ip = 0x1E8Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x1E8Eu; break;
        case 0x1E8Eu:
            vm->cpu.ip = 0x1E8Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu))));
            pc = 0x1E92u; break;
        case 0x1E92u:
            vm->cpu.ip = 0x1E92u;
            pc = pr_cc_e(&vm->cpu) ? 0x1EAAu : 0x1E94u; break;
        case 0x1E94u:
            vm->cpu.ip = 0x1E94u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u)));
            pc = 0x1E98u; break;
        case 0x1E98u:
            vm->cpu.ip = 0x1E98u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x1E9Cu; break;
        case 0x1E9Cu:
            vm->cpu.ip = 0x1E9Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x1EA0u; break;
        case 0x1EA0u:
            vm->cpu.ip = 0x1EA0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u), (uint16_t)(vm->cpu.ax));
            pc = 0x1EA4u; break;
        case 0x1EA4u:
            vm->cpu.ip = 0x1EA4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF54u), (uint16_t)(vm->cpu.dx));
            pc = 0x1EA8u; break;
        case 0x1EA8u:
            vm->cpu.ip = 0x1EA8u;
            pc = 0x1E86u; break;
        case 0x1EAAu:
            vm->cpu.ip = 0x1EAAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x1EAEu; break;
        case 0x1EAEu:
            vm->cpu.ip = 0x1EAEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF50u)));
            pc = 0x1EB2u; break;
        case 0x1EB2u:
            vm->cpu.ip = 0x1EB2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u)));
            pc = 0x1EB6u; break;
        case 0x1EB6u:
            vm->cpu.ip = 0x1EB6u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1EBAu; break;
        case 0x1EBAu:
            vm->cpu.ip = 0x1EBAu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x1EBEu; break;
        case 0x1EBEu:
            vm->cpu.ip = 0x1EBEu;
            pc = 0x1ED7u; break;
        case 0x1EC0u:
            vm->cpu.ip = 0x1EC0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u)));
            pc = 0x1EC4u; break;
        case 0x1EC4u:
            vm->cpu.ip = 0x1EC4u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1EC6u; break;
        case 0x1EC6u:
            vm->cpu.ip = 0x1EC6u;
            vm->cpu.cx = (uint16_t)(0x0005u);
            pc = 0x1EC9u; break;
        case 0x1EC9u:
            vm->cpu.ip = 0x1EC9u;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x1ECBu; break;
        case 0x1ECBu:
            vm->cpu.ip = 0x1ECBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(vm->cpu.ax));
            pc = 0x1ECFu; break;
        case 0x1ECFu:
            vm->cpu.ip = 0x1ECFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u)));
            pc = 0x1ED3u; break;
        case 0x1ED3u:
            vm->cpu.ip = 0x1ED3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1ED4u; break;
        case 0x1ED4u:
            vm->cpu.ip = 0x1ED4u;
            st = pr_vm_call_near(vm, 0x1ED7u, 0x0203u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ED7u:
            vm->cpu.ip = 0x1ED7u;
            pc = 0x2239u; break;
        case 0x1EDAu:
            vm->cpu.ip = 0x1EDAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Au);
            pc = 0x1EDCu; break;
        case 0x1EDCu:
            vm->cpu.ip = 0x1EDCu;
            pc = pr_cc_e(&vm->cpu) ? 0x1EE1u : 0x1EDEu; break;
        case 0x1EDEu:
            vm->cpu.ip = 0x1EDEu;
            pc = 0x222Cu; break;
        case 0x1EE1u:
            vm->cpu.ip = 0x1EE1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1EE5u; break;
        case 0x1EE5u:
            vm->cpu.ip = 0x1EE5u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0094u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1EEBu; break;
        case 0x1EEBu:
            vm->cpu.ip = 0x1EEBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1EF0u : 0x1EEDu; break;
        case 0x1EEDu:
            vm->cpu.ip = 0x1EEDu;
            pc = 0x222Au; break;
        case 0x1EF0u:
            vm->cpu.ip = 0x1EF0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1EF4u; break;
        case 0x1EF4u:
            vm->cpu.ip = 0x1EF4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0094u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1EF9u; break;
        case 0x1EF9u:
            vm->cpu.ip = 0x1EF9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1EFBu; break;
        case 0x1EFBu:
            vm->cpu.ip = 0x1EFBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EFCu; break;
        case 0x1EFCu:
            vm->cpu.ip = 0x1EFCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x1EFEu; break;
        case 0x1EFEu:
            vm->cpu.ip = 0x1EFEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1EFFu; break;
        case 0x1EFFu:
            vm->cpu.ip = 0x1EFFu;
            st = pr_vm_call_far(vm, 0x1F04u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F04u:
            vm->cpu.ip = 0x1F04u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF5Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1F08u; break;
        case 0x1F08u:
            vm->cpu.ip = 0x1F08u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF5Au))));
            pc = 0x1F0Cu; break;
        case 0x1F0Cu:
            vm->cpu.ip = 0x1F0Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1F0Eu; break;
        case 0x1F0Eu:
            vm->cpu.ip = 0x1F0Eu;
            pc = pr_cc_b(&vm->cpu) ? 0x1F36u : 0x1F10u; break;
        case 0x1F10u:
            vm->cpu.ip = 0x1F10u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Au);
            pc = 0x1F12u; break;
        case 0x1F12u:
            vm->cpu.ip = 0x1F12u;
            pc = pr_cc_a(&vm->cpu) ? 0x1F36u : 0x1F14u; break;
        case 0x1F14u:
            vm->cpu.ip = 0x1F14u;
            vm->cpu.ax = (uint16_t)(0x0384u);
            pc = 0x1F17u; break;
        case 0x1F17u:
            vm->cpu.ip = 0x1F17u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F18u; break;
        case 0x1F18u:
            vm->cpu.ip = 0x1F18u;
            st = pr_vm_call_far(vm, 0x1F1Du, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F1Du:
            vm->cpu.ip = 0x1F1Du;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1F1Fu; break;
        case 0x1F1Fu:
            vm->cpu.ip = 0x1F1Fu;
            st = pr_vm_call_far(vm, 0x1F24u, 0x0AF8u, 0x119Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F24u:
            vm->cpu.ip = 0x1F24u;
            st = pr_vm_call_far(vm, 0x1F29u, 0x0AF8u, 0x119Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F29u:
            vm->cpu.ip = 0x1F29u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0064u));
            pc = 0x1F2Cu; break;
        case 0x1F2Cu:
            vm->cpu.ip = 0x1F2Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x1F2Fu; break;
        case 0x1F2Fu:
            vm->cpu.ip = 0x1F2Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(vm->cpu.ax));
            pc = 0x1F33u; break;
        case 0x1F33u:
            vm->cpu.ip = 0x1F33u;
            pc = 0x202Cu; break;
        case 0x1F36u:
            vm->cpu.ip = 0x1F36u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Bu);
            pc = 0x1F38u; break;
        case 0x1F38u:
            vm->cpu.ip = 0x1F38u;
            pc = pr_cc_b(&vm->cpu) ? 0x1F60u : 0x1F3Au; break;
        case 0x1F3Au:
            vm->cpu.ip = 0x1F3Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x14u);
            pc = 0x1F3Cu; break;
        case 0x1F3Cu:
            vm->cpu.ip = 0x1F3Cu;
            pc = pr_cc_a(&vm->cpu) ? 0x1F60u : 0x1F3Eu; break;
        case 0x1F3Eu:
            vm->cpu.ip = 0x1F3Eu;
            vm->cpu.ax = (uint16_t)(0x03E8u);
            pc = 0x1F41u; break;
        case 0x1F41u:
            vm->cpu.ip = 0x1F41u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F42u; break;
        case 0x1F42u:
            vm->cpu.ip = 0x1F42u;
            st = pr_vm_call_far(vm, 0x1F47u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F47u:
            vm->cpu.ip = 0x1F47u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1F49u; break;
        case 0x1F49u:
            vm->cpu.ip = 0x1F49u;
            st = pr_vm_call_far(vm, 0x1F4Eu, 0x0AF8u, 0x119Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F4Eu:
            vm->cpu.ip = 0x1F4Eu;
            st = pr_vm_call_far(vm, 0x1F53u, 0x0AF8u, 0x119Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F53u:
            vm->cpu.ip = 0x1F53u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x00C8u));
            pc = 0x1F56u; break;
        case 0x1F56u:
            vm->cpu.ip = 0x1F56u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x1F59u; break;
        case 0x1F59u:
            vm->cpu.ip = 0x1F59u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(vm->cpu.ax));
            pc = 0x1F5Du; break;
        case 0x1F5Du:
            vm->cpu.ip = 0x1F5Du;
            pc = 0x202Cu; break;
        case 0x1F60u:
            vm->cpu.ip = 0x1F60u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x15u);
            pc = 0x1F62u; break;
        case 0x1F62u:
            vm->cpu.ip = 0x1F62u;
            pc = pr_cc_b(&vm->cpu) ? 0x1F8Au : 0x1F64u; break;
        case 0x1F64u:
            vm->cpu.ip = 0x1F64u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x28u);
            pc = 0x1F66u; break;
        case 0x1F66u:
            vm->cpu.ip = 0x1F66u;
            pc = pr_cc_a(&vm->cpu) ? 0x1F8Au : 0x1F68u; break;
        case 0x1F68u:
            vm->cpu.ip = 0x1F68u;
            vm->cpu.ax = (uint16_t)(0x05DCu);
            pc = 0x1F6Bu; break;
        case 0x1F6Bu:
            vm->cpu.ip = 0x1F6Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F6Cu; break;
        case 0x1F6Cu:
            vm->cpu.ip = 0x1F6Cu;
            st = pr_vm_call_far(vm, 0x1F71u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F71u:
            vm->cpu.ip = 0x1F71u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1F73u; break;
        case 0x1F73u:
            vm->cpu.ip = 0x1F73u;
            st = pr_vm_call_far(vm, 0x1F78u, 0x0AF8u, 0x119Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F78u:
            vm->cpu.ip = 0x1F78u;
            st = pr_vm_call_far(vm, 0x1F7Du, 0x0AF8u, 0x119Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F7Du:
            vm->cpu.ip = 0x1F7Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x012Cu));
            pc = 0x1F80u; break;
        case 0x1F80u:
            vm->cpu.ip = 0x1F80u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x1F83u; break;
        case 0x1F83u:
            vm->cpu.ip = 0x1F83u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(vm->cpu.ax));
            pc = 0x1F87u; break;
        case 0x1F87u:
            vm->cpu.ip = 0x1F87u;
            pc = 0x202Cu; break;
        case 0x1F8Au:
            vm->cpu.ip = 0x1F8Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x29u);
            pc = 0x1F8Cu; break;
        case 0x1F8Cu:
            vm->cpu.ip = 0x1F8Cu;
            pc = pr_cc_b(&vm->cpu) ? 0x1FB3u : 0x1F8Eu; break;
        case 0x1F8Eu:
            vm->cpu.ip = 0x1F8Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x1F90u; break;
        case 0x1F90u:
            vm->cpu.ip = 0x1F90u;
            pc = pr_cc_a(&vm->cpu) ? 0x1FB3u : 0x1F92u; break;
        case 0x1F92u:
            vm->cpu.ip = 0x1F92u;
            vm->cpu.ax = (uint16_t)(0x09C4u);
            pc = 0x1F95u; break;
        case 0x1F95u:
            vm->cpu.ip = 0x1F95u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1F96u; break;
        case 0x1F96u:
            vm->cpu.ip = 0x1F96u;
            st = pr_vm_call_far(vm, 0x1F9Bu, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1F9Bu:
            vm->cpu.ip = 0x1F9Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1F9Du; break;
        case 0x1F9Du:
            vm->cpu.ip = 0x1F9Du;
            st = pr_vm_call_far(vm, 0x1FA2u, 0x0AF8u, 0x119Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FA2u:
            vm->cpu.ip = 0x1FA2u;
            st = pr_vm_call_far(vm, 0x1FA7u, 0x0AF8u, 0x119Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FA7u:
            vm->cpu.ip = 0x1FA7u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x01F4u));
            pc = 0x1FAAu; break;
        case 0x1FAAu:
            vm->cpu.ip = 0x1FAAu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x1FADu; break;
        case 0x1FADu:
            vm->cpu.ip = 0x1FADu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(vm->cpu.ax));
            pc = 0x1FB1u; break;
        case 0x1FB1u:
            vm->cpu.ip = 0x1FB1u;
            pc = 0x202Cu; break;
        case 0x1FB3u:
            vm->cpu.ip = 0x1FB3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x33u);
            pc = 0x1FB5u; break;
        case 0x1FB5u:
            vm->cpu.ip = 0x1FB5u;
            pc = pr_cc_b(&vm->cpu) ? 0x1FDCu : 0x1FB7u; break;
        case 0x1FB7u:
            vm->cpu.ip = 0x1FB7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x46u);
            pc = 0x1FB9u; break;
        case 0x1FB9u:
            vm->cpu.ip = 0x1FB9u;
            pc = pr_cc_a(&vm->cpu) ? 0x1FDCu : 0x1FBBu; break;
        case 0x1FBBu:
            vm->cpu.ip = 0x1FBBu;
            vm->cpu.ax = (uint16_t)(0x1388u);
            pc = 0x1FBEu; break;
        case 0x1FBEu:
            vm->cpu.ip = 0x1FBEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FBFu; break;
        case 0x1FBFu:
            vm->cpu.ip = 0x1FBFu;
            st = pr_vm_call_far(vm, 0x1FC4u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FC4u:
            vm->cpu.ip = 0x1FC4u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1FC6u; break;
        case 0x1FC6u:
            vm->cpu.ip = 0x1FC6u;
            st = pr_vm_call_far(vm, 0x1FCBu, 0x0AF8u, 0x119Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FCBu:
            vm->cpu.ip = 0x1FCBu;
            st = pr_vm_call_far(vm, 0x1FD0u, 0x0AF8u, 0x119Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FD0u:
            vm->cpu.ip = 0x1FD0u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x03E8u));
            pc = 0x1FD3u; break;
        case 0x1FD3u:
            vm->cpu.ip = 0x1FD3u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x1FD6u; break;
        case 0x1FD6u:
            vm->cpu.ip = 0x1FD6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(vm->cpu.ax));
            pc = 0x1FDAu; break;
        case 0x1FDAu:
            vm->cpu.ip = 0x1FDAu;
            pc = 0x202Cu; break;
        case 0x1FDCu:
            vm->cpu.ip = 0x1FDCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x1FDEu; break;
        case 0x1FDEu:
            vm->cpu.ip = 0x1FDEu;
            pc = pr_cc_b(&vm->cpu) ? 0x2005u : 0x1FE0u; break;
        case 0x1FE0u:
            vm->cpu.ip = 0x1FE0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Au);
            pc = 0x1FE2u; break;
        case 0x1FE2u:
            vm->cpu.ip = 0x1FE2u;
            pc = pr_cc_a(&vm->cpu) ? 0x2005u : 0x1FE4u; break;
        case 0x1FE4u:
            vm->cpu.ip = 0x1FE4u;
            vm->cpu.ax = (uint16_t)(0x1770u);
            pc = 0x1FE7u; break;
        case 0x1FE7u:
            vm->cpu.ip = 0x1FE7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1FE8u; break;
        case 0x1FE8u:
            vm->cpu.ip = 0x1FE8u;
            st = pr_vm_call_far(vm, 0x1FEDu, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FEDu:
            vm->cpu.ip = 0x1FEDu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1FEFu; break;
        case 0x1FEFu:
            vm->cpu.ip = 0x1FEFu;
            st = pr_vm_call_far(vm, 0x1FF4u, 0x0AF8u, 0x119Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FF4u:
            vm->cpu.ip = 0x1FF4u;
            st = pr_vm_call_far(vm, 0x1FF9u, 0x0AF8u, 0x119Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1FF9u:
            vm->cpu.ip = 0x1FF9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x07D0u));
            pc = 0x1FFCu; break;
        case 0x1FFCu:
            vm->cpu.ip = 0x1FFCu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x1FFFu; break;
        case 0x1FFFu:
            vm->cpu.ip = 0x1FFFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(vm->cpu.ax));
            pc = 0x2003u; break;
        case 0x2003u:
            vm->cpu.ip = 0x2003u;
            pc = 0x202Cu; break;
        case 0x2005u:
            vm->cpu.ip = 0x2005u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Bu);
            pc = 0x2007u; break;
        case 0x2007u:
            vm->cpu.ip = 0x2007u;
            pc = pr_cc_b(&vm->cpu) ? 0x202Cu : 0x2009u; break;
        case 0x2009u:
            vm->cpu.ip = 0x2009u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x64u);
            pc = 0x200Bu; break;
        case 0x200Bu:
            vm->cpu.ip = 0x200Bu;
            pc = pr_cc_a(&vm->cpu) ? 0x202Cu : 0x200Du; break;
        case 0x200Du:
            vm->cpu.ip = 0x200Du;
            vm->cpu.ax = (uint16_t)(0x2710u);
            pc = 0x2010u; break;
        case 0x2010u:
            vm->cpu.ip = 0x2010u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2011u; break;
        case 0x2011u:
            vm->cpu.ip = 0x2011u;
            st = pr_vm_call_far(vm, 0x2016u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2016u:
            vm->cpu.ip = 0x2016u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2018u; break;
        case 0x2018u:
            vm->cpu.ip = 0x2018u;
            st = pr_vm_call_far(vm, 0x201Du, 0x0AF8u, 0x119Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x201Du:
            vm->cpu.ip = 0x201Du;
            st = pr_vm_call_far(vm, 0x2022u, 0x0AF8u, 0x119Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2022u:
            vm->cpu.ip = 0x2022u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x07D0u));
            pc = 0x2025u; break;
        case 0x2025u:
            vm->cpu.ip = 0x2025u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x2028u; break;
        case 0x2028u:
            vm->cpu.ip = 0x2028u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(vm->cpu.ax));
            pc = 0x202Cu; break;
        case 0x202Cu:
            vm->cpu.ip = 0x202Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u)));
            pc = 0x2030u; break;
        case 0x2030u:
            vm->cpu.ip = 0x2030u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2032u; break;
        case 0x2032u:
            vm->cpu.ip = 0x2032u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x2033u; break;
        case 0x2033u:
            vm->cpu.ip = 0x2033u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2034u; break;
        case 0x2034u:
            vm->cpu.ip = 0x2034u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2036u; break;
        case 0x2036u:
            vm->cpu.ip = 0x2036u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2037u; break;
        case 0x2037u:
            vm->cpu.ip = 0x2037u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x203Au; break;
        case 0x203Au:
            vm->cpu.ip = 0x203Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x203Bu; break;
        case 0x203Bu:
            vm->cpu.ip = 0x203Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x203Cu; break;
        case 0x203Cu:
            vm->cpu.ip = 0x203Cu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x203Fu; break;
        case 0x203Fu:
            vm->cpu.ip = 0x203Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2040u; break;
        case 0x2040u:
            vm->cpu.ip = 0x2040u;
            st = pr_vm_call_far(vm, 0x2045u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2045u:
            vm->cpu.ip = 0x2045u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE4Bu));
            pc = 0x2049u; break;
        case 0x2049u:
            vm->cpu.ip = 0x2049u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x204Au; break;
        case 0x204Au:
            vm->cpu.ip = 0x204Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x204Bu; break;
        case 0x204Bu:
            vm->cpu.ip = 0x204Bu;
            vm->cpu.di = (uint16_t)(0x199Au);
            pc = 0x204Eu; break;
        case 0x204Eu:
            vm->cpu.ip = 0x204Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x204Fu; break;
        case 0x204Fu:
            vm->cpu.ip = 0x204Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2050u; break;
        case 0x2050u:
            vm->cpu.ip = 0x2050u;
            st = pr_vm_call_far(vm, 0x2055u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2055u:
            vm->cpu.ip = 0x2055u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x2058u; break;
        case 0x2058u:
            vm->cpu.ip = 0x2058u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2059u; break;
        case 0x2059u:
            vm->cpu.ip = 0x2059u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x205Au; break;
        case 0x205Au:
            vm->cpu.ip = 0x205Au;
            st = pr_vm_call_far(vm, 0x205Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x205Fu:
            vm->cpu.ip = 0x205Fu;
            vm->cpu.di = (uint16_t)(0x197Bu);
            pc = 0x2062u; break;
        case 0x2062u:
            vm->cpu.ip = 0x2062u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2063u; break;
        case 0x2063u:
            vm->cpu.ip = 0x2063u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2064u; break;
        case 0x2064u:
            vm->cpu.ip = 0x2064u;
            st = pr_vm_call_far(vm, 0x2069u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2069u:
            vm->cpu.ip = 0x2069u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x206Cu; break;
        case 0x206Cu:
            vm->cpu.ip = 0x206Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x206Du; break;
        case 0x206Du:
            vm->cpu.ip = 0x206Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x206Eu; break;
        case 0x206Eu:
            vm->cpu.ip = 0x206Eu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2071u; break;
        case 0x2071u:
            vm->cpu.ip = 0x2071u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2072u; break;
        case 0x2072u:
            vm->cpu.ip = 0x2072u;
            st = pr_vm_call_far(vm, 0x2077u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2077u:
            vm->cpu.ip = 0x2077u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2079u; break;
        case 0x2079u:
            vm->cpu.ip = 0x2079u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x207Au; break;
        case 0x207Au:
            vm->cpu.ip = 0x207Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x207Cu; break;
        case 0x207Cu:
            vm->cpu.ip = 0x207Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x207Du; break;
        case 0x207Du:
            vm->cpu.ip = 0x207Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x207Fu; break;
        case 0x207Fu:
            vm->cpu.ip = 0x207Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2080u; break;
        case 0x2080u:
            vm->cpu.ip = 0x2080u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x2083u; break;
        case 0x2083u:
            vm->cpu.ip = 0x2083u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2084u; break;
        case 0x2084u:
            vm->cpu.ip = 0x2084u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2085u; break;
        case 0x2085u:
            vm->cpu.ip = 0x2085u;
            st = pr_vm_call_far(vm, 0x208Au, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x208Au:
            vm->cpu.ip = 0x208Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x208Eu; break;
        case 0x208Eu:
            vm->cpu.ip = 0x208Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2092u; break;
        case 0x2092u:
            vm->cpu.ip = 0x2092u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x2095u; break;
        case 0x2095u:
            vm->cpu.ip = 0x2095u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2096u; break;
        case 0x2096u:
            vm->cpu.ip = 0x2096u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF56u));
            pc = 0x209Au; break;
        case 0x209Au:
            vm->cpu.ip = 0x209Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x209Bu; break;
        case 0x209Bu:
            vm->cpu.ip = 0x209Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x209Cu; break;
        case 0x209Cu:
            vm->cpu.ip = 0x209Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x209Du; break;
        case 0x209Du:
            vm->cpu.ip = 0x209Du;
            st = pr_vm_call_near(vm, 0x20A0u, 0x0054u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20A0u:
            vm->cpu.ip = 0x20A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x20A2u; break;
        case 0x20A2u:
            vm->cpu.ip = 0x20A2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x20B0u : 0x20A4u; break;
        case 0x20A4u:
            vm->cpu.ip = 0x20A4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x20A8u; break;
        case 0x20A8u:
            vm->cpu.ip = 0x20A8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00C7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x10u); }
            pc = 0x20AEu; break;
        case 0x20AEu:
            vm->cpu.ip = 0x20AEu;
            pc = pr_cc_b(&vm->cpu) ? 0x20CBu : 0x20B0u; break;
        case 0x20B0u:
            vm->cpu.ip = 0x20B0u;
            vm->cpu.di = (uint16_t)(0x1980u);
            pc = 0x20B3u; break;
        case 0x20B3u:
            vm->cpu.ip = 0x20B3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x20B4u; break;
        case 0x20B4u:
            vm->cpu.ip = 0x20B4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20B5u; break;
        case 0x20B5u:
            vm->cpu.ip = 0x20B5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF5Bu));
            pc = 0x20B9u; break;
        case 0x20B9u:
            vm->cpu.ip = 0x20B9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20BAu; break;
        case 0x20BAu:
            vm->cpu.ip = 0x20BAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20BBu; break;
        case 0x20BBu:
            vm->cpu.ip = 0x20BBu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x20BEu; break;
        case 0x20BEu:
            vm->cpu.ip = 0x20BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20BFu; break;
        case 0x20BFu:
            vm->cpu.ip = 0x20BFu;
            st = pr_vm_call_far(vm, 0x20C4u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20C4u:
            vm->cpu.ip = 0x20C4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Bu), (uint8_t)(0x01u));
            pc = 0x20C9u; break;
        case 0x20C9u:
            vm->cpu.ip = 0x20C9u;
            pc = 0x20E4u; break;
        case 0x20CBu:
            vm->cpu.ip = 0x20CBu;
            vm->cpu.di = (uint16_t)(0x1985u);
            pc = 0x20CEu; break;
        case 0x20CEu:
            vm->cpu.ip = 0x20CEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x20CFu; break;
        case 0x20CFu:
            vm->cpu.ip = 0x20CFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20D0u; break;
        case 0x20D0u:
            vm->cpu.ip = 0x20D0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF5Bu));
            pc = 0x20D4u; break;
        case 0x20D4u:
            vm->cpu.ip = 0x20D4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20D5u; break;
        case 0x20D5u:
            vm->cpu.ip = 0x20D5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20D6u; break;
        case 0x20D6u:
            vm->cpu.ip = 0x20D6u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x20D9u; break;
        case 0x20D9u:
            vm->cpu.ip = 0x20D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20DAu; break;
        case 0x20DAu:
            vm->cpu.ip = 0x20DAu;
            st = pr_vm_call_far(vm, 0x20DFu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20DFu:
            vm->cpu.ip = 0x20DFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Bu), (uint8_t)(0x00u));
            pc = 0x20E4u; break;
        case 0x20E4u:
            vm->cpu.ip = 0x20E4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF40u));
            pc = 0x20E8u; break;
        case 0x20E8u:
            vm->cpu.ip = 0x20E8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20E9u; break;
        case 0x20E9u:
            vm->cpu.ip = 0x20E9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20EAu; break;
        case 0x20EAu:
            vm->cpu.ip = 0x20EAu;
            vm->cpu.di = (uint16_t)(0x198Fu);
            pc = 0x20EDu; break;
        case 0x20EDu:
            vm->cpu.ip = 0x20EDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x20EEu; break;
        case 0x20EEu:
            vm->cpu.ip = 0x20EEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20EFu; break;
        case 0x20EFu:
            vm->cpu.ip = 0x20EFu;
            st = pr_vm_call_far(vm, 0x20F4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x20F4u:
            vm->cpu.ip = 0x20F4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF5Bu));
            pc = 0x20F8u; break;
        case 0x20F8u:
            vm->cpu.ip = 0x20F8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x20F9u; break;
        case 0x20F9u:
            vm->cpu.ip = 0x20F9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x20FAu; break;
        case 0x20FAu:
            vm->cpu.ip = 0x20FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x20FCu; break;
        case 0x20FCu:
            vm->cpu.ip = 0x20FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x20FDu; break;
        case 0x20FDu:
            vm->cpu.ip = 0x20FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x20FFu; break;
        case 0x20FFu:
            vm->cpu.ip = 0x20FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2100u; break;
        case 0x2100u:
            vm->cpu.ip = 0x2100u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x2102u; break;
        case 0x2102u:
            vm->cpu.ip = 0x2102u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2103u; break;
        case 0x2103u:
            vm->cpu.ip = 0x2103u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2105u; break;
        case 0x2105u:
            vm->cpu.ip = 0x2105u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2106u; break;
        case 0x2106u:
            vm->cpu.ip = 0x2106u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2108u; break;
        case 0x2108u:
            vm->cpu.ip = 0x2108u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2109u; break;
        case 0x2109u:
            vm->cpu.ip = 0x2109u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF4Cu));
            pc = 0x210Du; break;
        case 0x210Du:
            vm->cpu.ip = 0x210Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x210Eu; break;
        case 0x210Eu:
            vm->cpu.ip = 0x210Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x210Fu; break;
        case 0x210Fu:
            vm->cpu.ip = 0x210Fu;
            st = pr_vm_call_far(vm, 0x2114u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2114u:
            vm->cpu.ip = 0x2114u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFADu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2117u; break;
        case 0x2117u:
            vm->cpu.ip = 0x2117u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFADu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x4Bu); }
            pc = 0x211Bu; break;
        case 0x211Bu:
            vm->cpu.ip = 0x211Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x2120u : 0x211Du; break;
        case 0x211Du:
            vm->cpu.ip = 0x211Du;
            pc = 0x2213u; break;
        case 0x2120u:
            vm->cpu.ip = 0x2120u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF4Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2125u; break;
        case 0x2125u:
            vm->cpu.ip = 0x2125u;
            pc = pr_cc_e(&vm->cpu) ? 0x212Au : 0x2127u; break;
        case 0x2127u:
            vm->cpu.ip = 0x2127u;
            pc = 0x2213u; break;
        case 0x212Au:
            vm->cpu.ip = 0x212Au;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x212Du; break;
        case 0x212Du:
            vm->cpu.ip = 0x212Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x212Eu; break;
        case 0x212Eu:
            vm->cpu.ip = 0x212Eu;
            st = pr_vm_call_far(vm, 0x2133u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2133u:
            vm->cpu.ip = 0x2133u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu), (uint16_t)(vm->cpu.ax));
            pc = 0x2137u; break;
        case 0x2137u:
            vm->cpu.ip = 0x2137u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF50u), (uint16_t)(vm->cpu.dx));
            pc = 0x213Bu; break;
        case 0x213Bu:
            vm->cpu.ip = 0x213Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x213Fu; break;
        case 0x213Fu:
            vm->cpu.ip = 0x213Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2140u; break;
        case 0x2140u:
            vm->cpu.ip = 0x2140u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2141u; break;
        case 0x2141u:
            vm->cpu.ip = 0x2141u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x2144u; break;
        case 0x2144u:
            vm->cpu.ip = 0x2144u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2145u; break;
        case 0x2145u:
            vm->cpu.ip = 0x2145u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2147u; break;
        case 0x2147u:
            vm->cpu.ip = 0x2147u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2148u; break;
        case 0x2148u:
            vm->cpu.ip = 0x2148u;
            st = pr_vm_call_far(vm, 0x214Du, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x214Du:
            vm->cpu.ip = 0x214Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x2151u; break;
        case 0x2151u:
            vm->cpu.ip = 0x2151u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2153u; break;
        case 0x2153u:
            vm->cpu.ip = 0x2153u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x2157u; break;
        case 0x2157u:
            vm->cpu.ip = 0x2157u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x215Bu; break;
        case 0x215Bu:
            vm->cpu.ip = 0x215Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x215Fu; break;
        case 0x215Fu:
            vm->cpu.ip = 0x215Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0034u), (uint8_t)(0x00u));
            pc = 0x2164u; break;
        case 0x2164u:
            vm->cpu.ip = 0x2164u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x2168u; break;
        case 0x2168u:
            vm->cpu.ip = 0x2168u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0031u), (uint8_t)(0xD6u));
            pc = 0x216Du; break;
        case 0x216Du:
            vm->cpu.ip = 0x216Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x2171u; break;
        case 0x2171u:
            vm->cpu.ip = 0x2171u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0030u), (uint8_t)(0x00u));
            pc = 0x2176u; break;
        case 0x2176u:
            vm->cpu.ip = 0x2176u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x217Au; break;
        case 0x217Au:
            vm->cpu.ip = 0x217Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Fu), (uint8_t)(0x00u));
            pc = 0x217Fu; break;
        case 0x217Fu:
            vm->cpu.ip = 0x217Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x2183u; break;
        case 0x2183u:
            vm->cpu.ip = 0x2183u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu), (uint8_t)(0x46u));
            pc = 0x2188u; break;
        case 0x2188u:
            vm->cpu.ip = 0x2188u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u)));
            pc = 0x218Cu; break;
        case 0x218Cu:
            vm->cpu.ip = 0x218Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x2190u; break;
        case 0x2190u:
            vm->cpu.ip = 0x2190u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Au), (uint16_t)(vm->cpu.ax));
            pc = 0x2194u; break;
        case 0x2194u:
            vm->cpu.ip = 0x2194u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x2198u; break;
        case 0x2198u:
            vm->cpu.ip = 0x2198u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0037u), (uint16_t)(0x0001u));
            pc = 0x219Eu; break;
        case 0x219Eu:
            vm->cpu.ip = 0x219Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x21A2u; break;
        case 0x21A2u:
            vm->cpu.ip = 0x21A2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0035u), (uint8_t)(0x00u));
            pc = 0x21A7u; break;
        case 0x21A7u:
            vm->cpu.ip = 0x21A7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x21ABu; break;
        case 0x21ABu:
            vm->cpu.ip = 0x21ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x21B0u; break;
        case 0x21B0u:
            vm->cpu.ip = 0x21B0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x21B5u; break;
        case 0x21B5u:
            vm->cpu.ip = 0x21B5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u), (uint16_t)(vm->cpu.ax));
            pc = 0x21B9u; break;
        case 0x21B9u:
            vm->cpu.ip = 0x21B9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF54u), (uint16_t)(vm->cpu.dx));
            pc = 0x21BDu; break;
        case 0x21BDu:
            vm->cpu.ip = 0x21BDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u)));
            pc = 0x21C1u; break;
        case 0x21C1u:
            vm->cpu.ip = 0x21C1u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF54u))));
            pc = 0x21C5u; break;
        case 0x21C5u:
            vm->cpu.ip = 0x21C5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x21D9u : 0x21C7u; break;
        case 0x21C7u:
            vm->cpu.ip = 0x21C7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x21CBu; break;
        case 0x21CBu:
            vm->cpu.ip = 0x21CBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF50u)));
            pc = 0x21CFu; break;
        case 0x21CFu:
            vm->cpu.ip = 0x21CFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u), (uint16_t)(vm->cpu.ax));
            pc = 0x21D3u; break;
        case 0x21D3u:
            vm->cpu.ip = 0x21D3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF54u), (uint16_t)(vm->cpu.dx));
            pc = 0x21D7u; break;
        case 0x21D7u:
            vm->cpu.ip = 0x21D7u;
            pc = 0x2211u; break;
        case 0x21D9u:
            vm->cpu.ip = 0x21D9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u)));
            pc = 0x21DDu; break;
        case 0x21DDu:
            vm->cpu.ip = 0x21DDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x21E1u; break;
        case 0x21E1u:
            vm->cpu.ip = 0x21E1u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu))));
            pc = 0x21E5u; break;
        case 0x21E5u:
            vm->cpu.ip = 0x21E5u;
            pc = pr_cc_e(&vm->cpu) ? 0x21FDu : 0x21E7u; break;
        case 0x21E7u:
            vm->cpu.ip = 0x21E7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u)));
            pc = 0x21EBu; break;
        case 0x21EBu:
            vm->cpu.ip = 0x21EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x21EFu; break;
        case 0x21EFu:
            vm->cpu.ip = 0x21EFu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x21F3u; break;
        case 0x21F3u:
            vm->cpu.ip = 0x21F3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u), (uint16_t)(vm->cpu.ax));
            pc = 0x21F7u; break;
        case 0x21F7u:
            vm->cpu.ip = 0x21F7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF54u), (uint16_t)(vm->cpu.dx));
            pc = 0x21FBu; break;
        case 0x21FBu:
            vm->cpu.ip = 0x21FBu;
            pc = 0x21D9u; break;
        case 0x21FDu:
            vm->cpu.ip = 0x21FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Eu)));
            pc = 0x2201u; break;
        case 0x2201u:
            vm->cpu.ip = 0x2201u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF50u)));
            pc = 0x2205u; break;
        case 0x2205u:
            vm->cpu.ip = 0x2205u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF52u)));
            pc = 0x2209u; break;
        case 0x2209u:
            vm->cpu.ip = 0x2209u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x220Du; break;
        case 0x220Du:
            vm->cpu.ip = 0x220Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x2211u; break;
        case 0x2211u:
            vm->cpu.ip = 0x2211u;
            pc = 0x222Au; break;
        case 0x2213u:
            vm->cpu.ip = 0x2213u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u)));
            pc = 0x2217u; break;
        case 0x2217u:
            vm->cpu.ip = 0x2217u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x2219u; break;
        case 0x2219u:
            vm->cpu.ip = 0x2219u;
            vm->cpu.cx = (uint16_t)(0x0005u);
            pc = 0x221Cu; break;
        case 0x221Cu:
            vm->cpu.ip = 0x221Cu;
            st = pr_vm_div16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x221Eu; break;
        case 0x221Eu:
            vm->cpu.ip = 0x221Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u), (uint16_t)(vm->cpu.ax));
            pc = 0x2222u; break;
        case 0x2222u:
            vm->cpu.ip = 0x2222u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF58u)));
            pc = 0x2226u; break;
        case 0x2226u:
            vm->cpu.ip = 0x2226u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2227u; break;
        case 0x2227u:
            vm->cpu.ip = 0x2227u;
            st = pr_vm_call_near(vm, 0x222Au, 0x0203u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x222Au:
            vm->cpu.ip = 0x222Au;
            pc = 0x2239u; break;
        case 0x222Cu:
            vm->cpu.ip = 0x222Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x222Eu; break;
        case 0x222Eu:
            vm->cpu.ip = 0x222Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x2234u : 0x2230u; break;
        case 0x2230u:
            vm->cpu.ip = 0x2230u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x2232u; break;
        case 0x2232u:
            vm->cpu.ip = 0x2232u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2239u : 0x2234u; break;
        case 0x2234u:
            vm->cpu.ip = 0x2234u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF4Du), (uint8_t)(0x01u));
            pc = 0x2239u; break;
        case 0x2239u:
            vm->cpu.ip = 0x2239u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x223Du; break;
        case 0x223Du:
            vm->cpu.ip = 0x223Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2241u; break;
        case 0x2241u:
            vm->cpu.ip = 0x2241u;
            st = pr_vm_call_far(vm, 0x2246u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2246u:
            vm->cpu.ip = 0x2246u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF4Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x224Bu; break;
        case 0x224Bu:
            vm->cpu.ip = 0x224Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2250u : 0x224Du; break;
        case 0x224Du:
            vm->cpu.ip = 0x224Du;
            pc = 0x19F7u; break;
        case 0x2250u:
            vm->cpu.ip = 0x2250u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2252u; break;
        case 0x2252u:
            vm->cpu.ip = 0x2252u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2253u; break;
        case 0x2253u:
            vm->cpu.ip = 0x2253u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007f_19b2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_007f_19b2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
