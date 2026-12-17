#include "poolrad/batch16d_vm.h"

/* OVL_03B4_016D: canonical_seg=0x03B4 entry=0x016D reachable_end=0x02A0 (307 code B, 307 bound B) */
pr_vm_status pr_vm_body_ovl_03b4_016d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x016Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x016Du:
            vm->cpu.ip = 0x016Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x016Eu; break;
        case 0x016Eu:
            vm->cpu.ip = 0x016Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0170u; break;
        case 0x0170u:
            vm->cpu.ip = 0x0170u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x0173u; break;
        case 0x0173u:
            vm->cpu.ip = 0x0173u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49FAu))));
            pc = 0x0176u; break;
        case 0x0176u:
            vm->cpu.ip = 0x0176u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0179u; break;
        case 0x0179u:
            vm->cpu.ip = 0x0179u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x017Du; break;
        case 0x017Du:
            vm->cpu.ip = 0x017Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0183u; break;
        case 0x0183u:
            vm->cpu.ip = 0x0183u;
            pc = pr_cc_e(&vm->cpu) ? 0x0189u : 0x0185u; break;
        case 0x0185u:
            vm->cpu.ip = 0x0185u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x0189u; break;
        case 0x0189u:
            vm->cpu.ip = 0x0189u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x018Cu; break;
        case 0x018Cu:
            vm->cpu.ip = 0x018Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x018Eu; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0193u : 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            pc = 0x0230u; break;
        case 0x0193u:
            vm->cpu.ip = 0x0193u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0196u; break;
        case 0x0196u:
            vm->cpu.ip = 0x0196u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0197u; break;
        case 0x0197u:
            vm->cpu.ip = 0x0197u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x019Au; break;
        case 0x019Au:
            vm->cpu.ip = 0x019Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x019Bu; break;
        case 0x019Bu:
            vm->cpu.ip = 0x019Bu;
            st = pr_vm_call_far(vm, 0x01A0u, 0x03D5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01A0u:
            vm->cpu.ip = 0x01A0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AB1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01A3u; break;
        case 0x01A3u:
            vm->cpu.ip = 0x01A3u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6AB1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x01A8u; break;
        case 0x01A8u:
            vm->cpu.ip = 0x01A8u;
            pc = pr_cc_be(&vm->cpu) ? 0x01BCu : 0x01AAu; break;
        case 0x01AAu:
            vm->cpu.ip = 0x01AAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x01AEu; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01FCu)));
            pc = 0x01B3u; break;
        case 0x01B3u:
            vm->cpu.ip = 0x01B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0C26u))));
            pc = 0x01B7u; break;
        case 0x01B7u:
            vm->cpu.ip = 0x01B7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6A60u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01BAu; break;
        case 0x01BAu:
            vm->cpu.ip = 0x01BAu;
            pc = 0x01CCu; break;
        case 0x01BCu:
            vm->cpu.ip = 0x01BCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01FAu)));
            pc = 0x01C5u; break;
        case 0x01C5u:
            vm->cpu.ip = 0x01C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0C26u))));
            pc = 0x01C9u; break;
        case 0x01C9u:
            vm->cpu.ip = 0x01C9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6A60u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01CCu; break;
        case 0x01CCu:
            vm->cpu.ip = 0x01CCu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E5u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x01D1u; break;
        case 0x01D1u:
            vm->cpu.ip = 0x01D1u;
            pc = pr_cc_e(&vm->cpu) ? 0x01F7u : 0x01D3u; break;
        case 0x01D3u:
            vm->cpu.ip = 0x01D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F69u))));
            pc = 0x01D6u; break;
        case 0x01D6u:
            vm->cpu.ip = 0x01D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01D7u; break;
        case 0x01D7u:
            vm->cpu.ip = 0x01D7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x01D8u; break;
        case 0x01D8u:
            vm->cpu.ip = 0x01D8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01D9u; break;
        case 0x01D9u:
            vm->cpu.ip = 0x01D9u;
            st = pr_vm_call_near(vm, 0x01DCu, 0x00C7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01DCu:
            vm->cpu.ip = 0x01DCu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6A61u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01DFu; break;
        case 0x01DFu:
            vm->cpu.ip = 0x01DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F69u))));
            pc = 0x01E2u; break;
        case 0x01E2u:
            vm->cpu.ip = 0x01E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01E3u; break;
        case 0x01E3u:
            vm->cpu.ip = 0x01E3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x01E4u; break;
        case 0x01E4u:
            vm->cpu.ip = 0x01E4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01E5u; break;
        case 0x01E5u:
            vm->cpu.ip = 0x01E5u;
            st = pr_vm_call_near(vm, 0x01E8u, 0x00FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01E8u:
            vm->cpu.ip = 0x01E8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6A62u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01EBu; break;
        case 0x01EBu:
            vm->cpu.ip = 0x01EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F68u))));
            pc = 0x01EEu; break;
        case 0x01EEu:
            vm->cpu.ip = 0x01EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01EFu; break;
        case 0x01EFu:
            vm->cpu.ip = 0x01EFu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x01F0u; break;
        case 0x01F0u:
            vm->cpu.ip = 0x01F0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01F1u; break;
        case 0x01F1u:
            vm->cpu.ip = 0x01F1u;
            st = pr_vm_call_near(vm, 0x01F4u, 0x012Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01F4u:
            vm->cpu.ip = 0x01F4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6A63u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x01F7u; break;
        case 0x01F7u:
            vm->cpu.ip = 0x01F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6A60u))));
            pc = 0x01FAu; break;
        case 0x01FAu:
            vm->cpu.ip = 0x01FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01FBu; break;
        case 0x01FBu:
            vm->cpu.ip = 0x01FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6A61u))));
            pc = 0x01FEu; break;
        case 0x01FEu:
            vm->cpu.ip = 0x01FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01FFu; break;
        case 0x01FFu:
            vm->cpu.ip = 0x01FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6A62u))));
            pc = 0x0202u; break;
        case 0x0202u:
            vm->cpu.ip = 0x0202u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0203u; break;
        case 0x0203u:
            vm->cpu.ip = 0x0203u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6A63u))));
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0207u; break;
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            st = pr_vm_call_far(vm, 0x020Cu, 0x03D5u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01F6u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0216u; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            pc = pr_cc_e(&vm->cpu) ? 0x021Du : 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6AACu), (uint8_t)(0x00u));
            pc = 0x021Du; break;
        case 0x021Du:
            vm->cpu.ip = 0x021Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0221u; break;
        case 0x0221u:
            vm->cpu.ip = 0x0221u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x0224u; break;
        case 0x0224u:
            vm->cpu.ip = 0x0224u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0225u; break;
        case 0x0225u:
            vm->cpu.ip = 0x0225u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0229u; break;
        case 0x0229u:
            vm->cpu.ip = 0x0229u;
            st = pr_vm_call_far(vm, 0x022Eu, 0x03D5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x022Eu:
            vm->cpu.ip = 0x022Eu;
            pc = 0x029Cu; break;
        case 0x0230u:
            vm->cpu.ip = 0x0230u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0232u; break;
        case 0x0232u:
            vm->cpu.ip = 0x0232u;
            pc = pr_cc_b(&vm->cpu) ? 0x029Cu : 0x0234u; break;
        case 0x0234u:
            vm->cpu.ip = 0x0234u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            pc = pr_cc_a(&vm->cpu) ? 0x029Cu : 0x0238u; break;
        case 0x0238u:
            vm->cpu.ip = 0x0238u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x023Du; break;
        case 0x023Du:
            vm->cpu.ip = 0x023Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x023Fu; break;
        case 0x023Fu:
            vm->cpu.ip = 0x023Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3C76u))));
            pc = 0x0243u; break;
        case 0x0243u:
            vm->cpu.ip = 0x0243u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0245u; break;
        case 0x0245u:
            vm->cpu.ip = 0x0245u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0186u))));
            pc = 0x024Eu; break;
        case 0x024Eu:
            vm->cpu.ip = 0x024Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x024Fu; break;
        case 0x024Fu:
            vm->cpu.ip = 0x024Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0253u; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0257u; break;
        case 0x0257u:
            vm->cpu.ip = 0x0257u;
            pc = pr_cc_ge(&vm->cpu) ? 0x025Du : 0x0259u; break;
        case 0x0259u:
            vm->cpu.ip = 0x0259u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x025Du; break;
        case 0x025Du:
            vm->cpu.ip = 0x025Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x27u); }
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            pc = pr_cc_le(&vm->cpu) ? 0x0267u : 0x0263u; break;
        case 0x0263u:
            vm->cpu.ip = 0x0263u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x27u));
            pc = 0x0267u; break;
        case 0x0267u:
            vm->cpu.ip = 0x0267u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x026Bu; break;
        case 0x026Bu:
            vm->cpu.ip = 0x026Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0188u)));
            pc = 0x0270u; break;
        case 0x0270u:
            vm->cpu.ip = 0x0270u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0271u; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0272u; break;
        case 0x0272u:
            vm->cpu.ip = 0x0272u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0275u; break;
        case 0x0275u:
            vm->cpu.ip = 0x0275u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0279u; break;
        case 0x0279u:
            vm->cpu.ip = 0x0279u;
            pc = pr_cc_ge(&vm->cpu) ? 0x027Fu : 0x027Bu; break;
        case 0x027Bu:
            vm->cpu.ip = 0x027Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Fu); }
            pc = 0x0283u; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            pc = pr_cc_le(&vm->cpu) ? 0x0289u : 0x0285u; break;
        case 0x0285u:
            vm->cpu.ip = 0x0285u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x1Fu));
            pc = 0x0289u; break;
        case 0x0289u:
            vm->cpu.ip = 0x0289u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x028Cu; break;
        case 0x028Cu:
            vm->cpu.ip = 0x028Cu;
            pr_vm_cbw(vm);
            pc = 0x028Du; break;
        case 0x028Du:
            vm->cpu.ip = 0x028Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x028Eu; break;
        case 0x028Eu:
            vm->cpu.ip = 0x028Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0291u; break;
        case 0x0291u:
            vm->cpu.ip = 0x0291u;
            pr_vm_cbw(vm);
            pc = 0x0292u; break;
        case 0x0292u:
            vm->cpu.ip = 0x0292u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0293u; break;
        case 0x0293u:
            vm->cpu.ip = 0x0293u;
            st = pr_vm_call_far(vm, 0x0298u, 0x03CDu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0298u:
            vm->cpu.ip = 0x0298u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0299u; break;
        case 0x0299u:
            vm->cpu.ip = 0x0299u;
            st = pr_vm_call_near(vm, 0x029Cu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x029Cu:
            vm->cpu.ip = 0x029Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x029Fu; break;
        case 0x029Fu:
            vm->cpu.ip = 0x029Fu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b4_016d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B4u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b4_016d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
