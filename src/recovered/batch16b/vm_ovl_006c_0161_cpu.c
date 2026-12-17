#include "poolrad/batch16b_vm.h"

/* OVL_006C_0161: canonical_seg=0x006C entry=0x0161 reachable_end=0x04F1 (912 code B, 1035 bound B) */
pr_vm_status pr_vm_body_ovl_006c_0161(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0161u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0161u:
            vm->cpu.ip = 0x0161u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0162u; break;
        case 0x0162u:
            vm->cpu.ip = 0x0162u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0164u; break;
        case 0x0164u:
            vm->cpu.ip = 0x0164u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0128u));
            pc = 0x0168u; break;
        case 0x0168u:
            vm->cpu.ip = 0x0168u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5376u), (uint8_t)(0x03u));
            pc = 0x016Du; break;
        case 0x016Du:
            vm->cpu.ip = 0x016Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(0x04u));
            pc = 0x0171u; break;
        case 0x0171u:
            vm->cpu.ip = 0x0171u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x01u));
            pc = 0x0175u; break;
        case 0x0175u:
            vm->cpu.ip = 0x0175u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x470Cu), (uint8_t)(0x00u));
            pc = 0x017Au; break;
        case 0x017Au:
            vm->cpu.ip = 0x017Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x00u));
            pc = 0x017Fu; break;
        case 0x017Fu:
            vm->cpu.ip = 0x017Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0183u; break;
        case 0x0183u:
            vm->cpu.ip = 0x0183u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0188u : 0x0185u; break;
        case 0x0185u:
            vm->cpu.ip = 0x0185u;
            pc = 0x02D0u; break;
        case 0x0188u:
            vm->cpu.ip = 0x0188u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x018Au; break;
        case 0x018Au:
            vm->cpu.ip = 0x018Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x018Du; break;
        case 0x018Du:
            vm->cpu.ip = 0x018Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x018Eu; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0191u; break;
        case 0x0191u:
            vm->cpu.ip = 0x0191u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0193u; break;
        case 0x0193u:
            vm->cpu.ip = 0x0193u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0196u; break;
        case 0x0196u:
            vm->cpu.ip = 0x0196u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0197u; break;
        case 0x0197u:
            vm->cpu.ip = 0x0197u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0199u; break;
        case 0x0199u:
            vm->cpu.ip = 0x0199u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x019Au; break;
        case 0x019Au:
            vm->cpu.ip = 0x019Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x019Du; break;
        case 0x019Du:
            vm->cpu.ip = 0x019Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x019Eu; break;
        case 0x019Eu:
            vm->cpu.ip = 0x019Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x019Fu; break;
        case 0x019Fu:
            vm->cpu.ip = 0x019Fu;
            vm->cpu.di = (uint16_t)(0x00E2u);
            pc = 0x01A2u; break;
        case 0x01A2u:
            vm->cpu.ip = 0x01A2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x01A3u; break;
        case 0x01A3u:
            vm->cpu.ip = 0x01A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01A4u; break;
        case 0x01A4u:
            vm->cpu.ip = 0x01A4u;
            st = pr_vm_call_far(vm, 0x01A9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01A9u:
            vm->cpu.ip = 0x01A9u;
            st = pr_vm_call_far(vm, 0x01AEu, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x01B1u; break;
        case 0x01B1u:
            vm->cpu.ip = 0x01B1u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u))));
            pc = 0x01B5u; break;
        case 0x01B5u:
            vm->cpu.ip = 0x01B5u;
            pc = pr_cc_e(&vm->cpu) ? 0x0201u : 0x01B7u; break;
        case 0x01B7u:
            vm->cpu.ip = 0x01B7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x01BBu; break;
        case 0x01BBu:
            vm->cpu.ip = 0x01BBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x01BFu; break;
        case 0x01BFu:
            vm->cpu.ip = 0x01BFu;
            st = pr_vm_call_far(vm, 0x01C4u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01C4u:
            vm->cpu.ip = 0x01C4u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x066Cu), (uint8_t)(0x01u));
            pc = 0x01C9u; break;
        case 0x01C9u:
            vm->cpu.ip = 0x01C9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x0696u), (uint8_t)(0x01u));
            pc = 0x01CEu; break;
        case 0x01CEu:
            vm->cpu.ip = 0x01CEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0550u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x01D8u; break;
        case 0x01D8u:
            vm->cpu.ip = 0x01D8u;
            pc = pr_cc_a(&vm->cpu) ? 0x01E1u : 0x01DAu; break;
        case 0x01DAu:
            vm->cpu.ip = 0x01DAu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x470Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x01DFu; break;
        case 0x01DFu:
            vm->cpu.ip = 0x01DFu;
            pc = pr_cc_e(&vm->cpu) ? 0x01E6u : 0x01E1u; break;
        case 0x01E1u:
            vm->cpu.ip = 0x01E1u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x06C0u), (uint8_t)(0x01u));
            pc = 0x01E6u; break;
        case 0x01E6u:
            vm->cpu.ip = 0x01E6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x06EAu), (uint8_t)(0x01u));
            pc = 0x01EBu; break;
        case 0x01EBu:
            vm->cpu.ip = 0x01EBu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x073Eu), (uint8_t)(0x01u));
            pc = 0x01F0u; break;
        case 0x01F0u:
            vm->cpu.ip = 0x01F0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x0768u), (uint8_t)(0x00u));
            pc = 0x01F5u; break;
        case 0x01F5u:
            vm->cpu.ip = 0x01F5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x0792u), (uint8_t)(0x01u));
            pc = 0x01FAu; break;
        case 0x01FAu:
            vm->cpu.ip = 0x01FAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x07BCu), (uint8_t)(0x01u));
            pc = 0x01FFu; break;
        case 0x01FFu:
            vm->cpu.ip = 0x01FFu;
            pc = 0x0229u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x066Cu), (uint8_t)(0x00u));
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x0696u), (uint8_t)(0x00u));
            pc = 0x020Bu; break;
        case 0x020Bu:
            vm->cpu.ip = 0x020Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x06C0u), (uint8_t)(0x00u));
            pc = 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x06EAu), (uint8_t)(0x00u));
            pc = 0x0215u; break;
        case 0x0215u:
            vm->cpu.ip = 0x0215u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x073Eu), (uint8_t)(0x00u));
            pc = 0x021Au; break;
        case 0x021Au:
            vm->cpu.ip = 0x021Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x0768u), (uint8_t)(0x01u));
            pc = 0x021Fu; break;
        case 0x021Fu:
            vm->cpu.ip = 0x021Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x0792u), (uint8_t)(0x00u));
            pc = 0x0224u; break;
        case 0x0224u:
            vm->cpu.ip = 0x0224u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x07BCu), (uint8_t)(0x00u));
            pc = 0x0229u; break;
        case 0x0229u:
            vm->cpu.ip = 0x0229u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(0x00u));
            pc = 0x022Du; break;
        case 0x022Du:
            vm->cpu.ip = 0x022Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0231u; break;
        case 0x0231u:
            vm->cpu.ip = 0x0231u;
            pc = 0x0236u; break;
        case 0x0233u:
            vm->cpu.ip = 0x0233u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            vm->cpu.dx = (uint16_t)(0x002Au);
            pc = 0x023Eu; break;
        case 0x023Eu:
            vm->cpu.ip = 0x023Eu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0240u; break;
        case 0x0240u:
            vm->cpu.ip = 0x0240u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0242u; break;
        case 0x0242u:
            vm->cpu.ip = 0x0242u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x0642u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0247u; break;
        case 0x0247u:
            vm->cpu.ip = 0x0247u;
            pc = pr_cc_e(&vm->cpu) ? 0x02C3u : 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x024Bu; break;
        case 0x024Bu:
            vm->cpu.ip = 0x024Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x024Cu; break;
        case 0x024Cu:
            vm->cpu.ip = 0x024Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x024Fu; break;
        case 0x024Fu:
            vm->cpu.ip = 0x024Fu;
            pr_vm_cbw(vm);
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x000Cu));
            pc = 0x0253u; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0254u; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0256u; break;
        case 0x0256u:
            vm->cpu.ip = 0x0256u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0257u; break;
        case 0x0257u:
            vm->cpu.ip = 0x0257u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF0u));
            pc = 0x025Bu; break;
        case 0x025Bu:
            vm->cpu.ip = 0x025Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x025Cu; break;
        case 0x025Cu:
            vm->cpu.ip = 0x025Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x025Du; break;
        case 0x025Du:
            vm->cpu.ip = 0x025Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0260u; break;
        case 0x0260u:
            vm->cpu.ip = 0x0260u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0262u; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            vm->cpu.dx = (uint16_t)(0x002Au);
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0267u; break;
        case 0x0267u:
            vm->cpu.ip = 0x0267u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x061Au))));
            pc = 0x026Du; break;
        case 0x026Du:
            vm->cpu.ip = 0x026Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x026Eu; break;
        case 0x026Eu:
            vm->cpu.ip = 0x026Eu;
            st = pr_vm_call_far(vm, 0x0273u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0273u:
            vm->cpu.ip = 0x0273u;
            st = pr_vm_call_far(vm, 0x0278u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0278u:
            vm->cpu.ip = 0x0278u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x027Au; break;
        case 0x027Au:
            vm->cpu.ip = 0x027Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x027Bu; break;
        case 0x027Bu:
            vm->cpu.ip = 0x027Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x027Eu; break;
        case 0x027Eu:
            vm->cpu.ip = 0x027Eu;
            pr_vm_cbw(vm);
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x000Cu));
            pc = 0x0282u; break;
        case 0x0282u:
            vm->cpu.ip = 0x0282u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0283u; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0285u; break;
        case 0x0285u:
            vm->cpu.ip = 0x0285u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0286u; break;
        case 0x0286u:
            vm->cpu.ip = 0x0286u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF0u));
            pc = 0x028Au; break;
        case 0x028Au:
            vm->cpu.ip = 0x028Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x028Bu; break;
        case 0x028Bu:
            vm->cpu.ip = 0x028Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x028Cu; break;
        case 0x028Cu:
            vm->cpu.ip = 0x028Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x028Fu; break;
        case 0x028Fu:
            vm->cpu.ip = 0x028Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0291u; break;
        case 0x0291u:
            vm->cpu.ip = 0x0291u;
            vm->cpu.dx = (uint16_t)(0x002Au);
            pc = 0x0294u; break;
        case 0x0294u:
            vm->cpu.ip = 0x0294u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x0296u; break;
        case 0x0296u:
            vm->cpu.ip = 0x0296u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0298u; break;
        case 0x0298u:
            vm->cpu.ip = 0x0298u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0619u));
            pc = 0x029Cu; break;
        case 0x029Cu:
            vm->cpu.ip = 0x029Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x029Du; break;
        case 0x029Du:
            vm->cpu.ip = 0x029Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x029Eu; break;
        case 0x029Eu:
            vm->cpu.ip = 0x029Eu;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x02A1u; break;
        case 0x02A1u:
            vm->cpu.ip = 0x02A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02A2u; break;
        case 0x02A2u:
            vm->cpu.ip = 0x02A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x02A5u; break;
        case 0x02A5u:
            vm->cpu.ip = 0x02A5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02A7u; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            vm->cpu.dx = (uint16_t)(0x002Au);
            pc = 0x02AAu; break;
        case 0x02AAu:
            vm->cpu.ip = 0x02AAu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x02ACu; break;
        case 0x02ACu:
            vm->cpu.ip = 0x02ACu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02AEu; break;
        case 0x02AEu:
            vm->cpu.ip = 0x02AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0619u))));
            pc = 0x02B2u; break;
        case 0x02B2u:
            vm->cpu.ip = 0x02B2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02B4u; break;
        case 0x02B4u:
            vm->cpu.ip = 0x02B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x02B5u; break;
        case 0x02B5u:
            vm->cpu.ip = 0x02B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02B6u; break;
        case 0x02B6u:
            vm->cpu.ip = 0x02B6u;
            st = pr_vm_call_far(vm, 0x02BBu, 0x0AF8u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02BBu:
            vm->cpu.ip = 0x02BBu;
            st = pr_vm_call_far(vm, 0x02C0u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02C0u:
            vm->cpu.ip = 0x02C0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x02C3u; break;
        case 0x02C3u:
            vm->cpu.ip = 0x02C3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Au); }
            pc = 0x02C7u; break;
        case 0x02C7u:
            vm->cpu.ip = 0x02C7u;
            pc = pr_cc_e(&vm->cpu) ? 0x02CCu : 0x02C9u; break;
        case 0x02C9u:
            vm->cpu.ip = 0x02C9u;
            pc = 0x0233u; break;
        case 0x02CCu:
            vm->cpu.ip = 0x02CCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x00u));
            pc = 0x02D0u; break;
        case 0x02D0u:
            vm->cpu.ip = 0x02D0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDDu));
            pc = 0x02D3u; break;
        case 0x02D3u:
            vm->cpu.ip = 0x02D3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02D4u; break;
        case 0x02D4u:
            vm->cpu.ip = 0x02D4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02D5u; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            vm->cpu.di = (uint16_t)(0x00E3u);
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02D9u; break;
        case 0x02D9u:
            vm->cpu.ip = 0x02D9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02DAu; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            st = pr_vm_call_far(vm, 0x02DFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            vm->cpu.di = (uint16_t)(0x05F0u);
            pc = 0x02E2u; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x02E3u; break;
        case 0x02E3u:
            vm->cpu.ip = 0x02E3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02E4u; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x02E6u; break;
        case 0x02E6u:
            vm->cpu.ip = 0x02E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02E7u; break;
        case 0x02E7u:
            vm->cpu.ip = 0x02E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02EAu; break;
        case 0x02EAu:
            vm->cpu.ip = 0x02EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02EDu; break;
        case 0x02EDu:
            vm->cpu.ip = 0x02EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x02EFu; break;
        case 0x02EFu:
            vm->cpu.ip = 0x02EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02F0u; break;
        case 0x02F0u:
            vm->cpu.ip = 0x02F0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02F3u; break;
        case 0x02F3u:
            vm->cpu.ip = 0x02F3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x02F6u; break;
        case 0x02F6u:
            vm->cpu.ip = 0x02F6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02F7u; break;
        case 0x02F7u:
            vm->cpu.ip = 0x02F7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02F8u; break;
        case 0x02F8u:
            vm->cpu.ip = 0x02F8u;
            st = pr_vm_call_far(vm, 0x02FDu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02FDu:
            vm->cpu.ip = 0x02FDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0300u; break;
        case 0x0300u:
            vm->cpu.ip = 0x0300u;
            st = pr_vm_call_far(vm, 0x0305u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0305u:
            vm->cpu.ip = 0x0305u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0309u; break;
        case 0x0309u:
            vm->cpu.ip = 0x0309u;
            pc = pr_cc_e(&vm->cpu) ? 0x0334u : 0x030Bu; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x030Eu; break;
        case 0x030Eu:
            vm->cpu.ip = 0x030Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            vm->cpu.di = (uint16_t)(0x00F6u);
            pc = 0x0312u; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0313u; break;
        case 0x0313u:
            vm->cpu.ip = 0x0313u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0314u; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            st = pr_vm_call_far(vm, 0x0319u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0319u:
            vm->cpu.ip = 0x0319u;
            pc = pr_cc_e(&vm->cpu) ? 0x0331u : 0x031Bu; break;
        case 0x031Bu:
            vm->cpu.ip = 0x031Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x031Eu; break;
        case 0x031Eu:
            vm->cpu.ip = 0x031Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x031Fu; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            st = pr_vm_call_far(vm, 0x0324u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0324u:
            vm->cpu.ip = 0x0324u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x032Cu; break;
        case 0x032Cu:
            vm->cpu.ip = 0x032Cu;
            st = pr_vm_call_far(vm, 0x0331u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            pc = 0x04EAu; break;
        case 0x0334u:
            vm->cpu.ip = 0x0334u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0337u; break;
        case 0x0337u:
            vm->cpu.ip = 0x0337u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0338u; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            vm->cpu.di = (uint16_t)(0x0116u);
            pc = 0x033Bu; break;
        case 0x033Bu:
            vm->cpu.ip = 0x033Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x033Cu; break;
        case 0x033Cu:
            vm->cpu.ip = 0x033Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            st = pr_vm_call_far(vm, 0x0342u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0342u:
            vm->cpu.ip = 0x0342u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0349u : 0x0344u; break;
        case 0x0344u:
            vm->cpu.ip = 0x0344u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x557Du), (uint8_t)(0x00u));
            pc = 0x0349u; break;
        case 0x0349u:
            vm->cpu.ip = 0x0349u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x034Cu; break;
        case 0x034Cu:
            vm->cpu.ip = 0x034Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x43u);
            pc = 0x034Eu; break;
        case 0x034Eu:
            vm->cpu.ip = 0x034Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x035Eu : 0x0350u; break;
        case 0x0350u:
            vm->cpu.ip = 0x0350u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x0642u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0355u; break;
        case 0x0355u:
            vm->cpu.ip = 0x0355u;
            pc = pr_cc_e(&vm->cpu) ? 0x035Bu : 0x0357u; break;
        case 0x0357u:
            vm->cpu.ip = 0x0357u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            st = pr_vm_call_near(vm, 0x035Bu, 0x056Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x035Bu:
            vm->cpu.ip = 0x035Bu;
            pc = 0x04E6u; break;
        case 0x035Eu:
            vm->cpu.ip = 0x035Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x44u);
            pc = 0x0360u; break;
        case 0x0360u:
            vm->cpu.ip = 0x0360u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0370u : 0x0362u; break;
        case 0x0362u:
            vm->cpu.ip = 0x0362u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x066Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0367u; break;
        case 0x0367u:
            vm->cpu.ip = 0x0367u;
            pc = pr_cc_e(&vm->cpu) ? 0x036Du : 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x036Au; break;
        case 0x036Au:
            vm->cpu.ip = 0x036Au;
            st = pr_vm_call_near(vm, 0x036Du, 0x1F37u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            pc = 0x04E6u; break;
        case 0x0370u:
            vm->cpu.ip = 0x0370u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x0372u; break;
        case 0x0372u:
            vm->cpu.ip = 0x0372u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0382u : 0x0374u; break;
        case 0x0374u:
            vm->cpu.ip = 0x0374u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x0696u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0379u; break;
        case 0x0379u:
            vm->cpu.ip = 0x0379u;
            pc = pr_cc_e(&vm->cpu) ? 0x037Fu : 0x037Bu; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x037Cu; break;
        case 0x037Cu:
            vm->cpu.ip = 0x037Cu;
            st = pr_vm_call_near(vm, 0x037Fu, 0x209Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            pc = 0x04E6u; break;
        case 0x0382u:
            vm->cpu.ip = 0x0382u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x0384u; break;
        case 0x0384u:
            vm->cpu.ip = 0x0384u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0394u : 0x0386u; break;
        case 0x0386u:
            vm->cpu.ip = 0x0386u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x06C0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0391u : 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x038Eu; break;
        case 0x038Eu:
            vm->cpu.ip = 0x038Eu;
            st = pr_vm_call_near(vm, 0x0391u, 0x29AEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0391u:
            vm->cpu.ip = 0x0391u;
            pc = 0x04E6u; break;
        case 0x0394u:
            vm->cpu.ip = 0x0394u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x56u);
            pc = 0x0396u; break;
        case 0x0396u:
            vm->cpu.ip = 0x0396u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03ACu : 0x0398u; break;
        case 0x0398u:
            vm->cpu.ip = 0x0398u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x06EAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            pc = pr_cc_e(&vm->cpu) ? 0x03A9u : 0x039Fu; break;
        case 0x039Fu:
            vm->cpu.ip = 0x039Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x03A2u; break;
        case 0x03A2u:
            vm->cpu.ip = 0x03A2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03A3u; break;
        case 0x03A3u:
            vm->cpu.ip = 0x03A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03A4u; break;
        case 0x03A4u:
            vm->cpu.ip = 0x03A4u;
            st = pr_vm_call_far(vm, 0x03A9u, 0x0085u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03A9u:
            vm->cpu.ip = 0x03A9u;
            pc = 0x04E6u; break;
        case 0x03ACu:
            vm->cpu.ip = 0x03ACu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x41u);
            pc = 0x03AEu; break;
        case 0x03AEu:
            vm->cpu.ip = 0x03AEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x03BEu : 0x03B0u; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x0714u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x03B5u; break;
        case 0x03B5u:
            vm->cpu.ip = 0x03B5u;
            pc = pr_cc_e(&vm->cpu) ? 0x03BBu : 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03B8u; break;
        case 0x03B8u:
            vm->cpu.ip = 0x03B8u;
            st = pr_vm_call_near(vm, 0x03BBu, 0x306Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03BBu:
            vm->cpu.ip = 0x03BBu;
            pc = 0x04E6u; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x52u);
            pc = 0x03C0u; break;
        case 0x03C0u:
            vm->cpu.ip = 0x03C0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03FBu : 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x073Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x03C7u; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            pc = pr_cc_e(&vm->cpu) ? 0x03F8u : 0x03C9u; break;
        case 0x03C9u:
            vm->cpu.ip = 0x03C9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x03CCu; break;
        case 0x03CCu:
            vm->cpu.ip = 0x03CCu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u))));
            pc = 0x03D0u; break;
        case 0x03D0u:
            vm->cpu.ip = 0x03D0u;
            pc = pr_cc_e(&vm->cpu) ? 0x03F8u : 0x03D2u; break;
        case 0x03D2u:
            vm->cpu.ip = 0x03D2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x03D6u; break;
        case 0x03D6u:
            vm->cpu.ip = 0x03D6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x03DAu; break;
        case 0x03DAu:
            vm->cpu.ip = 0x03DAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x03DDu; break;
        case 0x03DDu:
            vm->cpu.ip = 0x03DDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03DEu; break;
        case 0x03DEu:
            vm->cpu.ip = 0x03DEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03DFu; break;
        case 0x03DFu:
            vm->cpu.ip = 0x03DFu;
            vm->cpu.di = (uint16_t)(0x00E2u);
            pc = 0x03E2u; break;
        case 0x03E2u:
            vm->cpu.ip = 0x03E2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03E3u; break;
        case 0x03E3u:
            vm->cpu.ip = 0x03E3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03E4u; break;
        case 0x03E4u:
            vm->cpu.ip = 0x03E4u;
            st = pr_vm_call_far(vm, 0x03E9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03E9u:
            vm->cpu.ip = 0x03E9u;
            st = pr_vm_call_far(vm, 0x03EEu, 0x007Cu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03F0u; break;
        case 0x03F0u:
            vm->cpu.ip = 0x03F0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F1u; break;
        case 0x03F1u:
            vm->cpu.ip = 0x03F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F4u; break;
        case 0x03F4u:
            vm->cpu.ip = 0x03F4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x03F5u; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            st = pr_vm_call_near(vm, 0x03F8u, 0x3291u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03F8u:
            vm->cpu.ip = 0x03F8u;
            pc = 0x04E6u; break;
        case 0x03FBu:
            vm->cpu.ip = 0x03FBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Cu);
            pc = 0x03FDu; break;
        case 0x03FDu:
            vm->cpu.ip = 0x03FDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x041Du : 0x03FFu; break;
        case 0x03FFu:
            vm->cpu.ip = 0x03FFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x0768u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0404u; break;
        case 0x0404u:
            vm->cpu.ip = 0x0404u;
            pc = pr_cc_e(&vm->cpu) ? 0x041Au : 0x0406u; break;
        case 0x0406u:
            vm->cpu.ip = 0x0406u;
            st = pr_vm_call_far(vm, 0x040Bu, 0x007Cu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0410u; break;
        case 0x0410u:
            vm->cpu.ip = 0x0410u;
            pc = pr_cc_e(&vm->cpu) ? 0x041Au : 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F8u), (uint8_t)(0x01u));
            pc = 0x0417u; break;
        case 0x0417u:
            vm->cpu.ip = 0x0417u;
            pc = 0x04EDu; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            pc = 0x04E6u; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0439u : 0x0421u; break;
        case 0x0421u:
            vm->cpu.ip = 0x0421u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x0792u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0426u; break;
        case 0x0426u:
            vm->cpu.ip = 0x0426u;
            pc = pr_cc_e(&vm->cpu) ? 0x0436u : 0x0428u; break;
        case 0x0428u:
            vm->cpu.ip = 0x0428u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x042Bu; break;
        case 0x042Bu:
            vm->cpu.ip = 0x042Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u))));
            pc = 0x042Fu; break;
        case 0x042Fu:
            vm->cpu.ip = 0x042Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0436u : 0x0431u; break;
        case 0x0431u:
            vm->cpu.ip = 0x0431u;
            st = pr_vm_call_far(vm, 0x0436u, 0x007Cu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0436u:
            vm->cpu.ip = 0x0436u;
            pc = 0x04E6u; break;
        case 0x0439u:
            vm->cpu.ip = 0x0439u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x42u);
            pc = 0x043Bu; break;
        case 0x043Bu:
            vm->cpu.ip = 0x043Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x045Eu : 0x043Du; break;
        case 0x043Du:
            vm->cpu.ip = 0x043Du;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x07BCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0442u; break;
        case 0x0442u:
            vm->cpu.ip = 0x0442u;
            pc = pr_cc_e(&vm->cpu) ? 0x045Bu : 0x0444u; break;
        case 0x0444u:
            vm->cpu.ip = 0x0444u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u))));
            pc = 0x044Bu; break;
        case 0x044Bu:
            vm->cpu.ip = 0x044Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x045Bu : 0x044Du; break;
        case 0x044Du:
            vm->cpu.ip = 0x044Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u))));
            pc = 0x0450u; break;
        case 0x0450u:
            vm->cpu.ip = 0x0450u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0453u; break;
        case 0x0453u:
            vm->cpu.ip = 0x0453u;
            st = pr_vm_call_far(vm, 0x0458u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0458u:
            vm->cpu.ip = 0x0458u;
            pc = 0x04EDu; break;
        case 0x045Bu:
            vm->cpu.ip = 0x045Bu;
            pc = 0x04E6u; break;
        case 0x045Eu:
            vm->cpu.ip = 0x045Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x45u);
            pc = 0x0460u; break;
        case 0x0460u:
            vm->cpu.ip = 0x0460u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04ADu : 0x0462u; break;
        case 0x0462u:
            vm->cpu.ip = 0x0462u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x07E6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0467u; break;
        case 0x0467u:
            vm->cpu.ip = 0x0467u;
            pc = pr_cc_e(&vm->cpu) ? 0x04ABu : 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE3u));
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x046Du; break;
        case 0x046Du:
            vm->cpu.ip = 0x046Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x046Eu; break;
        case 0x046Eu:
            vm->cpu.ip = 0x046Eu;
            vm->cpu.di = (uint16_t)(0x0136u);
            pc = 0x0471u; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0472u; break;
        case 0x0472u:
            vm->cpu.ip = 0x0472u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            st = pr_vm_call_far(vm, 0x0478u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0478u:
            vm->cpu.ip = 0x0478u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x047Au; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x047Bu; break;
        case 0x047Bu:
            vm->cpu.ip = 0x047Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x047Du; break;
        case 0x047Du:
            vm->cpu.ip = 0x047Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x047Eu; break;
        case 0x047Eu:
            vm->cpu.ip = 0x047Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0480u; break;
        case 0x0480u:
            vm->cpu.ip = 0x0480u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0481u; break;
        case 0x0481u:
            vm->cpu.ip = 0x0481u;
            st = pr_vm_call_far(vm, 0x0486u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0486u:
            vm->cpu.ip = 0x0486u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0489u; break;
        case 0x0489u:
            vm->cpu.ip = 0x0489u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x048Du; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x04ABu : 0x048Fu; break;
        case 0x048Fu:
            vm->cpu.ip = 0x048Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x557Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0494u; break;
        case 0x0494u:
            vm->cpu.ip = 0x0494u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04A6u : 0x0496u; break;
        case 0x0496u:
            vm->cpu.ip = 0x0496u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0499u; break;
        case 0x0499u:
            vm->cpu.ip = 0x0499u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u))));
            pc = 0x049Du; break;
        case 0x049Du:
            vm->cpu.ip = 0x049Du;
            pc = pr_cc_e(&vm->cpu) ? 0x04A6u : 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            st = pr_vm_call_far(vm, 0x04A4u, 0x007Cu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04A4u:
            vm->cpu.ip = 0x04A4u;
            pc = 0x048Fu; break;
        case 0x04A6u:
            vm->cpu.ip = 0x04A6u;
            st = pr_vm_call_far(vm, 0x04ABu, 0x0899u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04ABu:
            vm->cpu.ip = 0x04ABu;
            pc = 0x04E6u; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Au);
            pc = 0x04AFu; break;
        case 0x04AFu:
            vm->cpu.ip = 0x04AFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x04E6u : 0x04B1u; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF0u));
            pc = 0x04B5u; break;
        case 0x04B5u:
            vm->cpu.ip = 0x04B5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04B6u; break;
        case 0x04B6u:
            vm->cpu.ip = 0x04B6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04B7u; break;
        case 0x04B7u:
            vm->cpu.ip = 0x04B7u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x04BAu; break;
        case 0x04BAu:
            vm->cpu.ip = 0x04BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            st = pr_vm_call_far(vm, 0x04C0u, 0x0AF8u, 0x16BCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04C0u:
            vm->cpu.ip = 0x04C0u;
            vm->cpu.di = (uint16_t)(0x0143u);
            pc = 0x04C3u; break;
        case 0x04C3u:
            vm->cpu.ip = 0x04C3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04C4u; break;
        case 0x04C4u:
            vm->cpu.ip = 0x04C4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04C5u; break;
        case 0x04C5u:
            vm->cpu.ip = 0x04C5u;
            st = pr_vm_call_far(vm, 0x04CAu, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04CAu:
            vm->cpu.ip = 0x04CAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x04E6u : 0x04CCu; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x470Cu), (uint8_t)(0x01u));
            pc = 0x04D1u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED8u));
            pc = 0x04D5u; break;
        case 0x04D5u:
            vm->cpu.ip = 0x04D5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04D7u; break;
        case 0x04D7u:
            vm->cpu.ip = 0x04D7u;
            vm->cpu.di = (uint16_t)(0x0149u);
            pc = 0x04DAu; break;
        case 0x04DAu:
            vm->cpu.ip = 0x04DAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x04DBu; break;
        case 0x04DBu:
            vm->cpu.ip = 0x04DBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x04DCu; break;
        case 0x04DCu:
            vm->cpu.ip = 0x04DCu;
            st = pr_vm_call_far(vm, 0x04E1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04E1u:
            vm->cpu.ip = 0x04E1u;
            st = pr_vm_call_far(vm, 0x04E6u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x01u));
            pc = 0x04EAu; break;
        case 0x04EAu:
            vm->cpu.ip = 0x04EAu;
            pc = 0x017Fu; break;
        case 0x04EDu:
            vm->cpu.ip = 0x04EDu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x04EFu; break;
        case 0x04EFu:
            vm->cpu.ip = 0x04EFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006c_0161(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006c_0161(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
