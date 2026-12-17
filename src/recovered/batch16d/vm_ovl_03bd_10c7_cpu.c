#include "poolrad/batch16d_vm.h"

/* OVL_03BD_10C7: canonical_seg=0x03BD entry=0x10C7 reachable_end=0x1206 (319 code B, 319 bound B) */
pr_vm_status pr_vm_body_ovl_03bd_10c7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10C7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10C7u:
            vm->cpu.ip = 0x10C7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x10C8u; break;
        case 0x10C8u:
            vm->cpu.ip = 0x10C8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x10CAu; break;
        case 0x10CAu:
            vm->cpu.ip = 0x10CAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0110u));
            pc = 0x10CEu; break;
        case 0x10CEu:
            vm->cpu.ip = 0x10CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x10D1u; break;
        case 0x10D1u:
            vm->cpu.ip = 0x10D1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x10D3u; break;
        case 0x10D3u:
            vm->cpu.ip = 0x10D3u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x10D5u; break;
        case 0x10D5u:
            vm->cpu.ip = 0x10D5u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x10D6u; break;
        case 0x10D6u:
            vm->cpu.ip = 0x10D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10D7u; break;
        case 0x10D7u:
            vm->cpu.ip = 0x10D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x10D9u; break;
        case 0x10D9u:
            vm->cpu.ip = 0x10D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10DAu; break;
        case 0x10DAu:
            vm->cpu.ip = 0x10DAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x10DDu; break;
        case 0x10DDu:
            vm->cpu.ip = 0x10DDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10DEu; break;
        case 0x10DEu:
            vm->cpu.ip = 0x10DEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10DFu; break;
        case 0x10DFu:
            vm->cpu.ip = 0x10DFu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x10E2u; break;
        case 0x10E2u:
            vm->cpu.ip = 0x10E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10E3u; break;
        case 0x10E3u:
            vm->cpu.ip = 0x10E3u;
            st = pr_vm_call_far(vm, 0x10E8u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10E8u:
            vm->cpu.ip = 0x10E8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF5u));
            pc = 0x10ECu; break;
        case 0x10ECu:
            vm->cpu.ip = 0x10ECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10EDu; break;
        case 0x10EDu:
            vm->cpu.ip = 0x10EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10EEu; break;
        case 0x10EEu:
            vm->cpu.ip = 0x10EEu;
            vm->cpu.di = (uint16_t)(0x109Du);
            pc = 0x10F1u; break;
        case 0x10F1u:
            vm->cpu.ip = 0x10F1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10F2u; break;
        case 0x10F2u:
            vm->cpu.ip = 0x10F2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10F3u; break;
        case 0x10F3u:
            vm->cpu.ip = 0x10F3u;
            st = pr_vm_call_far(vm, 0x10F8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x10FBu; break;
        case 0x10FBu:
            vm->cpu.ip = 0x10FBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10FCu; break;
        case 0x10FCu:
            vm->cpu.ip = 0x10FCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10FDu; break;
        case 0x10FDu:
            vm->cpu.ip = 0x10FDu;
            st = pr_vm_call_far(vm, 0x1102u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1102u:
            vm->cpu.ip = 0x1102u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF0u));
            pc = 0x1106u; break;
        case 0x1106u:
            vm->cpu.ip = 0x1106u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1107u; break;
        case 0x1107u:
            vm->cpu.ip = 0x1107u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1108u; break;
        case 0x1108u:
            vm->cpu.ip = 0x1108u;
            vm->cpu.di = (uint16_t)(0x10A1u);
            pc = 0x110Bu; break;
        case 0x110Bu:
            vm->cpu.ip = 0x110Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x110Cu; break;
        case 0x110Cu:
            vm->cpu.ip = 0x110Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x110Du; break;
        case 0x110Du:
            vm->cpu.ip = 0x110Du;
            st = pr_vm_call_far(vm, 0x1112u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1112u:
            vm->cpu.ip = 0x1112u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1115u; break;
        case 0x1115u:
            vm->cpu.ip = 0x1115u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1116u; break;
        case 0x1116u:
            vm->cpu.ip = 0x1116u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x1119u; break;
        case 0x1119u:
            vm->cpu.ip = 0x1119u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x111Au; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x111Bu; break;
        case 0x111Bu:
            vm->cpu.ip = 0x111Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x111Eu; break;
        case 0x111Eu:
            vm->cpu.ip = 0x111Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x111Fu; break;
        case 0x111Fu:
            vm->cpu.ip = 0x111Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1120u; break;
        case 0x1120u:
            vm->cpu.ip = 0x1120u;
            st = pr_vm_call_far(vm, 0x1125u, 0x0802u, 0x0716u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1125u:
            vm->cpu.ip = 0x1125u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1129u; break;
        case 0x1129u:
            vm->cpu.ip = 0x1129u;
            pc = pr_cc_e(&vm->cpu) ? 0x1132u : 0x112Bu; break;
        case 0x112Bu:
            vm->cpu.ip = 0x112Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0402u); }
            pc = 0x1130u; break;
        case 0x1130u:
            vm->cpu.ip = 0x1130u;
            pc = pr_cc_e(&vm->cpu) ? 0x1160u : 0x1132u; break;
        case 0x1132u:
            vm->cpu.ip = 0x1132u;
            st = pr_vm_call_far(vm, 0x1137u, 0x0464u, 0x00FFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1137u:
            vm->cpu.ip = 0x1137u;
            vm->cpu.di = (uint16_t)(0x8608u);
            pc = 0x113Au; break;
        case 0x113Au:
            vm->cpu.ip = 0x113Au;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x113Bu; break;
        case 0x113Bu:
            vm->cpu.ip = 0x113Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x113Cu; break;
        case 0x113Cu:
            vm->cpu.ip = 0x113Cu;
            vm->cpu.di = (uint16_t)(0x10A6u);
            pc = 0x113Fu; break;
        case 0x113Fu:
            vm->cpu.ip = 0x113Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1140u; break;
        case 0x1140u:
            vm->cpu.ip = 0x1140u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1141u; break;
        case 0x1141u:
            vm->cpu.ip = 0x1141u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1143u; break;
        case 0x1143u:
            vm->cpu.ip = 0x1143u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1144u; break;
        case 0x1144u:
            vm->cpu.ip = 0x1144u;
            st = pr_vm_call_far(vm, 0x1149u, 0x0AF8u, 0x0919u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1149u:
            vm->cpu.ip = 0x1149u;
            st = pr_vm_call_far(vm, 0x114Eu, 0x0AF8u, 0x084Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x114Eu:
            vm->cpu.ip = 0x114Eu;
            st = pr_vm_call_far(vm, 0x1153u, 0x0899u, 0x0059u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1153u:
            vm->cpu.ip = 0x1153u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1156u; break;
        case 0x1156u:
            vm->cpu.ip = 0x1156u;
            st = pr_vm_call_far(vm, 0x115Bu, 0x0464u, 0x00FFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x115Bu:
            vm->cpu.ip = 0x115Bu;
            st = pr_vm_call_far(vm, 0x1160u, 0x0899u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1160u:
            vm->cpu.ip = 0x1160u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(0x0002u));
            pc = 0x1165u; break;
        case 0x1165u:
            vm->cpu.ip = 0x1165u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1168u; break;
        case 0x1168u:
            vm->cpu.ip = 0x1168u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x116Bu; break;
        case 0x116Bu:
            vm->cpu.ip = 0x116Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x116Du; break;
        case 0x116Du:
            vm->cpu.ip = 0x116Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x116Eu; break;
        case 0x116Eu:
            vm->cpu.ip = 0x116Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x116Fu; break;
        case 0x116Fu:
            vm->cpu.ip = 0x116Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6A5Cu)));
            pc = 0x1173u; break;
        case 0x1173u:
            vm->cpu.ip = 0x1173u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1174u; break;
        case 0x1174u:
            vm->cpu.ip = 0x1174u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1175u; break;
        case 0x1175u:
            vm->cpu.ip = 0x1175u;
            vm->cpu.ax = (uint16_t)(0x0100u);
            pc = 0x1178u; break;
        case 0x1178u:
            vm->cpu.ip = 0x1178u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1179u; break;
        case 0x1179u:
            vm->cpu.ip = 0x1179u;
            st = pr_vm_call_far(vm, 0x117Eu, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x117Eu:
            vm->cpu.ip = 0x117Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0100u))); }
            pc = 0x1183u; break;
        case 0x1183u:
            vm->cpu.ip = 0x1183u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1186u; break;
        case 0x1186u:
            vm->cpu.ip = 0x1186u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1189u; break;
        case 0x1189u:
            vm->cpu.ip = 0x1189u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x118Bu; break;
        case 0x118Bu:
            vm->cpu.ip = 0x118Bu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x118Cu; break;
        case 0x118Cu:
            vm->cpu.ip = 0x118Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x118Du; break;
        case 0x118Du:
            vm->cpu.ip = 0x118Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6A5Cu)));
            pc = 0x1191u; break;
        case 0x1191u:
            vm->cpu.ip = 0x1191u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0100u));
            pc = 0x1195u; break;
        case 0x1195u:
            vm->cpu.ip = 0x1195u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1196u; break;
        case 0x1196u:
            vm->cpu.ip = 0x1196u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1197u; break;
        case 0x1197u:
            vm->cpu.ip = 0x1197u;
            vm->cpu.ax = (uint16_t)(0x0100u);
            pc = 0x119Au; break;
        case 0x119Au:
            vm->cpu.ip = 0x119Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x119Bu; break;
        case 0x119Bu:
            vm->cpu.ip = 0x119Bu;
            st = pr_vm_call_far(vm, 0x11A0u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11A0u:
            vm->cpu.ip = 0x11A0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0100u))); }
            pc = 0x11A5u; break;
        case 0x11A5u:
            vm->cpu.ip = 0x11A5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x11A8u; break;
        case 0x11A8u:
            vm->cpu.ip = 0x11A8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x11ABu; break;
        case 0x11ABu:
            vm->cpu.ip = 0x11ABu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x11ADu; break;
        case 0x11ADu:
            vm->cpu.ip = 0x11ADu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x11AEu; break;
        case 0x11AEu:
            vm->cpu.ip = 0x11AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11AFu; break;
        case 0x11AFu:
            vm->cpu.ip = 0x11AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6A5Cu)));
            pc = 0x11B3u; break;
        case 0x11B3u:
            vm->cpu.ip = 0x11B3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0200u));
            pc = 0x11B7u; break;
        case 0x11B7u:
            vm->cpu.ip = 0x11B7u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x11B8u; break;
        case 0x11B8u:
            vm->cpu.ip = 0x11B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11B9u; break;
        case 0x11B9u:
            vm->cpu.ip = 0x11B9u;
            vm->cpu.ax = (uint16_t)(0x0100u);
            pc = 0x11BCu; break;
        case 0x11BCu:
            vm->cpu.ip = 0x11BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11BDu; break;
        case 0x11BDu:
            vm->cpu.ip = 0x11BDu;
            st = pr_vm_call_far(vm, 0x11C2u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11C2u:
            vm->cpu.ip = 0x11C2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0100u))); }
            pc = 0x11C7u; break;
        case 0x11C7u:
            vm->cpu.ip = 0x11C7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x11CAu; break;
        case 0x11CAu:
            vm->cpu.ip = 0x11CAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x11CDu; break;
        case 0x11CDu:
            vm->cpu.ip = 0x11CDu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x11CFu; break;
        case 0x11CFu:
            vm->cpu.ip = 0x11CFu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x11D0u; break;
        case 0x11D0u:
            vm->cpu.ip = 0x11D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11D1u; break;
        case 0x11D1u:
            vm->cpu.ip = 0x11D1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6A5Cu)));
            pc = 0x11D5u; break;
        case 0x11D5u:
            vm->cpu.ip = 0x11D5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0300u));
            pc = 0x11D9u; break;
        case 0x11D9u:
            vm->cpu.ip = 0x11D9u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x11DAu; break;
        case 0x11DAu:
            vm->cpu.ip = 0x11DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11DBu; break;
        case 0x11DBu:
            vm->cpu.ip = 0x11DBu;
            vm->cpu.ax = (uint16_t)(0x0100u);
            pc = 0x11DEu; break;
        case 0x11DEu:
            vm->cpu.ip = 0x11DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11DFu; break;
        case 0x11DFu:
            vm->cpu.ip = 0x11DFu;
            st = pr_vm_call_far(vm, 0x11E4u, 0x0AF8u, 0x1685u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11E4u:
            vm->cpu.ip = 0x11E4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x11E7u; break;
        case 0x11E7u:
            vm->cpu.ip = 0x11E7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x11EAu; break;
        case 0x11EAu:
            vm->cpu.ip = 0x11EAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x11EDu; break;
        case 0x11EDu:
            vm->cpu.ip = 0x11EDu;
            st = pr_vm_call_far(vm, 0x11F2u, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11F2u:
            vm->cpu.ip = 0x11F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x11F5u; break;
        case 0x11F5u:
            vm->cpu.ip = 0x11F5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x11F7u; break;
        case 0x11F7u:
            vm->cpu.ip = 0x11F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x11FBu; break;
        case 0x11FBu:
            vm->cpu.ip = 0x11FBu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x018Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1200u; break;
        case 0x1200u:
            vm->cpu.ip = 0x1200u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1202u; break;
        case 0x1202u:
            vm->cpu.ip = 0x1202u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1203u; break;
        case 0x1203u:
            vm->cpu.ip = 0x1203u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03bd_10c7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03BDu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03bd_10c7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
