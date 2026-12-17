#include "poolrad/batch16b_vm.h"

/* OVL_006A_0FBC: canonical_seg=0x006A entry=0x0FBC reachable_end=0x13D1 (1045 code B, 1077 bound B) */
pr_vm_status pr_vm_body_ovl_006a_0fbc(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0FBCu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0FBCu:
            vm->cpu.ip = 0x0FBCu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0FBDu; break;
        case 0x0FBDu:
            vm->cpu.ip = 0x0FBDu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0FBFu; break;
        case 0x0FBFu:
            vm->cpu.ip = 0x0FBFu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0244u));
            pc = 0x0FC3u; break;
        case 0x0FC3u:
            vm->cpu.ip = 0x0FC3u;
            vm->cpu.ax = (uint16_t)(0x002Eu);
            pc = 0x0FC6u; break;
        case 0x0FC6u:
            vm->cpu.ip = 0x0FC6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FC7u; break;
        case 0x0FC7u:
            vm->cpu.ip = 0x0FC7u;
            st = pr_vm_call_far(vm, 0x0FCCu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FCCu:
            vm->cpu.ip = 0x0FCCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0FCFu; break;
        case 0x0FCFu:
            vm->cpu.ip = 0x0FCFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0FD2u; break;
        case 0x0FD2u:
            vm->cpu.ip = 0x0FD2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0FD5u; break;
        case 0x0FD5u:
            vm->cpu.ip = 0x0FD5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0FD8u; break;
        case 0x0FD8u:
            vm->cpu.ip = 0x0FD8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0FDBu; break;
        case 0x0FDBu:
            vm->cpu.ip = 0x0FDBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x0FDEu; break;
        case 0x0FDEu:
            vm->cpu.ip = 0x0FDEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0FE1u; break;
        case 0x0FE1u:
            vm->cpu.ip = 0x0FE1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0029u), (uint8_t)(0x00u));
            pc = 0x0FE6u; break;
        case 0x0FE6u:
            vm->cpu.ip = 0x0FE6u;
            vm->cpu.di = (uint16_t)(0x0EBEu);
            pc = 0x0FE9u; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FEAu; break;
        case 0x0FEAu:
            vm->cpu.ip = 0x0FEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FEBu; break;
        case 0x0FEBu:
            vm->cpu.ip = 0x0FEBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0FEEu; break;
        case 0x0FEEu:
            vm->cpu.ip = 0x0FEEu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0FEFu; break;
        case 0x0FEFu:
            vm->cpu.ip = 0x0FEFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FF0u; break;
        case 0x0FF0u:
            vm->cpu.ip = 0x0FF0u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x0FF3u; break;
        case 0x0FF3u:
            vm->cpu.ip = 0x0FF3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FF4u; break;
        case 0x0FF4u:
            vm->cpu.ip = 0x0FF4u;
            st = pr_vm_call_far(vm, 0x0FF9u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x0FFCu; break;
        case 0x0FFCu:
            vm->cpu.ip = 0x0FFCu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0FFEu; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1002u; break;
        case 0x1002u:
            vm->cpu.ip = 0x1002u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x1006u; break;
        case 0x1006u:
            vm->cpu.ip = 0x1006u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1009u; break;
        case 0x1009u:
            vm->cpu.ip = 0x1009u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x100Du; break;
        case 0x100Du:
            vm->cpu.ip = 0x100Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1010u; break;
        case 0x1010u:
            vm->cpu.ip = 0x1010u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x1013u; break;
        case 0x1013u:
            vm->cpu.ip = 0x1013u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1016u; break;
        case 0x1016u:
            vm->cpu.ip = 0x1016u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x1019u; break;
        case 0x1019u:
            vm->cpu.ip = 0x1019u;
            pc = pr_cc_ne(&vm->cpu) ? 0x101Eu : 0x101Bu; break;
        case 0x101Bu:
            vm->cpu.ip = 0x101Bu;
            pc = 0x133Cu; break;
        case 0x101Eu:
            vm->cpu.ip = 0x101Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x00u));
            pc = 0x1022u; break;
        case 0x1022u:
            vm->cpu.ip = 0x1022u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1024u; break;
        case 0x1024u:
            vm->cpu.ip = 0x1024u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1025u; break;
        case 0x1025u:
            vm->cpu.ip = 0x1025u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1028u; break;
        case 0x1028u:
            vm->cpu.ip = 0x1028u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1029u; break;
        case 0x1029u:
            vm->cpu.ip = 0x1029u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x102Au; break;
        case 0x102Au:
            vm->cpu.ip = 0x102Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x102Bu; break;
        case 0x102Bu:
            vm->cpu.ip = 0x102Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x102Cu; break;
        case 0x102Cu:
            vm->cpu.ip = 0x102Cu;
            st = pr_vm_call_near(vm, 0x102Fu, 0x0E37u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x102Fu:
            vm->cpu.ip = 0x102Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1032u; break;
        case 0x1032u:
            vm->cpu.ip = 0x1032u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x1036u; break;
        case 0x1036u:
            vm->cpu.ip = 0x1036u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x103Bu; break;
        case 0x103Bu:
            vm->cpu.ip = 0x103Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x103Eu; break;
        case 0x103Eu:
            vm->cpu.ip = 0x103Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1041u; break;
        case 0x1041u:
            vm->cpu.ip = 0x1041u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1044u; break;
        case 0x1044u:
            vm->cpu.ip = 0x1044u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1047u; break;
        case 0x1047u:
            vm->cpu.ip = 0x1047u;
            pc = pr_cc_ne(&vm->cpu) ? 0x104Cu : 0x1049u; break;
        case 0x1049u:
            vm->cpu.ip = 0x1049u;
            pc = 0x12F2u; break;
        case 0x104Cu:
            vm->cpu.ip = 0x104Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x01u));
            pc = 0x1050u; break;
        case 0x1050u:
            vm->cpu.ip = 0x1050u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1053u; break;
        case 0x1053u:
            vm->cpu.ip = 0x1053u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1056u; break;
        case 0x1056u:
            vm->cpu.ip = 0x1056u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1059u; break;
        case 0x1059u:
            vm->cpu.ip = 0x1059u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x105Cu; break;
        case 0x105Cu:
            vm->cpu.ip = 0x105Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x105Eu; break;
        case 0x105Eu:
            vm->cpu.ip = 0x105Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x1060u; break;
        case 0x1060u:
            vm->cpu.ip = 0x1060u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1062u; break;
        case 0x1062u:
            vm->cpu.ip = 0x1062u;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x1064u; break;
        case 0x1064u:
            vm->cpu.ip = 0x1064u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x1066u; break;
        case 0x1066u:
            vm->cpu.ip = 0x1066u;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x1068u; break;
        case 0x1068u:
            vm->cpu.ip = 0x1068u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x106Au; break;
        case 0x106Au:
            vm->cpu.ip = 0x106Au;
            pc = pr_cc_b(&vm->cpu) ? 0x1070u : 0x106Cu; break;
        case 0x106Cu:
            vm->cpu.ip = 0x106Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Eu);
            pc = 0x106Eu; break;
        case 0x106Eu:
            vm->cpu.ip = 0x106Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x10BAu : 0x1070u; break;
        case 0x1070u:
            vm->cpu.ip = 0x1070u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x1072u; break;
        case 0x1072u:
            vm->cpu.ip = 0x1072u;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x1074u; break;
        case 0x1074u:
            vm->cpu.ip = 0x1074u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x11u);
            pc = 0x1076u; break;
        case 0x1076u:
            vm->cpu.ip = 0x1076u;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x1078u; break;
        case 0x1078u:
            vm->cpu.ip = 0x1078u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x13u);
            pc = 0x107Au; break;
        case 0x107Au:
            vm->cpu.ip = 0x107Au;
            pc = pr_cc_b(&vm->cpu) ? 0x1080u : 0x107Cu; break;
        case 0x107Cu:
            vm->cpu.ip = 0x107Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x107Eu; break;
        case 0x107Eu:
            vm->cpu.ip = 0x107Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x10BAu : 0x1080u; break;
        case 0x1080u:
            vm->cpu.ip = 0x1080u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Cu);
            pc = 0x1082u; break;
        case 0x1082u:
            vm->cpu.ip = 0x1082u;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x1084u; break;
        case 0x1084u:
            vm->cpu.ip = 0x1084u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Du);
            pc = 0x1086u; break;
        case 0x1086u:
            vm->cpu.ip = 0x1086u;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x1088u; break;
        case 0x1088u:
            vm->cpu.ip = 0x1088u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x20u);
            pc = 0x108Au; break;
        case 0x108Au:
            vm->cpu.ip = 0x108Au;
            pc = pr_cc_b(&vm->cpu) ? 0x1090u : 0x108Cu; break;
        case 0x108Cu:
            vm->cpu.ip = 0x108Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x22u);
            pc = 0x108Eu; break;
        case 0x108Eu:
            vm->cpu.ip = 0x108Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x10BAu : 0x1090u; break;
        case 0x1090u:
            vm->cpu.ip = 0x1090u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x24u);
            pc = 0x1092u; break;
        case 0x1092u:
            vm->cpu.ip = 0x1092u;
            pc = pr_cc_b(&vm->cpu) ? 0x1098u : 0x1094u; break;
        case 0x1094u:
            vm->cpu.ip = 0x1094u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x27u);
            pc = 0x1096u; break;
        case 0x1096u:
            vm->cpu.ip = 0x1096u;
            pc = pr_cc_be(&vm->cpu) ? 0x10BAu : 0x1098u; break;
        case 0x1098u:
            vm->cpu.ip = 0x1098u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x29u);
            pc = 0x109Au; break;
        case 0x109Au:
            vm->cpu.ip = 0x109Au;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x109Cu; break;
        case 0x109Cu:
            vm->cpu.ip = 0x109Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Au);
            pc = 0x109Eu; break;
        case 0x109Eu:
            vm->cpu.ip = 0x109Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x10A0u; break;
        case 0x10A0u:
            vm->cpu.ip = 0x10A0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Du);
            pc = 0x10A2u; break;
        case 0x10A2u:
            vm->cpu.ip = 0x10A2u;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x10A4u; break;
        case 0x10A4u:
            vm->cpu.ip = 0x10A4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Eu);
            pc = 0x10A6u; break;
        case 0x10A6u:
            vm->cpu.ip = 0x10A6u;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x10A8u; break;
        case 0x10A8u:
            vm->cpu.ip = 0x10A8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x31u);
            pc = 0x10AAu; break;
        case 0x10AAu:
            vm->cpu.ip = 0x10AAu;
            pc = pr_cc_e(&vm->cpu) ? 0x10BAu : 0x10ACu; break;
        case 0x10ACu:
            vm->cpu.ip = 0x10ACu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x33u);
            pc = 0x10AEu; break;
        case 0x10AEu:
            vm->cpu.ip = 0x10AEu;
            pc = pr_cc_ae(&vm->cpu) ? 0x10B3u : 0x10B0u; break;
        case 0x10B0u:
            vm->cpu.ip = 0x10B0u;
            pc = 0x1148u; break;
        case 0x10B3u:
            vm->cpu.ip = 0x10B3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x35u);
            pc = 0x10B5u; break;
        case 0x10B5u:
            vm->cpu.ip = 0x10B5u;
            pc = pr_cc_be(&vm->cpu) ? 0x10BAu : 0x10B7u; break;
        case 0x10B7u:
            vm->cpu.ip = 0x10B7u;
            pc = 0x1148u; break;
        case 0x10BAu:
            vm->cpu.ip = 0x10BAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(0x01u));
            pc = 0x10BEu; break;
        case 0x10BEu:
            vm->cpu.ip = 0x10BEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(0x00u));
            pc = 0x10C2u; break;
        case 0x10C2u:
            vm->cpu.ip = 0x10C2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x38u); }
            pc = 0x10C6u; break;
        case 0x10C6u:
            vm->cpu.ip = 0x10C6u;
            pc = pr_cc_a(&vm->cpu) ? 0x110Du : 0x10C8u; break;
        case 0x10C8u:
            vm->cpu.ip = 0x10C8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x10CCu; break;
        case 0x10CCu:
            vm->cpu.ip = 0x10CCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x110Du : 0x10CEu; break;
        case 0x10CEu:
            vm->cpu.ip = 0x10CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x10D1u; break;
        case 0x10D1u:
            vm->cpu.ip = 0x10D1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x10D3u; break;
        case 0x10D3u:
            vm->cpu.ip = 0x10D3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x10D5u; break;
        case 0x10D5u:
            vm->cpu.ip = 0x10D5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x10D7u; break;
        case 0x10D7u:
            vm->cpu.ip = 0x10D7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x10D9u; break;
        case 0x10D9u:
            vm->cpu.ip = 0x10D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3204u))));
            pc = 0x10DDu; break;
        case 0x10DDu:
            vm->cpu.ip = 0x10DDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x10E0u; break;
        case 0x10E0u:
            vm->cpu.ip = 0x10E0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1108u : 0x10E2u; break;
        case 0x10E2u:
            vm->cpu.ip = 0x10E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x10E5u; break;
        case 0x10E5u:
            vm->cpu.ip = 0x10E5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x10E7u; break;
        case 0x10E7u:
            vm->cpu.ip = 0x10E7u;
            vm->cpu.dx = (uint16_t)(0x0029u);
            pc = 0x10EAu; break;
        case 0x10EAu:
            vm->cpu.ip = 0x10EAu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x10ECu; break;
        case 0x10ECu:
            vm->cpu.ip = 0x10ECu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x10EEu; break;
        case 0x10EEu:
            vm->cpu.ip = 0x10EEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x28E9u));
            pc = 0x10F2u; break;
        case 0x10F2u:
            vm->cpu.ip = 0x10F2u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x10F3u; break;
        case 0x10F3u:
            vm->cpu.ip = 0x10F3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10F4u; break;
        case 0x10F4u:
            vm->cpu.ip = 0x10F4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x10F7u; break;
        case 0x10F7u:
            vm->cpu.ip = 0x10F7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10F9u; break;
        case 0x10F9u:
            vm->cpu.ip = 0x10F9u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x10FCu; break;
        case 0x10FCu:
            vm->cpu.ip = 0x10FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10FDu; break;
        case 0x10FDu:
            vm->cpu.ip = 0x10FDu;
            st = pr_vm_call_far(vm, 0x1102u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1102u:
            vm->cpu.ip = 0x1102u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(0x01u));
            pc = 0x1106u; break;
        case 0x1106u:
            vm->cpu.ip = 0x1106u;
            pc = 0x110Bu; break;
        case 0x1108u:
            vm->cpu.ip = 0x1108u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x110Bu; break;
        case 0x110Bu:
            vm->cpu.ip = 0x110Bu;
            pc = 0x10C2u; break;
        case 0x110Du:
            vm->cpu.ip = 0x110Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1111u; break;
        case 0x1111u:
            vm->cpu.ip = 0x1111u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1145u : 0x1113u; break;
        case 0x1113u:
            vm->cpu.ip = 0x1113u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDBDu));
            pc = 0x1117u; break;
        case 0x1117u:
            vm->cpu.ip = 0x1117u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1118u; break;
        case 0x1118u:
            vm->cpu.ip = 0x1118u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1119u; break;
        case 0x1119u:
            vm->cpu.ip = 0x1119u;
            vm->cpu.di = (uint16_t)(0x0EC0u);
            pc = 0x111Cu; break;
        case 0x111Cu:
            vm->cpu.ip = 0x111Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x111Du; break;
        case 0x111Du:
            vm->cpu.ip = 0x111Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x111Eu; break;
        case 0x111Eu:
            vm->cpu.ip = 0x111Eu;
            st = pr_vm_call_far(vm, 0x1123u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1123u:
            vm->cpu.ip = 0x1123u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBDu));
            pc = 0x1127u; break;
        case 0x1127u:
            vm->cpu.ip = 0x1127u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1128u; break;
        case 0x1128u:
            vm->cpu.ip = 0x1128u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1129u; break;
        case 0x1129u:
            vm->cpu.ip = 0x1129u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu))));
            pc = 0x112Cu; break;
        case 0x112Cu:
            vm->cpu.ip = 0x112Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x112Du; break;
        case 0x112Du:
            vm->cpu.ip = 0x112Du;
            st = pr_vm_call_far(vm, 0x1132u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1132u:
            vm->cpu.ip = 0x1132u;
            st = pr_vm_call_far(vm, 0x1137u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1137u:
            vm->cpu.ip = 0x1137u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x113Au; break;
        case 0x113Au:
            vm->cpu.ip = 0x113Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x113Bu; break;
        case 0x113Bu:
            vm->cpu.ip = 0x113Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x113Cu; break;
        case 0x113Cu:
            vm->cpu.ip = 0x113Cu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x113Fu; break;
        case 0x113Fu:
            vm->cpu.ip = 0x113Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1140u; break;
        case 0x1140u:
            vm->cpu.ip = 0x1140u;
            st = pr_vm_call_far(vm, 0x1145u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1145u:
            vm->cpu.ip = 0x1145u;
            pc = 0x12B3u; break;
        case 0x1148u:
            vm->cpu.ip = 0x1148u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x114Au; break;
        case 0x114Au:
            vm->cpu.ip = 0x114Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1162u : 0x114Cu; break;
        case 0x114Cu:
            vm->cpu.ip = 0x114Cu;
            vm->cpu.di = (uint16_t)(0x0EC8u);
            pc = 0x114Fu; break;
        case 0x114Fu:
            vm->cpu.ip = 0x114Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1150u; break;
        case 0x1150u:
            vm->cpu.ip = 0x1150u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1151u; break;
        case 0x1151u:
            vm->cpu.ip = 0x1151u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x1154u; break;
        case 0x1154u:
            vm->cpu.ip = 0x1154u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1155u; break;
        case 0x1155u:
            vm->cpu.ip = 0x1155u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1156u; break;
        case 0x1156u:
            vm->cpu.ip = 0x1156u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1159u; break;
        case 0x1159u:
            vm->cpu.ip = 0x1159u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x115Au; break;
        case 0x115Au:
            vm->cpu.ip = 0x115Au;
            st = pr_vm_call_far(vm, 0x115Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x115Fu:
            vm->cpu.ip = 0x115Fu;
            pc = 0x12B3u; break;
        case 0x1162u:
            vm->cpu.ip = 0x1162u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x1164u; break;
        case 0x1164u:
            vm->cpu.ip = 0x1164u;
            pc = pr_cc_ne(&vm->cpu) ? 0x117Cu : 0x1166u; break;
        case 0x1166u:
            vm->cpu.ip = 0x1166u;
            vm->cpu.di = (uint16_t)(0x0EE9u);
            pc = 0x1169u; break;
        case 0x1169u:
            vm->cpu.ip = 0x1169u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x116Au; break;
        case 0x116Au:
            vm->cpu.ip = 0x116Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x116Bu; break;
        case 0x116Bu:
            vm->cpu.ip = 0x116Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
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
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1173u; break;
        case 0x1173u:
            vm->cpu.ip = 0x1173u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1174u; break;
        case 0x1174u:
            vm->cpu.ip = 0x1174u;
            st = pr_vm_call_far(vm, 0x1179u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1179u:
            vm->cpu.ip = 0x1179u;
            pc = 0x12B3u; break;
        case 0x117Cu:
            vm->cpu.ip = 0x117Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Bu);
            pc = 0x117Eu; break;
        case 0x117Eu:
            vm->cpu.ip = 0x117Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1196u : 0x1180u; break;
        case 0x1180u:
            vm->cpu.ip = 0x1180u;
            vm->cpu.di = (uint16_t)(0x0F0Fu);
            pc = 0x1183u; break;
        case 0x1183u:
            vm->cpu.ip = 0x1183u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1184u; break;
        case 0x1184u:
            vm->cpu.ip = 0x1184u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1185u; break;
        case 0x1185u:
            vm->cpu.ip = 0x1185u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x1188u; break;
        case 0x1188u:
            vm->cpu.ip = 0x1188u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1189u; break;
        case 0x1189u:
            vm->cpu.ip = 0x1189u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x118Au; break;
        case 0x118Au:
            vm->cpu.ip = 0x118Au;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x118Du; break;
        case 0x118Du:
            vm->cpu.ip = 0x118Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x118Eu; break;
        case 0x118Eu:
            vm->cpu.ip = 0x118Eu;
            st = pr_vm_call_far(vm, 0x1193u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1193u:
            vm->cpu.ip = 0x1193u;
            pc = 0x12B3u; break;
        case 0x1196u:
            vm->cpu.ip = 0x1196u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Fu);
            pc = 0x1198u; break;
        case 0x1198u:
            vm->cpu.ip = 0x1198u;
            pc = pr_cc_ne(&vm->cpu) ? 0x11B0u : 0x119Au; break;
        case 0x119Au:
            vm->cpu.ip = 0x119Au;
            vm->cpu.di = (uint16_t)(0x0F1Cu);
            pc = 0x119Du; break;
        case 0x119Du:
            vm->cpu.ip = 0x119Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x119Eu; break;
        case 0x119Eu:
            vm->cpu.ip = 0x119Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x119Fu; break;
        case 0x119Fu:
            vm->cpu.ip = 0x119Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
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
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x11A7u; break;
        case 0x11A7u:
            vm->cpu.ip = 0x11A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11A8u; break;
        case 0x11A8u:
            vm->cpu.ip = 0x11A8u;
            st = pr_vm_call_far(vm, 0x11ADu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11ADu:
            vm->cpu.ip = 0x11ADu;
            pc = 0x12B3u; break;
        case 0x11B0u:
            vm->cpu.ip = 0x11B0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x23u);
            pc = 0x11B2u; break;
        case 0x11B2u:
            vm->cpu.ip = 0x11B2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x11CAu : 0x11B4u; break;
        case 0x11B4u:
            vm->cpu.ip = 0x11B4u;
            vm->cpu.di = (uint16_t)(0x0F25u);
            pc = 0x11B7u; break;
        case 0x11B7u:
            vm->cpu.ip = 0x11B7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11B8u; break;
        case 0x11B8u:
            vm->cpu.ip = 0x11B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11B9u; break;
        case 0x11B9u:
            vm->cpu.ip = 0x11B9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x11BCu; break;
        case 0x11BCu:
            vm->cpu.ip = 0x11BCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11BDu; break;
        case 0x11BDu:
            vm->cpu.ip = 0x11BDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11BEu; break;
        case 0x11BEu:
            vm->cpu.ip = 0x11BEu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x11C1u; break;
        case 0x11C1u:
            vm->cpu.ip = 0x11C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11C2u; break;
        case 0x11C2u:
            vm->cpu.ip = 0x11C2u;
            st = pr_vm_call_far(vm, 0x11C7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11C7u:
            vm->cpu.ip = 0x11C7u;
            pc = 0x12B3u; break;
        case 0x11CAu:
            vm->cpu.ip = 0x11CAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Cu);
            pc = 0x11CCu; break;
        case 0x11CCu:
            vm->cpu.ip = 0x11CCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x11E4u : 0x11CEu; break;
        case 0x11CEu:
            vm->cpu.ip = 0x11CEu;
            vm->cpu.di = (uint16_t)(0x0F2Cu);
            pc = 0x11D1u; break;
        case 0x11D1u:
            vm->cpu.ip = 0x11D1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11D2u; break;
        case 0x11D2u:
            vm->cpu.ip = 0x11D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11D3u; break;
        case 0x11D3u:
            vm->cpu.ip = 0x11D3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x11D6u; break;
        case 0x11D6u:
            vm->cpu.ip = 0x11D6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11D7u; break;
        case 0x11D7u:
            vm->cpu.ip = 0x11D7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11D8u; break;
        case 0x11D8u:
            vm->cpu.ip = 0x11D8u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x11DBu; break;
        case 0x11DBu:
            vm->cpu.ip = 0x11DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11DCu; break;
        case 0x11DCu:
            vm->cpu.ip = 0x11DCu;
            st = pr_vm_call_far(vm, 0x11E1u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11E1u:
            vm->cpu.ip = 0x11E1u;
            pc = 0x12B3u; break;
        case 0x11E4u:
            vm->cpu.ip = 0x11E4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x11E6u; break;
        case 0x11E6u:
            vm->cpu.ip = 0x11E6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x11FEu : 0x11E8u; break;
        case 0x11E8u:
            vm->cpu.ip = 0x11E8u;
            vm->cpu.di = (uint16_t)(0x0F3Au);
            pc = 0x11EBu; break;
        case 0x11EBu:
            vm->cpu.ip = 0x11EBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11ECu; break;
        case 0x11ECu:
            vm->cpu.ip = 0x11ECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11EDu; break;
        case 0x11EDu:
            vm->cpu.ip = 0x11EDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x11F0u; break;
        case 0x11F0u:
            vm->cpu.ip = 0x11F0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11F1u; break;
        case 0x11F1u:
            vm->cpu.ip = 0x11F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11F2u; break;
        case 0x11F2u:
            vm->cpu.ip = 0x11F2u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x11F5u; break;
        case 0x11F5u:
            vm->cpu.ip = 0x11F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11F6u; break;
        case 0x11F6u:
            vm->cpu.ip = 0x11F6u;
            st = pr_vm_call_far(vm, 0x11FBu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11FBu:
            vm->cpu.ip = 0x11FBu;
            pc = 0x12B3u; break;
        case 0x11FEu:
            vm->cpu.ip = 0x11FEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x36u);
            pc = 0x1200u; break;
        case 0x1200u:
            vm->cpu.ip = 0x1200u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1218u : 0x1202u; break;
        case 0x1202u:
            vm->cpu.ip = 0x1202u;
            vm->cpu.di = (uint16_t)(0x0F50u);
            pc = 0x1205u; break;
        case 0x1205u:
            vm->cpu.ip = 0x1205u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1206u; break;
        case 0x1206u:
            vm->cpu.ip = 0x1206u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1207u; break;
        case 0x1207u:
            vm->cpu.ip = 0x1207u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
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
            vm->cpu.ax = (uint16_t)(0x0028u);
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
            pc = 0x12B3u; break;
        case 0x1218u:
            vm->cpu.ip = 0x1218u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x37u);
            pc = 0x121Au; break;
        case 0x121Au:
            vm->cpu.ip = 0x121Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1232u : 0x121Cu; break;
        case 0x121Cu:
            vm->cpu.ip = 0x121Cu;
            vm->cpu.di = (uint16_t)(0x0F59u);
            pc = 0x121Fu; break;
        case 0x121Fu:
            vm->cpu.ip = 0x121Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1220u; break;
        case 0x1220u:
            vm->cpu.ip = 0x1220u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1221u; break;
        case 0x1221u:
            vm->cpu.ip = 0x1221u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x1224u; break;
        case 0x1224u:
            vm->cpu.ip = 0x1224u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1225u; break;
        case 0x1225u:
            vm->cpu.ip = 0x1225u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1226u; break;
        case 0x1226u:
            vm->cpu.ip = 0x1226u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1229u; break;
        case 0x1229u:
            vm->cpu.ip = 0x1229u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x122Au; break;
        case 0x122Au:
            vm->cpu.ip = 0x122Au;
            st = pr_vm_call_far(vm, 0x122Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x122Fu:
            vm->cpu.ip = 0x122Fu;
            pc = 0x12B3u; break;
        case 0x1232u:
            vm->cpu.ip = 0x1232u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Bu);
            pc = 0x1234u; break;
        case 0x1234u:
            vm->cpu.ip = 0x1234u;
            pc = pr_cc_ne(&vm->cpu) ? 0x124Bu : 0x1236u; break;
        case 0x1236u:
            vm->cpu.ip = 0x1236u;
            vm->cpu.di = (uint16_t)(0x0F62u);
            pc = 0x1239u; break;
        case 0x1239u:
            vm->cpu.ip = 0x1239u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x123Au; break;
        case 0x123Au:
            vm->cpu.ip = 0x123Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x123Bu; break;
        case 0x123Bu:
            vm->cpu.ip = 0x123Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x123Eu; break;
        case 0x123Eu:
            vm->cpu.ip = 0x123Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x123Fu; break;
        case 0x123Fu:
            vm->cpu.ip = 0x123Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1240u; break;
        case 0x1240u:
            vm->cpu.ip = 0x1240u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1243u; break;
        case 0x1243u:
            vm->cpu.ip = 0x1243u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1244u; break;
        case 0x1244u:
            vm->cpu.ip = 0x1244u;
            st = pr_vm_call_far(vm, 0x1249u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1249u:
            vm->cpu.ip = 0x1249u;
            pc = 0x12B3u; break;
        case 0x124Bu:
            vm->cpu.ip = 0x124Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x3Du);
            pc = 0x124Du; break;
        case 0x124Du:
            vm->cpu.ip = 0x124Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1264u : 0x124Fu; break;
        case 0x124Fu:
            vm->cpu.ip = 0x124Fu;
            vm->cpu.di = (uint16_t)(0x0F6Fu);
            pc = 0x1252u; break;
        case 0x1252u:
            vm->cpu.ip = 0x1252u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1253u; break;
        case 0x1253u:
            vm->cpu.ip = 0x1253u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1254u; break;
        case 0x1254u:
            vm->cpu.ip = 0x1254u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x1257u; break;
        case 0x1257u:
            vm->cpu.ip = 0x1257u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1258u; break;
        case 0x1258u:
            vm->cpu.ip = 0x1258u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1259u; break;
        case 0x1259u:
            vm->cpu.ip = 0x1259u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x125Cu; break;
        case 0x125Cu:
            vm->cpu.ip = 0x125Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x125Du; break;
        case 0x125Du:
            vm->cpu.ip = 0x125Du;
            st = pr_vm_call_far(vm, 0x1262u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1262u:
            vm->cpu.ip = 0x1262u;
            pc = 0x12B3u; break;
        case 0x1264u:
            vm->cpu.ip = 0x1264u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x1266u; break;
        case 0x1266u:
            vm->cpu.ip = 0x1266u;
            pc = pr_cc_ne(&vm->cpu) ? 0x127Du : 0x1268u; break;
        case 0x1268u:
            vm->cpu.ip = 0x1268u;
            vm->cpu.di = (uint16_t)(0x0F7Fu);
            pc = 0x126Bu; break;
        case 0x126Bu:
            vm->cpu.ip = 0x126Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x126Cu; break;
        case 0x126Cu:
            vm->cpu.ip = 0x126Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x126Du; break;
        case 0x126Du:
            vm->cpu.ip = 0x126Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x1270u; break;
        case 0x1270u:
            vm->cpu.ip = 0x1270u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1271u; break;
        case 0x1271u:
            vm->cpu.ip = 0x1271u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1272u; break;
        case 0x1272u:
            vm->cpu.ip = 0x1272u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1275u; break;
        case 0x1275u:
            vm->cpu.ip = 0x1275u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1276u; break;
        case 0x1276u:
            vm->cpu.ip = 0x1276u;
            st = pr_vm_call_far(vm, 0x127Bu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x127Bu:
            vm->cpu.ip = 0x127Bu;
            pc = 0x12B3u; break;
        case 0x127Du:
            vm->cpu.ip = 0x127Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x48u);
            pc = 0x127Fu; break;
        case 0x127Fu:
            vm->cpu.ip = 0x127Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1296u : 0x1281u; break;
        case 0x1281u:
            vm->cpu.ip = 0x1281u;
            vm->cpu.di = (uint16_t)(0x0F89u);
            pc = 0x1284u; break;
        case 0x1284u:
            vm->cpu.ip = 0x1284u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1285u; break;
        case 0x1285u:
            vm->cpu.ip = 0x1285u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1286u; break;
        case 0x1286u:
            vm->cpu.ip = 0x1286u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x1289u; break;
        case 0x1289u:
            vm->cpu.ip = 0x1289u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x128Au; break;
        case 0x128Au:
            vm->cpu.ip = 0x128Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x128Bu; break;
        case 0x128Bu:
            vm->cpu.ip = 0x128Bu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x128Eu; break;
        case 0x128Eu:
            vm->cpu.ip = 0x128Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x128Fu; break;
        case 0x128Fu:
            vm->cpu.ip = 0x128Fu;
            st = pr_vm_call_far(vm, 0x1294u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1294u:
            vm->cpu.ip = 0x1294u;
            pc = 0x12B3u; break;
        case 0x1296u:
            vm->cpu.ip = 0x1296u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x1298u; break;
        case 0x1298u:
            vm->cpu.ip = 0x1298u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12AFu : 0x129Au; break;
        case 0x129Au:
            vm->cpu.ip = 0x129Au;
            vm->cpu.di = (uint16_t)(0x0F95u);
            pc = 0x129Du; break;
        case 0x129Du:
            vm->cpu.ip = 0x129Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x129Eu; break;
        case 0x129Eu:
            vm->cpu.ip = 0x129Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x129Fu; break;
        case 0x129Fu:
            vm->cpu.ip = 0x129Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x12A2u; break;
        case 0x12A2u:
            vm->cpu.ip = 0x12A2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x12A3u; break;
        case 0x12A3u:
            vm->cpu.ip = 0x12A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x12A4u; break;
        case 0x12A4u:
            vm->cpu.ip = 0x12A4u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x12A7u; break;
        case 0x12A7u:
            vm->cpu.ip = 0x12A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12A8u; break;
        case 0x12A8u:
            vm->cpu.ip = 0x12A8u;
            st = pr_vm_call_far(vm, 0x12ADu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12ADu:
            vm->cpu.ip = 0x12ADu;
            pc = 0x12B3u; break;
        case 0x12AFu:
            vm->cpu.ip = 0x12AFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(0x00u));
            pc = 0x12B3u; break;
        case 0x12B3u:
            vm->cpu.ip = 0x12B3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12B7u; break;
        case 0x12B7u:
            vm->cpu.ip = 0x12B7u;
            pc = pr_cc_e(&vm->cpu) ? 0x12DEu : 0x12B9u; break;
        case 0x12B9u:
            vm->cpu.ip = 0x12B9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x12BCu; break;
        case 0x12BCu:
            vm->cpu.ip = 0x12BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x12BEu; break;
        case 0x12BEu:
            vm->cpu.ip = 0x12BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12BFu; break;
        case 0x12BFu:
            vm->cpu.ip = 0x12BFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBDu));
            pc = 0x12C3u; break;
        case 0x12C3u:
            vm->cpu.ip = 0x12C3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x12C4u; break;
        case 0x12C4u:
            vm->cpu.ip = 0x12C4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x12C5u; break;
        case 0x12C5u:
            vm->cpu.ip = 0x12C5u;
            vm->cpu.di = (uint16_t)(0x0EBEu);
            pc = 0x12C8u; break;
        case 0x12C8u:
            vm->cpu.ip = 0x12C8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x12C9u; break;
        case 0x12C9u:
            vm->cpu.ip = 0x12C9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x12CAu; break;
        case 0x12CAu:
            vm->cpu.ip = 0x12CAu;
            st = pr_vm_call_far(vm, 0x12CFu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12CFu:
            vm->cpu.ip = 0x12CFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC0u));
            pc = 0x12D2u; break;
        case 0x12D2u:
            vm->cpu.ip = 0x12D2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x12D3u; break;
        case 0x12D3u:
            vm->cpu.ip = 0x12D3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x12D4u; break;
        case 0x12D4u:
            vm->cpu.ip = 0x12D4u;
            st = pr_vm_call_far(vm, 0x12D9u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12D9u:
            vm->cpu.ip = 0x12D9u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x12DAu; break;
        case 0x12DAu:
            vm->cpu.ip = 0x12DAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x12DBu; break;
        case 0x12DBu:
            vm->cpu.ip = 0x12DBu;
            st = pr_vm_call_near(vm, 0x12DEu, 0x0E37u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12DEu:
            vm->cpu.ip = 0x12DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x12E1u; break;
        case 0x12E1u:
            vm->cpu.ip = 0x12E1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x12E5u; break;
        case 0x12E5u:
            vm->cpu.ip = 0x12E5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x12E9u; break;
        case 0x12E9u:
            vm->cpu.ip = 0x12E9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x12ECu; break;
        case 0x12ECu:
            vm->cpu.ip = 0x12ECu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x12EFu; break;
        case 0x12EFu:
            vm->cpu.ip = 0x12EFu;
            pc = 0x1041u; break;
        case 0x12F2u:
            vm->cpu.ip = 0x12F2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12F6u; break;
        case 0x12F6u:
            vm->cpu.ip = 0x12F6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x130Fu : 0x12F8u; break;
        case 0x12F8u:
            vm->cpu.ip = 0x12F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x12FAu; break;
        case 0x12FAu:
            vm->cpu.ip = 0x12FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12FBu; break;
        case 0x12FBu:
            vm->cpu.ip = 0x12FBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFA9u));
            pc = 0x12FEu; break;
        case 0x12FEu:
            vm->cpu.ip = 0x12FEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x12FFu; break;
        case 0x12FFu:
            vm->cpu.ip = 0x12FFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1300u; break;
        case 0x1300u:
            vm->cpu.ip = 0x1300u;
            vm->cpu.di = (uint16_t)(0x0F9Fu);
            pc = 0x1303u; break;
        case 0x1303u:
            vm->cpu.ip = 0x1303u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1304u; break;
        case 0x1304u:
            vm->cpu.ip = 0x1304u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1305u; break;
        case 0x1305u:
            vm->cpu.ip = 0x1305u;
            st = pr_vm_call_far(vm, 0x130Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x130Au:
            vm->cpu.ip = 0x130Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x130Bu; break;
        case 0x130Bu:
            vm->cpu.ip = 0x130Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x130Cu; break;
        case 0x130Cu:
            vm->cpu.ip = 0x130Cu;
            st = pr_vm_call_near(vm, 0x130Fu, 0x0E37u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x130Fu:
            vm->cpu.ip = 0x130Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1311u; break;
        case 0x1311u:
            vm->cpu.ip = 0x1311u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1312u; break;
        case 0x1312u:
            vm->cpu.ip = 0x1312u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBBu));
            pc = 0x1315u; break;
        case 0x1315u:
            vm->cpu.ip = 0x1315u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1316u; break;
        case 0x1316u:
            vm->cpu.ip = 0x1316u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1317u; break;
        case 0x1317u:
            vm->cpu.ip = 0x1317u;
            vm->cpu.di = (uint16_t)(0x0EBEu);
            pc = 0x131Au; break;
        case 0x131Au:
            vm->cpu.ip = 0x131Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x131Bu; break;
        case 0x131Bu:
            vm->cpu.ip = 0x131Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x131Cu; break;
        case 0x131Cu:
            vm->cpu.ip = 0x131Cu;
            st = pr_vm_call_far(vm, 0x1321u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1321u:
            vm->cpu.ip = 0x1321u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1322u; break;
        case 0x1322u:
            vm->cpu.ip = 0x1322u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1323u; break;
        case 0x1323u:
            vm->cpu.ip = 0x1323u;
            st = pr_vm_call_near(vm, 0x1326u, 0x0E37u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1326u:
            vm->cpu.ip = 0x1326u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1329u; break;
        case 0x1329u:
            vm->cpu.ip = 0x1329u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x132Eu; break;
        case 0x132Eu:
            vm->cpu.ip = 0x132Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1333u; break;
        case 0x1333u:
            vm->cpu.ip = 0x1333u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1336u; break;
        case 0x1336u:
            vm->cpu.ip = 0x1336u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x1339u; break;
        case 0x1339u:
            vm->cpu.ip = 0x1339u;
            pc = 0x1013u; break;
        case 0x133Cu:
            vm->cpu.ip = 0x133Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x01u));
            pc = 0x1340u; break;
        case 0x1340u:
            vm->cpu.ip = 0x1340u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1342u; break;
        case 0x1342u:
            vm->cpu.ip = 0x1342u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1345u; break;
        case 0x1345u:
            vm->cpu.ip = 0x1345u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1347u; break;
        case 0x1347u:
            vm->cpu.ip = 0x1347u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1348u; break;
        case 0x1348u:
            vm->cpu.ip = 0x1348u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x134Au; break;
        case 0x134Au:
            vm->cpu.ip = 0x134Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x134Bu; break;
        case 0x134Bu:
            vm->cpu.ip = 0x134Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x134Du; break;
        case 0x134Du:
            vm->cpu.ip = 0x134Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x134Eu; break;
        case 0x134Eu:
            vm->cpu.ip = 0x134Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1350u; break;
        case 0x1350u:
            vm->cpu.ip = 0x1350u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1351u; break;
        case 0x1351u:
            vm->cpu.ip = 0x1351u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1353u; break;
        case 0x1353u:
            vm->cpu.ip = 0x1353u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1354u; break;
        case 0x1354u:
            vm->cpu.ip = 0x1354u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1356u; break;
        case 0x1356u:
            vm->cpu.ip = 0x1356u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1357u; break;
        case 0x1357u:
            vm->cpu.ip = 0x1357u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFB5u));
            pc = 0x135Au; break;
        case 0x135Au:
            vm->cpu.ip = 0x135Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x135Bu; break;
        case 0x135Bu:
            vm->cpu.ip = 0x135Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x135Cu; break;
        case 0x135Cu:
            vm->cpu.ip = 0x135Cu;
            vm->cpu.di = (uint16_t)(0x0FB3u);
            pc = 0x135Fu; break;
        case 0x135Fu:
            vm->cpu.ip = 0x135Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1360u; break;
        case 0x1360u:
            vm->cpu.ip = 0x1360u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1361u; break;
        case 0x1361u:
            vm->cpu.ip = 0x1361u;
            st = pr_vm_call_far(vm, 0x1366u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1366u:
            vm->cpu.ip = 0x1366u;
            st = pr_vm_call_far(vm, 0x136Bu, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x136Bu:
            vm->cpu.ip = 0x136Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBCu));
            pc = 0x136Eu; break;
        case 0x136Eu:
            vm->cpu.ip = 0x136Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x136Fu; break;
        case 0x136Fu:
            vm->cpu.ip = 0x136Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1370u; break;
        case 0x1370u:
            vm->cpu.ip = 0x1370u;
            vm->cpu.di = (uint16_t)(0x0FBBu);
            pc = 0x1373u; break;
        case 0x1373u:
            vm->cpu.ip = 0x1373u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1374u; break;
        case 0x1374u:
            vm->cpu.ip = 0x1374u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1375u; break;
        case 0x1375u:
            vm->cpu.ip = 0x1375u;
            st = pr_vm_call_far(vm, 0x137Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x137Au:
            vm->cpu.ip = 0x137Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBBu));
            pc = 0x137Du; break;
        case 0x137Du:
            vm->cpu.ip = 0x137Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x137Eu; break;
        case 0x137Eu:
            vm->cpu.ip = 0x137Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x137Fu; break;
        case 0x137Fu:
            vm->cpu.ip = 0x137Fu;
            vm->cpu.di = (uint16_t)(0x0FBBu);
            pc = 0x1382u; break;
        case 0x1382u:
            vm->cpu.ip = 0x1382u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1383u; break;
        case 0x1383u:
            vm->cpu.ip = 0x1383u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1384u; break;
        case 0x1384u:
            vm->cpu.ip = 0x1384u;
            st = pr_vm_call_far(vm, 0x1389u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1389u:
            vm->cpu.ip = 0x1389u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x138Bu; break;
        case 0x138Bu:
            vm->cpu.ip = 0x138Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x138Cu; break;
        case 0x138Cu:
            vm->cpu.ip = 0x138Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x138Eu; break;
        case 0x138Eu:
            vm->cpu.ip = 0x138Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x138Fu; break;
        case 0x138Fu:
            vm->cpu.ip = 0x138Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1391u; break;
        case 0x1391u:
            vm->cpu.ip = 0x1391u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1392u; break;
        case 0x1392u:
            vm->cpu.ip = 0x1392u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1394u; break;
        case 0x1394u:
            vm->cpu.ip = 0x1394u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1395u; break;
        case 0x1395u:
            vm->cpu.ip = 0x1395u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1397u; break;
        case 0x1397u:
            vm->cpu.ip = 0x1397u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1398u; break;
        case 0x1398u:
            vm->cpu.ip = 0x1398u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x139Au; break;
        case 0x139Au:
            vm->cpu.ip = 0x139Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x139Bu; break;
        case 0x139Bu:
            vm->cpu.ip = 0x139Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x139Du; break;
        case 0x139Du:
            vm->cpu.ip = 0x139Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x139Eu; break;
        case 0x139Eu:
            vm->cpu.ip = 0x139Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x13A1u; break;
        case 0x13A1u:
            vm->cpu.ip = 0x13A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x13A4u; break;
        case 0x13A4u:
            vm->cpu.ip = 0x13A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x13A6u; break;
        case 0x13A6u:
            vm->cpu.ip = 0x13A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13A7u; break;
        case 0x13A7u:
            vm->cpu.ip = 0x13A7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE9u));
            pc = 0x13AAu; break;
        case 0x13AAu:
            vm->cpu.ip = 0x13AAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13ABu; break;
        case 0x13ABu:
            vm->cpu.ip = 0x13ABu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13ACu; break;
        case 0x13ACu:
            vm->cpu.ip = 0x13ACu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFBEu));
            pc = 0x13AFu; break;
        case 0x13AFu:
            vm->cpu.ip = 0x13AFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13B0u; break;
        case 0x13B0u:
            vm->cpu.ip = 0x13B0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13B1u; break;
        case 0x13B1u:
            vm->cpu.ip = 0x13B1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x13B4u; break;
        case 0x13B4u:
            vm->cpu.ip = 0x13B4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13B5u; break;
        case 0x13B5u:
            vm->cpu.ip = 0x13B5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13B6u; break;
        case 0x13B6u:
            vm->cpu.ip = 0x13B6u;
            st = pr_vm_call_far(vm, 0x13BBu, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13BBu:
            vm->cpu.ip = 0x13BBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x13BEu; break;
        case 0x13BEu:
            vm->cpu.ip = 0x13BEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x13C1u; break;
        case 0x13C1u:
            vm->cpu.ip = 0x13C1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13C2u; break;
        case 0x13C2u:
            vm->cpu.ip = 0x13C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13C3u; break;
        case 0x13C3u:
            vm->cpu.ip = 0x13C3u;
            st = pr_vm_call_far(vm, 0x13C8u, 0x03C5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13C8u:
            vm->cpu.ip = 0x13C8u;
            st = pr_vm_call_far(vm, 0x13CDu, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13CDu:
            vm->cpu.ip = 0x13CDu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x13CFu; break;
        case 0x13CFu:
            vm->cpu.ip = 0x13CFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x13D0u; break;
        case 0x13D0u:
            vm->cpu.ip = 0x13D0u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_0fbc(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_0fbc(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
