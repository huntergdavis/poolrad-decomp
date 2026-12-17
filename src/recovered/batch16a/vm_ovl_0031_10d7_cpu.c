#include "poolrad/batch16a_vm.h"

/* OVL_0031_10D7: canonical_seg=0x0031 entry=0x10D7 reachable_end=0x128D (438 code B, 438 bound B) */
pr_vm_status pr_vm_body_ovl_0031_10d7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10D7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10D7u:
            vm->cpu.ip = 0x10D7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x10D8u; break;
        case 0x10D8u:
            vm->cpu.ip = 0x10D8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x10DAu; break;
        case 0x10DAu:
            vm->cpu.ip = 0x10DAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0016u));
            pc = 0x10DDu; break;
        case 0x10DDu:
            vm->cpu.ip = 0x10DDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x10E1u; break;
        case 0x10E1u:
            vm->cpu.ip = 0x10E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x10E4u; break;
        case 0x10E4u:
            vm->cpu.ip = 0x10E4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x10E9u; break;
        case 0x10E9u:
            vm->cpu.ip = 0x10E9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0014u), (uint8_t)(0x00u));
            pc = 0x10EEu; break;
        case 0x10EEu:
            vm->cpu.ip = 0x10EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x10F1u; break;
        case 0x10F1u:
            vm->cpu.ip = 0x10F1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x10F4u; break;
        case 0x10F4u:
            vm->cpu.ip = 0x10F4u;
            st = pr_vm_call_far(vm, 0x10F9u, 0x00B0u, 0x0066u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10F9u:
            vm->cpu.ip = 0x10F9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x10FCu; break;
        case 0x10FCu:
            vm->cpu.ip = 0x10FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1101u; break;
        case 0x1101u:
            vm->cpu.ip = 0x1101u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1106u; break;
        case 0x1106u:
            vm->cpu.ip = 0x1106u;
            pc = pr_cc_e(&vm->cpu) ? 0x1138u : 0x1108u; break;
        case 0x1108u:
            vm->cpu.ip = 0x1108u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x110Bu; break;
        case 0x110Bu:
            vm->cpu.ip = 0x110Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1110u; break;
        case 0x1110u:
            vm->cpu.ip = 0x1110u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0014u), (uint8_t)(0x01u));
            pc = 0x1115u; break;
        case 0x1115u:
            vm->cpu.ip = 0x1115u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1118u; break;
        case 0x1118u:
            vm->cpu.ip = 0x1118u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x111Bu; break;
        case 0x111Bu:
            vm->cpu.ip = 0x111Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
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
            vm->cpu.di = (uint16_t)(0x10BAu);
            pc = 0x1123u; break;
        case 0x1123u:
            vm->cpu.ip = 0x1123u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1124u; break;
        case 0x1124u:
            vm->cpu.ip = 0x1124u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1125u; break;
        case 0x1125u:
            vm->cpu.ip = 0x1125u;
            st = pr_vm_call_far(vm, 0x112Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x112Au:
            vm->cpu.ip = 0x112Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x112Cu; break;
        case 0x112Cu:
            vm->cpu.ip = 0x112Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x112Du; break;
        case 0x112Du:
            vm->cpu.ip = 0x112Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x112Fu; break;
        case 0x112Fu:
            vm->cpu.ip = 0x112Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1130u; break;
        case 0x1130u:
            vm->cpu.ip = 0x1130u;
            st = pr_vm_call_far(vm, 0x1135u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1135u:
            vm->cpu.ip = 0x1135u;
            pc = 0x1284u; break;
        case 0x1138u:
            vm->cpu.ip = 0x1138u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x113Bu; break;
        case 0x113Bu:
            vm->cpu.ip = 0x113Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x1141u; break;
        case 0x1141u:
            vm->cpu.ip = 0x1141u;
            pc = pr_cc_a(&vm->cpu) ? 0x1146u : 0x1143u; break;
        case 0x1143u:
            vm->cpu.ip = 0x1143u;
            pc = 0x1284u; break;
        case 0x1146u:
            vm->cpu.ip = 0x1146u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1149u; break;
        case 0x1149u:
            vm->cpu.ip = 0x1149u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0084u))));
            pc = 0x114Eu; break;
        case 0x114Eu:
            vm->cpu.ip = 0x114Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x1150u; break;
        case 0x1150u:
            vm->cpu.ip = 0x1150u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1152u; break;
        case 0x1152u:
            vm->cpu.ip = 0x1152u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1154u; break;
        case 0x1154u:
            vm->cpu.ip = 0x1154u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6825u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1157u; break;
        case 0x1157u:
            vm->cpu.ip = 0x1157u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6825u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x66u); }
            pc = 0x115Cu; break;
        case 0x115Cu:
            vm->cpu.ip = 0x115Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x1163u : 0x115Eu; break;
        case 0x115Eu:
            vm->cpu.ip = 0x115Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6825u), (uint8_t)(0x00u));
            pc = 0x1163u; break;
        case 0x1163u:
            vm->cpu.ip = 0x1163u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x1165u; break;
        case 0x1165u:
            vm->cpu.ip = 0x1165u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1166u; break;
        case 0x1166u:
            vm->cpu.ip = 0x1166u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1169u; break;
        case 0x1169u:
            vm->cpu.ip = 0x1169u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x116Cu; break;
        case 0x116Cu:
            vm->cpu.ip = 0x116Cu;
            st = pr_vm_call_far(vm, 0x1171u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1171u:
            vm->cpu.ip = 0x1171u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1174u; break;
        case 0x1174u:
            vm->cpu.ip = 0x1174u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x1178u; break;
        case 0x1178u:
            vm->cpu.ip = 0x1178u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x117Au; break;
        case 0x117Au:
            vm->cpu.ip = 0x117Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x117Cu; break;
        case 0x117Cu:
            vm->cpu.ip = 0x117Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x117Fu; break;
        case 0x117Fu:
            vm->cpu.ip = 0x117Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x1184u; break;
        case 0x1184u:
            vm->cpu.ip = 0x1184u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1186u; break;
        case 0x1186u:
            vm->cpu.ip = 0x1186u;
            vm->cpu.dx = (uint16_t)(0x0064u);
            pc = 0x1189u; break;
        case 0x1189u:
            vm->cpu.ip = 0x1189u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x118Bu; break;
        case 0x118Bu:
            vm->cpu.ip = 0x118Bu;
            pr_vm_cwd(vm);
            pc = 0x118Cu; break;
        case 0x118Cu:
            vm->cpu.ip = 0x118Cu;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x118Eu; break;
        case 0x118Eu:
            vm->cpu.ip = 0x118Eu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1190u; break;
        case 0x1190u:
            vm->cpu.ip = 0x1190u;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x1193u; break;
        case 0x1193u:
            vm->cpu.ip = 0x1193u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1195u; break;
        case 0x1195u:
            vm->cpu.ip = 0x1195u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1197u; break;
        case 0x1197u:
            vm->cpu.ip = 0x1197u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6825u))));
            pc = 0x119Au; break;
        case 0x119Au:
            vm->cpu.ip = 0x119Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x119Cu; break;
        case 0x119Cu:
            vm->cpu.ip = 0x119Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x119Eu; break;
        case 0x119Eu:
            vm->cpu.ip = 0x119Eu;
            pc = pr_cc_l(&vm->cpu) ? 0x11AAu : 0x11A0u; break;
        case 0x11A0u:
            vm->cpu.ip = 0x11A0u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6825u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x11A5u; break;
        case 0x11A5u:
            vm->cpu.ip = 0x11A5u;
            pc = pr_cc_e(&vm->cpu) ? 0x11AAu : 0x11A7u; break;
        case 0x11A7u:
            vm->cpu.ip = 0x11A7u;
            pc = 0x1284u; break;
        case 0x11AAu:
            vm->cpu.ip = 0x11AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6825u))));
            pc = 0x11ADu; break;
        case 0x11ADu:
            vm->cpu.ip = 0x11ADu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11B0u; break;
        case 0x11B0u:
            vm->cpu.ip = 0x11B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6E2Fu))));
            pc = 0x11B3u; break;
        case 0x11B3u:
            vm->cpu.ip = 0x11B3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6825u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11B6u; break;
        case 0x11B6u:
            vm->cpu.ip = 0x11B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x11B8u; break;
        case 0x11B8u:
            vm->cpu.ip = 0x11B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11B9u; break;
        case 0x11B9u:
            vm->cpu.ip = 0x11B9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x11BCu; break;
        case 0x11BCu:
            vm->cpu.ip = 0x11BCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x11BFu; break;
        case 0x11BFu:
            vm->cpu.ip = 0x11BFu;
            st = pr_vm_call_far(vm, 0x11C4u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11C4u:
            vm->cpu.ip = 0x11C4u;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x11C7u; break;
        case 0x11C7u:
            vm->cpu.ip = 0x11C7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x11CBu; break;
        case 0x11CBu:
            vm->cpu.ip = 0x11CBu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x058Cu))));
            pc = 0x11D0u; break;
        case 0x11D0u:
            vm->cpu.ip = 0x11D0u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x11D2u; break;
        case 0x11D2u:
            vm->cpu.ip = 0x11D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6825u))));
            pc = 0x11D5u; break;
        case 0x11D5u:
            vm->cpu.ip = 0x11D5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x11D7u; break;
        case 0x11D7u:
            vm->cpu.ip = 0x11D7u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x11D9u; break;
        case 0x11D9u:
            vm->cpu.ip = 0x11D9u;
            pc = pr_cc_b(&vm->cpu) ? 0x11F0u : 0x11DBu; break;
        case 0x11DBu:
            vm->cpu.ip = 0x11DBu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6825u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x11E0u; break;
        case 0x11E0u:
            vm->cpu.ip = 0x11E0u;
            pc = pr_cc_e(&vm->cpu) ? 0x11F0u : 0x11E2u; break;
        case 0x11E2u:
            vm->cpu.ip = 0x11E2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x11E5u; break;
        case 0x11E5u:
            vm->cpu.ip = 0x11E5u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x11EBu; break;
        case 0x11EBu:
            vm->cpu.ip = 0x11EBu;
            pc = pr_cc_e(&vm->cpu) ? 0x11F0u : 0x11EDu; break;
        case 0x11EDu:
            vm->cpu.ip = 0x11EDu;
            pc = 0x1284u; break;
        case 0x11F0u:
            vm->cpu.ip = 0x11F0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x11F3u; break;
        case 0x11F3u:
            vm->cpu.ip = 0x11F3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x11F6u; break;
        case 0x11F6u:
            vm->cpu.ip = 0x11F6u;
            st = pr_vm_call_far(vm, 0x11FBu, 0x0068u, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11FBu:
            vm->cpu.ip = 0x11FBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11FEu; break;
        case 0x11FEu:
            vm->cpu.ip = 0x11FEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1201u; break;
        case 0x1201u:
            vm->cpu.ip = 0x1201u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1204u; break;
        case 0x1204u:
            vm->cpu.ip = 0x1204u;
            st = pr_vm_call_far(vm, 0x1209u, 0x0068u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1209u:
            vm->cpu.ip = 0x1209u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x120Bu; break;
        case 0x120Bu:
            vm->cpu.ip = 0x120Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x120Du; break;
        case 0x120Du:
            vm->cpu.ip = 0x120Du;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x120Fu; break;
        case 0x120Fu:
            vm->cpu.ip = 0x120Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1212u; break;
        case 0x1212u:
            vm->cpu.ip = 0x1212u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1214u; break;
        case 0x1214u:
            vm->cpu.ip = 0x1214u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x1216u; break;
        case 0x1216u:
            vm->cpu.ip = 0x1216u;
            pc = pr_cc_g(&vm->cpu) ? 0x124Fu : 0x1218u; break;
        case 0x1218u:
            vm->cpu.ip = 0x1218u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x121Bu; break;
        case 0x121Bu:
            vm->cpu.ip = 0x121Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1220u; break;
        case 0x1220u:
            vm->cpu.ip = 0x1220u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0014u), (uint8_t)(0x01u));
            pc = 0x1225u; break;
        case 0x1225u:
            vm->cpu.ip = 0x1225u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1228u; break;
        case 0x1228u:
            vm->cpu.ip = 0x1228u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x122Bu; break;
        case 0x122Bu:
            vm->cpu.ip = 0x122Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Au));
            pc = 0x122Du; break;
        case 0x122Du:
            vm->cpu.ip = 0x122Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x122Eu; break;
        case 0x122Eu:
            vm->cpu.ip = 0x122Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1230u; break;
        case 0x1230u:
            vm->cpu.ip = 0x1230u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1232u; break;
        case 0x1232u:
            vm->cpu.ip = 0x1232u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1233u; break;
        case 0x1233u:
            vm->cpu.ip = 0x1233u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1234u; break;
        case 0x1234u:
            vm->cpu.ip = 0x1234u;
            st = pr_vm_call_far(vm, 0x1239u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1239u:
            vm->cpu.ip = 0x1239u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x123Cu; break;
        case 0x123Cu:
            vm->cpu.ip = 0x123Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x123Fu; break;
        case 0x123Fu:
            vm->cpu.ip = 0x123Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Bu));
            pc = 0x1241u; break;
        case 0x1241u:
            vm->cpu.ip = 0x1241u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1242u; break;
        case 0x1242u:
            vm->cpu.ip = 0x1242u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1244u; break;
        case 0x1244u:
            vm->cpu.ip = 0x1244u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1246u; break;
        case 0x1246u:
            vm->cpu.ip = 0x1246u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1247u; break;
        case 0x1247u:
            vm->cpu.ip = 0x1247u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1248u; break;
        case 0x1248u:
            vm->cpu.ip = 0x1248u;
            st = pr_vm_call_far(vm, 0x124Du, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x124Du:
            vm->cpu.ip = 0x124Du;
            pc = 0x1284u; break;
        case 0x124Fu:
            vm->cpu.ip = 0x124Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1252u; break;
        case 0x1252u:
            vm->cpu.ip = 0x1252u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0011u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1257u; break;
        case 0x1257u:
            vm->cpu.ip = 0x1257u;
            pc = pr_cc_be(&vm->cpu) ? 0x1284u : 0x1259u; break;
        case 0x1259u:
            vm->cpu.ip = 0x1259u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x125Cu; break;
        case 0x125Cu:
            vm->cpu.ip = 0x125Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x125Fu; break;
        case 0x125Fu:
            vm->cpu.ip = 0x125Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1261u; break;
        case 0x1261u:
            vm->cpu.ip = 0x1261u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1262u; break;
        case 0x1262u:
            vm->cpu.ip = 0x1262u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x1265u; break;
        case 0x1265u:
            vm->cpu.ip = 0x1265u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1266u; break;
        case 0x1266u:
            vm->cpu.ip = 0x1266u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1267u; break;
        case 0x1267u:
            vm->cpu.ip = 0x1267u;
            vm->cpu.di = (uint16_t)(0x10CCu);
            pc = 0x126Au; break;
        case 0x126Au:
            vm->cpu.ip = 0x126Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x126Bu; break;
        case 0x126Bu:
            vm->cpu.ip = 0x126Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x126Cu; break;
        case 0x126Cu:
            vm->cpu.ip = 0x126Cu;
            st = pr_vm_call_far(vm, 0x1271u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1271u:
            vm->cpu.ip = 0x1271u;
            st = pr_vm_call_far(vm, 0x1276u, 0x00B0u, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1276u:
            vm->cpu.ip = 0x1276u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1279u; break;
        case 0x1279u:
            vm->cpu.ip = 0x1279u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x127Cu; break;
        case 0x127Cu:
            vm->cpu.ip = 0x127Cu;
            st = pr_vm_call_far(vm, 0x1281u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1281u:
            vm->cpu.ip = 0x1281u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1284u; break;
        case 0x1284u:
            vm->cpu.ip = 0x1284u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1287u; break;
        case 0x1287u:
            vm->cpu.ip = 0x1287u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1289u; break;
        case 0x1289u:
            vm->cpu.ip = 0x1289u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x128Au; break;
        case 0x128Au:
            vm->cpu.ip = 0x128Au;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0031_10d7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0031u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0031_10d7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
