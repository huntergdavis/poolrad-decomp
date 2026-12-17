#include "poolrad/batch16c_vm.h"

/* OVL_0077_299C: canonical_seg=0x0077 entry=0x299C reachable_end=0x2B0D (369 code B, 369 bound B) */
pr_vm_status pr_vm_body_ovl_0077_299c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x299Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x299Cu:
            vm->cpu.ip = 0x299Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x299Du; break;
        case 0x299Du:
            vm->cpu.ip = 0x299Du;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x299Fu; break;
        case 0x299Fu:
            vm->cpu.ip = 0x299Fu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x012Au));
            pc = 0x29A3u; break;
        case 0x29A3u:
            vm->cpu.ip = 0x29A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x29A6u; break;
        case 0x29A6u:
            vm->cpu.ip = 0x29A6u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x29A8u; break;
        case 0x29A8u:
            vm->cpu.ip = 0x29A8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x29C0u : 0x29AAu; break;
        case 0x29AAu:
            vm->cpu.ip = 0x29AAu;
            vm->cpu.di = (uint16_t)(0x2939u);
            pc = 0x29ADu; break;
        case 0x29ADu:
            vm->cpu.ip = 0x29ADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x29AEu; break;
        case 0x29AEu:
            vm->cpu.ip = 0x29AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29AFu; break;
        case 0x29AFu:
            vm->cpu.ip = 0x29AFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x29B2u; break;
        case 0x29B2u:
            vm->cpu.ip = 0x29B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x29B3u; break;
        case 0x29B3u:
            vm->cpu.ip = 0x29B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29B4u; break;
        case 0x29B4u:
            vm->cpu.ip = 0x29B4u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x29B7u; break;
        case 0x29B7u:
            vm->cpu.ip = 0x29B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29B8u; break;
        case 0x29B8u:
            vm->cpu.ip = 0x29B8u;
            st = pr_vm_call_far(vm, 0x29BDu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29BDu:
            vm->cpu.ip = 0x29BDu;
            pc = 0x2A5Bu; break;
        case 0x29C0u:
            vm->cpu.ip = 0x29C0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x29C2u; break;
        case 0x29C2u:
            vm->cpu.ip = 0x29C2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x29DAu : 0x29C4u; break;
        case 0x29C4u:
            vm->cpu.ip = 0x29C4u;
            vm->cpu.di = (uint16_t)(0x2943u);
            pc = 0x29C7u; break;
        case 0x29C7u:
            vm->cpu.ip = 0x29C7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x29C8u; break;
        case 0x29C8u:
            vm->cpu.ip = 0x29C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29C9u; break;
        case 0x29C9u:
            vm->cpu.ip = 0x29C9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x29CCu; break;
        case 0x29CCu:
            vm->cpu.ip = 0x29CCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x29CDu; break;
        case 0x29CDu:
            vm->cpu.ip = 0x29CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29CEu; break;
        case 0x29CEu:
            vm->cpu.ip = 0x29CEu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x29D1u; break;
        case 0x29D1u:
            vm->cpu.ip = 0x29D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29D2u; break;
        case 0x29D2u:
            vm->cpu.ip = 0x29D2u;
            st = pr_vm_call_far(vm, 0x29D7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29D7u:
            vm->cpu.ip = 0x29D7u;
            pc = 0x2A5Bu; break;
        case 0x29DAu:
            vm->cpu.ip = 0x29DAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x29DCu; break;
        case 0x29DCu:
            vm->cpu.ip = 0x29DCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x29F3u : 0x29DEu; break;
        case 0x29DEu:
            vm->cpu.ip = 0x29DEu;
            vm->cpu.di = (uint16_t)(0x2951u);
            pc = 0x29E1u; break;
        case 0x29E1u:
            vm->cpu.ip = 0x29E1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x29E2u; break;
        case 0x29E2u:
            vm->cpu.ip = 0x29E2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29E3u; break;
        case 0x29E3u:
            vm->cpu.ip = 0x29E3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x29E6u; break;
        case 0x29E6u:
            vm->cpu.ip = 0x29E6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x29E7u; break;
        case 0x29E7u:
            vm->cpu.ip = 0x29E7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29E8u; break;
        case 0x29E8u:
            vm->cpu.ip = 0x29E8u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x29EBu; break;
        case 0x29EBu:
            vm->cpu.ip = 0x29EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29ECu; break;
        case 0x29ECu:
            vm->cpu.ip = 0x29ECu;
            st = pr_vm_call_far(vm, 0x29F1u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29F1u:
            vm->cpu.ip = 0x29F1u;
            pc = 0x2A5Bu; break;
        case 0x29F3u:
            vm->cpu.ip = 0x29F3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x29F5u; break;
        case 0x29F5u:
            vm->cpu.ip = 0x29F5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2A0Cu : 0x29F7u; break;
        case 0x29F7u:
            vm->cpu.ip = 0x29F7u;
            vm->cpu.di = (uint16_t)(0x295Bu);
            pc = 0x29FAu; break;
        case 0x29FAu:
            vm->cpu.ip = 0x29FAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x29FBu; break;
        case 0x29FBu:
            vm->cpu.ip = 0x29FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29FCu; break;
        case 0x29FCu:
            vm->cpu.ip = 0x29FCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x29FFu; break;
        case 0x29FFu:
            vm->cpu.ip = 0x29FFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A00u; break;
        case 0x2A00u:
            vm->cpu.ip = 0x2A00u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A01u; break;
        case 0x2A01u:
            vm->cpu.ip = 0x2A01u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2A04u; break;
        case 0x2A04u:
            vm->cpu.ip = 0x2A04u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A05u; break;
        case 0x2A05u:
            vm->cpu.ip = 0x2A05u;
            st = pr_vm_call_far(vm, 0x2A0Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A0Au:
            vm->cpu.ip = 0x2A0Au;
            pc = 0x2A5Bu; break;
        case 0x2A0Cu:
            vm->cpu.ip = 0x2A0Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x2A0Eu; break;
        case 0x2A0Eu:
            vm->cpu.ip = 0x2A0Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2A25u : 0x2A10u; break;
        case 0x2A10u:
            vm->cpu.ip = 0x2A10u;
            vm->cpu.di = (uint16_t)(0x2966u);
            pc = 0x2A13u; break;
        case 0x2A13u:
            vm->cpu.ip = 0x2A13u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2A14u; break;
        case 0x2A14u:
            vm->cpu.ip = 0x2A14u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A15u; break;
        case 0x2A15u:
            vm->cpu.ip = 0x2A15u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2A18u; break;
        case 0x2A18u:
            vm->cpu.ip = 0x2A18u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A19u; break;
        case 0x2A19u:
            vm->cpu.ip = 0x2A19u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A1Au; break;
        case 0x2A1Au:
            vm->cpu.ip = 0x2A1Au;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2A1Du; break;
        case 0x2A1Du:
            vm->cpu.ip = 0x2A1Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A1Eu; break;
        case 0x2A1Eu:
            vm->cpu.ip = 0x2A1Eu;
            st = pr_vm_call_far(vm, 0x2A23u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A23u:
            vm->cpu.ip = 0x2A23u;
            pc = 0x2A5Bu; break;
        case 0x2A25u:
            vm->cpu.ip = 0x2A25u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x2A27u; break;
        case 0x2A27u:
            vm->cpu.ip = 0x2A27u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2A3Eu : 0x2A29u; break;
        case 0x2A29u:
            vm->cpu.ip = 0x2A29u;
            vm->cpu.di = (uint16_t)(0x2975u);
            pc = 0x2A2Cu; break;
        case 0x2A2Cu:
            vm->cpu.ip = 0x2A2Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2A2Du; break;
        case 0x2A2Du:
            vm->cpu.ip = 0x2A2Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A2Eu; break;
        case 0x2A2Eu:
            vm->cpu.ip = 0x2A2Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2A31u; break;
        case 0x2A31u:
            vm->cpu.ip = 0x2A31u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A32u; break;
        case 0x2A32u:
            vm->cpu.ip = 0x2A32u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A33u; break;
        case 0x2A33u:
            vm->cpu.ip = 0x2A33u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2A36u; break;
        case 0x2A36u:
            vm->cpu.ip = 0x2A36u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A37u; break;
        case 0x2A37u:
            vm->cpu.ip = 0x2A37u;
            st = pr_vm_call_far(vm, 0x2A3Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A3Cu:
            vm->cpu.ip = 0x2A3Cu;
            pc = 0x2A5Bu; break;
        case 0x2A3Eu:
            vm->cpu.ip = 0x2A3Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x2A40u; break;
        case 0x2A40u:
            vm->cpu.ip = 0x2A40u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2A57u : 0x2A42u; break;
        case 0x2A42u:
            vm->cpu.ip = 0x2A42u;
            vm->cpu.di = (uint16_t)(0x2985u);
            pc = 0x2A45u; break;
        case 0x2A45u:
            vm->cpu.ip = 0x2A45u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2A46u; break;
        case 0x2A46u:
            vm->cpu.ip = 0x2A46u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A47u; break;
        case 0x2A47u:
            vm->cpu.ip = 0x2A47u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2A4Au; break;
        case 0x2A4Au:
            vm->cpu.ip = 0x2A4Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A4Bu; break;
        case 0x2A4Bu:
            vm->cpu.ip = 0x2A4Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A4Cu; break;
        case 0x2A4Cu:
            vm->cpu.ip = 0x2A4Cu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x2A4Fu; break;
        case 0x2A4Fu:
            vm->cpu.ip = 0x2A4Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A50u; break;
        case 0x2A50u:
            vm->cpu.ip = 0x2A50u;
            st = pr_vm_call_far(vm, 0x2A55u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A55u:
            vm->cpu.ip = 0x2A55u;
            pc = 0x2A5Bu; break;
        case 0x2A57u:
            vm->cpu.ip = 0x2A57u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u), (uint8_t)(0x00u));
            pc = 0x2A5Bu; break;
        case 0x2A5Bu:
            vm->cpu.ip = 0x2A5Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x2A5Eu; break;
        case 0x2A5Eu:
            vm->cpu.ip = 0x2A5Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A5Fu; break;
        case 0x2A5Fu:
            vm->cpu.ip = 0x2A5Fu;
            st = pr_vm_call_far(vm, 0x2A64u, 0x0096u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A64u:
            vm->cpu.ip = 0x2A64u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2A67u; break;
        case 0x2A67u:
            vm->cpu.ip = 0x2A67u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2A6Au; break;
        case 0x2A6Au:
            vm->cpu.ip = 0x2A6Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2A6Du; break;
        case 0x2A6Du:
            vm->cpu.ip = 0x2A6Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2A71u; break;
        case 0x2A71u:
            vm->cpu.ip = 0x2A71u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2A76u : 0x2A73u; break;
        case 0x2A73u:
            vm->cpu.ip = 0x2A73u;
            pc = 0x2B00u; break;
        case 0x2A76u:
            vm->cpu.ip = 0x2A76u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2A79u; break;
        case 0x2A79u:
            vm->cpu.ip = 0x2A79u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x2A7Du; break;
        case 0x2A7Du:
            vm->cpu.ip = 0x2A7Du;
            pc = pr_cc_ge(&vm->cpu) ? 0x2AEDu : 0x2A7Fu; break;
        case 0x2A7Fu:
            vm->cpu.ip = 0x2A7Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2A81u; break;
        case 0x2A81u:
            vm->cpu.ip = 0x2A81u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A82u; break;
        case 0x2A82u:
            vm->cpu.ip = 0x2A82u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2A84u; break;
        case 0x2A84u:
            vm->cpu.ip = 0x2A84u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A85u; break;
        case 0x2A85u:
            vm->cpu.ip = 0x2A85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2A87u; break;
        case 0x2A87u:
            vm->cpu.ip = 0x2A87u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A88u; break;
        case 0x2A88u:
            vm->cpu.ip = 0x2A88u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2A8Au; break;
        case 0x2A8Au:
            vm->cpu.ip = 0x2A8Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A8Bu; break;
        case 0x2A8Bu:
            vm->cpu.ip = 0x2A8Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2A8Du; break;
        case 0x2A8Du:
            vm->cpu.ip = 0x2A8Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A8Eu; break;
        case 0x2A8Eu:
            vm->cpu.ip = 0x2A8Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2A90u; break;
        case 0x2A90u:
            vm->cpu.ip = 0x2A90u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2A91u; break;
        case 0x2A91u:
            vm->cpu.ip = 0x2A91u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x2A94u; break;
        case 0x2A94u:
            vm->cpu.ip = 0x2A94u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2A95u; break;
        case 0x2A95u:
            vm->cpu.ip = 0x2A95u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A96u; break;
        case 0x2A96u:
            vm->cpu.ip = 0x2A96u;
            vm->cpu.di = (uint16_t)(0x2993u);
            pc = 0x2A99u; break;
        case 0x2A99u:
            vm->cpu.ip = 0x2A99u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2A9Au; break;
        case 0x2A9Au:
            vm->cpu.ip = 0x2A9Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2A9Bu; break;
        case 0x2A9Bu:
            vm->cpu.ip = 0x2A9Bu;
            st = pr_vm_call_far(vm, 0x2AA0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AA0u:
            vm->cpu.ip = 0x2AA0u;
            st = pr_vm_call_far(vm, 0x2AA5u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AA5u:
            vm->cpu.ip = 0x2AA5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x2AA9u; break;
        case 0x2AA9u:
            vm->cpu.ip = 0x2AA9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2AADu; break;
        case 0x2AADu:
            vm->cpu.ip = 0x2AADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2AAFu; break;
        case 0x2AAFu:
            vm->cpu.ip = 0x2AAFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AB0u; break;
        case 0x2AB0u:
            vm->cpu.ip = 0x2AB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2AB2u; break;
        case 0x2AB2u:
            vm->cpu.ip = 0x2AB2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AB3u; break;
        case 0x2AB3u:
            vm->cpu.ip = 0x2AB3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2AB5u; break;
        case 0x2AB5u:
            vm->cpu.ip = 0x2AB5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AB6u; break;
        case 0x2AB6u:
            vm->cpu.ip = 0x2AB6u;
            st = pr_vm_call_far(vm, 0x2ABBu, 0x00BAu, 0x1816u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ABBu:
            vm->cpu.ip = 0x2ABBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2ABFu; break;
        case 0x2ABFu:
            vm->cpu.ip = 0x2ABFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x2AC2u; break;
        case 0x2AC2u:
            vm->cpu.ip = 0x2AC2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2AC4u; break;
        case 0x2AC4u:
            vm->cpu.ip = 0x2AC4u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0004u));
            pc = 0x2AC7u; break;
        case 0x2AC7u:
            vm->cpu.ip = 0x2AC7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AC8u; break;
        case 0x2AC8u:
            vm->cpu.ip = 0x2AC8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2ACAu; break;
        case 0x2ACAu:
            vm->cpu.ip = 0x2ACAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2ACBu; break;
        case 0x2ACBu:
            vm->cpu.ip = 0x2ACBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2ACDu; break;
        case 0x2ACDu:
            vm->cpu.ip = 0x2ACDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2ACEu; break;
        case 0x2ACEu:
            vm->cpu.ip = 0x2ACEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x2AD2u; break;
        case 0x2AD2u:
            vm->cpu.ip = 0x2AD2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2AD3u; break;
        case 0x2AD3u:
            vm->cpu.ip = 0x2AD3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2AD4u; break;
        case 0x2AD4u:
            vm->cpu.ip = 0x2AD4u;
            vm->cpu.di = (uint16_t)(0x2994u);
            pc = 0x2AD7u; break;
        case 0x2AD7u:
            vm->cpu.ip = 0x2AD7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2AD8u; break;
        case 0x2AD8u:
            vm->cpu.ip = 0x2AD8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2AD9u; break;
        case 0x2AD9u:
            vm->cpu.ip = 0x2AD9u;
            st = pr_vm_call_far(vm, 0x2ADEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2ADEu:
            vm->cpu.ip = 0x2ADEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x2AE1u; break;
        case 0x2AE1u:
            vm->cpu.ip = 0x2AE1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2AE2u; break;
        case 0x2AE2u:
            vm->cpu.ip = 0x2AE2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2AE3u; break;
        case 0x2AE3u:
            vm->cpu.ip = 0x2AE3u;
            st = pr_vm_call_far(vm, 0x2AE8u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AE8u:
            vm->cpu.ip = 0x2AE8u;
            st = pr_vm_call_far(vm, 0x2AEDu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AEDu:
            vm->cpu.ip = 0x2AEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x2AF0u; break;
        case 0x2AF0u:
            vm->cpu.ip = 0x2AF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2AF1u; break;
        case 0x2AF1u:
            vm->cpu.ip = 0x2AF1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x2AF4u; break;
        case 0x2AF4u:
            vm->cpu.ip = 0x2AF4u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x2AF5u; break;
        case 0x2AF5u:
            vm->cpu.ip = 0x2AF5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2AF6u; break;
        case 0x2AF6u:
            vm->cpu.ip = 0x2AF6u;
            st = pr_vm_call_far(vm, 0x2AFBu, 0x0096u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2AFBu:
            vm->cpu.ip = 0x2AFBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2AFEu; break;
        case 0x2AFEu:
            vm->cpu.ip = 0x2AFEu;
            pc = 0x2B04u; break;
        case 0x2B00u:
            vm->cpu.ip = 0x2B00u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x2B04u; break;
        case 0x2B04u:
            vm->cpu.ip = 0x2B04u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2B07u; break;
        case 0x2B07u:
            vm->cpu.ip = 0x2B07u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2B09u; break;
        case 0x2B09u:
            vm->cpu.ip = 0x2B09u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2B0Au; break;
        case 0x2B0Au:
            vm->cpu.ip = 0x2B0Au;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_299c(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0077_299c(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
