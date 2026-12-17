#include "poolrad/batch16d_vm.h"

/* OVL_009E_1344: canonical_seg=0x009E entry=0x1344 reachable_end=0x1648 (772 code B, 786 bound B) */
pr_vm_status pr_vm_body_ovl_009e_1344(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1344u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1344u:
            vm->cpu.ip = 0x1344u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1345u; break;
        case 0x1345u:
            vm->cpu.ip = 0x1345u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1347u; break;
        case 0x1347u:
            vm->cpu.ip = 0x1347u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0300u));
            pc = 0x134Bu; break;
        case 0x134Bu:
            vm->cpu.ip = 0x134Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x134Eu; break;
        case 0x134Eu:
            vm->cpu.ip = 0x134Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6818u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1351u; break;
        case 0x1351u:
            vm->cpu.ip = 0x1351u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x1353u; break;
        case 0x1353u:
            vm->cpu.ip = 0x1353u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1354u; break;
        case 0x1354u:
            vm->cpu.ip = 0x1354u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1357u; break;
        case 0x1357u:
            vm->cpu.ip = 0x1357u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x135Au; break;
        case 0x135Au:
            vm->cpu.ip = 0x135Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x135Bu; break;
        case 0x135Bu:
            vm->cpu.ip = 0x135Bu;
            st = pr_vm_call_near(vm, 0x135Eu, 0x02FAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x135Eu:
            vm->cpu.ip = 0x135Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1362u; break;
        case 0x1362u:
            vm->cpu.ip = 0x1362u;
            pc = pr_cc_e(&vm->cpu) ? 0x1380u : 0x1364u; break;
        case 0x1364u:
            vm->cpu.ip = 0x1364u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x1367u; break;
        case 0x1367u:
            vm->cpu.ip = 0x1367u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1369u; break;
        case 0x1369u:
            vm->cpu.ip = 0x1369u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1372u : 0x136Bu; break;
        case 0x136Bu:
            vm->cpu.ip = 0x136Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6818u), (uint8_t)(0x00u));
            pc = 0x1370u; break;
        case 0x1370u:
            vm->cpu.ip = 0x1370u;
            pc = 0x1380u; break;
        case 0x1372u:
            vm->cpu.ip = 0x1372u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1374u; break;
        case 0x1374u:
            vm->cpu.ip = 0x1374u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1380u : 0x1376u; break;
        case 0x1376u:
            vm->cpu.ip = 0x1376u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6818u))));
            pc = 0x1379u; break;
        case 0x1379u:
            vm->cpu.ip = 0x1379u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x137Bu; break;
        case 0x137Bu:
            vm->cpu.ip = 0x137Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x137Du; break;
        case 0x137Du:
            vm->cpu.ip = 0x137Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6818u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1380u; break;
        case 0x1380u:
            vm->cpu.ip = 0x1380u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6818u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1385u; break;
        case 0x1385u:
            vm->cpu.ip = 0x1385u;
            pc = pr_cc_a(&vm->cpu) ? 0x138Au : 0x1387u; break;
        case 0x1387u:
            vm->cpu.ip = 0x1387u;
            pc = 0x1642u; break;
        case 0x138Au:
            vm->cpu.ip = 0x138Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6818u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x138Fu; break;
        case 0x138Fu:
            vm->cpu.ip = 0x138Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x13D0u : 0x1391u; break;
        case 0x1391u:
            vm->cpu.ip = 0x1391u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFD00u));
            pc = 0x1395u; break;
        case 0x1395u:
            vm->cpu.ip = 0x1395u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1396u; break;
        case 0x1396u:
            vm->cpu.ip = 0x1396u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1397u; break;
        case 0x1397u:
            vm->cpu.ip = 0x1397u;
            vm->cpu.di = (uint16_t)(0x1287u);
            pc = 0x139Au; break;
        case 0x139Au:
            vm->cpu.ip = 0x139Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x139Bu; break;
        case 0x139Bu:
            vm->cpu.ip = 0x139Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x139Cu; break;
        case 0x139Cu:
            vm->cpu.ip = 0x139Cu;
            st = pr_vm_call_far(vm, 0x13A1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13A1u:
            vm->cpu.ip = 0x13A1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x13A5u; break;
        case 0x13A5u:
            vm->cpu.ip = 0x13A5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13A6u; break;
        case 0x13A6u:
            vm->cpu.ip = 0x13A6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13A7u; break;
        case 0x13A7u:
            vm->cpu.ip = 0x13A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6818u))));
            pc = 0x13AAu; break;
        case 0x13AAu:
            vm->cpu.ip = 0x13AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13ABu; break;
        case 0x13ABu:
            vm->cpu.ip = 0x13ABu;
            st = pr_vm_call_far(vm, 0x13B0u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13B0u:
            vm->cpu.ip = 0x13B0u;
            st = pr_vm_call_far(vm, 0x13B5u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13B5u:
            vm->cpu.ip = 0x13B5u;
            vm->cpu.di = (uint16_t)(0x128Eu);
            pc = 0x13B8u; break;
        case 0x13B8u:
            vm->cpu.ip = 0x13B8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x13B9u; break;
        case 0x13B9u:
            vm->cpu.ip = 0x13B9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13BAu; break;
        case 0x13BAu:
            vm->cpu.ip = 0x13BAu;
            st = pr_vm_call_far(vm, 0x13BFu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13BFu:
            vm->cpu.ip = 0x13BFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x13C3u; break;
        case 0x13C3u:
            vm->cpu.ip = 0x13C3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13C4u; break;
        case 0x13C4u:
            vm->cpu.ip = 0x13C4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13C5u; break;
        case 0x13C5u:
            vm->cpu.ip = 0x13C5u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x13C8u; break;
        case 0x13C8u:
            vm->cpu.ip = 0x13C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13C9u; break;
        case 0x13C9u:
            vm->cpu.ip = 0x13C9u;
            st = pr_vm_call_far(vm, 0x13CEu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13CEu:
            vm->cpu.ip = 0x13CEu;
            pc = 0x13E4u; break;
        case 0x13D0u:
            vm->cpu.ip = 0x13D0u;
            vm->cpu.di = (uint16_t)(0x12A1u);
            pc = 0x13D3u; break;
        case 0x13D3u:
            vm->cpu.ip = 0x13D3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x13D4u; break;
        case 0x13D4u:
            vm->cpu.ip = 0x13D4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13D5u; break;
        case 0x13D5u:
            vm->cpu.ip = 0x13D5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x13D9u; break;
        case 0x13D9u:
            vm->cpu.ip = 0x13D9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13DAu; break;
        case 0x13DAu:
            vm->cpu.ip = 0x13DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13DBu; break;
        case 0x13DBu:
            vm->cpu.ip = 0x13DBu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x13DEu; break;
        case 0x13DEu:
            vm->cpu.ip = 0x13DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13DFu; break;
        case 0x13DFu:
            vm->cpu.ip = 0x13DFu;
            st = pr_vm_call_far(vm, 0x13E4u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13E4u:
            vm->cpu.ip = 0x13E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6819u))));
            pc = 0x13E7u; break;
        case 0x13E7u:
            vm->cpu.ip = 0x13E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0xF7u)));
            pc = 0x13E9u; break;
        case 0x13E9u:
            vm->cpu.ip = 0x13E9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x13EBu; break;
        case 0x13EBu:
            vm->cpu.ip = 0x13EBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x141Au : 0x13EDu; break;
        case 0x13EDu:
            vm->cpu.ip = 0x13EDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x13F1u; break;
        case 0x13F1u:
            vm->cpu.ip = 0x13F1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13F2u; break;
        case 0x13F2u:
            vm->cpu.ip = 0x13F2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13F3u; break;
        case 0x13F3u:
            vm->cpu.ip = 0x13F3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x13F7u; break;
        case 0x13F7u:
            vm->cpu.ip = 0x13F7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13F8u; break;
        case 0x13F8u:
            vm->cpu.ip = 0x13F8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13F9u; break;
        case 0x13F9u:
            vm->cpu.ip = 0x13F9u;
            st = pr_vm_call_far(vm, 0x13FEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13FEu:
            vm->cpu.ip = 0x13FEu;
            vm->cpu.di = (uint16_t)(0x12BAu);
            pc = 0x1401u; break;
        case 0x1401u:
            vm->cpu.ip = 0x1401u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1402u; break;
        case 0x1402u:
            vm->cpu.ip = 0x1402u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1403u; break;
        case 0x1403u:
            vm->cpu.ip = 0x1403u;
            st = pr_vm_call_far(vm, 0x1408u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1408u:
            vm->cpu.ip = 0x1408u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x140Cu; break;
        case 0x140Cu:
            vm->cpu.ip = 0x140Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x140Du; break;
        case 0x140Du:
            vm->cpu.ip = 0x140Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x140Eu; break;
        case 0x140Eu:
            vm->cpu.ip = 0x140Eu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x1411u; break;
        case 0x1411u:
            vm->cpu.ip = 0x1411u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1412u; break;
        case 0x1412u:
            vm->cpu.ip = 0x1412u;
            st = pr_vm_call_far(vm, 0x1417u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1417u:
            vm->cpu.ip = 0x1417u;
            pc = 0x14A8u; break;
        case 0x141Au:
            vm->cpu.ip = 0x141Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x141Cu; break;
        case 0x141Cu:
            vm->cpu.ip = 0x141Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x144Au : 0x141Eu; break;
        case 0x141Eu:
            vm->cpu.ip = 0x141Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x1422u; break;
        case 0x1422u:
            vm->cpu.ip = 0x1422u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1423u; break;
        case 0x1423u:
            vm->cpu.ip = 0x1423u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1424u; break;
        case 0x1424u:
            vm->cpu.ip = 0x1424u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x1428u; break;
        case 0x1428u:
            vm->cpu.ip = 0x1428u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1429u; break;
        case 0x1429u:
            vm->cpu.ip = 0x1429u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x142Au; break;
        case 0x142Au:
            vm->cpu.ip = 0x142Au;
            st = pr_vm_call_far(vm, 0x142Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x142Fu:
            vm->cpu.ip = 0x142Fu;
            vm->cpu.di = (uint16_t)(0x12C4u);
            pc = 0x1432u; break;
        case 0x1432u:
            vm->cpu.ip = 0x1432u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1433u; break;
        case 0x1433u:
            vm->cpu.ip = 0x1433u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1434u; break;
        case 0x1434u:
            vm->cpu.ip = 0x1434u;
            st = pr_vm_call_far(vm, 0x1439u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1439u:
            vm->cpu.ip = 0x1439u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x143Du; break;
        case 0x143Du:
            vm->cpu.ip = 0x143Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x143Eu; break;
        case 0x143Eu:
            vm->cpu.ip = 0x143Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x143Fu; break;
        case 0x143Fu:
            vm->cpu.ip = 0x143Fu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x1442u; break;
        case 0x1442u:
            vm->cpu.ip = 0x1442u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1443u; break;
        case 0x1443u:
            vm->cpu.ip = 0x1443u;
            st = pr_vm_call_far(vm, 0x1448u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1448u:
            vm->cpu.ip = 0x1448u;
            pc = 0x14A8u; break;
        case 0x144Au:
            vm->cpu.ip = 0x144Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x144Cu; break;
        case 0x144Cu:
            vm->cpu.ip = 0x144Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x147Au : 0x144Eu; break;
        case 0x144Eu:
            vm->cpu.ip = 0x144Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x1452u; break;
        case 0x1452u:
            vm->cpu.ip = 0x1452u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1453u; break;
        case 0x1453u:
            vm->cpu.ip = 0x1453u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1454u; break;
        case 0x1454u:
            vm->cpu.ip = 0x1454u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x1458u; break;
        case 0x1458u:
            vm->cpu.ip = 0x1458u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1459u; break;
        case 0x1459u:
            vm->cpu.ip = 0x1459u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x145Au; break;
        case 0x145Au:
            vm->cpu.ip = 0x145Au;
            st = pr_vm_call_far(vm, 0x145Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x145Fu:
            vm->cpu.ip = 0x145Fu;
            vm->cpu.di = (uint16_t)(0x12CEu);
            pc = 0x1462u; break;
        case 0x1462u:
            vm->cpu.ip = 0x1462u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1463u; break;
        case 0x1463u:
            vm->cpu.ip = 0x1463u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1464u; break;
        case 0x1464u:
            vm->cpu.ip = 0x1464u;
            st = pr_vm_call_far(vm, 0x1469u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1469u:
            vm->cpu.ip = 0x1469u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x146Du; break;
        case 0x146Du:
            vm->cpu.ip = 0x146Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x146Eu; break;
        case 0x146Eu:
            vm->cpu.ip = 0x146Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x146Fu; break;
        case 0x146Fu:
            vm->cpu.ip = 0x146Fu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x1472u; break;
        case 0x1472u:
            vm->cpu.ip = 0x1472u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1473u; break;
        case 0x1473u:
            vm->cpu.ip = 0x1473u;
            st = pr_vm_call_far(vm, 0x1478u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1478u:
            vm->cpu.ip = 0x1478u;
            pc = 0x14A8u; break;
        case 0x147Au:
            vm->cpu.ip = 0x147Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x147Cu; break;
        case 0x147Cu:
            vm->cpu.ip = 0x147Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x14A8u : 0x147Eu; break;
        case 0x147Eu:
            vm->cpu.ip = 0x147Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x1482u; break;
        case 0x1482u:
            vm->cpu.ip = 0x1482u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1483u; break;
        case 0x1483u:
            vm->cpu.ip = 0x1483u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1484u; break;
        case 0x1484u:
            vm->cpu.ip = 0x1484u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x1488u; break;
        case 0x1488u:
            vm->cpu.ip = 0x1488u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1489u; break;
        case 0x1489u:
            vm->cpu.ip = 0x1489u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x148Au; break;
        case 0x148Au:
            vm->cpu.ip = 0x148Au;
            st = pr_vm_call_far(vm, 0x148Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x148Fu:
            vm->cpu.ip = 0x148Fu;
            vm->cpu.di = (uint16_t)(0x12DFu);
            pc = 0x1492u; break;
        case 0x1492u:
            vm->cpu.ip = 0x1492u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1493u; break;
        case 0x1493u:
            vm->cpu.ip = 0x1493u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1494u; break;
        case 0x1494u:
            vm->cpu.ip = 0x1494u;
            st = pr_vm_call_far(vm, 0x1499u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1499u:
            vm->cpu.ip = 0x1499u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x149Du; break;
        case 0x149Du:
            vm->cpu.ip = 0x149Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x149Eu; break;
        case 0x149Eu:
            vm->cpu.ip = 0x149Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x149Fu; break;
        case 0x149Fu:
            vm->cpu.ip = 0x149Fu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x14A2u; break;
        case 0x14A2u:
            vm->cpu.ip = 0x14A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14A3u; break;
        case 0x14A3u:
            vm->cpu.ip = 0x14A3u;
            st = pr_vm_call_far(vm, 0x14A8u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14A8u:
            vm->cpu.ip = 0x14A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6819u))));
            pc = 0x14ABu; break;
        case 0x14ABu:
            vm->cpu.ip = 0x14ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x08u)));
            pc = 0x14ADu; break;
        case 0x14ADu:
            vm->cpu.ip = 0x14ADu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6819u)));
            pc = 0x14B1u; break;
        case 0x14B1u:
            vm->cpu.ip = 0x14B1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x14DDu : 0x14B3u; break;
        case 0x14B3u:
            vm->cpu.ip = 0x14B3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x14B7u; break;
        case 0x14B7u:
            vm->cpu.ip = 0x14B7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x14B8u; break;
        case 0x14B8u:
            vm->cpu.ip = 0x14B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14B9u; break;
        case 0x14B9u:
            vm->cpu.ip = 0x14B9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x14BDu; break;
        case 0x14BDu:
            vm->cpu.ip = 0x14BDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x14BEu; break;
        case 0x14BEu:
            vm->cpu.ip = 0x14BEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14BFu; break;
        case 0x14BFu:
            vm->cpu.ip = 0x14BFu;
            st = pr_vm_call_far(vm, 0x14C4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14C4u:
            vm->cpu.ip = 0x14C4u;
            vm->cpu.di = (uint16_t)(0x12E9u);
            pc = 0x14C7u; break;
        case 0x14C7u:
            vm->cpu.ip = 0x14C7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x14C8u; break;
        case 0x14C8u:
            vm->cpu.ip = 0x14C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14C9u; break;
        case 0x14C9u:
            vm->cpu.ip = 0x14C9u;
            st = pr_vm_call_far(vm, 0x14CEu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14CEu:
            vm->cpu.ip = 0x14CEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x14D2u; break;
        case 0x14D2u:
            vm->cpu.ip = 0x14D2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x14D3u; break;
        case 0x14D3u:
            vm->cpu.ip = 0x14D3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14D4u; break;
        case 0x14D4u:
            vm->cpu.ip = 0x14D4u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x14D7u; break;
        case 0x14D7u:
            vm->cpu.ip = 0x14D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14D8u; break;
        case 0x14D8u:
            vm->cpu.ip = 0x14D8u;
            st = pr_vm_call_far(vm, 0x14DDu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14DDu:
            vm->cpu.ip = 0x14DDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x14E0u; break;
        case 0x14E0u:
            vm->cpu.ip = 0x14E0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x14E3u; break;
        case 0x14E3u:
            vm->cpu.ip = 0x14E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x14E5u; break;
        case 0x14E5u:
            vm->cpu.ip = 0x14E5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14E6u; break;
        case 0x14E6u:
            vm->cpu.ip = 0x14E6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x14EAu; break;
        case 0x14EAu:
            vm->cpu.ip = 0x14EAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x14EBu; break;
        case 0x14EBu:
            vm->cpu.ip = 0x14EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14ECu; break;
        case 0x14ECu:
            vm->cpu.ip = 0x14ECu;
            st = pr_vm_call_far(vm, 0x14F1u, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14F1u:
            vm->cpu.ip = 0x14F1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x14F4u; break;
        case 0x14F4u:
            vm->cpu.ip = 0x14F4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x14F7u; break;
        case 0x14F7u:
            vm->cpu.ip = 0x14F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6818u))));
            pc = 0x14FAu; break;
        case 0x14FAu:
            vm->cpu.ip = 0x14FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14FBu; break;
        case 0x14FBu:
            vm->cpu.ip = 0x14FBu;
            st = pr_vm_call_far(vm, 0x1500u, 0x00BAu, 0x2228u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1500u:
            vm->cpu.ip = 0x1500u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1505u; break;
        case 0x1505u:
            vm->cpu.ip = 0x1505u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1560u : 0x1507u; break;
        case 0x1507u:
            vm->cpu.ip = 0x1507u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x150Au; break;
        case 0x150Au:
            vm->cpu.ip = 0x150Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x150Fu; break;
        case 0x150Fu:
            vm->cpu.ip = 0x150Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u), (uint8_t)(0x00u));
            pc = 0x1514u; break;
        case 0x1514u:
            vm->cpu.ip = 0x1514u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1517u; break;
        case 0x1517u:
            vm->cpu.ip = 0x1517u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x151Cu; break;
        case 0x151Cu:
            vm->cpu.ip = 0x151Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1520u; break;
        case 0x1520u:
            vm->cpu.ip = 0x1520u;
            pc = pr_cc_be(&vm->cpu) ? 0x1560u : 0x1522u; break;
        case 0x1522u:
            vm->cpu.ip = 0x1522u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1525u; break;
        case 0x1525u:
            vm->cpu.ip = 0x1525u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1528u; break;
        case 0x1528u:
            vm->cpu.ip = 0x1528u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF3u));
            pc = 0x152Cu; break;
        case 0x152Cu:
            vm->cpu.ip = 0x152Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x152Du; break;
        case 0x152Du:
            vm->cpu.ip = 0x152Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x152Eu; break;
        case 0x152Eu:
            vm->cpu.ip = 0x152Eu;
            vm->cpu.di = (uint16_t)(0x12F4u);
            pc = 0x1531u; break;
        case 0x1531u:
            vm->cpu.ip = 0x1531u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1532u; break;
        case 0x1532u:
            vm->cpu.ip = 0x1532u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1533u; break;
        case 0x1533u:
            vm->cpu.ip = 0x1533u;
            st = pr_vm_call_far(vm, 0x1538u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1538u:
            vm->cpu.ip = 0x1538u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x153Au; break;
        case 0x153Au:
            vm->cpu.ip = 0x153Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x153Bu; break;
        case 0x153Bu:
            vm->cpu.ip = 0x153Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x153Du; break;
        case 0x153Du:
            vm->cpu.ip = 0x153Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x153Eu; break;
        case 0x153Eu:
            vm->cpu.ip = 0x153Eu;
            st = pr_vm_call_far(vm, 0x1543u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1543u:
            vm->cpu.ip = 0x1543u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1546u; break;
        case 0x1546u:
            vm->cpu.ip = 0x1546u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x154Bu; break;
        case 0x154Bu:
            vm->cpu.ip = 0x154Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x154Eu; break;
        case 0x154Eu:
            vm->cpu.ip = 0x154Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x154Fu; break;
        case 0x154Fu:
            vm->cpu.ip = 0x154Fu;
            st = pr_vm_call_far(vm, 0x1554u, 0x00BAu, 0x148Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1554u:
            vm->cpu.ip = 0x1554u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1557u; break;
        case 0x1557u:
            vm->cpu.ip = 0x1557u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x155Cu; break;
        case 0x155Cu:
            vm->cpu.ip = 0x155Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x1560u; break;
        case 0x1560u:
            vm->cpu.ip = 0x1560u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1563u; break;
        case 0x1563u:
            vm->cpu.ip = 0x1563u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1569u; break;
        case 0x1569u:
            vm->cpu.ip = 0x1569u;
            pc = pr_cc_e(&vm->cpu) ? 0x156Eu : 0x156Bu; break;
        case 0x156Bu:
            vm->cpu.ip = 0x156Bu;
            pc = 0x163Du; break;
        case 0x156Eu:
            vm->cpu.ip = 0x156Eu;
            vm->cpu.di = (uint16_t)(0x1301u);
            pc = 0x1571u; break;
        case 0x1571u:
            vm->cpu.ip = 0x1571u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1572u; break;
        case 0x1572u:
            vm->cpu.ip = 0x1572u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1573u; break;
        case 0x1573u:
            vm->cpu.ip = 0x1573u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x1577u; break;
        case 0x1577u:
            vm->cpu.ip = 0x1577u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1578u; break;
        case 0x1578u:
            vm->cpu.ip = 0x1578u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1579u; break;
        case 0x1579u:
            vm->cpu.ip = 0x1579u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x157Cu; break;
        case 0x157Cu:
            vm->cpu.ip = 0x157Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x157Du; break;
        case 0x157Du:
            vm->cpu.ip = 0x157Du;
            st = pr_vm_call_far(vm, 0x1582u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1582u:
            vm->cpu.ip = 0x1582u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1585u; break;
        case 0x1585u:
            vm->cpu.ip = 0x1585u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x158Bu; break;
        case 0x158Bu:
            vm->cpu.ip = 0x158Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x15B7u : 0x158Du; break;
        case 0x158Du:
            vm->cpu.ip = 0x158Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x1591u; break;
        case 0x1591u:
            vm->cpu.ip = 0x1591u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1592u; break;
        case 0x1592u:
            vm->cpu.ip = 0x1592u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1593u; break;
        case 0x1593u:
            vm->cpu.ip = 0x1593u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x1597u; break;
        case 0x1597u:
            vm->cpu.ip = 0x1597u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1598u; break;
        case 0x1598u:
            vm->cpu.ip = 0x1598u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1599u; break;
        case 0x1599u:
            vm->cpu.ip = 0x1599u;
            st = pr_vm_call_far(vm, 0x159Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x159Eu:
            vm->cpu.ip = 0x159Eu;
            vm->cpu.di = (uint16_t)(0x130Bu);
            pc = 0x15A1u; break;
        case 0x15A1u:
            vm->cpu.ip = 0x15A1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x15A2u; break;
        case 0x15A2u:
            vm->cpu.ip = 0x15A2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15A3u; break;
        case 0x15A3u:
            vm->cpu.ip = 0x15A3u;
            st = pr_vm_call_far(vm, 0x15A8u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15A8u:
            vm->cpu.ip = 0x15A8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x15ACu; break;
        case 0x15ACu:
            vm->cpu.ip = 0x15ACu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x15ADu; break;
        case 0x15ADu:
            vm->cpu.ip = 0x15ADu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15AEu; break;
        case 0x15AEu:
            vm->cpu.ip = 0x15AEu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x15B1u; break;
        case 0x15B1u:
            vm->cpu.ip = 0x15B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15B2u; break;
        case 0x15B2u:
            vm->cpu.ip = 0x15B2u;
            st = pr_vm_call_far(vm, 0x15B7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15B7u:
            vm->cpu.ip = 0x15B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x15BAu; break;
        case 0x15BAu:
            vm->cpu.ip = 0x15BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu))));
            pc = 0x15BFu; break;
        case 0x15BFu:
            vm->cpu.ip = 0x15BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15C0u; break;
        case 0x15C0u:
            vm->cpu.ip = 0x15C0u;
            vm->cpu.di = (uint16_t)(0x131Au);
            pc = 0x15C3u; break;
        case 0x15C3u:
            vm->cpu.ip = 0x15C3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x15C4u; break;
        case 0x15C4u:
            vm->cpu.ip = 0x15C4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15C5u; break;
        case 0x15C5u:
            vm->cpu.ip = 0x15C5u;
            st = pr_vm_call_far(vm, 0x15CAu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15CAu:
            vm->cpu.ip = 0x15CAu;
            pc = pr_cc_e(&vm->cpu) ? 0x15E0u : 0x15CCu; break;
        case 0x15CCu:
            vm->cpu.ip = 0x15CCu;
            vm->cpu.di = (uint16_t)(0x133Au);
            pc = 0x15CFu; break;
        case 0x15CFu:
            vm->cpu.ip = 0x15CFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x15D0u; break;
        case 0x15D0u:
            vm->cpu.ip = 0x15D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15D1u; break;
        case 0x15D1u:
            vm->cpu.ip = 0x15D1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x15D5u; break;
        case 0x15D5u:
            vm->cpu.ip = 0x15D5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x15D6u; break;
        case 0x15D6u:
            vm->cpu.ip = 0x15D6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15D7u; break;
        case 0x15D7u:
            vm->cpu.ip = 0x15D7u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x15DAu; break;
        case 0x15DAu:
            vm->cpu.ip = 0x15DAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15DBu; break;
        case 0x15DBu:
            vm->cpu.ip = 0x15DBu;
            st = pr_vm_call_far(vm, 0x15E0u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15E0u:
            vm->cpu.ip = 0x15E0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x15E3u; break;
        case 0x15E3u:
            vm->cpu.ip = 0x15E3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x15E6u; break;
        case 0x15E6u:
            vm->cpu.ip = 0x15E6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x15EAu; break;
        case 0x15EAu:
            vm->cpu.ip = 0x15EAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x15EBu; break;
        case 0x15EBu:
            vm->cpu.ip = 0x15EBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15ECu; break;
        case 0x15ECu:
            vm->cpu.ip = 0x15ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5E25u))));
            pc = 0x15EFu; break;
        case 0x15EFu:
            vm->cpu.ip = 0x15EFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15F1u; break;
        case 0x15F1u:
            vm->cpu.ip = 0x15F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x15F2u; break;
        case 0x15F2u:
            vm->cpu.ip = 0x15F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15F3u; break;
        case 0x15F3u:
            vm->cpu.ip = 0x15F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x15F5u; break;
        case 0x15F5u:
            vm->cpu.ip = 0x15F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15F6u; break;
        case 0x15F6u:
            vm->cpu.ip = 0x15F6u;
            st = pr_vm_call_far(vm, 0x15FBu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15FBu:
            vm->cpu.ip = 0x15FBu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1600u; break;
        case 0x1600u:
            vm->cpu.ip = 0x1600u;
            pc = pr_cc_e(&vm->cpu) ? 0x1609u : 0x1602u; break;
        case 0x1602u:
            vm->cpu.ip = 0x1602u;
            st = pr_vm_call_far(vm, 0x1607u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1607u:
            vm->cpu.ip = 0x1607u;
            pc = 0x163Du; break;
        case 0x1609u:
            vm->cpu.ip = 0x1609u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x160Cu; break;
        case 0x160Cu:
            vm->cpu.ip = 0x160Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x160Fu; break;
        case 0x160Fu:
            vm->cpu.ip = 0x160Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1610u; break;
        case 0x1610u:
            vm->cpu.ip = 0x1610u;
            st = pr_vm_call_near(vm, 0x1613u, 0x100Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1613u:
            vm->cpu.ip = 0x1613u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1615u; break;
        case 0x1615u:
            vm->cpu.ip = 0x1615u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1616u; break;
        case 0x1616u:
            vm->cpu.ip = 0x1616u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1619u; break;
        case 0x1619u:
            vm->cpu.ip = 0x1619u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x161Cu; break;
        case 0x161Cu:
            vm->cpu.ip = 0x161Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x161Du; break;
        case 0x161Du:
            vm->cpu.ip = 0x161Du;
            st = pr_vm_call_near(vm, 0x1620u, 0x02FAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1620u:
            vm->cpu.ip = 0x1620u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1623u; break;
        case 0x1623u:
            vm->cpu.ip = 0x1623u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1629u; break;
        case 0x1629u:
            vm->cpu.ip = 0x1629u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1638u : 0x162Bu; break;
        case 0x162Bu:
            vm->cpu.ip = 0x162Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x162Eu; break;
        case 0x162Eu:
            vm->cpu.ip = 0x162Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1631u; break;
        case 0x1631u:
            vm->cpu.ip = 0x1631u;
            st = pr_vm_call_far(vm, 0x1636u, 0x03E0u, 0x0075u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1636u:
            vm->cpu.ip = 0x1636u;
            pc = 0x163Du; break;
        case 0x1638u:
            vm->cpu.ip = 0x1638u;
            st = pr_vm_call_far(vm, 0x163Du, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x163Du:
            vm->cpu.ip = 0x163Du;
            st = pr_vm_call_far(vm, 0x1642u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1642u:
            vm->cpu.ip = 0x1642u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1644u; break;
        case 0x1644u:
            vm->cpu.ip = 0x1644u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1645u; break;
        case 0x1645u:
            vm->cpu.ip = 0x1645u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_1344(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_1344(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
