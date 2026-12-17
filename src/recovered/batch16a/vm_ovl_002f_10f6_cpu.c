#include "poolrad/batch16a_vm.h"

/* OVL_002F_10F6: canonical_seg=0x002F entry=0x10F6 reachable_end=0x122B (309 code B, 309 bound B) */
pr_vm_status pr_vm_body_ovl_002f_10f6(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10F6u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10F6u:
            vm->cpu.ip = 0x10F6u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x10F7u; break;
        case 0x10F7u:
            vm->cpu.ip = 0x10F7u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x10F9u; break;
        case 0x10F9u:
            vm->cpu.ip = 0x10F9u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0254u));
            pc = 0x10FDu; break;
        case 0x10FDu:
            vm->cpu.ip = 0x10FDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFADu), (uint8_t)(0x20u));
            pc = 0x1101u; break;
        case 0x1101u:
            vm->cpu.ip = 0x1101u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFADu))));
            pc = 0x1104u; break;
        case 0x1104u:
            vm->cpu.ip = 0x1104u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1105u; break;
        case 0x1105u:
            vm->cpu.ip = 0x1105u;
            vm->cpu.di = (uint16_t)(0x10AFu);
            pc = 0x1108u; break;
        case 0x1108u:
            vm->cpu.ip = 0x1108u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1109u; break;
        case 0x1109u:
            vm->cpu.ip = 0x1109u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x110Au; break;
        case 0x110Au:
            vm->cpu.ip = 0x110Au;
            st = pr_vm_call_far(vm, 0x110Fu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x110Fu:
            vm->cpu.ip = 0x110Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x1114u : 0x1111u; break;
        case 0x1111u:
            vm->cpu.ip = 0x1111u;
            pc = 0x1227u; break;
        case 0x1114u:
            vm->cpu.ip = 0x1114u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDADu));
            pc = 0x1118u; break;
        case 0x1118u:
            vm->cpu.ip = 0x1118u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1119u; break;
        case 0x1119u:
            vm->cpu.ip = 0x1119u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x111Au; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            vm->cpu.di = (uint16_t)(0x10CFu);
            pc = 0x111Du; break;
        case 0x111Du:
            vm->cpu.ip = 0x111Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x111Eu; break;
        case 0x111Eu:
            vm->cpu.ip = 0x111Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x111Fu; break;
        case 0x111Fu:
            vm->cpu.ip = 0x111Fu;
            st = pr_vm_call_far(vm, 0x1124u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1124u:
            vm->cpu.ip = 0x1124u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEADu));
            pc = 0x1128u; break;
        case 0x1128u:
            vm->cpu.ip = 0x1128u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1129u; break;
        case 0x1129u:
            vm->cpu.ip = 0x1129u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x112Au; break;
        case 0x112Au:
            vm->cpu.ip = 0x112Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x49E2u))));
            pc = 0x112Du; break;
        case 0x112Du:
            vm->cpu.ip = 0x112Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x112Eu; break;
        case 0x112Eu:
            vm->cpu.ip = 0x112Eu;
            st = pr_vm_call_far(vm, 0x1133u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1133u:
            vm->cpu.ip = 0x1133u;
            st = pr_vm_call_far(vm, 0x1138u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1138u:
            vm->cpu.ip = 0x1138u;
            vm->cpu.di = (uint16_t)(0x10DBu);
            pc = 0x113Bu; break;
        case 0x113Bu:
            vm->cpu.ip = 0x113Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x113Cu; break;
        case 0x113Cu:
            vm->cpu.ip = 0x113Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x113Du; break;
        case 0x113Du:
            vm->cpu.ip = 0x113Du;
            st = pr_vm_call_far(vm, 0x1142u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1142u:
            vm->cpu.ip = 0x1142u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x1145u; break;
        case 0x1145u:
            vm->cpu.ip = 0x1145u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1146u; break;
        case 0x1146u:
            vm->cpu.ip = 0x1146u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1147u; break;
        case 0x1147u:
            vm->cpu.ip = 0x1147u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x114Au; break;
        case 0x114Au:
            vm->cpu.ip = 0x114Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x114Bu; break;
        case 0x114Bu:
            vm->cpu.ip = 0x114Bu;
            st = pr_vm_call_far(vm, 0x1150u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1150u:
            vm->cpu.ip = 0x1150u;
            vm->cpu.di = (uint16_t)(0x10DFu);
            pc = 0x1153u; break;
        case 0x1153u:
            vm->cpu.ip = 0x1153u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1154u; break;
        case 0x1154u:
            vm->cpu.ip = 0x1154u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1155u; break;
        case 0x1155u:
            vm->cpu.ip = 0x1155u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1158u; break;
        case 0x1158u:
            vm->cpu.ip = 0x1158u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1159u; break;
        case 0x1159u:
            vm->cpu.ip = 0x1159u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x115Au; break;
        case 0x115Au:
            vm->cpu.ip = 0x115Au;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x115Du; break;
        case 0x115Du:
            vm->cpu.ip = 0x115Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x115Eu; break;
        case 0x115Eu:
            vm->cpu.ip = 0x115Eu;
            st = pr_vm_call_far(vm, 0x1163u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1163u:
            vm->cpu.ip = 0x1163u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x09u); }
            pc = 0x1168u; break;
        case 0x1168u:
            vm->cpu.ip = 0x1168u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1192u : 0x116Au; break;
        case 0x116Au:
            vm->cpu.ip = 0x116Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEADu));
            pc = 0x116Eu; break;
        case 0x116Eu:
            vm->cpu.ip = 0x116Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x116Fu; break;
        case 0x116Fu:
            vm->cpu.ip = 0x116Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1170u; break;
        case 0x1170u:
            vm->cpu.ip = 0x1170u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1173u; break;
        case 0x1173u:
            vm->cpu.ip = 0x1173u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1174u; break;
        case 0x1174u:
            vm->cpu.ip = 0x1174u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1175u; break;
        case 0x1175u:
            vm->cpu.ip = 0x1175u;
            st = pr_vm_call_far(vm, 0x117Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x117Au:
            vm->cpu.ip = 0x117Au;
            vm->cpu.di = (uint16_t)(0x10E1u);
            pc = 0x117Du; break;
        case 0x117Du:
            vm->cpu.ip = 0x117Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x117Eu; break;
        case 0x117Eu:
            vm->cpu.ip = 0x117Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x117Fu; break;
        case 0x117Fu:
            vm->cpu.ip = 0x117Fu;
            st = pr_vm_call_far(vm, 0x1184u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1184u:
            vm->cpu.ip = 0x1184u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1187u; break;
        case 0x1187u:
            vm->cpu.ip = 0x1187u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1188u; break;
        case 0x1188u:
            vm->cpu.ip = 0x1188u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1189u; break;
        case 0x1189u:
            vm->cpu.ip = 0x1189u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x118Cu; break;
        case 0x118Cu:
            vm->cpu.ip = 0x118Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x118Du; break;
        case 0x118Du:
            vm->cpu.ip = 0x118Du;
            st = pr_vm_call_far(vm, 0x1192u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1192u:
            vm->cpu.ip = 0x1192u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1197u; break;
        case 0x1197u:
            vm->cpu.ip = 0x1197u;
            pc = pr_cc_be(&vm->cpu) ? 0x11C1u : 0x1199u; break;
        case 0x1199u:
            vm->cpu.ip = 0x1199u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEADu));
            pc = 0x119Du; break;
        case 0x119Du:
            vm->cpu.ip = 0x119Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x119Eu; break;
        case 0x119Eu:
            vm->cpu.ip = 0x119Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x119Fu; break;
        case 0x119Fu:
            vm->cpu.ip = 0x119Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x11A2u; break;
        case 0x11A2u:
            vm->cpu.ip = 0x11A2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11A3u; break;
        case 0x11A3u:
            vm->cpu.ip = 0x11A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11A4u; break;
        case 0x11A4u:
            vm->cpu.ip = 0x11A4u;
            st = pr_vm_call_far(vm, 0x11A9u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11A9u:
            vm->cpu.ip = 0x11A9u;
            vm->cpu.di = (uint16_t)(0x10E9u);
            pc = 0x11ACu; break;
        case 0x11ACu:
            vm->cpu.ip = 0x11ACu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11ADu; break;
        case 0x11ADu:
            vm->cpu.ip = 0x11ADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11AEu; break;
        case 0x11AEu:
            vm->cpu.ip = 0x11AEu;
            st = pr_vm_call_far(vm, 0x11B3u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11B3u:
            vm->cpu.ip = 0x11B3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x11B6u; break;
        case 0x11B6u:
            vm->cpu.ip = 0x11B6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11B7u; break;
        case 0x11B7u:
            vm->cpu.ip = 0x11B7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11B8u; break;
        case 0x11B8u:
            vm->cpu.ip = 0x11B8u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x11BBu; break;
        case 0x11BBu:
            vm->cpu.ip = 0x11BBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11BCu; break;
        case 0x11BCu:
            vm->cpu.ip = 0x11BCu;
            st = pr_vm_call_far(vm, 0x11C1u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11C1u:
            vm->cpu.ip = 0x11C1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEADu));
            pc = 0x11C5u; break;
        case 0x11C5u:
            vm->cpu.ip = 0x11C5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11C6u; break;
        case 0x11C6u:
            vm->cpu.ip = 0x11C6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11C7u; break;
        case 0x11C7u:
            vm->cpu.ip = 0x11C7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x11CAu; break;
        case 0x11CAu:
            vm->cpu.ip = 0x11CAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11CBu; break;
        case 0x11CBu:
            vm->cpu.ip = 0x11CBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11CCu; break;
        case 0x11CCu:
            vm->cpu.ip = 0x11CCu;
            st = pr_vm_call_far(vm, 0x11D1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11D1u:
            vm->cpu.ip = 0x11D1u;
            vm->cpu.di = (uint16_t)(0x10F1u);
            pc = 0x11D4u; break;
        case 0x11D4u:
            vm->cpu.ip = 0x11D4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11D5u; break;
        case 0x11D5u:
            vm->cpu.ip = 0x11D5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11D6u; break;
        case 0x11D6u:
            vm->cpu.ip = 0x11D6u;
            st = pr_vm_call_far(vm, 0x11DBu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11DBu:
            vm->cpu.ip = 0x11DBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x11DEu; break;
        case 0x11DEu:
            vm->cpu.ip = 0x11DEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11DFu; break;
        case 0x11DFu:
            vm->cpu.ip = 0x11DFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11E0u; break;
        case 0x11E0u:
            vm->cpu.ip = 0x11E0u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x11E3u; break;
        case 0x11E3u:
            vm->cpu.ip = 0x11E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11E4u; break;
        case 0x11E4u:
            vm->cpu.ip = 0x11E4u;
            st = pr_vm_call_far(vm, 0x11E9u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11E9u:
            vm->cpu.ip = 0x11E9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAEu));
            pc = 0x11ECu; break;
        case 0x11ECu:
            vm->cpu.ip = 0x11ECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11EDu; break;
        case 0x11EDu:
            vm->cpu.ip = 0x11EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11EEu; break;
        case 0x11EEu:
            vm->cpu.ip = 0x11EEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x11F1u; break;
        case 0x11F1u:
            vm->cpu.ip = 0x11F1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11F2u; break;
        case 0x11F2u:
            vm->cpu.ip = 0x11F2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11F3u; break;
        case 0x11F3u:
            vm->cpu.ip = 0x11F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x11F5u; break;
        case 0x11F5u:
            vm->cpu.ip = 0x11F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11F6u; break;
        case 0x11F6u:
            vm->cpu.ip = 0x11F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x11F8u; break;
        case 0x11F8u:
            vm->cpu.ip = 0x11F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11F9u; break;
        case 0x11F9u:
            vm->cpu.ip = 0x11F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x11FBu; break;
        case 0x11FBu:
            vm->cpu.ip = 0x11FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11FCu; break;
        case 0x11FCu:
            vm->cpu.ip = 0x11FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x11FEu; break;
        case 0x11FEu:
            vm->cpu.ip = 0x11FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11FFu; break;
        case 0x11FFu:
            vm->cpu.ip = 0x11FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1201u; break;
        case 0x1201u:
            vm->cpu.ip = 0x1201u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1202u; break;
        case 0x1202u:
            vm->cpu.ip = 0x1202u;
            vm->cpu.di = (uint16_t)(0x6E31u);
            pc = 0x1205u; break;
        case 0x1205u:
            vm->cpu.ip = 0x1205u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1206u; break;
        case 0x1206u:
            vm->cpu.ip = 0x1206u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1207u; break;
        case 0x1207u:
            vm->cpu.ip = 0x1207u;
            st = pr_vm_call_far(vm, 0x120Cu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x120Cu:
            vm->cpu.ip = 0x120Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFADu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x120Fu; break;
        case 0x120Fu:
            vm->cpu.ip = 0x120Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFADu))));
            pc = 0x1212u; break;
        case 0x1212u:
            vm->cpu.ip = 0x1212u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x1214u; break;
        case 0x1214u:
            vm->cpu.ip = 0x1214u;
            pc = pr_cc_ne(&vm->cpu) ? 0x121Cu : 0x1216u; break;
        case 0x1216u:
            vm->cpu.ip = 0x1216u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x121Au; break;
        case 0x121Au:
            vm->cpu.ip = 0x121Au;
            pc = 0x1224u; break;
        case 0x121Cu:
            vm->cpu.ip = 0x121Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x46u);
            pc = 0x121Eu; break;
        case 0x121Eu:
            vm->cpu.ip = 0x121Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1224u : 0x1220u; break;
        case 0x1220u:
            vm->cpu.ip = 0x1220u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49E2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1224u; break;
        case 0x1224u:
            vm->cpu.ip = 0x1224u;
            pc = 0x1101u; break;
        case 0x1227u:
            vm->cpu.ip = 0x1227u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1229u; break;
        case 0x1229u:
            vm->cpu.ip = 0x1229u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x122Au; break;
        case 0x122Au:
            vm->cpu.ip = 0x122Au;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_10f6(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x002Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_002f_10f6(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
