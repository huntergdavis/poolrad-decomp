#include "poolrad/batch16a_vm.h"

/* OVL_0020_12E8: canonical_seg=0x0020 entry=0x12E8 reachable_end=0x14CE (486 code B, 575 bound B) */
pr_vm_status pr_vm_body_ovl_0020_12e8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x12E8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x12E8u:
            vm->cpu.ip = 0x12E8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x12E9u; break;
        case 0x12E9u:
            vm->cpu.ip = 0x12E9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x12EBu; break;
        case 0x12EBu:
            vm->cpu.ip = 0x12EBu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0116u));
            pc = 0x12EFu; break;
        case 0x12EFu:
            vm->cpu.ip = 0x12EFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x00u));
            pc = 0x12F3u; break;
        case 0x12F3u:
            vm->cpu.ip = 0x12F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x12F6u; break;
        case 0x12F6u:
            vm->cpu.ip = 0x12F6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x12FAu; break;
        case 0x12FAu:
            vm->cpu.ip = 0x12FAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x12FDu; break;
        case 0x12FDu:
            vm->cpu.ip = 0x12FDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1300u; break;
        case 0x1300u:
            vm->cpu.ip = 0x1300u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x1304u; break;
        case 0x1304u:
            vm->cpu.ip = 0x1304u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(0x00u));
            pc = 0x1308u; break;
        case 0x1308u:
            vm->cpu.ip = 0x1308u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x130Bu; break;
        case 0x130Bu:
            vm->cpu.ip = 0x130Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x130Eu; break;
        case 0x130Eu:
            vm->cpu.ip = 0x130Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x135Au : 0x1310u; break;
        case 0x1310u:
            vm->cpu.ip = 0x1310u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1313u; break;
        case 0x1313u:
            vm->cpu.ip = 0x1313u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x1319u; break;
        case 0x1319u:
            vm->cpu.ip = 0x1319u;
            pc = pr_cc_be(&vm->cpu) ? 0x1342u : 0x131Bu; break;
        case 0x131Bu:
            vm->cpu.ip = 0x131Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x131Eu; break;
        case 0x131Eu:
            vm->cpu.ip = 0x131Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1324u; break;
        case 0x1324u:
            vm->cpu.ip = 0x1324u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1342u : 0x1326u; break;
        case 0x1326u:
            vm->cpu.ip = 0x1326u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1329u; break;
        case 0x1329u:
            vm->cpu.ip = 0x1329u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0085u))));
            pc = 0x132Eu; break;
        case 0x132Eu:
            vm->cpu.ip = 0x132Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x07u)));
            pc = 0x1330u; break;
        case 0x1330u:
            vm->cpu.ip = 0x1330u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x1333u; break;
        case 0x1333u:
            vm->cpu.ip = 0x1333u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1336u; break;
        case 0x1336u:
            vm->cpu.ip = 0x1336u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0085u))));
            pc = 0x133Bu; break;
        case 0x133Bu:
            vm->cpu.ip = 0x133Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x07u)));
            pc = 0x133Du; break;
        case 0x133Du:
            vm->cpu.ip = 0x133Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x1340u; break;
        case 0x1340u:
            vm->cpu.ip = 0x1340u;
            pc = 0x1345u; break;
        case 0x1342u:
            vm->cpu.ip = 0x1342u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1345u; break;
        case 0x1345u:
            vm->cpu.ip = 0x1345u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1348u; break;
        case 0x1348u:
            vm->cpu.ip = 0x1348u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x134Du; break;
        case 0x134Du:
            vm->cpu.ip = 0x134Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1352u; break;
        case 0x1352u:
            vm->cpu.ip = 0x1352u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1355u; break;
        case 0x1355u:
            vm->cpu.ip = 0x1355u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1358u; break;
        case 0x1358u:
            vm->cpu.ip = 0x1358u;
            pc = 0x1308u; break;
        case 0x135Au:
            vm->cpu.ip = 0x135Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x135Eu; break;
        case 0x135Eu:
            vm->cpu.ip = 0x135Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x13D7u : 0x1360u; break;
        case 0x1360u:
            vm->cpu.ip = 0x1360u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(0x00u));
            pc = 0x1364u; break;
        case 0x1364u:
            vm->cpu.ip = 0x1364u;
            pc = 0x1369u; break;
        case 0x1366u:
            vm->cpu.ip = 0x1366u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1369u; break;
        case 0x1369u:
            vm->cpu.ip = 0x1369u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x136Cu; break;
        case 0x136Cu:
            vm->cpu.ip = 0x136Cu;
            pr_vm_cbw(vm);
            pc = 0x136Du; break;
        case 0x136Du:
            vm->cpu.ip = 0x136Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x136Fu; break;
        case 0x136Fu:
            vm->cpu.ip = 0x136Fu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1371u; break;
        case 0x1371u:
            vm->cpu.ip = 0x1371u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1373u; break;
        case 0x1373u:
            vm->cpu.ip = 0x1373u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F6u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1378u; break;
        case 0x1378u:
            vm->cpu.ip = 0x1378u;
            pc = pr_cc_g(&vm->cpu) ? 0x1383u : 0x137Au; break;
        case 0x137Au:
            vm->cpu.ip = 0x137Au;
            pc = pr_cc_l(&vm->cpu) ? 0x13D1u : 0x137Cu; break;
        case 0x137Cu:
            vm->cpu.ip = 0x137Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F4u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1381u; break;
        case 0x1381u:
            vm->cpu.ip = 0x1381u;
            pc = pr_cc_be(&vm->cpu) ? 0x13D1u : 0x1383u; break;
        case 0x1383u:
            vm->cpu.ip = 0x1383u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x1386u; break;
        case 0x1386u:
            vm->cpu.ip = 0x1386u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1388u; break;
        case 0x1388u:
            vm->cpu.ip = 0x1388u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x138Au; break;
        case 0x138Au:
            vm->cpu.ip = 0x138Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x138Cu; break;
        case 0x138Cu:
            vm->cpu.ip = 0x138Cu;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x138Eu; break;
        case 0x138Eu:
            vm->cpu.ip = 0x138Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x1391u; break;
        case 0x1391u:
            vm->cpu.ip = 0x1391u;
            pr_vm_cbw(vm);
            pc = 0x1392u; break;
        case 0x1392u:
            vm->cpu.ip = 0x1392u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1394u; break;
        case 0x1394u:
            vm->cpu.ip = 0x1394u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1396u; break;
        case 0x1396u:
            vm->cpu.ip = 0x1396u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1398u; break;
        case 0x1398u:
            vm->cpu.ip = 0x1398u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x67F4u)));
            pc = 0x139Cu; break;
        case 0x139Cu:
            vm->cpu.ip = 0x139Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x67F6u)));
            pc = 0x13A0u; break;
        case 0x13A0u:
            vm->cpu.ip = 0x13A0u;
            st = pr_vm_call_far(vm, 0x13A5u, 0x0AF8u, 0x0A76u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13A5u:
            vm->cpu.ip = 0x13A5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x13A8u; break;
        case 0x13A8u:
            vm->cpu.ip = 0x13A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x13ABu; break;
        case 0x13ABu:
            vm->cpu.ip = 0x13ABu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x13ADu; break;
        case 0x13ADu:
            vm->cpu.ip = 0x13ADu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x13AFu; break;
        case 0x13AFu:
            vm->cpu.ip = 0x13AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x13B2u; break;
        case 0x13B2u:
            vm->cpu.ip = 0x13B2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x13B4u; break;
        case 0x13B4u:
            vm->cpu.ip = 0x13B4u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x13B6u; break;
        case 0x13B6u:
            vm->cpu.ip = 0x13B6u;
            pr_vm_cwd(vm);
            pc = 0x13B7u; break;
        case 0x13B7u:
            vm->cpu.ip = 0x13B7u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x13B9u; break;
        case 0x13B9u:
            vm->cpu.ip = 0x13B9u;
            vm->cpu.bx = (uint16_t)(vm->cpu.dx);
            pc = 0x13BBu; break;
        case 0x13BBu:
            vm->cpu.ip = 0x13BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u))));
            pc = 0x13BEu; break;
        case 0x13BEu:
            vm->cpu.ip = 0x13BEu;
            pr_vm_cbw(vm);
            pc = 0x13BFu; break;
        case 0x13BFu:
            vm->cpu.ip = 0x13BFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x13C1u; break;
        case 0x13C1u:
            vm->cpu.ip = 0x13C1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x13C3u; break;
        case 0x13C3u:
            vm->cpu.ip = 0x13C3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x13C5u; break;
        case 0x13C5u:
            vm->cpu.ip = 0x13C5u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F4u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.cx))); }
            pc = 0x13C9u; break;
        case 0x13C9u:
            vm->cpu.ip = 0x13C9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x67F6u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sbb16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.bx))); }
            pc = 0x13CDu; break;
        case 0x13CDu:
            vm->cpu.ip = 0x13CDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x01u));
            pc = 0x13D1u; break;
        case 0x13D1u:
            vm->cpu.ip = 0x13D1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x13D5u; break;
        case 0x13D5u:
            vm->cpu.ip = 0x13D5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1366u : 0x13D7u; break;
        case 0x13D7u:
            vm->cpu.ip = 0x13D7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x13DBu; break;
        case 0x13DBu:
            vm->cpu.ip = 0x13DBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x13E0u : 0x13DDu; break;
        case 0x13DDu:
            vm->cpu.ip = 0x13DDu;
            pc = 0x14CAu; break;
        case 0x13E0u:
            vm->cpu.ip = 0x13E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x13E2u; break;
        case 0x13E2u:
            vm->cpu.ip = 0x13E2u;
            pr_vm_push16(vm, vm->cpu.ax);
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
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x13E8u; break;
        case 0x13E8u:
            vm->cpu.ip = 0x13E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13E9u; break;
        case 0x13E9u:
            vm->cpu.ip = 0x13E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x13EBu; break;
        case 0x13EBu:
            vm->cpu.ip = 0x13EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13ECu; break;
        case 0x13ECu:
            vm->cpu.ip = 0x13ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x13EEu; break;
        case 0x13EEu:
            vm->cpu.ip = 0x13EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13EFu; break;
        case 0x13EFu:
            vm->cpu.ip = 0x13EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x13F1u; break;
        case 0x13F1u:
            vm->cpu.ip = 0x13F1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13F2u; break;
        case 0x13F2u:
            vm->cpu.ip = 0x13F2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEAu));
            pc = 0x13F5u; break;
        case 0x13F5u:
            vm->cpu.ip = 0x13F5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13F6u; break;
        case 0x13F6u:
            vm->cpu.ip = 0x13F6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13F7u; break;
        case 0x13F7u:
            vm->cpu.ip = 0x13F7u;
            vm->cpu.di = (uint16_t)(0x12A8u);
            pc = 0x13FAu; break;
        case 0x13FAu:
            vm->cpu.ip = 0x13FAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x13FBu; break;
        case 0x13FBu:
            vm->cpu.ip = 0x13FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13FCu; break;
        case 0x13FCu:
            vm->cpu.ip = 0x13FCu;
            st = pr_vm_call_far(vm, 0x1401u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1401u:
            vm->cpu.ip = 0x1401u;
            st = pr_vm_call_far(vm, 0x1406u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1406u:
            vm->cpu.ip = 0x1406u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1409u; break;
        case 0x1409u:
            vm->cpu.ip = 0x1409u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x140Du; break;
        case 0x140Du:
            vm->cpu.ip = 0x140Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1410u; break;
        case 0x1410u:
            vm->cpu.ip = 0x1410u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1413u; break;
        case 0x1413u:
            vm->cpu.ip = 0x1413u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(0x00u));
            pc = 0x1417u; break;
        case 0x1417u:
            vm->cpu.ip = 0x1417u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x141Au; break;
        case 0x141Au:
            vm->cpu.ip = 0x141Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x141Du; break;
        case 0x141Du:
            vm->cpu.ip = 0x141Du;
            pc = pr_cc_e(&vm->cpu) ? 0x1490u : 0x141Fu; break;
        case 0x141Fu:
            vm->cpu.ip = 0x141Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1422u; break;
        case 0x1422u:
            vm->cpu.ip = 0x1422u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x1428u; break;
        case 0x1428u:
            vm->cpu.ip = 0x1428u;
            pc = pr_cc_be(&vm->cpu) ? 0x147Bu : 0x142Au; break;
        case 0x142Au:
            vm->cpu.ip = 0x142Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x142Du; break;
        case 0x142Du:
            vm->cpu.ip = 0x142Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1433u; break;
        case 0x1433u:
            vm->cpu.ip = 0x1433u;
            pc = pr_cc_ne(&vm->cpu) ? 0x147Bu : 0x1435u; break;
        case 0x1435u:
            vm->cpu.ip = 0x1435u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1438u; break;
        case 0x1438u:
            vm->cpu.ip = 0x1438u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0085u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x143Eu; break;
        case 0x143Eu:
            vm->cpu.ip = 0x143Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x147Bu : 0x1440u; break;
        case 0x1440u:
            vm->cpu.ip = 0x1440u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x1442u; break;
        case 0x1442u:
            vm->cpu.ip = 0x1442u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1443u; break;
        case 0x1443u:
            vm->cpu.ip = 0x1443u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x1446u; break;
        case 0x1446u:
            vm->cpu.ip = 0x1446u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1448u; break;
        case 0x1448u:
            vm->cpu.ip = 0x1448u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0005u));
            pc = 0x144Bu; break;
        case 0x144Bu:
            vm->cpu.ip = 0x144Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x144Cu; break;
        case 0x144Cu:
            vm->cpu.ip = 0x144Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x22u));
            pc = 0x144Eu; break;
        case 0x144Eu:
            vm->cpu.ip = 0x144Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x144Fu; break;
        case 0x144Fu:
            vm->cpu.ip = 0x144Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x1451u; break;
        case 0x1451u:
            vm->cpu.ip = 0x1451u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1452u; break;
        case 0x1452u:
            vm->cpu.ip = 0x1452u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1454u; break;
        case 0x1454u:
            vm->cpu.ip = 0x1454u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1455u; break;
        case 0x1455u:
            vm->cpu.ip = 0x1455u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1457u; break;
        case 0x1457u:
            vm->cpu.ip = 0x1457u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1458u; break;
        case 0x1458u:
            vm->cpu.ip = 0x1458u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEEBu));
            pc = 0x145Cu; break;
        case 0x145Cu:
            vm->cpu.ip = 0x145Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x145Du; break;
        case 0x145Du:
            vm->cpu.ip = 0x145Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x145Eu; break;
        case 0x145Eu:
            vm->cpu.ip = 0x145Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1461u; break;
        case 0x1461u:
            vm->cpu.ip = 0x1461u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1462u; break;
        case 0x1462u:
            vm->cpu.ip = 0x1462u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1463u; break;
        case 0x1463u:
            vm->cpu.ip = 0x1463u;
            st = pr_vm_call_far(vm, 0x1468u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1468u:
            vm->cpu.ip = 0x1468u;
            vm->cpu.di = (uint16_t)(0x12A9u);
            pc = 0x146Bu; break;
        case 0x146Bu:
            vm->cpu.ip = 0x146Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x146Cu; break;
        case 0x146Cu:
            vm->cpu.ip = 0x146Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x146Du; break;
        case 0x146Du:
            vm->cpu.ip = 0x146Du;
            st = pr_vm_call_far(vm, 0x1472u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1472u:
            vm->cpu.ip = 0x1472u;
            st = pr_vm_call_far(vm, 0x1477u, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1477u:
            vm->cpu.ip = 0x1477u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF8u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x147Bu; break;
        case 0x147Bu:
            vm->cpu.ip = 0x147Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x147Eu; break;
        case 0x147Eu:
            vm->cpu.ip = 0x147Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1483u; break;
        case 0x1483u:
            vm->cpu.ip = 0x1483u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1488u; break;
        case 0x1488u:
            vm->cpu.ip = 0x1488u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x148Bu; break;
        case 0x148Bu:
            vm->cpu.ip = 0x148Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x148Eu; break;
        case 0x148Eu:
            vm->cpu.ip = 0x148Eu;
            pc = 0x1417u; break;
        case 0x1490u:
            vm->cpu.ip = 0x1490u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEAu));
            pc = 0x1493u; break;
        case 0x1493u:
            vm->cpu.ip = 0x1493u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1494u; break;
        case 0x1494u:
            vm->cpu.ip = 0x1494u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1495u; break;
        case 0x1495u:
            vm->cpu.ip = 0x1495u;
            vm->cpu.di = (uint16_t)(0x12A8u);
            pc = 0x1498u; break;
        case 0x1498u:
            vm->cpu.ip = 0x1498u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1499u; break;
        case 0x1499u:
            vm->cpu.ip = 0x1499u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x149Au; break;
        case 0x149Au:
            vm->cpu.ip = 0x149Au;
            st = pr_vm_call_far(vm, 0x149Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x149Fu:
            vm->cpu.ip = 0x149Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC7u));
            pc = 0x14A2u; break;
        case 0x14A2u:
            vm->cpu.ip = 0x14A2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x14A3u; break;
        case 0x14A3u:
            vm->cpu.ip = 0x14A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14A4u; break;
        case 0x14A4u:
            vm->cpu.ip = 0x14A4u;
            vm->cpu.di = (uint16_t)(0x12C5u);
            pc = 0x14A7u; break;
        case 0x14A7u:
            vm->cpu.ip = 0x14A7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x14A8u; break;
        case 0x14A8u:
            vm->cpu.ip = 0x14A8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14A9u; break;
        case 0x14A9u:
            vm->cpu.ip = 0x14A9u;
            st = pr_vm_call_far(vm, 0x14AEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14AEu:
            vm->cpu.ip = 0x14AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x14B0u; break;
        case 0x14B0u:
            vm->cpu.ip = 0x14B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14B1u; break;
        case 0x14B1u:
            vm->cpu.ip = 0x14B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x14B3u; break;
        case 0x14B3u:
            vm->cpu.ip = 0x14B3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14B4u; break;
        case 0x14B4u:
            vm->cpu.ip = 0x14B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x14B6u; break;
        case 0x14B6u:
            vm->cpu.ip = 0x14B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14B7u; break;
        case 0x14B7u:
            vm->cpu.ip = 0x14B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x14B9u; break;
        case 0x14B9u:
            vm->cpu.ip = 0x14B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14BAu; break;
        case 0x14BAu:
            vm->cpu.ip = 0x14BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x14BCu; break;
        case 0x14BCu:
            vm->cpu.ip = 0x14BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14BDu; break;
        case 0x14BDu:
            vm->cpu.ip = 0x14BDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFECu));
            pc = 0x14C0u; break;
        case 0x14C0u:
            vm->cpu.ip = 0x14C0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x14C1u; break;
        case 0x14C1u:
            vm->cpu.ip = 0x14C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x14C2u; break;
        case 0x14C2u:
            vm->cpu.ip = 0x14C2u;
            st = pr_vm_call_far(vm, 0x14C7u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14C7u:
            vm->cpu.ip = 0x14C7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x14CAu; break;
        case 0x14CAu:
            vm->cpu.ip = 0x14CAu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x14CCu; break;
        case 0x14CCu:
            vm->cpu.ip = 0x14CCu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x14CDu; break;
        case 0x14CDu:
            vm->cpu.ip = 0x14CDu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0020_12e8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0020u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0020_12e8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
