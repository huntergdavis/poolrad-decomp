#include "poolrad/batch15b_vm.h"

/* OVL_0025_12FB: canonical_seg=0x0025 entry=0x12FB reachable_end=0x154D (594 code B, 626 bound B) */
pr_vm_status pr_vm_body_ovl_0025_12fb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x12FBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x12FBu:
            vm->cpu.ip = 0x12FBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x12FCu; break;
        case 0x12FCu:
            vm->cpu.ip = 0x12FCu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x12FEu; break;
        case 0x12FEu:
            vm->cpu.ip = 0x12FEu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0202u));
            pc = 0x1302u; break;
        case 0x1302u:
            vm->cpu.ip = 0x1302u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1305u; break;
        case 0x1305u:
            vm->cpu.ip = 0x1305u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1306u; break;
        case 0x1306u:
            vm->cpu.ip = 0x1306u;
            st = pr_vm_call_near(vm, 0x1309u, 0x06FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1309u:
            vm->cpu.ip = 0x1309u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x130Cu; break;
        case 0x130Cu:
            vm->cpu.ip = 0x130Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x130Fu; break;
        case 0x130Fu:
            vm->cpu.ip = 0x130Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1311u; break;
        case 0x1311u:
            vm->cpu.ip = 0x1311u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1313u; break;
        case 0x1313u:
            vm->cpu.ip = 0x1313u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1315u; break;
        case 0x1315u:
            vm->cpu.ip = 0x1315u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1317u; break;
        case 0x1317u:
            vm->cpu.ip = 0x1317u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6FC8u), (uint8_t)(0x00u));
            pc = 0x131Cu; break;
        case 0x131Cu:
            vm->cpu.ip = 0x131Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x1320u; break;
        case 0x1320u:
            vm->cpu.ip = 0x1320u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1323u; break;
        case 0x1323u:
            vm->cpu.ip = 0x1323u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1325u; break;
        case 0x1325u:
            vm->cpu.ip = 0x1325u;
            pc = pr_cc_ne(&vm->cpu) ? 0x13A3u : 0x1327u; break;
        case 0x1327u:
            vm->cpu.ip = 0x1327u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x132Au; break;
        case 0x132Au:
            vm->cpu.ip = 0x132Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x132Cu; break;
        case 0x132Cu:
            vm->cpu.ip = 0x132Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x132Fu; break;
        case 0x132Fu:
            vm->cpu.ip = 0x132Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1331u; break;
        case 0x1331u:
            vm->cpu.ip = 0x1331u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1335u; break;
        case 0x1335u:
            vm->cpu.ip = 0x1335u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1337u; break;
        case 0x1337u:
            vm->cpu.ip = 0x1337u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x6E00u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x133Du; break;
        case 0x133Du:
            vm->cpu.ip = 0x133Du;
            pc = pr_cc_e(&vm->cpu) ? 0x13A0u : 0x133Fu; break;
        case 0x133Fu:
            vm->cpu.ip = 0x133Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x1343u; break;
        case 0x1343u:
            vm->cpu.ip = 0x1343u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1344u; break;
        case 0x1344u:
            vm->cpu.ip = 0x1344u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1345u; break;
        case 0x1345u:
            vm->cpu.ip = 0x1345u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x1348u; break;
        case 0x1348u:
            vm->cpu.ip = 0x1348u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x134Au; break;
        case 0x134Au:
            vm->cpu.ip = 0x134Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x134Cu; break;
        case 0x134Cu:
            vm->cpu.ip = 0x134Cu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x134Eu; break;
        case 0x134Eu:
            vm->cpu.ip = 0x134Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1350u; break;
        case 0x1350u:
            vm->cpu.ip = 0x1350u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x1354u; break;
        case 0x1354u:
            vm->cpu.ip = 0x1354u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1355u; break;
        case 0x1355u:
            vm->cpu.ip = 0x1355u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1356u; break;
        case 0x1356u:
            vm->cpu.ip = 0x1356u;
            st = pr_vm_call_far(vm, 0x135Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x135Bu:
            vm->cpu.ip = 0x135Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFEu));
            pc = 0x135Fu; break;
        case 0x135Fu:
            vm->cpu.ip = 0x135Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1360u; break;
        case 0x1360u:
            vm->cpu.ip = 0x1360u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1361u; break;
        case 0x1361u:
            vm->cpu.ip = 0x1361u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1364u; break;
        case 0x1364u:
            vm->cpu.ip = 0x1364u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1366u; break;
        case 0x1366u:
            vm->cpu.ip = 0x1366u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1369u; break;
        case 0x1369u:
            vm->cpu.ip = 0x1369u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x136Bu; break;
        case 0x136Bu:
            vm->cpu.ip = 0x136Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x136Fu; break;
        case 0x136Fu:
            vm->cpu.ip = 0x136Fu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1371u; break;
        case 0x1371u:
            vm->cpu.ip = 0x1371u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x6E00u))));
            pc = 0x1376u; break;
        case 0x1376u:
            vm->cpu.ip = 0x1376u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1377u; break;
        case 0x1377u:
            vm->cpu.ip = 0x1377u;
            st = pr_vm_call_far(vm, 0x137Cu, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x137Cu:
            vm->cpu.ip = 0x137Cu;
            st = pr_vm_call_far(vm, 0x1381u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1381u:
            vm->cpu.ip = 0x1381u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x1384u; break;
        case 0x1384u:
            vm->cpu.ip = 0x1384u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1386u; break;
        case 0x1386u:
            vm->cpu.ip = 0x1386u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1388u; break;
        case 0x1388u:
            vm->cpu.ip = 0x1388u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x138Au; break;
        case 0x138Au:
            vm->cpu.ip = 0x138Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x138Cu; break;
        case 0x138Cu:
            vm->cpu.ip = 0x138Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x1390u; break;
        case 0x1390u:
            vm->cpu.ip = 0x1390u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1391u; break;
        case 0x1391u:
            vm->cpu.ip = 0x1391u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1392u; break;
        case 0x1392u:
            vm->cpu.ip = 0x1392u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x1395u; break;
        case 0x1395u:
            vm->cpu.ip = 0x1395u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1396u; break;
        case 0x1396u:
            vm->cpu.ip = 0x1396u;
            st = pr_vm_call_far(vm, 0x139Bu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x139Bu:
            vm->cpu.ip = 0x139Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x139Eu; break;
        case 0x139Eu:
            vm->cpu.ip = 0x139Eu;
            pc = 0x1327u; break;
        case 0x13A0u:
            vm->cpu.ip = 0x13A0u;
            pc = 0x1547u; break;
        case 0x13A3u:
            vm->cpu.ip = 0x13A3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x13A5u; break;
        case 0x13A5u:
            vm->cpu.ip = 0x13A5u;
            pc = pr_cc_e(&vm->cpu) ? 0x13AAu : 0x13A7u; break;
        case 0x13A7u:
            vm->cpu.ip = 0x13A7u;
            pc = 0x144Fu; break;
        case 0x13AAu:
            vm->cpu.ip = 0x13AAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x6B00u); }
            pc = 0x13AFu; break;
        case 0x13AFu:
            vm->cpu.ip = 0x13AFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x13D3u : 0x13B1u; break;
        case 0x13B1u:
            vm->cpu.ip = 0x13B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x13B5u; break;
        case 0x13B5u:
            vm->cpu.ip = 0x13B5u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x13B6u; break;
        case 0x13B6u:
            vm->cpu.ip = 0x13B6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13B7u; break;
        case 0x13B7u:
            vm->cpu.ip = 0x13B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x13BAu; break;
        case 0x13BAu:
            vm->cpu.ip = 0x13BAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x13BCu; break;
        case 0x13BCu:
            vm->cpu.ip = 0x13BCu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x13BEu; break;
        case 0x13BEu:
            vm->cpu.ip = 0x13BEu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x13C0u; break;
        case 0x13C0u:
            vm->cpu.ip = 0x13C0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x13C2u; break;
        case 0x13C2u:
            vm->cpu.ip = 0x13C2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x13C6u; break;
        case 0x13C6u:
            vm->cpu.ip = 0x13C6u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x13C7u; break;
        case 0x13C7u:
            vm->cpu.ip = 0x13C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13C8u; break;
        case 0x13C8u:
            vm->cpu.ip = 0x13C8u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x13CBu; break;
        case 0x13CBu:
            vm->cpu.ip = 0x13CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13CCu; break;
        case 0x13CCu:
            vm->cpu.ip = 0x13CCu;
            st = pr_vm_call_far(vm, 0x13D1u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13D1u:
            vm->cpu.ip = 0x13D1u;
            pc = 0x144Cu; break;
        case 0x13D3u:
            vm->cpu.ip = 0x13D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x13D6u; break;
        case 0x13D6u:
            vm->cpu.ip = 0x13D6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x13D8u; break;
        case 0x13D8u:
            vm->cpu.ip = 0x13D8u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x13DBu; break;
        case 0x13DBu:
            vm->cpu.ip = 0x13DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x13DDu; break;
        case 0x13DDu:
            vm->cpu.ip = 0x13DDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x13E1u; break;
        case 0x13E1u:
            vm->cpu.ip = 0x13E1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x13E3u; break;
        case 0x13E3u:
            vm->cpu.ip = 0x13E3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x2A00u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x13E9u; break;
        case 0x13E9u:
            vm->cpu.ip = 0x13E9u;
            pc = pr_cc_e(&vm->cpu) ? 0x144Cu : 0x13EBu; break;
        case 0x13EBu:
            vm->cpu.ip = 0x13EBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x13EFu; break;
        case 0x13EFu:
            vm->cpu.ip = 0x13EFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13F0u; break;
        case 0x13F0u:
            vm->cpu.ip = 0x13F0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13F1u; break;
        case 0x13F1u:
            vm->cpu.ip = 0x13F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x13F4u; break;
        case 0x13F4u:
            vm->cpu.ip = 0x13F4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x13F6u; break;
        case 0x13F6u:
            vm->cpu.ip = 0x13F6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x13F8u; break;
        case 0x13F8u:
            vm->cpu.ip = 0x13F8u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x13FAu; break;
        case 0x13FAu:
            vm->cpu.ip = 0x13FAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x13FCu; break;
        case 0x13FCu:
            vm->cpu.ip = 0x13FCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x1400u; break;
        case 0x1400u:
            vm->cpu.ip = 0x1400u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1401u; break;
        case 0x1401u:
            vm->cpu.ip = 0x1401u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1402u; break;
        case 0x1402u:
            vm->cpu.ip = 0x1402u;
            st = pr_vm_call_far(vm, 0x1407u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFEu));
            pc = 0x140Bu; break;
        case 0x140Bu:
            vm->cpu.ip = 0x140Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x140Cu; break;
        case 0x140Cu:
            vm->cpu.ip = 0x140Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x140Du; break;
        case 0x140Du:
            vm->cpu.ip = 0x140Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1410u; break;
        case 0x1410u:
            vm->cpu.ip = 0x1410u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1412u; break;
        case 0x1412u:
            vm->cpu.ip = 0x1412u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1415u; break;
        case 0x1415u:
            vm->cpu.ip = 0x1415u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1417u; break;
        case 0x1417u:
            vm->cpu.ip = 0x1417u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x141Bu; break;
        case 0x141Bu:
            vm->cpu.ip = 0x141Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x141Du; break;
        case 0x141Du:
            vm->cpu.ip = 0x141Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x2A00u))));
            pc = 0x1422u; break;
        case 0x1422u:
            vm->cpu.ip = 0x1422u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1423u; break;
        case 0x1423u:
            vm->cpu.ip = 0x1423u;
            st = pr_vm_call_far(vm, 0x1428u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1428u:
            vm->cpu.ip = 0x1428u;
            st = pr_vm_call_far(vm, 0x142Du, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x142Du:
            vm->cpu.ip = 0x142Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x1430u; break;
        case 0x1430u:
            vm->cpu.ip = 0x1430u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1432u; break;
        case 0x1432u:
            vm->cpu.ip = 0x1432u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1434u; break;
        case 0x1434u:
            vm->cpu.ip = 0x1434u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1436u; break;
        case 0x1436u:
            vm->cpu.ip = 0x1436u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1438u; break;
        case 0x1438u:
            vm->cpu.ip = 0x1438u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x143Cu; break;
        case 0x143Cu:
            vm->cpu.ip = 0x143Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x143Du; break;
        case 0x143Du:
            vm->cpu.ip = 0x143Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x143Eu; break;
        case 0x143Eu:
            vm->cpu.ip = 0x143Eu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x1441u; break;
        case 0x1441u:
            vm->cpu.ip = 0x1441u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1442u; break;
        case 0x1442u:
            vm->cpu.ip = 0x1442u;
            st = pr_vm_call_far(vm, 0x1447u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1447u:
            vm->cpu.ip = 0x1447u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x144Au; break;
        case 0x144Au:
            vm->cpu.ip = 0x144Au;
            pc = 0x13D3u; break;
        case 0x144Cu:
            vm->cpu.ip = 0x144Cu;
            pc = 0x1547u; break;
        case 0x144Fu:
            vm->cpu.ip = 0x144Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1451u; break;
        case 0x1451u:
            vm->cpu.ip = 0x1451u;
            pc = pr_cc_ne(&vm->cpu) ? 0x14CEu : 0x1453u; break;
        case 0x1453u:
            vm->cpu.ip = 0x1453u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1456u; break;
        case 0x1456u:
            vm->cpu.ip = 0x1456u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1458u; break;
        case 0x1458u:
            vm->cpu.ip = 0x1458u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x145Bu; break;
        case 0x145Bu:
            vm->cpu.ip = 0x145Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x145Du; break;
        case 0x145Du:
            vm->cpu.ip = 0x145Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DAu)));
            pc = 0x1461u; break;
        case 0x1461u:
            vm->cpu.ip = 0x1461u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1463u; break;
        case 0x1463u:
            vm->cpu.ip = 0x1463u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0xD200u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1469u; break;
        case 0x1469u:
            vm->cpu.ip = 0x1469u;
            pc = pr_cc_e(&vm->cpu) ? 0x14CCu : 0x146Bu; break;
        case 0x146Bu:
            vm->cpu.ip = 0x146Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x146Fu; break;
        case 0x146Fu:
            vm->cpu.ip = 0x146Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1470u; break;
        case 0x1470u:
            vm->cpu.ip = 0x1470u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1471u; break;
        case 0x1471u:
            vm->cpu.ip = 0x1471u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x1474u; break;
        case 0x1474u:
            vm->cpu.ip = 0x1474u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1476u; break;
        case 0x1476u:
            vm->cpu.ip = 0x1476u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1478u; break;
        case 0x1478u:
            vm->cpu.ip = 0x1478u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x147Au; break;
        case 0x147Au:
            vm->cpu.ip = 0x147Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x147Cu; break;
        case 0x147Cu:
            vm->cpu.ip = 0x147Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x1480u; break;
        case 0x1480u:
            vm->cpu.ip = 0x1480u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1481u; break;
        case 0x1481u:
            vm->cpu.ip = 0x1481u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1482u; break;
        case 0x1482u:
            vm->cpu.ip = 0x1482u;
            st = pr_vm_call_far(vm, 0x1487u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1487u:
            vm->cpu.ip = 0x1487u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFEu));
            pc = 0x148Bu; break;
        case 0x148Bu:
            vm->cpu.ip = 0x148Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x148Cu; break;
        case 0x148Cu:
            vm->cpu.ip = 0x148Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x148Du; break;
        case 0x148Du:
            vm->cpu.ip = 0x148Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1490u; break;
        case 0x1490u:
            vm->cpu.ip = 0x1490u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1492u; break;
        case 0x1492u:
            vm->cpu.ip = 0x1492u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1495u; break;
        case 0x1495u:
            vm->cpu.ip = 0x1495u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1497u; break;
        case 0x1497u:
            vm->cpu.ip = 0x1497u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DAu)));
            pc = 0x149Bu; break;
        case 0x149Bu:
            vm->cpu.ip = 0x149Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x149Du; break;
        case 0x149Du:
            vm->cpu.ip = 0x149Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0xD200u))));
            pc = 0x14A2u; break;
        case 0x14A2u:
            vm->cpu.ip = 0x14A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14A3u; break;
        case 0x14A3u:
            vm->cpu.ip = 0x14A3u;
            st = pr_vm_call_far(vm, 0x14A8u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14A8u:
            vm->cpu.ip = 0x14A8u;
            st = pr_vm_call_far(vm, 0x14ADu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14ADu:
            vm->cpu.ip = 0x14ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x14B0u; break;
        case 0x14B0u:
            vm->cpu.ip = 0x14B0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14B2u; break;
        case 0x14B2u:
            vm->cpu.ip = 0x14B2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x14B4u; break;
        case 0x14B4u:
            vm->cpu.ip = 0x14B4u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x14B6u; break;
        case 0x14B6u:
            vm->cpu.ip = 0x14B6u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x14B8u; break;
        case 0x14B8u:
            vm->cpu.ip = 0x14B8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x14BCu; break;
        case 0x14BCu:
            vm->cpu.ip = 0x14BCu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x14BDu; break;
        case 0x14BDu:
            vm->cpu.ip = 0x14BDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14BEu; break;
        case 0x14BEu:
            vm->cpu.ip = 0x14BEu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x14C1u; break;
        case 0x14C1u:
            vm->cpu.ip = 0x14C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14C2u; break;
        case 0x14C2u:
            vm->cpu.ip = 0x14C2u;
            st = pr_vm_call_far(vm, 0x14C7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14C7u:
            vm->cpu.ip = 0x14C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x14CAu; break;
        case 0x14CAu:
            vm->cpu.ip = 0x14CAu;
            pc = 0x1453u; break;
        case 0x14CCu:
            vm->cpu.ip = 0x14CCu;
            pc = 0x1547u; break;
        case 0x14CEu:
            vm->cpu.ip = 0x14CEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x14D0u; break;
        case 0x14D0u:
            vm->cpu.ip = 0x14D0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1547u : 0x14D2u; break;
        case 0x14D2u:
            vm->cpu.ip = 0x14D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x14D5u; break;
        case 0x14D5u:
            vm->cpu.ip = 0x14D5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14D7u; break;
        case 0x14D7u:
            vm->cpu.ip = 0x14D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x14DAu; break;
        case 0x14DAu:
            vm->cpu.ip = 0x14DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DEu)));
            pc = 0x14DEu; break;
        case 0x14DEu:
            vm->cpu.ip = 0x14DEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x14E0u; break;
        case 0x14E0u:
            vm->cpu.ip = 0x14E0u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x6700u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x14E6u; break;
        case 0x14E6u:
            vm->cpu.ip = 0x14E6u;
            pc = pr_cc_e(&vm->cpu) ? 0x1547u : 0x14E8u; break;
        case 0x14E8u:
            vm->cpu.ip = 0x14E8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x14ECu; break;
        case 0x14ECu:
            vm->cpu.ip = 0x14ECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x14EDu; break;
        case 0x14EDu:
            vm->cpu.ip = 0x14EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14EEu; break;
        case 0x14EEu:
            vm->cpu.ip = 0x14EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x14F1u; break;
        case 0x14F1u:
            vm->cpu.ip = 0x14F1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14F3u; break;
        case 0x14F3u:
            vm->cpu.ip = 0x14F3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x14F5u; break;
        case 0x14F5u:
            vm->cpu.ip = 0x14F5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x14F7u; break;
        case 0x14F7u:
            vm->cpu.ip = 0x14F7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x14F9u; break;
        case 0x14F9u:
            vm->cpu.ip = 0x14F9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x14FDu; break;
        case 0x14FDu:
            vm->cpu.ip = 0x14FDu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x14FEu; break;
        case 0x14FEu:
            vm->cpu.ip = 0x14FEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14FFu; break;
        case 0x14FFu:
            vm->cpu.ip = 0x14FFu;
            st = pr_vm_call_far(vm, 0x1504u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1504u:
            vm->cpu.ip = 0x1504u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFEu));
            pc = 0x1508u; break;
        case 0x1508u:
            vm->cpu.ip = 0x1508u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1509u; break;
        case 0x1509u:
            vm->cpu.ip = 0x1509u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x150Au; break;
        case 0x150Au:
            vm->cpu.ip = 0x150Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x150Du; break;
        case 0x150Du:
            vm->cpu.ip = 0x150Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x150Fu; break;
        case 0x150Fu:
            vm->cpu.ip = 0x150Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1512u; break;
        case 0x1512u:
            vm->cpu.ip = 0x1512u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DEu)));
            pc = 0x1516u; break;
        case 0x1516u:
            vm->cpu.ip = 0x1516u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1518u; break;
        case 0x1518u:
            vm->cpu.ip = 0x1518u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x6700u))));
            pc = 0x151Du; break;
        case 0x151Du:
            vm->cpu.ip = 0x151Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x151Eu; break;
        case 0x151Eu:
            vm->cpu.ip = 0x151Eu;
            st = pr_vm_call_far(vm, 0x1523u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1523u:
            vm->cpu.ip = 0x1523u;
            st = pr_vm_call_far(vm, 0x1528u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1528u:
            vm->cpu.ip = 0x1528u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x152Bu; break;
        case 0x152Bu:
            vm->cpu.ip = 0x152Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x152Du; break;
        case 0x152Du:
            vm->cpu.ip = 0x152Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x152Fu; break;
        case 0x152Fu:
            vm->cpu.ip = 0x152Fu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1531u; break;
        case 0x1531u:
            vm->cpu.ip = 0x1531u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1533u; break;
        case 0x1533u:
            vm->cpu.ip = 0x1533u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x6FC8u));
            pc = 0x1537u; break;
        case 0x1537u:
            vm->cpu.ip = 0x1537u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1538u; break;
        case 0x1538u:
            vm->cpu.ip = 0x1538u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1539u; break;
        case 0x1539u:
            vm->cpu.ip = 0x1539u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x153Cu; break;
        case 0x153Cu:
            vm->cpu.ip = 0x153Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x153Du; break;
        case 0x153Du:
            vm->cpu.ip = 0x153Du;
            st = pr_vm_call_far(vm, 0x1542u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1542u:
            vm->cpu.ip = 0x1542u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1545u; break;
        case 0x1545u:
            vm->cpu.ip = 0x1545u;
            pc = 0x14D2u; break;
        case 0x1547u:
            vm->cpu.ip = 0x1547u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1549u; break;
        case 0x1549u:
            vm->cpu.ip = 0x1549u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x154Au; break;
        case 0x154Au:
            vm->cpu.ip = 0x154Au;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0025_12fb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0025u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0025_12fb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
