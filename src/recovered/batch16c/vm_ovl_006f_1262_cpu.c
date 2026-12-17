#include "poolrad/batch16c_vm.h"

/* OVL_006F_1262: canonical_seg=0x006F entry=0x1262 reachable_end=0x1426 (452 code B, 484 bound B) */
pr_vm_status pr_vm_body_ovl_006f_1262(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1262u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1262u:
            vm->cpu.ip = 0x1262u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1263u; break;
        case 0x1263u:
            vm->cpu.ip = 0x1263u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1265u; break;
        case 0x1265u:
            vm->cpu.ip = 0x1265u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x1268u; break;
        case 0x1268u:
            vm->cpu.ip = 0x1268u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x126Cu; break;
        case 0x126Cu:
            vm->cpu.ip = 0x126Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x067Cu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0007u); }
            pc = 0x1272u; break;
        case 0x1272u:
            vm->cpu.ip = 0x1272u;
            pc = pr_cc_be(&vm->cpu) ? 0x1277u : 0x1274u; break;
        case 0x1274u:
            vm->cpu.ip = 0x1274u;
            pc = 0x1420u; break;
        case 0x1277u:
            vm->cpu.ip = 0x1277u;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x127Au; break;
        case 0x127Au:
            vm->cpu.ip = 0x127Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x127Bu; break;
        case 0x127Bu:
            vm->cpu.ip = 0x127Bu;
            st = pr_vm_call_far(vm, 0x1280u, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1280u:
            vm->cpu.ip = 0x1280u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1283u; break;
        case 0x1283u:
            vm->cpu.ip = 0x1283u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1286u; break;
        case 0x1286u:
            vm->cpu.ip = 0x1286u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1289u; break;
        case 0x1289u:
            vm->cpu.ip = 0x1289u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x128Au; break;
        case 0x128Au:
            vm->cpu.ip = 0x128Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x128Du; break;
        case 0x128Du:
            vm->cpu.ip = 0x128Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1290u; break;
        case 0x1290u:
            vm->cpu.ip = 0x1290u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1291u; break;
        case 0x1291u:
            vm->cpu.ip = 0x1291u;
            st = pr_vm_call_near(vm, 0x1294u, 0x0EC4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1294u:
            vm->cpu.ip = 0x1294u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1297u; break;
        case 0x1297u:
            vm->cpu.ip = 0x1297u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.di));
            pc = 0x129Au; break;
        case 0x129Au:
            vm->cpu.ip = 0x129Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.es));
            pc = 0x129Du; break;
        case 0x129Du:
            vm->cpu.ip = 0x129Du;
            vm->cpu.ax = (uint16_t)(0x0100u);
            pc = 0x12A0u; break;
        case 0x12A0u:
            vm->cpu.ip = 0x12A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12A1u; break;
        case 0x12A1u:
            vm->cpu.ip = 0x12A1u;
            st = pr_vm_call_far(vm, 0x12A6u, 0x0AF8u, 0x11C0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x12A6u:
            vm->cpu.ip = 0x12A6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x12A9u; break;
        case 0x12A9u:
            vm->cpu.ip = 0x12A9u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00ABu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x12AEu; break;
        case 0x12AEu:
            vm->cpu.ip = 0x12AEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(0x00u));
            pc = 0x12B2u; break;
        case 0x12B2u:
            vm->cpu.ip = 0x12B2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint8_t)(0x00u));
            pc = 0x12B6u; break;
        case 0x12B6u:
            vm->cpu.ip = 0x12B6u;
            pc = 0x12BBu; break;
        case 0x12B8u:
            vm->cpu.ip = 0x12B8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x12BBu; break;
        case 0x12BBu:
            vm->cpu.ip = 0x12BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x12BEu; break;
        case 0x12BEu:
            vm->cpu.ip = 0x12BEu;
            pr_vm_cbw(vm);
            pc = 0x12BFu; break;
        case 0x12BFu:
            vm->cpu.ip = 0x12BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x12C2u; break;
        case 0x12C2u:
            vm->cpu.ip = 0x12C2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x12C4u; break;
        case 0x12C4u:
            vm->cpu.ip = 0x12C4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12CAu; break;
        case 0x12CAu:
            vm->cpu.ip = 0x12CAu;
            pc = pr_cc_le(&vm->cpu) ? 0x12DCu : 0x12CCu; break;
        case 0x12CCu:
            vm->cpu.ip = 0x12CCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x12CFu; break;
        case 0x12CFu:
            vm->cpu.ip = 0x12CFu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x12D2u; break;
        case 0x12D2u:
            vm->cpu.ip = 0x12D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x12D5u; break;
        case 0x12D5u:
            vm->cpu.ip = 0x12D5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x12D7u; break;
        case 0x12D7u:
            vm->cpu.ip = 0x12D7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x12D9u; break;
        case 0x12D9u:
            vm->cpu.ip = 0x12D9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF1u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x12DCu; break;
        case 0x12DCu:
            vm->cpu.ip = 0x12DCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x12E0u; break;
        case 0x12E0u:
            vm->cpu.ip = 0x12E0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12B8u : 0x12E2u; break;
        case 0x12E2u:
            vm->cpu.ip = 0x12E2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12E6u; break;
        case 0x12E6u:
            vm->cpu.ip = 0x12E6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12F7u : 0x12E8u; break;
        case 0x12E8u:
            vm->cpu.ip = 0x12E8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(0x01u));
            pc = 0x12ECu; break;
        case 0x12ECu:
            vm->cpu.ip = 0x12ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x12EFu; break;
        case 0x12EFu:
            vm->cpu.ip = 0x12EFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x12F1u; break;
        case 0x12F1u:
            vm->cpu.ip = 0x12F1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x12F3u; break;
        case 0x12F3u:
            vm->cpu.ip = 0x12F3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF1u), (uint8_t)(0x02u));
            pc = 0x12F7u; break;
        case 0x12F7u:
            vm->cpu.ip = 0x12F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x12F9u; break;
        case 0x12F9u:
            vm->cpu.ip = 0x12F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12FAu; break;
        case 0x12FAu:
            vm->cpu.ip = 0x12FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x12FDu; break;
        case 0x12FDu:
            vm->cpu.ip = 0x12FDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x12FEu; break;
        case 0x12FEu:
            vm->cpu.ip = 0x12FEu;
            st = pr_vm_call_far(vm, 0x1303u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1303u:
            vm->cpu.ip = 0x1303u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1306u; break;
        case 0x1306u:
            vm->cpu.ip = 0x1306u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x1309u; break;
        case 0x1309u:
            vm->cpu.ip = 0x1309u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x130Bu; break;
        case 0x130Bu:
            vm->cpu.ip = 0x130Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x130Du; break;
        case 0x130Du:
            vm->cpu.ip = 0x130Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF1u))));
            pc = 0x1310u; break;
        case 0x1310u:
            vm->cpu.ip = 0x1310u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1312u; break;
        case 0x1312u:
            vm->cpu.ip = 0x1312u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1347u : 0x1314u; break;
        case 0x1314u:
            vm->cpu.ip = 0x1314u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1316u; break;
        case 0x1316u:
            vm->cpu.ip = 0x1316u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1317u; break;
        case 0x1317u:
            vm->cpu.ip = 0x1317u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x1319u; break;
        case 0x1319u:
            vm->cpu.ip = 0x1319u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x131Au; break;
        case 0x131Au:
            vm->cpu.ip = 0x131Au;
            st = pr_vm_call_far(vm, 0x131Fu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x131Fu:
            vm->cpu.ip = 0x131Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1321u; break;
        case 0x1321u:
            vm->cpu.ip = 0x1321u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1323u; break;
        case 0x1323u:
            vm->cpu.ip = 0x1323u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1326u; break;
        case 0x1326u:
            vm->cpu.ip = 0x1326u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x132Bu; break;
        case 0x132Bu:
            vm->cpu.ip = 0x132Bu;
            pr_vm_cbw(vm);
            pc = 0x132Cu; break;
        case 0x132Cu:
            vm->cpu.ip = 0x132Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x132Eu; break;
        case 0x132Eu:
            vm->cpu.ip = 0x132Eu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1330u; break;
        case 0x1330u:
            vm->cpu.ip = 0x1330u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1332u; break;
        case 0x1332u:
            vm->cpu.ip = 0x1332u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1334u; break;
        case 0x1334u:
            vm->cpu.ip = 0x1334u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x1336u; break;
        case 0x1336u:
            vm->cpu.ip = 0x1336u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1338u; break;
        case 0x1338u:
            vm->cpu.ip = 0x1338u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x08D7u))));
            pc = 0x133Cu; break;
        case 0x133Cu:
            vm->cpu.ip = 0x133Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x133Fu; break;
        case 0x133Fu:
            vm->cpu.ip = 0x133Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1344u; break;
        case 0x1344u:
            vm->cpu.ip = 0x1344u;
            pc = 0x13E3u; break;
        case 0x1347u:
            vm->cpu.ip = 0x1347u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x1349u; break;
        case 0x1349u:
            vm->cpu.ip = 0x1349u;
            pc = pr_cc_ne(&vm->cpu) ? 0x137Du : 0x134Bu; break;
        case 0x134Bu:
            vm->cpu.ip = 0x134Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x134Du; break;
        case 0x134Du:
            vm->cpu.ip = 0x134Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x134Eu; break;
        case 0x134Eu:
            vm->cpu.ip = 0x134Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x1350u; break;
        case 0x1350u:
            vm->cpu.ip = 0x1350u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1351u; break;
        case 0x1351u:
            vm->cpu.ip = 0x1351u;
            st = pr_vm_call_far(vm, 0x1356u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1356u:
            vm->cpu.ip = 0x1356u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1358u; break;
        case 0x1358u:
            vm->cpu.ip = 0x1358u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x135Au; break;
        case 0x135Au:
            vm->cpu.ip = 0x135Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x135Du; break;
        case 0x135Du:
            vm->cpu.ip = 0x135Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x1362u; break;
        case 0x1362u:
            vm->cpu.ip = 0x1362u;
            pr_vm_cbw(vm);
            pc = 0x1363u; break;
        case 0x1363u:
            vm->cpu.ip = 0x1363u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1365u; break;
        case 0x1365u:
            vm->cpu.ip = 0x1365u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x1367u; break;
        case 0x1367u:
            vm->cpu.ip = 0x1367u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1369u; break;
        case 0x1369u:
            vm->cpu.ip = 0x1369u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x136Bu; break;
        case 0x136Bu:
            vm->cpu.ip = 0x136Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x136Du; break;
        case 0x136Du:
            vm->cpu.ip = 0x136Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x136Fu; break;
        case 0x136Fu:
            vm->cpu.ip = 0x136Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x08EBu))));
            pc = 0x1373u; break;
        case 0x1373u:
            vm->cpu.ip = 0x1373u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1376u; break;
        case 0x1376u:
            vm->cpu.ip = 0x1376u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x137Bu; break;
        case 0x137Bu:
            vm->cpu.ip = 0x137Bu;
            pc = 0x13E3u; break;
        case 0x137Du:
            vm->cpu.ip = 0x137Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x137Fu; break;
        case 0x137Fu:
            vm->cpu.ip = 0x137Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x13B3u : 0x1381u; break;
        case 0x1381u:
            vm->cpu.ip = 0x1381u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1383u; break;
        case 0x1383u:
            vm->cpu.ip = 0x1383u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1384u; break;
        case 0x1384u:
            vm->cpu.ip = 0x1384u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x1386u; break;
        case 0x1386u:
            vm->cpu.ip = 0x1386u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1387u; break;
        case 0x1387u:
            vm->cpu.ip = 0x1387u;
            st = pr_vm_call_far(vm, 0x138Cu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x138Cu:
            vm->cpu.ip = 0x138Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x138Eu; break;
        case 0x138Eu:
            vm->cpu.ip = 0x138Eu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1390u; break;
        case 0x1390u:
            vm->cpu.ip = 0x1390u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x1393u; break;
        case 0x1393u:
            vm->cpu.ip = 0x1393u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x1398u; break;
        case 0x1398u:
            vm->cpu.ip = 0x1398u;
            pr_vm_cbw(vm);
            pc = 0x1399u; break;
        case 0x1399u:
            vm->cpu.ip = 0x1399u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x139Bu; break;
        case 0x139Bu:
            vm->cpu.ip = 0x139Bu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x139Du; break;
        case 0x139Du:
            vm->cpu.ip = 0x139Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x139Fu; break;
        case 0x139Fu:
            vm->cpu.ip = 0x139Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x13A1u; break;
        case 0x13A1u:
            vm->cpu.ip = 0x13A1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x13A3u; break;
        case 0x13A3u:
            vm->cpu.ip = 0x13A3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x13A5u; break;
        case 0x13A5u:
            vm->cpu.ip = 0x13A5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x08F5u))));
            pc = 0x13A9u; break;
        case 0x13A9u:
            vm->cpu.ip = 0x13A9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x13ACu; break;
        case 0x13ACu:
            vm->cpu.ip = 0x13ACu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x13B1u; break;
        case 0x13B1u:
            vm->cpu.ip = 0x13B1u;
            pc = 0x13E3u; break;
        case 0x13B3u:
            vm->cpu.ip = 0x13B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x13B5u; break;
        case 0x13B5u:
            vm->cpu.ip = 0x13B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13B6u; break;
        case 0x13B6u:
            vm->cpu.ip = 0x13B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x13B8u; break;
        case 0x13B8u:
            vm->cpu.ip = 0x13B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13B9u; break;
        case 0x13B9u:
            vm->cpu.ip = 0x13B9u;
            st = pr_vm_call_far(vm, 0x13BEu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13BEu:
            vm->cpu.ip = 0x13BEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x13C0u; break;
        case 0x13C0u:
            vm->cpu.ip = 0x13C0u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x13C2u; break;
        case 0x13C2u:
            vm->cpu.ip = 0x13C2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x13C5u; break;
        case 0x13C5u:
            vm->cpu.ip = 0x13C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x13CAu; break;
        case 0x13CAu:
            vm->cpu.ip = 0x13CAu;
            pr_vm_cbw(vm);
            pc = 0x13CBu; break;
        case 0x13CBu:
            vm->cpu.ip = 0x13CBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x13CDu; break;
        case 0x13CDu:
            vm->cpu.ip = 0x13CDu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x13CFu; break;
        case 0x13CFu:
            vm->cpu.ip = 0x13CFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x13D1u; break;
        case 0x13D1u:
            vm->cpu.ip = 0x13D1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x13D3u; break;
        case 0x13D3u:
            vm->cpu.ip = 0x13D3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x13D5u; break;
        case 0x13D5u:
            vm->cpu.ip = 0x13D5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x13D7u; break;
        case 0x13D7u:
            vm->cpu.ip = 0x13D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x08E1u))));
            pc = 0x13DBu; break;
        case 0x13DBu:
            vm->cpu.ip = 0x13DBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x13DEu; break;
        case 0x13DEu:
            vm->cpu.ip = 0x13DEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x13E3u; break;
        case 0x13E3u:
            vm->cpu.ip = 0x13E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x13E5u; break;
        case 0x13E5u:
            vm->cpu.ip = 0x13E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13E6u; break;
        case 0x13E6u:
            vm->cpu.ip = 0x13E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x13E8u; break;
        case 0x13E8u:
            vm->cpu.ip = 0x13E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13E9u; break;
        case 0x13E9u:
            vm->cpu.ip = 0x13E9u;
            st = pr_vm_call_far(vm, 0x13EEu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13EEu:
            vm->cpu.ip = 0x13EEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x13F0u; break;
        case 0x13F0u:
            vm->cpu.ip = 0x13F0u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x13F2u; break;
        case 0x13F2u:
            vm->cpu.ip = 0x13F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x13F5u; break;
        case 0x13F5u:
            vm->cpu.ip = 0x13F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x009Eu))));
            pc = 0x13FAu; break;
        case 0x13FAu:
            vm->cpu.ip = 0x13FAu;
            pr_vm_cbw(vm);
            pc = 0x13FBu; break;
        case 0x13FBu:
            vm->cpu.ip = 0x13FBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x13FDu; break;
        case 0x13FDu:
            vm->cpu.ip = 0x13FDu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x13FFu; break;
        case 0x13FFu:
            vm->cpu.ip = 0x13FFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1401u; break;
        case 0x1401u:
            vm->cpu.ip = 0x1401u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x1403u; break;
        case 0x1403u:
            vm->cpu.ip = 0x1403u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x08C7u))));
            pc = 0x1407u; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu)));
            pc = 0x140Au; break;
        case 0x140Au:
            vm->cpu.ip = 0x140Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x140Fu; break;
        case 0x140Fu:
            vm->cpu.ip = 0x140Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1412u; break;
        case 0x1412u:
            vm->cpu.ip = 0x1412u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1415u; break;
        case 0x1415u:
            vm->cpu.ip = 0x1415u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1416u; break;
        case 0x1416u:
            vm->cpu.ip = 0x1416u;
            st = pr_vm_call_near(vm, 0x1419u, 0x1446u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1419u:
            vm->cpu.ip = 0x1419u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x141Bu; break;
        case 0x141Bu:
            vm->cpu.ip = 0x141Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x141Cu; break;
        case 0x141Cu:
            vm->cpu.ip = 0x141Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x141Du; break;
        case 0x141Du:
            vm->cpu.ip = 0x141Du;
            st = pr_vm_call_near(vm, 0x1420u, 0x0482u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1420u:
            vm->cpu.ip = 0x1420u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1422u; break;
        case 0x1422u:
            vm->cpu.ip = 0x1422u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1423u; break;
        case 0x1423u:
            vm->cpu.ip = 0x1423u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_1262(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006f_1262(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
