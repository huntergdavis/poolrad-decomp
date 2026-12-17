#include "poolrad/batch16d_vm.h"

/* OVL_03CE_01C8: canonical_seg=0x03CE entry=0x01C8 reachable_end=0x04FC (820 code B, 820 bound B) */
pr_vm_status pr_vm_body_ovl_03ce_01c8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x01C8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x01C8u:
            vm->cpu.ip = 0x01C8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x01C9u; break;
        case 0x01C9u:
            vm->cpu.ip = 0x01C9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x01CBu; break;
        case 0x01CBu:
            vm->cpu.ip = 0x01CBu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0404u));
            pc = 0x01CFu; break;
        case 0x01CFu:
            vm->cpu.ip = 0x01CFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x01D3u; break;
        case 0x01D3u:
            vm->cpu.ip = 0x01D3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01D4u; break;
        case 0x01D4u:
            vm->cpu.ip = 0x01D4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x01D8u; break;
        case 0x01D8u:
            vm->cpu.ip = 0x01D8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01D9u; break;
        case 0x01D9u:
            vm->cpu.ip = 0x01D9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01DAu; break;
        case 0x01DAu:
            vm->cpu.ip = 0x01DAu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x01DDu; break;
        case 0x01DDu:
            vm->cpu.ip = 0x01DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01DEu; break;
        case 0x01DEu:
            vm->cpu.ip = 0x01DEu;
            st = pr_vm_call_far(vm, 0x01E3u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01E3u:
            vm->cpu.ip = 0x01E3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFDu));
            pc = 0x01E7u; break;
        case 0x01E7u:
            vm->cpu.ip = 0x01E7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01E8u; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01E9u; break;
        case 0x01E9u:
            vm->cpu.ip = 0x01E9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x01EEu; break;
        case 0x01EEu:
            vm->cpu.ip = 0x01EEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01EFu; break;
        case 0x01EFu:
            vm->cpu.ip = 0x01EFu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x01F2u; break;
        case 0x01F2u:
            vm->cpu.ip = 0x01F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F3u; break;
        case 0x01F3u:
            vm->cpu.ip = 0x01F3u;
            vm->cpu.ax = (uint16_t)(0x0005u);
            pc = 0x01F6u; break;
        case 0x01F6u:
            vm->cpu.ip = 0x01F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F7u; break;
        case 0x01F7u:
            vm->cpu.ip = 0x01F7u;
            st = pr_vm_call_far(vm, 0x01FCu, 0x0AF8u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            vm->cpu.di = (uint16_t)(0x01B0u);
            pc = 0x01FFu; break;
        case 0x01FFu:
            vm->cpu.ip = 0x01FFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0200u; break;
        case 0x0200u:
            vm->cpu.ip = 0x0200u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            st = pr_vm_call_far(vm, 0x0206u, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pc = pr_cc_e(&vm->cpu) ? 0x0230u : 0x0208u; break;
        case 0x0208u:
            vm->cpu.ip = 0x0208u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCFDu));
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x020Du; break;
        case 0x020Du:
            vm->cpu.ip = 0x020Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x020Eu; break;
        case 0x020Eu:
            vm->cpu.ip = 0x020Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0212u; break;
        case 0x0212u:
            vm->cpu.ip = 0x0212u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0213u; break;
        case 0x0213u:
            vm->cpu.ip = 0x0213u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x0217u; break;
        case 0x0217u:
            vm->cpu.ip = 0x0217u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            vm->cpu.ax = (uint16_t)(0x0005u);
            pc = 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x021Cu; break;
        case 0x021Cu:
            vm->cpu.ip = 0x021Cu;
            st = pr_vm_call_far(vm, 0x0221u, 0x0AF8u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0221u:
            vm->cpu.ip = 0x0221u;
            vm->cpu.di = (uint16_t)(0x01B6u);
            pc = 0x0224u; break;
        case 0x0224u:
            vm->cpu.ip = 0x0224u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            st = pr_vm_call_far(vm, 0x022Bu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x022Bu:
            vm->cpu.ip = 0x022Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0230u : 0x022Du; break;
        case 0x022Du:
            vm->cpu.ip = 0x022Du;
            pc = 0x02FBu; break;
        case 0x0230u:
            vm->cpu.ip = 0x0230u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF00u))));
            pc = 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0238u; break;
        case 0x0238u:
            vm->cpu.ip = 0x0238u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFF00u))));
            pc = 0x023Cu; break;
        case 0x023Cu:
            vm->cpu.ip = 0x023Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x023Du; break;
        case 0x023Du:
            vm->cpu.ip = 0x023Du;
            st = pr_vm_call_far(vm, 0x0242u, 0x0AF8u, 0x182Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0242u:
            vm->cpu.ip = 0x0242u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x0244u; break;
        case 0x0244u:
            vm->cpu.ip = 0x0244u;
            pc = pr_cc_ne(&vm->cpu) ? 0x024Au : 0x0246u; break;
        case 0x0246u:
            vm->cpu.ip = 0x0246u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x40u))); }
            pc = 0x024Au; break;
        case 0x024Au:
            vm->cpu.ip = 0x024Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFDu));
            pc = 0x024Eu; break;
        case 0x024Eu:
            vm->cpu.ip = 0x024Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x024Fu; break;
        case 0x024Fu:
            vm->cpu.ip = 0x024Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0254u; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0255u; break;
        case 0x0255u:
            vm->cpu.ip = 0x0255u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0256u; break;
        case 0x0256u:
            vm->cpu.ip = 0x0256u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x0259u; break;
        case 0x0259u:
            vm->cpu.ip = 0x0259u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x025Au; break;
        case 0x025Au:
            vm->cpu.ip = 0x025Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF00u))));
            pc = 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0260u; break;
        case 0x0260u:
            vm->cpu.ip = 0x0260u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0262u; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            st = pr_vm_call_far(vm, 0x0267u, 0x0AF8u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0267u:
            vm->cpu.ip = 0x0267u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x026Bu; break;
        case 0x026Bu:
            vm->cpu.ip = 0x026Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x026Cu; break;
        case 0x026Cu:
            vm->cpu.ip = 0x026Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x026Du; break;
        case 0x026Du:
            vm->cpu.ip = 0x026Du;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0270u; break;
        case 0x0270u:
            vm->cpu.ip = 0x0270u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0271u; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            st = pr_vm_call_far(vm, 0x0276u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0276u:
            vm->cpu.ip = 0x0276u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFEu), (uint8_t)(0x00u));
            pc = 0x027Bu; break;
        case 0x027Bu:
            vm->cpu.ip = 0x027Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFDu));
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0280u; break;
        case 0x0280u:
            vm->cpu.ip = 0x0280u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0281u; break;
        case 0x0281u:
            vm->cpu.ip = 0x0281u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0285u; break;
        case 0x0285u:
            vm->cpu.ip = 0x0285u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0286u; break;
        case 0x0286u:
            vm->cpu.ip = 0x0286u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0287u; break;
        case 0x0287u:
            vm->cpu.ip = 0x0287u;
            st = pr_vm_call_far(vm, 0x028Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x028Cu:
            vm->cpu.ip = 0x028Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x0290u; break;
        case 0x0290u:
            vm->cpu.ip = 0x0290u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0291u; break;
        case 0x0291u:
            vm->cpu.ip = 0x0291u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0292u; break;
        case 0x0292u:
            vm->cpu.ip = 0x0292u;
            st = pr_vm_call_far(vm, 0x0297u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0297u:
            vm->cpu.ip = 0x0297u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x029Au; break;
        case 0x029Au:
            vm->cpu.ip = 0x029Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x029Bu; break;
        case 0x029Bu:
            vm->cpu.ip = 0x029Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x029Du; break;
        case 0x029Du:
            vm->cpu.ip = 0x029Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02A0u; break;
        case 0x02A0u:
            vm->cpu.ip = 0x02A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02A1u; break;
        case 0x02A1u:
            vm->cpu.ip = 0x02A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x02A4u; break;
        case 0x02A4u:
            vm->cpu.ip = 0x02A4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02A6u; break;
        case 0x02A6u:
            vm->cpu.ip = 0x02A6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02A8u; break;
        case 0x02A8u:
            vm->cpu.ip = 0x02A8u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x02AAu; break;
        case 0x02AAu:
            vm->cpu.ip = 0x02AAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x02ACu; break;
        case 0x02ACu:
            vm->cpu.ip = 0x02ACu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x5E5Au));
            pc = 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x02B1u; break;
        case 0x02B1u:
            vm->cpu.ip = 0x02B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02B2u; break;
        case 0x02B2u:
            vm->cpu.ip = 0x02B2u;
            st = pr_vm_call_far(vm, 0x02B7u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02B7u:
            vm->cpu.ip = 0x02B7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFDu));
            pc = 0x02BBu; break;
        case 0x02BBu:
            vm->cpu.ip = 0x02BBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02BCu; break;
        case 0x02BCu:
            vm->cpu.ip = 0x02BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02BDu; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x02C1u; break;
        case 0x02C1u:
            vm->cpu.ip = 0x02C1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02C2u; break;
        case 0x02C2u:
            vm->cpu.ip = 0x02C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02C3u; break;
        case 0x02C3u:
            vm->cpu.ip = 0x02C3u;
            st = pr_vm_call_far(vm, 0x02C8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02C8u:
            vm->cpu.ip = 0x02C8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x02CCu; break;
        case 0x02CCu:
            vm->cpu.ip = 0x02CCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02CDu; break;
        case 0x02CDu:
            vm->cpu.ip = 0x02CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02CEu; break;
        case 0x02CEu:
            vm->cpu.ip = 0x02CEu;
            st = pr_vm_call_far(vm, 0x02D3u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02D3u:
            vm->cpu.ip = 0x02D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x02D6u; break;
        case 0x02D6u:
            vm->cpu.ip = 0x02D6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0080u));
            pc = 0x02DBu; break;
        case 0x02DBu:
            vm->cpu.ip = 0x02DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02DCu; break;
        case 0x02DCu:
            vm->cpu.ip = 0x02DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x02DEu; break;
        case 0x02DEu:
            vm->cpu.ip = 0x02DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02DFu; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02E1u; break;
        case 0x02E1u:
            vm->cpu.ip = 0x02E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02E2u; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x02E5u; break;
        case 0x02E5u:
            vm->cpu.ip = 0x02E5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02E7u; break;
        case 0x02E7u:
            vm->cpu.ip = 0x02E7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x02EBu; break;
        case 0x02EBu:
            vm->cpu.ip = 0x02EBu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x02EDu; break;
        case 0x02EDu:
            vm->cpu.ip = 0x02EDu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x5E5Eu));
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02F3u; break;
        case 0x02F3u:
            vm->cpu.ip = 0x02F3u;
            st = pr_vm_call_far(vm, 0x02F8u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02F8u:
            vm->cpu.ip = 0x02F8u;
            pc = 0x04F1u; break;
        case 0x02FBu:
            vm->cpu.ip = 0x02FBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x02FFu; break;
        case 0x02FFu:
            vm->cpu.ip = 0x02FFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0300u; break;
        case 0x0300u:
            vm->cpu.ip = 0x0300u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0301u; break;
        case 0x0301u:
            vm->cpu.ip = 0x0301u;
            vm->cpu.di = (uint16_t)(0x01BCu);
            pc = 0x0304u; break;
        case 0x0304u:
            vm->cpu.ip = 0x0304u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0305u; break;
        case 0x0305u:
            vm->cpu.ip = 0x0305u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0306u; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            st = pr_vm_call_far(vm, 0x030Bu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0322u : 0x030Du; break;
        case 0x030Du:
            vm->cpu.ip = 0x030Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0311u; break;
        case 0x0311u:
            vm->cpu.ip = 0x0311u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0312u; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0313u; break;
        case 0x0313u:
            vm->cpu.ip = 0x0313u;
            vm->cpu.di = (uint16_t)(0x01C3u);
            pc = 0x0316u; break;
        case 0x0316u:
            vm->cpu.ip = 0x0316u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0317u; break;
        case 0x0317u:
            vm->cpu.ip = 0x0317u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0318u; break;
        case 0x0318u:
            vm->cpu.ip = 0x0318u;
            st = pr_vm_call_far(vm, 0x031Du, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x031Du:
            vm->cpu.ip = 0x031Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0322u : 0x031Fu; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            pc = 0x0409u; break;
        case 0x0322u:
            vm->cpu.ip = 0x0322u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFEu), (uint8_t)(0x00u));
            pc = 0x0327u; break;
        case 0x0327u:
            vm->cpu.ip = 0x0327u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFDu));
            pc = 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x032Cu; break;
        case 0x032Cu:
            vm->cpu.ip = 0x032Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x032Du; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0331u; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0332u; break;
        case 0x0332u:
            vm->cpu.ip = 0x0332u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0333u; break;
        case 0x0333u:
            vm->cpu.ip = 0x0333u;
            st = pr_vm_call_far(vm, 0x0338u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x033Cu; break;
        case 0x033Cu:
            vm->cpu.ip = 0x033Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x033Eu; break;
        case 0x033Eu:
            vm->cpu.ip = 0x033Eu;
            st = pr_vm_call_far(vm, 0x0343u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0343u:
            vm->cpu.ip = 0x0343u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0346u; break;
        case 0x0346u:
            vm->cpu.ip = 0x0346u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0347u; break;
        case 0x0347u:
            vm->cpu.ip = 0x0347u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0349u; break;
        case 0x0349u:
            vm->cpu.ip = 0x0349u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x034Cu; break;
        case 0x034Cu:
            vm->cpu.ip = 0x034Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x034Du; break;
        case 0x034Du:
            vm->cpu.ip = 0x034Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0350u; break;
        case 0x0350u:
            vm->cpu.ip = 0x0350u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0352u; break;
        case 0x0352u:
            vm->cpu.ip = 0x0352u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0354u; break;
        case 0x0354u:
            vm->cpu.ip = 0x0354u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0356u; break;
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x5E5Au));
            pc = 0x035Cu; break;
        case 0x035Cu:
            vm->cpu.ip = 0x035Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x035Du; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x035Eu; break;
        case 0x035Eu:
            vm->cpu.ip = 0x035Eu;
            st = pr_vm_call_far(vm, 0x0363u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFDu));
            pc = 0x0367u; break;
        case 0x0367u:
            vm->cpu.ip = 0x0367u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0368u; break;
        case 0x0368u:
            vm->cpu.ip = 0x0368u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x036Eu; break;
        case 0x036Eu:
            vm->cpu.ip = 0x036Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x036Fu; break;
        case 0x036Fu:
            vm->cpu.ip = 0x036Fu;
            st = pr_vm_call_far(vm, 0x0374u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0374u:
            vm->cpu.ip = 0x0374u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0379u; break;
        case 0x0379u:
            vm->cpu.ip = 0x0379u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x037Au; break;
        case 0x037Au:
            vm->cpu.ip = 0x037Au;
            st = pr_vm_call_far(vm, 0x037Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0382u; break;
        case 0x0382u:
            vm->cpu.ip = 0x0382u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0384u; break;
        case 0x0384u:
            vm->cpu.ip = 0x0384u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0080u));
            pc = 0x0387u; break;
        case 0x0387u:
            vm->cpu.ip = 0x0387u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0388u; break;
        case 0x0388u:
            vm->cpu.ip = 0x0388u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x038Au; break;
        case 0x038Au:
            vm->cpu.ip = 0x038Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x038Eu; break;
        case 0x038Eu:
            vm->cpu.ip = 0x038Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0391u; break;
        case 0x0391u:
            vm->cpu.ip = 0x0391u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0393u; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0395u; break;
        case 0x0395u:
            vm->cpu.ip = 0x0395u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0397u; break;
        case 0x0397u:
            vm->cpu.ip = 0x0397u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0399u; break;
        case 0x0399u:
            vm->cpu.ip = 0x0399u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x5E5Eu));
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x039Eu; break;
        case 0x039Eu:
            vm->cpu.ip = 0x039Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x039Fu; break;
        case 0x039Fu:
            vm->cpu.ip = 0x039Fu;
            st = pr_vm_call_far(vm, 0x03A4u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03A4u:
            vm->cpu.ip = 0x03A4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x03A8u; break;
        case 0x03A8u:
            vm->cpu.ip = 0x03A8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03A9u; break;
        case 0x03A9u:
            vm->cpu.ip = 0x03A9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03AAu; break;
        case 0x03AAu:
            vm->cpu.ip = 0x03AAu;
            vm->cpu.di = (uint16_t)(0x01C3u);
            pc = 0x03ADu; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03AEu; break;
        case 0x03AEu:
            vm->cpu.ip = 0x03AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03AFu; break;
        case 0x03AFu:
            vm->cpu.ip = 0x03AFu;
            st = pr_vm_call_far(vm, 0x03B4u, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0406u : 0x03B6u; break;
        case 0x03B6u:
            vm->cpu.ip = 0x03B6u;
            vm->cpu.di = (uint16_t)(0x0CD2u);
            pc = 0x03B9u; break;
        case 0x03B9u:
            vm->cpu.ip = 0x03B9u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x03BAu; break;
        case 0x03BAu:
            vm->cpu.ip = 0x03BAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03BBu; break;
        case 0x03BBu:
            vm->cpu.ip = 0x03BBu;
            vm->cpu.di = (uint16_t)(0x0CF2u);
            pc = 0x03BEu; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x03BFu; break;
        case 0x03BFu:
            vm->cpu.ip = 0x03BFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C0u; break;
        case 0x03C0u:
            vm->cpu.ip = 0x03C0u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03C3u; break;
        case 0x03C3u:
            vm->cpu.ip = 0x03C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03C5u; break;
        case 0x03C5u:
            vm->cpu.ip = 0x03C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03C6u; break;
        case 0x03C6u:
            vm->cpu.ip = 0x03C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x03C9u; break;
        case 0x03C9u:
            vm->cpu.ip = 0x03C9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03CBu; break;
        case 0x03CBu:
            vm->cpu.ip = 0x03CBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x03CDu; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x03CFu; break;
        case 0x03CFu:
            vm->cpu.ip = 0x03CFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x03D1u; break;
        case 0x03D1u:
            vm->cpu.ip = 0x03D1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Cu)));
            pc = 0x03D5u; break;
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Au)));
            pc = 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            st = pr_vm_call_far(vm, 0x03DEu, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            vm->cpu.di = (uint16_t)(0x0CD2u);
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x03E2u; break;
        case 0x03E2u:
            vm->cpu.ip = 0x03E2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03E3u; break;
        case 0x03E3u:
            vm->cpu.ip = 0x03E3u;
            vm->cpu.di = (uint16_t)(0x0CF2u);
            pc = 0x03E6u; break;
        case 0x03E6u:
            vm->cpu.ip = 0x03E6u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x03E7u; break;
        case 0x03E7u:
            vm->cpu.ip = 0x03E7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03E8u; break;
        case 0x03E8u:
            vm->cpu.ip = 0x03E8u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03EAu; break;
        case 0x03EAu:
            vm->cpu.ip = 0x03EAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03EBu; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03EDu; break;
        case 0x03EDu:
            vm->cpu.ip = 0x03EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03EEu; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x03F1u; break;
        case 0x03F1u:
            vm->cpu.ip = 0x03F1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x03F5u; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x03F7u; break;
        case 0x03F7u:
            vm->cpu.ip = 0x03F7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x03F9u; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E60u)));
            pc = 0x03FDu; break;
        case 0x03FDu:
            vm->cpu.ip = 0x03FDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Eu)));
            pc = 0x0401u; break;
        case 0x0401u:
            vm->cpu.ip = 0x0401u;
            st = pr_vm_call_far(vm, 0x0406u, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0406u:
            vm->cpu.ip = 0x0406u;
            pc = 0x04F1u; break;
        case 0x0409u:
            vm->cpu.ip = 0x0409u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x040Cu; break;
        case 0x040Cu:
            vm->cpu.ip = 0x040Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x040Eu; break;
        case 0x040Eu:
            vm->cpu.ip = 0x040Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0410u; break;
        case 0x0410u:
            vm->cpu.ip = 0x0410u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0411u; break;
        case 0x0411u:
            vm->cpu.ip = 0x0411u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0414u; break;
        case 0x0414u:
            vm->cpu.ip = 0x0414u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x041Au; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x041Bu; break;
        case 0x041Bu:
            vm->cpu.ip = 0x041Bu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            st = pr_vm_call_far(vm, 0x0424u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0424u:
            vm->cpu.ip = 0x0424u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFDu));
            pc = 0x0428u; break;
        case 0x0428u:
            vm->cpu.ip = 0x0428u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0429u; break;
        case 0x0429u:
            vm->cpu.ip = 0x0429u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x042Au; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x042Fu; break;
        case 0x042Fu:
            vm->cpu.ip = 0x042Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            st = pr_vm_call_far(vm, 0x0435u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0435u:
            vm->cpu.ip = 0x0435u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x0439u; break;
        case 0x0439u:
            vm->cpu.ip = 0x0439u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x043Bu; break;
        case 0x043Bu:
            vm->cpu.ip = 0x043Bu;
            st = pr_vm_call_far(vm, 0x0440u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0443u; break;
        case 0x0443u:
            vm->cpu.ip = 0x0443u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0444u; break;
        case 0x0444u:
            vm->cpu.ip = 0x0444u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0446u; break;
        case 0x0446u:
            vm->cpu.ip = 0x0446u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Au; break;
        case 0x044Au:
            vm->cpu.ip = 0x044Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x044Du; break;
        case 0x044Du:
            vm->cpu.ip = 0x044Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x044Fu; break;
        case 0x044Fu:
            vm->cpu.ip = 0x044Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0453u; break;
        case 0x0453u:
            vm->cpu.ip = 0x0453u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0455u; break;
        case 0x0455u:
            vm->cpu.ip = 0x0455u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x5E5Au));
            pc = 0x0459u; break;
        case 0x0459u:
            vm->cpu.ip = 0x0459u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x045Au; break;
        case 0x045Au:
            vm->cpu.ip = 0x045Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x045Bu; break;
        case 0x045Bu:
            vm->cpu.ip = 0x045Bu;
            st = pr_vm_call_far(vm, 0x0460u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0460u:
            vm->cpu.ip = 0x0460u;
            vm->cpu.di = (uint16_t)(0x0CD2u);
            pc = 0x0463u; break;
        case 0x0463u:
            vm->cpu.ip = 0x0463u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0464u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0465u; break;
        case 0x0465u:
            vm->cpu.ip = 0x0465u;
            vm->cpu.di = (uint16_t)(0x0CE2u);
            pc = 0x0468u; break;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x046Au; break;
        case 0x046Au:
            vm->cpu.ip = 0x046Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Du; break;
        case 0x046Du:
            vm->cpu.ip = 0x046Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x046Fu; break;
        case 0x046Fu:
            vm->cpu.ip = 0x046Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0477u; break;
        case 0x0477u:
            vm->cpu.ip = 0x0477u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0479u; break;
        case 0x0479u:
            vm->cpu.ip = 0x0479u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x047Bu; break;
        case 0x047Bu:
            vm->cpu.ip = 0x047Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Cu)));
            pc = 0x047Fu; break;
        case 0x047Fu:
            vm->cpu.ip = 0x047Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Au)));
            pc = 0x0483u; break;
        case 0x0483u:
            vm->cpu.ip = 0x0483u;
            st = pr_vm_call_far(vm, 0x0488u, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0488u:
            vm->cpu.ip = 0x0488u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBFDu));
            pc = 0x048Cu; break;
        case 0x048Cu:
            vm->cpu.ip = 0x048Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x048Du; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x048Eu; break;
        case 0x048Eu:
            vm->cpu.ip = 0x048Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0492u; break;
        case 0x0492u:
            vm->cpu.ip = 0x0492u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0493u; break;
        case 0x0493u:
            vm->cpu.ip = 0x0493u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0494u; break;
        case 0x0494u:
            vm->cpu.ip = 0x0494u;
            st = pr_vm_call_far(vm, 0x0499u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0499u:
            vm->cpu.ip = 0x0499u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x049Du; break;
        case 0x049Du:
            vm->cpu.ip = 0x049Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x049Eu; break;
        case 0x049Eu:
            vm->cpu.ip = 0x049Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            st = pr_vm_call_far(vm, 0x04A4u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04A4u:
            vm->cpu.ip = 0x04A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x04A7u; break;
        case 0x04A7u:
            vm->cpu.ip = 0x04A7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04A9u; break;
        case 0x04A9u:
            vm->cpu.ip = 0x04A9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0080u));
            pc = 0x04ACu; break;
        case 0x04ACu:
            vm->cpu.ip = 0x04ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04ADu; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x04AFu; break;
        case 0x04AFu:
            vm->cpu.ip = 0x04AFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B0u; break;
        case 0x04B0u:
            vm->cpu.ip = 0x04B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04B2u; break;
        case 0x04B2u:
            vm->cpu.ip = 0x04B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B3u; break;
        case 0x04B3u:
            vm->cpu.ip = 0x04B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x04B6u; break;
        case 0x04B6u:
            vm->cpu.ip = 0x04B6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04B8u; break;
        case 0x04B8u:
            vm->cpu.ip = 0x04B8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x04BAu; break;
        case 0x04BAu:
            vm->cpu.ip = 0x04BAu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x04BCu; break;
        case 0x04BCu:
            vm->cpu.ip = 0x04BCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x04BEu; break;
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x5E5Eu));
            pc = 0x04C2u; break;
        case 0x04C2u:
            vm->cpu.ip = 0x04C2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x04C3u; break;
        case 0x04C3u:
            vm->cpu.ip = 0x04C3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04C4u; break;
        case 0x04C4u:
            vm->cpu.ip = 0x04C4u;
            st = pr_vm_call_far(vm, 0x04C9u, 0x0464u, 0x0111u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04C9u:
            vm->cpu.ip = 0x04C9u;
            vm->cpu.di = (uint16_t)(0x0CD2u);
            pc = 0x04CCu; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x04CDu; break;
        case 0x04CDu:
            vm->cpu.ip = 0x04CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04CEu; break;
        case 0x04CEu:
            vm->cpu.ip = 0x04CEu;
            vm->cpu.di = (uint16_t)(0x0CE2u);
            pc = 0x04D1u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x04D2u; break;
        case 0x04D2u:
            vm->cpu.ip = 0x04D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04D3u; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x04D5u; break;
        case 0x04D5u:
            vm->cpu.ip = 0x04D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x04D8u; break;
        case 0x04D8u:
            vm->cpu.ip = 0x04D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04D9u; break;
        case 0x04D9u:
            vm->cpu.ip = 0x04D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x04DCu; break;
        case 0x04DCu:
            vm->cpu.ip = 0x04DCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04DEu; break;
        case 0x04DEu:
            vm->cpu.ip = 0x04DEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x04E0u; break;
        case 0x04E0u:
            vm->cpu.ip = 0x04E0u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x04E2u; break;
        case 0x04E2u:
            vm->cpu.ip = 0x04E2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x04E4u; break;
        case 0x04E4u:
            vm->cpu.ip = 0x04E4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E60u)));
            pc = 0x04E8u; break;
        case 0x04E8u:
            vm->cpu.ip = 0x04E8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5E5Eu)));
            pc = 0x04ECu; break;
        case 0x04ECu:
            vm->cpu.ip = 0x04ECu;
            st = pr_vm_call_far(vm, 0x04F1u, 0x0464u, 0x1E5Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04F1u:
            vm->cpu.ip = 0x04F1u;
            st = pr_vm_call_far(vm, 0x04F6u, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04F6u:
            vm->cpu.ip = 0x04F6u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x04F8u; break;
        case 0x04F8u:
            vm->cpu.ip = 0x04F8u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x04F9u; break;
        case 0x04F9u:
            vm->cpu.ip = 0x04F9u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03ce_01c8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03CEu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03ce_01c8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
