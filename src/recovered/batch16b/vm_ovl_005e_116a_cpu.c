#include "poolrad/batch16b_vm.h"

/* OVL_005E_116A: canonical_seg=0x005E entry=0x116A reachable_end=0x1351 (487 code B, 487 bound B) */
pr_vm_status pr_vm_body_ovl_005e_116a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x116Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x116Au:
            vm->cpu.ip = 0x116Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x116Bu; break;
        case 0x116Bu:
            vm->cpu.ip = 0x116Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x116Du; break;
        case 0x116Du:
            vm->cpu.ip = 0x116Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x001Eu));
            pc = 0x1170u; break;
        case 0x1170u:
            vm->cpu.ip = 0x1170u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1173u; break;
        case 0x1173u:
            vm->cpu.ip = 0x1173u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1176u; break;
        case 0x1176u:
            vm->cpu.ip = 0x1176u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE5u));
            pc = 0x1179u; break;
        case 0x1179u:
            vm->cpu.ip = 0x1179u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x117Au; break;
        case 0x117Au:
            vm->cpu.ip = 0x117Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x117Bu; break;
        case 0x117Bu:
            vm->cpu.ip = 0x117Bu;
            vm->cpu.di = (uint16_t)(0x1130u);
            pc = 0x117Eu; break;
        case 0x117Eu:
            vm->cpu.ip = 0x117Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x117Fu; break;
        case 0x117Fu:
            vm->cpu.ip = 0x117Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1180u; break;
        case 0x1180u:
            vm->cpu.ip = 0x1180u;
            st = pr_vm_call_far(vm, 0x1185u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1185u:
            vm->cpu.ip = 0x1185u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1187u; break;
        case 0x1187u:
            vm->cpu.ip = 0x1187u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1188u; break;
        case 0x1188u:
            vm->cpu.ip = 0x1188u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x118Au; break;
        case 0x118Au:
            vm->cpu.ip = 0x118Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x118Bu; break;
        case 0x118Bu:
            vm->cpu.ip = 0x118Bu;
            st = pr_vm_call_far(vm, 0x1190u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1190u:
            vm->cpu.ip = 0x1190u;
            st = pr_vm_call_far(vm, 0x1195u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1195u:
            vm->cpu.ip = 0x1195u;
            st = pr_vm_call_far(vm, 0x119Au, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x119Au:
            vm->cpu.ip = 0x119Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x119Eu; break;
        case 0x119Eu:
            vm->cpu.ip = 0x119Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x00u));
            pc = 0x11A2u; break;
        case 0x11A2u:
            vm->cpu.ip = 0x11A2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x11A5u; break;
        case 0x11A5u:
            vm->cpu.ip = 0x11A5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x11AAu; break;
        case 0x11AAu:
            vm->cpu.ip = 0x11AAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0011u), (uint8_t)(0x01u));
            pc = 0x11AFu; break;
        case 0x11AFu:
            vm->cpu.ip = 0x11AFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x06u));
            pc = 0x11B3u; break;
        case 0x11B3u:
            vm->cpu.ip = 0x11B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11B5u; break;
        case 0x11B5u:
            vm->cpu.ip = 0x11B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11B6u; break;
        case 0x11B6u:
            vm->cpu.ip = 0x11B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x11B8u; break;
        case 0x11B8u:
            vm->cpu.ip = 0x11B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11B9u; break;
        case 0x11B9u:
            vm->cpu.ip = 0x11B9u;
            st = pr_vm_call_far(vm, 0x11BEu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11BEu:
            vm->cpu.ip = 0x11BEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11C1u; break;
        case 0x11C1u:
            vm->cpu.ip = 0x11C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11C3u; break;
        case 0x11C3u:
            vm->cpu.ip = 0x11C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11C4u; break;
        case 0x11C4u:
            vm->cpu.ip = 0x11C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x14u));
            pc = 0x11C6u; break;
        case 0x11C6u:
            vm->cpu.ip = 0x11C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11C7u; break;
        case 0x11C7u:
            vm->cpu.ip = 0x11C7u;
            st = pr_vm_call_far(vm, 0x11CCu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11CCu:
            vm->cpu.ip = 0x11CCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11CFu; break;
        case 0x11CFu:
            vm->cpu.ip = 0x11CFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x11D2u; break;
        case 0x11D2u:
            vm->cpu.ip = 0x11D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x11D7u; break;
        case 0x11D7u:
            vm->cpu.ip = 0x11D7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x11D9u; break;
        case 0x11D9u:
            vm->cpu.ip = 0x11D9u;
            pc = pr_cc_l(&vm->cpu) ? 0x11ECu : 0x11DBu; break;
        case 0x11DBu:
            vm->cpu.ip = 0x11DBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x11DDu; break;
        case 0x11DDu:
            vm->cpu.ip = 0x11DDu;
            pc = pr_cc_g(&vm->cpu) ? 0x11ECu : 0x11DFu; break;
        case 0x11DFu:
            vm->cpu.ip = 0x11DFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x11E2u; break;
        case 0x11E2u:
            vm->cpu.ip = 0x11E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0096u))));
            pc = 0x11E7u; break;
        case 0x11E7u:
            vm->cpu.ip = 0x11E7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11EAu; break;
        case 0x11EAu:
            vm->cpu.ip = 0x11EAu;
            pc = 0x11FEu; break;
        case 0x11ECu:
            vm->cpu.ip = 0x11ECu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x11EEu; break;
        case 0x11EEu:
            vm->cpu.ip = 0x11EEu;
            pc = pr_cc_l(&vm->cpu) ? 0x11FAu : 0x11F0u; break;
        case 0x11F0u:
            vm->cpu.ip = 0x11F0u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x11F2u; break;
        case 0x11F2u:
            vm->cpu.ip = 0x11F2u;
            pc = pr_cc_g(&vm->cpu) ? 0x11FAu : 0x11F4u; break;
        case 0x11F4u:
            vm->cpu.ip = 0x11F4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x09u));
            pc = 0x11F8u; break;
        case 0x11F8u:
            vm->cpu.ip = 0x11F8u;
            pc = 0x11FEu; break;
        case 0x11FAu:
            vm->cpu.ip = 0x11FAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x0Au));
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
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x1207u; break;
        case 0x1207u:
            vm->cpu.ip = 0x1207u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1208u; break;
        case 0x1208u:
            vm->cpu.ip = 0x1208u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1209u; break;
        case 0x1209u:
            vm->cpu.ip = 0x1209u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x120Au; break;
        case 0x120Au:
            vm->cpu.ip = 0x120Au;
            st = pr_vm_call_near(vm, 0x120Du, 0x1351u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x120Du:
            vm->cpu.ip = 0x120Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x120Fu; break;
        case 0x120Fu:
            vm->cpu.ip = 0x120Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1214u : 0x1211u; break;
        case 0x1211u:
            vm->cpu.ip = 0x1211u;
            pc = 0x1319u; break;
        case 0x1214u:
            vm->cpu.ip = 0x1214u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1218u; break;
        case 0x1218u:
            vm->cpu.ip = 0x1218u;
            pc = pr_cc_a(&vm->cpu) ? 0x121Du : 0x121Au; break;
        case 0x121Au:
            vm->cpu.ip = 0x121Au;
            pc = 0x1319u; break;
        case 0x121Du:
            vm->cpu.ip = 0x121Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1221u; break;
        case 0x1221u:
            vm->cpu.ip = 0x1221u;
            pc = pr_cc_e(&vm->cpu) ? 0x1226u : 0x1223u; break;
        case 0x1223u:
            vm->cpu.ip = 0x1223u;
            pc = 0x1319u; break;
        case 0x1226u:
            vm->cpu.ip = 0x1226u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x1229u; break;
        case 0x1229u:
            vm->cpu.ip = 0x1229u;
            pr_vm_cbw(vm);
            pc = 0x122Au; break;
        case 0x122Au:
            vm->cpu.ip = 0x122Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x122Cu; break;
        case 0x122Cu:
            vm->cpu.ip = 0x122Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x122Fu; break;
        case 0x122Fu:
            vm->cpu.ip = 0x122Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0076u))));
            pc = 0x1233u; break;
        case 0x1233u:
            vm->cpu.ip = 0x1233u;
            pr_vm_cbw(vm);
            pc = 0x1234u; break;
        case 0x1234u:
            vm->cpu.ip = 0x1234u;
            vm->cpu.dx = (uint16_t)(0x000Au);
            pc = 0x1237u; break;
        case 0x1237u:
            vm->cpu.ip = 0x1237u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1239u; break;
        case 0x1239u:
            vm->cpu.ip = 0x1239u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x123Bu; break;
        case 0x123Bu:
            vm->cpu.ip = 0x123Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x123Du; break;
        case 0x123Du:
            vm->cpu.ip = 0x123Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x0447u))));
            pc = 0x1241u; break;
        case 0x1241u:
            vm->cpu.ip = 0x1241u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1244u; break;
        case 0x1244u:
            vm->cpu.ip = 0x1244u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x1247u; break;
        case 0x1247u:
            vm->cpu.ip = 0x1247u;
            pr_vm_cbw(vm);
            pc = 0x1248u; break;
        case 0x1248u:
            vm->cpu.ip = 0x1248u;
            pr_vm_cwd(vm);
            pc = 0x1249u; break;
        case 0x1249u:
            vm->cpu.ip = 0x1249u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x124Bu; break;
        case 0x124Bu:
            vm->cpu.ip = 0x124Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x124Du; break;
        case 0x124Du:
            vm->cpu.ip = 0x124Du;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x124Fu; break;
        case 0x124Fu:
            vm->cpu.ip = 0x124Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1252u; break;
        case 0x1252u:
            vm->cpu.ip = 0x1252u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1254u; break;
        case 0x1254u:
            vm->cpu.ip = 0x1254u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x1256u; break;
        case 0x1256u:
            vm->cpu.ip = 0x1256u;
            pc = pr_cc_ge(&vm->cpu) ? 0x125Bu : 0x1258u; break;
        case 0x1258u:
            vm->cpu.ip = 0x1258u;
            pc = 0x1312u; break;
        case 0x125Bu:
            vm->cpu.ip = 0x125Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x125Fu; break;
        case 0x125Fu:
            vm->cpu.ip = 0x125Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1262u; break;
        case 0x1262u:
            vm->cpu.ip = 0x1262u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1265u; break;
        case 0x1265u:
            vm->cpu.ip = 0x1265u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x1267u; break;
        case 0x1267u:
            vm->cpu.ip = 0x1267u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1268u; break;
        case 0x1268u:
            vm->cpu.ip = 0x1268u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x126Au; break;
        case 0x126Au:
            vm->cpu.ip = 0x126Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x126Bu; break;
        case 0x126Bu:
            vm->cpu.ip = 0x126Bu;
            st = pr_vm_call_far(vm, 0x1270u, 0x03E0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1270u:
            vm->cpu.ip = 0x1270u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1273u; break;
        case 0x1273u:
            vm->cpu.ip = 0x1273u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1276u; break;
        case 0x1276u:
            vm->cpu.ip = 0x1276u;
            st = pr_vm_call_far(vm, 0x127Bu, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x127Bu:
            vm->cpu.ip = 0x127Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x127Fu; break;
        case 0x127Fu:
            vm->cpu.ip = 0x127Fu;
            pc = pr_cc_le(&vm->cpu) ? 0x12ADu : 0x1281u; break;
        case 0x1281u:
            vm->cpu.ip = 0x1281u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1284u; break;
        case 0x1284u:
            vm->cpu.ip = 0x1284u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1289u; break;
        case 0x1289u:
            vm->cpu.ip = 0x1289u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(0x01u));
            pc = 0x128Eu; break;
        case 0x128Eu:
            vm->cpu.ip = 0x128Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1291u; break;
        case 0x1291u:
            vm->cpu.ip = 0x1291u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1294u; break;
        case 0x1294u:
            vm->cpu.ip = 0x1294u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1296u; break;
        case 0x1296u:
            vm->cpu.ip = 0x1296u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1297u; break;
        case 0x1297u:
            vm->cpu.ip = 0x1297u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x129Au; break;
        case 0x129Au:
            vm->cpu.ip = 0x129Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x129Bu; break;
        case 0x129Bu:
            vm->cpu.ip = 0x129Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x129Cu; break;
        case 0x129Cu:
            vm->cpu.ip = 0x129Cu;
            vm->cpu.di = (uint16_t)(0x1140u);
            pc = 0x129Fu; break;
        case 0x129Fu:
            vm->cpu.ip = 0x129Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x12A0u; break;
        case 0x12A0u:
            vm->cpu.ip = 0x12A0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x12A1u; break;
        case 0x12A1u:
            vm->cpu.ip = 0x12A1u;
            st = pr_vm_call_far(vm, 0x12A6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12A6u:
            vm->cpu.ip = 0x12A6u;
            st = pr_vm_call_far(vm, 0x12ABu, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12ABu:
            vm->cpu.ip = 0x12ABu;
            pc = 0x12EAu; break;
        case 0x12ADu:
            vm->cpu.ip = 0x12ADu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x12B0u; break;
        case 0x12B0u:
            vm->cpu.ip = 0x12B0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x12B3u; break;
        case 0x12B3u:
            vm->cpu.ip = 0x12B3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE8u));
            pc = 0x12B6u; break;
        case 0x12B6u:
            vm->cpu.ip = 0x12B6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x12B7u; break;
        case 0x12B7u:
            vm->cpu.ip = 0x12B7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x12B8u; break;
        case 0x12B8u:
            vm->cpu.ip = 0x12B8u;
            vm->cpu.di = (uint16_t)(0x114Au);
            pc = 0x12BBu; break;
        case 0x12BBu:
            vm->cpu.ip = 0x12BBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x12BCu; break;
        case 0x12BCu:
            vm->cpu.ip = 0x12BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x12BDu; break;
        case 0x12BDu:
            vm->cpu.ip = 0x12BDu;
            st = pr_vm_call_far(vm, 0x12C2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12C2u:
            vm->cpu.ip = 0x12C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x12C4u; break;
        case 0x12C4u:
            vm->cpu.ip = 0x12C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12C5u; break;
        case 0x12C5u:
            vm->cpu.ip = 0x12C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x12C7u; break;
        case 0x12C7u:
            vm->cpu.ip = 0x12C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12C8u; break;
        case 0x12C8u:
            vm->cpu.ip = 0x12C8u;
            st = pr_vm_call_far(vm, 0x12CDu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12CDu:
            vm->cpu.ip = 0x12CDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x12D0u; break;
        case 0x12D0u:
            vm->cpu.ip = 0x12D0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x12D3u; break;
        case 0x12D3u:
            vm->cpu.ip = 0x12D3u;
            st = pr_vm_call_far(vm, 0x12D8u, 0x03E0u, 0x0075u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12D8u:
            vm->cpu.ip = 0x12D8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x12DBu; break;
        case 0x12DBu:
            vm->cpu.ip = 0x12DBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x08u));
            pc = 0x12E1u; break;
        case 0x12E1u:
            vm->cpu.ip = 0x12E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x12E4u; break;
        case 0x12E4u:
            vm->cpu.ip = 0x12E4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x00u));
            pc = 0x12EAu; break;
        case 0x12EAu:
            vm->cpu.ip = 0x12EAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12EEu; break;
        case 0x12EEu:
            vm->cpu.ip = 0x12EEu;
            pc = pr_cc_be(&vm->cpu) ? 0x12F3u : 0x12F0u; break;
        case 0x12F0u:
            vm->cpu.ip = 0x12F0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x12F3u; break;
        case 0x12F3u:
            vm->cpu.ip = 0x12F3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x12F6u; break;
        case 0x12F6u:
            vm->cpu.ip = 0x12F6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12FAu; break;
        case 0x12FAu:
            vm->cpu.ip = 0x12FAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x130Bu : 0x12FCu; break;
        case 0x12FCu:
            vm->cpu.ip = 0x12FCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1300u; break;
        case 0x1300u:
            vm->cpu.ip = 0x1300u;
            pc = pr_cc_be(&vm->cpu) ? 0x130Bu : 0x1302u; break;
        case 0x1302u:
            vm->cpu.ip = 0x1302u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1306u; break;
        case 0x1306u:
            vm->cpu.ip = 0x1306u;
            pc = pr_cc_ge(&vm->cpu) ? 0x130Bu : 0x1308u; break;
        case 0x1308u:
            vm->cpu.ip = 0x1308u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x130Bu; break;
        case 0x130Bu:
            vm->cpu.ip = 0x130Bu;
            st = pr_vm_call_far(vm, 0x1310u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1310u:
            vm->cpu.ip = 0x1310u;
            pc = 0x1316u; break;
        case 0x1312u:
            vm->cpu.ip = 0x1312u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x01u));
            pc = 0x1316u; break;
        case 0x1316u:
            vm->cpu.ip = 0x1316u;
            pc = 0x11FEu; break;
        case 0x1319u:
            vm->cpu.ip = 0x1319u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x131Du; break;
        case 0x131Du:
            vm->cpu.ip = 0x131Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1333u : 0x131Fu; break;
        case 0x131Fu:
            vm->cpu.ip = 0x131Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE2u));
            pc = 0x1322u; break;
        case 0x1322u:
            vm->cpu.ip = 0x1322u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1323u; break;
        case 0x1323u:
            vm->cpu.ip = 0x1323u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1324u; break;
        case 0x1324u:
            vm->cpu.ip = 0x1324u;
            vm->cpu.di = (uint16_t)(0x1157u);
            pc = 0x1327u; break;
        case 0x1327u:
            vm->cpu.ip = 0x1327u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1328u; break;
        case 0x1328u:
            vm->cpu.ip = 0x1328u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1329u; break;
        case 0x1329u:
            vm->cpu.ip = 0x1329u;
            st = pr_vm_call_far(vm, 0x132Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x132Eu:
            vm->cpu.ip = 0x132Eu;
            st = pr_vm_call_far(vm, 0x1333u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1333u:
            vm->cpu.ip = 0x1333u;
            st = pr_vm_call_far(vm, 0x1338u, 0x00BAu, 0x23DBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1338u:
            vm->cpu.ip = 0x1338u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x133Bu; break;
        case 0x133Bu:
            vm->cpu.ip = 0x133Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x133Eu; break;
        case 0x133Eu:
            vm->cpu.ip = 0x133Eu;
            st = pr_vm_call_far(vm, 0x1343u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1343u:
            vm->cpu.ip = 0x1343u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6E31u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1346u; break;
        case 0x1346u:
            vm->cpu.ip = 0x1346u;
            st = pr_vm_call_far(vm, 0x134Bu, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x134Bu:
            vm->cpu.ip = 0x134Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x134Du; break;
        case 0x134Du:
            vm->cpu.ip = 0x134Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x134Eu; break;
        case 0x134Eu:
            vm->cpu.ip = 0x134Eu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_116a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_116a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
