#include "poolrad/batch16a_vm.h"

/* OVL_001C_10D1: canonical_seg=0x001C entry=0x10D1 reachable_end=0x125D (396 code B, 396 bound B) */
pr_vm_status pr_vm_body_ovl_001c_10d1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10D1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10D1u:
            vm->cpu.ip = 0x10D1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x10D2u; break;
        case 0x10D2u:
            vm->cpu.ip = 0x10D2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x10D4u; break;
        case 0x10D4u:
            vm->cpu.ip = 0x10D4u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0140u));
            pc = 0x10D8u; break;
        case 0x10D8u:
            vm->cpu.ip = 0x10D8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x10DCu; break;
        case 0x10DCu:
            vm->cpu.ip = 0x10DCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u), (uint8_t)(0x00u));
            pc = 0x10E0u; break;
        case 0x10E0u:
            vm->cpu.ip = 0x10E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x10E2u; break;
        case 0x10E2u:
            vm->cpu.ip = 0x10E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10E3u; break;
        case 0x10E3u:
            vm->cpu.ip = 0x10E3u;
            st = pr_vm_call_far(vm, 0x10E8u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10E8u:
            vm->cpu.ip = 0x10E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7086u))));
            pc = 0x10EBu; break;
        case 0x10EBu:
            vm->cpu.ip = 0x10EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10ECu; break;
        case 0x10ECu:
            vm->cpu.ip = 0x10ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x7046u))));
            pc = 0x10EFu; break;
        case 0x10EFu:
            vm->cpu.ip = 0x10EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10F0u; break;
        case 0x10F0u:
            vm->cpu.ip = 0x10F0u;
            st = pr_vm_call_far(vm, 0x10F5u, 0x002Bu, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10F5u:
            vm->cpu.ip = 0x10F5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u), (uint16_t)(vm->cpu.ax));
            pc = 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x10FAu; break;
        case 0x10FAu:
            vm->cpu.ip = 0x10FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10FBu; break;
        case 0x10FBu:
            vm->cpu.ip = 0x10FBu;
            st = pr_vm_call_far(vm, 0x1100u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1100u:
            vm->cpu.ip = 0x1100u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1103u; break;
        case 0x1103u:
            vm->cpu.ip = 0x1103u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49EDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x1107u; break;
        case 0x1107u:
            vm->cpu.ip = 0x1107u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x110Au; break;
        case 0x110Au:
            vm->cpu.ip = 0x110Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x110Bu; break;
        case 0x110Bu:
            vm->cpu.ip = 0x110Bu;
            st = pr_vm_call_far(vm, 0x1110u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1110u:
            vm->cpu.ip = 0x1110u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC8u), (uint8_t)(0x00u));
            pc = 0x1114u; break;
        case 0x1114u:
            vm->cpu.ip = 0x1114u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1118u; break;
        case 0x1118u:
            vm->cpu.ip = 0x1118u;
            pc = pr_cc_ne(&vm->cpu) ? 0x114Cu : 0x111Au; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC5u), (uint8_t)(0x01u));
            pc = 0x111Eu; break;
        case 0x111Eu:
            vm->cpu.ip = 0x111Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u), (uint8_t)(0x0Fu));
            pc = 0x1122u; break;
        case 0x1122u:
            vm->cpu.ip = 0x1122u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC2u), (uint8_t)(0x0Fu));
            pc = 0x1126u; break;
        case 0x1126u:
            vm->cpu.ip = 0x1126u;
            vm->cpu.di = (uint16_t)(0x70C8u);
            pc = 0x1129u; break;
        case 0x1129u:
            vm->cpu.ip = 0x1129u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x112Au; break;
        case 0x112Au:
            vm->cpu.ip = 0x112Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x112Bu; break;
        case 0x112Bu:
            vm->cpu.ip = 0x112Bu;
            vm->cpu.di = (uint16_t)(0x1085u);
            pc = 0x112Eu; break;
        case 0x112Eu:
            vm->cpu.ip = 0x112Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x112Fu; break;
        case 0x112Fu:
            vm->cpu.ip = 0x112Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1130u; break;
        case 0x1130u:
            vm->cpu.ip = 0x1130u;
            st = pr_vm_call_far(vm, 0x1135u, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1135u:
            vm->cpu.ip = 0x1135u;
            pc = pr_cc_ne(&vm->cpu) ? 0x114Au : 0x1137u; break;
        case 0x1137u:
            vm->cpu.ip = 0x1137u;
            vm->cpu.di = (uint16_t)(0x10AAu);
            pc = 0x113Au; break;
        case 0x113Au:
            vm->cpu.ip = 0x113Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x113Bu; break;
        case 0x113Bu:
            vm->cpu.ip = 0x113Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x113Cu; break;
        case 0x113Cu:
            vm->cpu.ip = 0x113Cu;
            vm->cpu.di = (uint16_t)(0x70C8u);
            pc = 0x113Fu; break;
        case 0x113Fu:
            vm->cpu.ip = 0x113Fu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1140u; break;
        case 0x1140u:
            vm->cpu.ip = 0x1140u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1141u; break;
        case 0x1141u:
            vm->cpu.ip = 0x1141u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x1144u; break;
        case 0x1144u:
            vm->cpu.ip = 0x1144u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1145u; break;
        case 0x1145u:
            vm->cpu.ip = 0x1145u;
            st = pr_vm_call_far(vm, 0x114Au, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x114Au:
            vm->cpu.ip = 0x114Au;
            pc = 0x1158u; break;
        case 0x114Cu:
            vm->cpu.ip = 0x114Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC5u), (uint8_t)(0x00u));
            pc = 0x1150u; break;
        case 0x1150u:
            vm->cpu.ip = 0x1150u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u), (uint8_t)(0x0Fu));
            pc = 0x1154u; break;
        case 0x1154u:
            vm->cpu.ip = 0x1154u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC2u), (uint8_t)(0x0Au));
            pc = 0x1158u; break;
        case 0x1158u:
            vm->cpu.ip = 0x1158u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x115Du; break;
        case 0x115Du:
            vm->cpu.ip = 0x115Du;
            pc = pr_cc_e(&vm->cpu) ? 0x1166u : 0x115Fu; break;
        case 0x115Fu:
            vm->cpu.ip = 0x115Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1164u; break;
        case 0x1164u:
            vm->cpu.ip = 0x1164u;
            pc = pr_cc_ne(&vm->cpu) ? 0x116Au : 0x1166u; break;
        case 0x1166u:
            vm->cpu.ip = 0x1166u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1168u; break;
        case 0x1168u:
            vm->cpu.ip = 0x1168u;
            pc = 0x116Cu; break;
        case 0x116Au:
            vm->cpu.ip = 0x116Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x116Cu; break;
        case 0x116Cu:
            vm->cpu.ip = 0x116Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x116Fu; break;
        case 0x116Fu:
            vm->cpu.ip = 0x116Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1172u; break;
        case 0x1172u:
            vm->cpu.ip = 0x1172u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1174u; break;
        case 0x1174u:
            vm->cpu.ip = 0x1174u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x1175u; break;
        case 0x1175u:
            vm->cpu.ip = 0x1175u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1178u; break;
        case 0x1178u:
            vm->cpu.ip = 0x1178u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x117Au; break;
        case 0x117Au:
            vm->cpu.ip = 0x117Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x117Du; break;
        case 0x117Du:
            vm->cpu.ip = 0x117Du;
            pc = pr_cc_a(&vm->cpu) ? 0x11D7u : 0x117Fu; break;
        case 0x117Fu:
            vm->cpu.ip = 0x117Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1182u; break;
        case 0x1182u:
            vm->cpu.ip = 0x1182u;
            pc = 0x1187u; break;
        case 0x1184u:
            vm->cpu.ip = 0x1184u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1187u; break;
        case 0x1187u:
            vm->cpu.ip = 0x1187u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEC1u));
            pc = 0x118Bu; break;
        case 0x118Bu:
            vm->cpu.ip = 0x118Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x118Cu; break;
        case 0x118Cu:
            vm->cpu.ip = 0x118Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x118Du; break;
        case 0x118Du:
            vm->cpu.ip = 0x118Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x1190u; break;
        case 0x1190u:
            vm->cpu.ip = 0x1190u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1191u; break;
        case 0x1191u:
            vm->cpu.ip = 0x1191u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1192u; break;
        case 0x1192u:
            vm->cpu.ip = 0x1192u;
            st = pr_vm_call_far(vm, 0x1197u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1197u:
            vm->cpu.ip = 0x1197u;
            vm->cpu.di = (uint16_t)(0x10CDu);
            pc = 0x119Au; break;
        case 0x119Au:
            vm->cpu.ip = 0x119Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x119Bu; break;
        case 0x119Bu:
            vm->cpu.ip = 0x119Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x119Cu; break;
        case 0x119Cu:
            vm->cpu.ip = 0x119Cu;
            st = pr_vm_call_far(vm, 0x11A1u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11A1u:
            vm->cpu.ip = 0x11A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x11A4u; break;
        case 0x11A4u:
            vm->cpu.ip = 0x11A4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x11A6u; break;
        case 0x11A6u:
            vm->cpu.ip = 0x11A6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x11A8u; break;
        case 0x11A8u:
            vm->cpu.ip = 0x11A8u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x11AAu; break;
        case 0x11AAu:
            vm->cpu.ip = 0x11AAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x11ACu; break;
        case 0x11ACu:
            vm->cpu.ip = 0x11ACu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x11B0u; break;
        case 0x11B0u:
            vm->cpu.ip = 0x11B0u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x11B1u; break;
        case 0x11B1u:
            vm->cpu.ip = 0x11B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11B2u; break;
        case 0x11B2u:
            vm->cpu.ip = 0x11B2u;
            st = pr_vm_call_far(vm, 0x11B7u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11B7u:
            vm->cpu.ip = 0x11B7u;
            vm->cpu.di = (uint16_t)(0x10CFu);
            pc = 0x11BAu; break;
        case 0x11BAu:
            vm->cpu.ip = 0x11BAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11BBu; break;
        case 0x11BBu:
            vm->cpu.ip = 0x11BBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11BCu; break;
        case 0x11BCu:
            vm->cpu.ip = 0x11BCu;
            st = pr_vm_call_far(vm, 0x11C1u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11C1u:
            vm->cpu.ip = 0x11C1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x11C4u; break;
        case 0x11C4u:
            vm->cpu.ip = 0x11C4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11C5u; break;
        case 0x11C5u:
            vm->cpu.ip = 0x11C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11C6u; break;
        case 0x11C6u:
            vm->cpu.ip = 0x11C6u;
            vm->cpu.ax = (uint16_t)(0x0032u);
            pc = 0x11C9u; break;
        case 0x11C9u:
            vm->cpu.ip = 0x11C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11CAu; break;
        case 0x11CAu:
            vm->cpu.ip = 0x11CAu;
            st = pr_vm_call_far(vm, 0x11CFu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11CFu:
            vm->cpu.ip = 0x11CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x11D2u; break;
        case 0x11D2u:
            vm->cpu.ip = 0x11D2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u)));
            pc = 0x11D5u; break;
        case 0x11D5u:
            vm->cpu.ip = 0x11D5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1184u : 0x11D7u; break;
        case 0x11D7u:
            vm->cpu.ip = 0x11D7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEC2u));
            pc = 0x11DBu; break;
        case 0x11DBu:
            vm->cpu.ip = 0x11DBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11DCu; break;
        case 0x11DCu:
            vm->cpu.ip = 0x11DCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11DDu; break;
        case 0x11DDu:
            vm->cpu.ip = 0x11DDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x11E0u; break;
        case 0x11E0u:
            vm->cpu.ip = 0x11E0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11E1u; break;
        case 0x11E1u:
            vm->cpu.ip = 0x11E1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11E2u; break;
        case 0x11E2u:
            vm->cpu.ip = 0x11E2u;
            st = pr_vm_call_far(vm, 0x11E7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11E7u:
            vm->cpu.ip = 0x11E7u;
            vm->cpu.di = (uint16_t)(0x10CDu);
            pc = 0x11EAu; break;
        case 0x11EAu:
            vm->cpu.ip = 0x11EAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11EBu; break;
        case 0x11EBu:
            vm->cpu.ip = 0x11EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11ECu; break;
        case 0x11ECu:
            vm->cpu.ip = 0x11ECu;
            st = pr_vm_call_far(vm, 0x11F1u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11F1u:
            vm->cpu.ip = 0x11F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x11F4u; break;
        case 0x11F4u:
            vm->cpu.ip = 0x11F4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x11F6u; break;
        case 0x11F6u:
            vm->cpu.ip = 0x11F6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x11F8u; break;
        case 0x11F8u:
            vm->cpu.ip = 0x11F8u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x11FAu; break;
        case 0x11FAu:
            vm->cpu.ip = 0x11FAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x11FCu; break;
        case 0x11FCu:
            vm->cpu.ip = 0x11FCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x1200u; break;
        case 0x1200u:
            vm->cpu.ip = 0x1200u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1201u; break;
        case 0x1201u:
            vm->cpu.ip = 0x1201u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1202u; break;
        case 0x1202u:
            vm->cpu.ip = 0x1202u;
            st = pr_vm_call_far(vm, 0x1207u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1207u:
            vm->cpu.ip = 0x1207u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x120Au; break;
        case 0x120Au:
            vm->cpu.ip = 0x120Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x120Bu; break;
        case 0x120Bu:
            vm->cpu.ip = 0x120Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x120Cu; break;
        case 0x120Cu:
            vm->cpu.ip = 0x120Cu;
            vm->cpu.ax = (uint16_t)(0x0032u);
            pc = 0x120Fu; break;
        case 0x120Fu:
            vm->cpu.ip = 0x120Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1210u; break;
        case 0x1210u:
            vm->cpu.ip = 0x1210u;
            st = pr_vm_call_far(vm, 0x1215u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1215u:
            vm->cpu.ip = 0x1215u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x1218u; break;
        case 0x1218u:
            vm->cpu.ip = 0x1218u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1219u; break;
        case 0x1219u:
            vm->cpu.ip = 0x1219u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x121Au; break;
        case 0x121Au:
            vm->cpu.ip = 0x121Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC8u));
            pc = 0x121Du; break;
        case 0x121Du:
            vm->cpu.ip = 0x121Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x121Eu; break;
        case 0x121Eu:
            vm->cpu.ip = 0x121Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x121Fu; break;
        case 0x121Fu:
            vm->cpu.ip = 0x121Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1221u; break;
        case 0x1221u:
            vm->cpu.ip = 0x1221u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1222u; break;
        case 0x1222u:
            vm->cpu.ip = 0x1222u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC2u))));
            pc = 0x1225u; break;
        case 0x1225u:
            vm->cpu.ip = 0x1225u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1226u; break;
        case 0x1226u:
            vm->cpu.ip = 0x1226u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC3u))));
            pc = 0x1229u; break;
        case 0x1229u:
            vm->cpu.ip = 0x1229u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x122Au; break;
        case 0x122Au:
            vm->cpu.ip = 0x122Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC5u))));
            pc = 0x122Du; break;
        case 0x122Du:
            vm->cpu.ip = 0x122Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x122Eu; break;
        case 0x122Eu:
            vm->cpu.ip = 0x122Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC4u))));
            pc = 0x1231u; break;
        case 0x1231u:
            vm->cpu.ip = 0x1231u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1232u; break;
        case 0x1232u:
            vm->cpu.ip = 0x1232u;
            st = pr_vm_call_far(vm, 0x1237u, 0x002Bu, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1237u:
            vm->cpu.ip = 0x1237u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x123Au; break;
        case 0x123Au:
            vm->cpu.ip = 0x123Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC6u)));
            pc = 0x123Du; break;
        case 0x123Du:
            vm->cpu.ip = 0x123Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1240u; break;
        case 0x1240u:
            vm->cpu.ip = 0x1240u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1242u; break;
        case 0x1242u:
            vm->cpu.ip = 0x1242u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1243u; break;
        case 0x1243u:
            vm->cpu.ip = 0x1243u;
            st = pr_vm_call_far(vm, 0x1248u, 0x002Bu, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1248u:
            vm->cpu.ip = 0x1248u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x124Au; break;
        case 0x124Au:
            vm->cpu.ip = 0x124Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x124Bu; break;
        case 0x124Bu:
            vm->cpu.ip = 0x124Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x124Du; break;
        case 0x124Du:
            vm->cpu.ip = 0x124Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x124Eu; break;
        case 0x124Eu:
            vm->cpu.ip = 0x124Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x1250u; break;
        case 0x1250u:
            vm->cpu.ip = 0x1250u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1251u; break;
        case 0x1251u:
            vm->cpu.ip = 0x1251u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x1253u; break;
        case 0x1253u:
            vm->cpu.ip = 0x1253u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1254u; break;
        case 0x1254u:
            vm->cpu.ip = 0x1254u;
            st = pr_vm_call_far(vm, 0x1259u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1259u:
            vm->cpu.ip = 0x1259u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x125Bu; break;
        case 0x125Bu:
            vm->cpu.ip = 0x125Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x125Cu; break;
        case 0x125Cu:
            vm->cpu.ip = 0x125Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_10d1(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_10d1(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
