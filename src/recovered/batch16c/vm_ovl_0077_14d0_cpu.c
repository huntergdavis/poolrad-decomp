#include "poolrad/batch16c_vm.h"

/* OVL_0077_14D0: canonical_seg=0x0077 entry=0x14D0 reachable_end=0x1718 (584 code B, 612 bound B) */
pr_vm_status pr_vm_body_ovl_0077_14d0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x14D0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x14D0u:
            vm->cpu.ip = 0x14D0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x14D1u; break;
        case 0x14D1u:
            vm->cpu.ip = 0x14D1u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x14D3u; break;
        case 0x14D3u:
            vm->cpu.ip = 0x14D3u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0108u));
            pc = 0x14D7u; break;
        case 0x14D7u:
            vm->cpu.ip = 0x14D7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x14DAu; break;
        case 0x14DAu:
            vm->cpu.ip = 0x14DAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x003Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x14DFu; break;
        case 0x14DFu:
            vm->cpu.ip = 0x14DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x14E1u; break;
        case 0x14E1u:
            vm->cpu.ip = 0x14E1u;
            pc = pr_cc_be(&vm->cpu) ? 0x14E4u : 0x14E3u; break;
        case 0x14E3u:
            vm->cpu.ip = 0x14E3u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x14E4u; break;
        case 0x14E4u:
            vm->cpu.ip = 0x14E4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x14E7u; break;
        case 0x14E7u:
            vm->cpu.ip = 0x14E7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x14EAu; break;
        case 0x14EAu:
            vm->cpu.ip = 0x14EAu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x14EEu; break;
        case 0x14EEu:
            vm->cpu.ip = 0x14EEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x14F1u; break;
        case 0x14F1u:
            vm->cpu.ip = 0x14F1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.dx));
            pc = 0x14F4u; break;
        case 0x14F4u:
            vm->cpu.ip = 0x14F4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x14F7u; break;
        case 0x14F7u:
            vm->cpu.ip = 0x14F7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0034u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x14FCu; break;
        case 0x14FCu:
            vm->cpu.ip = 0x14FCu;
            pc = pr_cc_e(&vm->cpu) ? 0x154Bu : 0x14FEu; break;
        case 0x14FEu:
            vm->cpu.ip = 0x14FEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1501u; break;
        case 0x1501u:
            vm->cpu.ip = 0x1501u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0036u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1506u; break;
        case 0x1506u:
            vm->cpu.ip = 0x1506u;
            pc = pr_cc_e(&vm->cpu) ? 0x151Eu : 0x1508u; break;
        case 0x1508u:
            vm->cpu.ip = 0x1508u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x150Bu; break;
        case 0x150Bu:
            vm->cpu.ip = 0x150Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x150Cu; break;
        case 0x150Cu:
            vm->cpu.ip = 0x150Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x150Du; break;
        case 0x150Du:
            vm->cpu.ip = 0x150Du;
            vm->cpu.di = (uint16_t)(0x1494u);
            pc = 0x1510u; break;
        case 0x1510u:
            vm->cpu.ip = 0x1510u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1511u; break;
        case 0x1511u:
            vm->cpu.ip = 0x1511u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1512u; break;
        case 0x1512u:
            vm->cpu.ip = 0x1512u;
            st = pr_vm_call_far(vm, 0x1517u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1517u:
            vm->cpu.ip = 0x1517u;
            st = pr_vm_call_far(vm, 0x151Cu, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x151Cu:
            vm->cpu.ip = 0x151Cu;
            pc = 0x1548u; break;
        case 0x151Eu:
            vm->cpu.ip = 0x151Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1521u; break;
        case 0x1521u:
            vm->cpu.ip = 0x1521u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0034u), (uint8_t)(0x00u));
            pc = 0x1526u; break;
        case 0x1526u:
            vm->cpu.ip = 0x1526u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x152Au; break;
        case 0x152Au:
            vm->cpu.ip = 0x152Au;
            pc = pr_cc_e(&vm->cpu) ? 0x1548u : 0x152Cu; break;
        case 0x152Cu:
            vm->cpu.ip = 0x152Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x152Fu; break;
        case 0x152Fu:
            vm->cpu.ip = 0x152Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Eu))));
            pc = 0x1533u; break;
        case 0x1533u:
            vm->cpu.ip = 0x1533u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1534u; break;
        case 0x1534u:
            vm->cpu.ip = 0x1534u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1537u; break;
        case 0x1537u:
            vm->cpu.ip = 0x1537u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x153Au; break;
        case 0x153Au:
            vm->cpu.ip = 0x153Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x153Du; break;
        case 0x153Du:
            vm->cpu.ip = 0x153Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1540u; break;
        case 0x1540u:
            vm->cpu.ip = 0x1540u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1542u; break;
        case 0x1542u:
            vm->cpu.ip = 0x1542u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1543u; break;
        case 0x1543u:
            vm->cpu.ip = 0x1543u;
            st = pr_vm_call_far(vm, 0x1548u, 0x00B0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1548u:
            vm->cpu.ip = 0x1548u;
            pc = 0x1712u; break;
        case 0x154Bu:
            vm->cpu.ip = 0x154Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x154Fu; break;
        case 0x154Fu:
            vm->cpu.ip = 0x154Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1552u; break;
        case 0x1552u:
            vm->cpu.ip = 0x1552u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1556u; break;
        case 0x1556u:
            vm->cpu.ip = 0x1556u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1558u; break;
        case 0x1558u:
            vm->cpu.ip = 0x1558u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x155Au; break;
        case 0x155Au:
            vm->cpu.ip = 0x155Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x155Cu; break;
        case 0x155Cu:
            vm->cpu.ip = 0x155Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x155Eu; break;
        case 0x155Eu:
            vm->cpu.ip = 0x155Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5583u))));
            pc = 0x1562u; break;
        case 0x1562u:
            vm->cpu.ip = 0x1562u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1564u; break;
        case 0x1564u:
            vm->cpu.ip = 0x1564u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1566u; break;
        case 0x1566u:
            vm->cpu.ip = 0x1566u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1569u; break;
        case 0x1569u:
            vm->cpu.ip = 0x1569u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u))));
            pc = 0x156Eu; break;
        case 0x156Eu:
            vm->cpu.ip = 0x156Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1570u; break;
        case 0x1570u:
            vm->cpu.ip = 0x1570u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1572u; break;
        case 0x1572u:
            vm->cpu.ip = 0x1572u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0002u);
            pc = 0x1575u; break;
        case 0x1575u:
            vm->cpu.ip = 0x1575u;
            pc = pr_cc_le(&vm->cpu) ? 0x157Bu : 0x1577u; break;
        case 0x1577u:
            vm->cpu.ip = 0x1577u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x03u));
            pc = 0x157Bu; break;
        case 0x157Bu:
            vm->cpu.ip = 0x157Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x157Eu; break;
        case 0x157Eu:
            vm->cpu.ip = 0x157Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1582u; break;
        case 0x1582u:
            vm->cpu.ip = 0x1582u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1584u; break;
        case 0x1584u:
            vm->cpu.ip = 0x1584u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1586u; break;
        case 0x1586u:
            vm->cpu.ip = 0x1586u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1588u; break;
        case 0x1588u:
            vm->cpu.ip = 0x1588u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x158Au; break;
        case 0x158Au:
            vm->cpu.ip = 0x158Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5582u))));
            pc = 0x158Eu; break;
        case 0x158Eu:
            vm->cpu.ip = 0x158Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1591u; break;
        case 0x1591u:
            vm->cpu.ip = 0x1591u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1594u; break;
        case 0x1594u:
            vm->cpu.ip = 0x1594u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1596u; break;
        case 0x1596u:
            vm->cpu.ip = 0x1596u;
            pc = pr_cc_b(&vm->cpu) ? 0x15BBu : 0x1598u; break;
        case 0x1598u:
            vm->cpu.ip = 0x1598u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x08u);
            pc = 0x159Au; break;
        case 0x159Au:
            vm->cpu.ip = 0x159Au;
            pc = pr_cc_a(&vm->cpu) ? 0x15BBu : 0x159Cu; break;
        case 0x159Cu:
            vm->cpu.ip = 0x159Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x159Fu; break;
        case 0x159Fu:
            vm->cpu.ip = 0x159Fu;
            pr_vm_cbw(vm);
            pc = 0x15A0u; break;
        case 0x15A0u:
            vm->cpu.ip = 0x15A0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x15A2u; break;
        case 0x15A2u:
            vm->cpu.ip = 0x15A2u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x15A4u; break;
        case 0x15A4u:
            vm->cpu.ip = 0x15A4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x15A7u; break;
        case 0x15A7u:
            vm->cpu.ip = 0x15A7u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x15A9u; break;
        case 0x15A9u:
            vm->cpu.ip = 0x15A9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x15AEu; break;
        case 0x15AEu:
            vm->cpu.ip = 0x15AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x15B3u; break;
        case 0x15B3u:
            vm->cpu.ip = 0x15B3u;
            pc = pr_cc_e(&vm->cpu) ? 0x15B9u : 0x15B5u; break;
        case 0x15B5u:
            vm->cpu.ip = 0x15B5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x02u));
            pc = 0x15B9u; break;
        case 0x15B9u:
            vm->cpu.ip = 0x15B9u;
            pc = 0x15D2u; break;
        case 0x15BBu:
            vm->cpu.ip = 0x15BBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x09u);
            pc = 0x15BDu; break;
        case 0x15BDu:
            vm->cpu.ip = 0x15BDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x15D2u : 0x15BFu; break;
        case 0x15BFu:
            vm->cpu.ip = 0x15BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x15C2u; break;
        case 0x15C2u:
            vm->cpu.ip = 0x15C2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F4u)));
            pc = 0x15C7u; break;
        case 0x15C7u:
            vm->cpu.ip = 0x15C7u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F6u))));
            pc = 0x15CCu; break;
        case 0x15CCu:
            vm->cpu.ip = 0x15CCu;
            pc = pr_cc_e(&vm->cpu) ? 0x15D2u : 0x15CEu; break;
        case 0x15CEu:
            vm->cpu.ip = 0x15CEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x02u));
            pc = 0x15D2u; break;
        case 0x15D2u:
            vm->cpu.ip = 0x15D2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x15D5u; break;
        case 0x15D5u:
            vm->cpu.ip = 0x15D5u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x49u); }
            pc = 0x15DAu; break;
        case 0x15DAu:
            vm->cpu.ip = 0x15DAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x15F3u : 0x15DCu; break;
        case 0x15DCu:
            vm->cpu.ip = 0x15DCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x15DFu; break;
        case 0x15DFu:
            vm->cpu.ip = 0x15DFu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F8u)));
            pc = 0x15E4u; break;
        case 0x15E4u:
            vm->cpu.ip = 0x15E4u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00FAu))));
            pc = 0x15E9u; break;
        case 0x15E9u:
            vm->cpu.ip = 0x15E9u;
            pc = pr_cc_e(&vm->cpu) ? 0x15F3u : 0x15EBu; break;
        case 0x15EBu:
            vm->cpu.ip = 0x15EBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x02u));
            pc = 0x15EFu; break;
        case 0x15EFu:
            vm->cpu.ip = 0x15EFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x0Bu));
            pc = 0x15F3u; break;
        case 0x15F3u:
            vm->cpu.ip = 0x15F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x15F6u; break;
        case 0x15F6u:
            vm->cpu.ip = 0x15F6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x1Cu); }
            pc = 0x15FBu; break;
        case 0x15FBu:
            vm->cpu.ip = 0x15FBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1614u : 0x15FDu; break;
        case 0x15FDu:
            vm->cpu.ip = 0x15FDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1600u; break;
        case 0x1600u:
            vm->cpu.ip = 0x1600u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00FCu)));
            pc = 0x1605u; break;
        case 0x1605u:
            vm->cpu.ip = 0x1605u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00FEu))));
            pc = 0x160Au; break;
        case 0x160Au:
            vm->cpu.ip = 0x160Au;
            pc = pr_cc_e(&vm->cpu) ? 0x1614u : 0x160Cu; break;
        case 0x160Cu:
            vm->cpu.ip = 0x160Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x02u));
            pc = 0x1610u; break;
        case 0x1610u:
            vm->cpu.ip = 0x1610u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x0Cu));
            pc = 0x1614u; break;
        case 0x1614u:
            vm->cpu.ip = 0x1614u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1617u; break;
        case 0x1617u:
            vm->cpu.ip = 0x1617u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x161Bu; break;
        case 0x161Bu:
            vm->cpu.ip = 0x161Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x161Du; break;
        case 0x161Du:
            vm->cpu.ip = 0x161Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x161Fu; break;
        case 0x161Fu:
            vm->cpu.ip = 0x161Fu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1621u; break;
        case 0x1621u:
            vm->cpu.ip = 0x1621u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1623u; break;
        case 0x1623u:
            vm->cpu.ip = 0x1623u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x558Fu))));
            pc = 0x1627u; break;
        case 0x1627u:
            vm->cpu.ip = 0x1627u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x162Au; break;
        case 0x162Au:
            vm->cpu.ip = 0x162Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B0u)))));
            pc = 0x162Fu; break;
        case 0x162Fu:
            vm->cpu.ip = 0x162Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1631u; break;
        case 0x1631u:
            vm->cpu.ip = 0x1631u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1637u : 0x1633u; break;
        case 0x1633u:
            vm->cpu.ip = 0x1633u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x1637u; break;
        case 0x1637u:
            vm->cpu.ip = 0x1637u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x163Au; break;
        case 0x163Au:
            vm->cpu.ip = 0x163Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x163Cu; break;
        case 0x163Cu:
            vm->cpu.ip = 0x163Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x166Bu : 0x163Eu; break;
        case 0x163Eu:
            vm->cpu.ip = 0x163Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1641u; break;
        case 0x1641u:
            vm->cpu.ip = 0x1641u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0034u), (uint8_t)(0x01u));
            pc = 0x1646u; break;
        case 0x1646u:
            vm->cpu.ip = 0x1646u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x164Au; break;
        case 0x164Au:
            vm->cpu.ip = 0x164Au;
            pc = pr_cc_e(&vm->cpu) ? 0x1668u : 0x164Cu; break;
        case 0x164Cu:
            vm->cpu.ip = 0x164Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x164Fu; break;
        case 0x164Fu:
            vm->cpu.ip = 0x164Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Eu))));
            pc = 0x1653u; break;
        case 0x1653u:
            vm->cpu.ip = 0x1653u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1654u; break;
        case 0x1654u:
            vm->cpu.ip = 0x1654u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1657u; break;
        case 0x1657u:
            vm->cpu.ip = 0x1657u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x165Au; break;
        case 0x165Au:
            vm->cpu.ip = 0x165Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x165Du; break;
        case 0x165Du:
            vm->cpu.ip = 0x165Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1660u; break;
        case 0x1660u:
            vm->cpu.ip = 0x1660u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1662u; break;
        case 0x1662u:
            vm->cpu.ip = 0x1662u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1663u; break;
        case 0x1663u:
            vm->cpu.ip = 0x1663u;
            st = pr_vm_call_far(vm, 0x1668u, 0x00B0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1668u:
            vm->cpu.ip = 0x1668u;
            pc = 0x1712u; break;
        case 0x166Bu:
            vm->cpu.ip = 0x166Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x166Du; break;
        case 0x166Du:
            vm->cpu.ip = 0x166Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1686u : 0x166Fu; break;
        case 0x166Fu:
            vm->cpu.ip = 0x166Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x1672u; break;
        case 0x1672u:
            vm->cpu.ip = 0x1672u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1673u; break;
        case 0x1673u:
            vm->cpu.ip = 0x1673u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1674u; break;
        case 0x1674u:
            vm->cpu.ip = 0x1674u;
            vm->cpu.di = (uint16_t)(0x14A0u);
            pc = 0x1677u; break;
        case 0x1677u:
            vm->cpu.ip = 0x1677u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1678u; break;
        case 0x1678u:
            vm->cpu.ip = 0x1678u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1679u; break;
        case 0x1679u:
            vm->cpu.ip = 0x1679u;
            st = pr_vm_call_far(vm, 0x167Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x167Eu:
            vm->cpu.ip = 0x167Eu;
            st = pr_vm_call_far(vm, 0x1683u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1683u:
            vm->cpu.ip = 0x1683u;
            pc = 0x1712u; break;
        case 0x1686u:
            vm->cpu.ip = 0x1686u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1688u; break;
        case 0x1688u:
            vm->cpu.ip = 0x1688u;
            pc = pr_cc_ne(&vm->cpu) ? 0x16E8u : 0x168Au; break;
        case 0x168Au:
            vm->cpu.ip = 0x168Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x168Du; break;
        case 0x168Du:
            vm->cpu.ip = 0x168Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1690u; break;
        case 0x1690u:
            vm->cpu.ip = 0x1690u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1693u; break;
        case 0x1693u:
            vm->cpu.ip = 0x1693u;
            pr_vm_cbw(vm);
            pc = 0x1694u; break;
        case 0x1694u:
            vm->cpu.ip = 0x1694u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1696u; break;
        case 0x1696u:
            vm->cpu.ip = 0x1696u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1698u; break;
        case 0x1698u:
            vm->cpu.ip = 0x1698u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x169Bu; break;
        case 0x169Bu:
            vm->cpu.ip = 0x169Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x169Du; break;
        case 0x169Du:
            vm->cpu.ip = 0x169Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu)));
            pc = 0x16A2u; break;
        case 0x16A2u:
            vm->cpu.ip = 0x16A2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x16A7u; break;
        case 0x16A7u:
            vm->cpu.ip = 0x16A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x16A9u; break;
        case 0x16A9u:
            vm->cpu.ip = 0x16A9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16AAu; break;
        case 0x16AAu:
            vm->cpu.ip = 0x16AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x16ACu; break;
        case 0x16ACu:
            vm->cpu.ip = 0x16ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16ADu; break;
        case 0x16ADu:
            vm->cpu.ip = 0x16ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x16AFu; break;
        case 0x16AFu:
            vm->cpu.ip = 0x16AFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16B0u; break;
        case 0x16B0u:
            vm->cpu.ip = 0x16B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x16B2u; break;
        case 0x16B2u:
            vm->cpu.ip = 0x16B2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16B3u; break;
        case 0x16B3u:
            vm->cpu.ip = 0x16B3u;
            st = pr_vm_call_far(vm, 0x16B8u, 0x00BAu, 0x0442u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16B8u:
            vm->cpu.ip = 0x16B8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF9u));
            pc = 0x16BCu; break;
        case 0x16BCu:
            vm->cpu.ip = 0x16BCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16BDu; break;
        case 0x16BDu:
            vm->cpu.ip = 0x16BDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16BEu; break;
        case 0x16BEu:
            vm->cpu.ip = 0x16BEu;
            vm->cpu.di = (uint16_t)(0x14ACu);
            pc = 0x16C1u; break;
        case 0x16C1u:
            vm->cpu.ip = 0x16C1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x16C2u; break;
        case 0x16C2u:
            vm->cpu.ip = 0x16C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16C3u; break;
        case 0x16C3u:
            vm->cpu.ip = 0x16C3u;
            st = pr_vm_call_far(vm, 0x16C8u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16C8u:
            vm->cpu.ip = 0x16C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x16CBu; break;
        case 0x16CBu:
            vm->cpu.ip = 0x16CBu;
            pr_vm_cbw(vm);
            pc = 0x16CCu; break;
        case 0x16CCu:
            vm->cpu.ip = 0x16CCu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x16CEu; break;
        case 0x16CEu:
            vm->cpu.ip = 0x16CEu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x16D0u; break;
        case 0x16D0u:
            vm->cpu.ip = 0x16D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x16D3u; break;
        case 0x16D3u:
            vm->cpu.ip = 0x16D3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x16D5u; break;
        case 0x16D5u:
            vm->cpu.ip = 0x16D5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x16DAu; break;
        case 0x16DAu:
            vm->cpu.ip = 0x16DAu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x16DBu; break;
        case 0x16DBu:
            vm->cpu.ip = 0x16DBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16DCu; break;
        case 0x16DCu:
            vm->cpu.ip = 0x16DCu;
            st = pr_vm_call_far(vm, 0x16E1u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16E1u:
            vm->cpu.ip = 0x16E1u;
            st = pr_vm_call_far(vm, 0x16E6u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16E6u:
            vm->cpu.ip = 0x16E6u;
            pc = 0x1712u; break;
        case 0x16E8u:
            vm->cpu.ip = 0x16E8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x16EAu; break;
        case 0x16EAu:
            vm->cpu.ip = 0x16EAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1712u : 0x16ECu; break;
        case 0x16ECu:
            vm->cpu.ip = 0x16ECu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x16F1u; break;
        case 0x16F1u:
            vm->cpu.ip = 0x16F1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x16FEu : 0x16F3u; break;
        case 0x16F3u:
            vm->cpu.ip = 0x16F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x16F6u; break;
        case 0x16F6u:
            vm->cpu.ip = 0x16F6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x16FCu; break;
        case 0x16FCu:
            vm->cpu.ip = 0x16FCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1712u : 0x16FEu; break;
        case 0x16FEu:
            vm->cpu.ip = 0x16FEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE4u));
            pc = 0x1701u; break;
        case 0x1701u:
            vm->cpu.ip = 0x1701u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1702u; break;
        case 0x1702u:
            vm->cpu.ip = 0x1702u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1703u; break;
        case 0x1703u:
            vm->cpu.ip = 0x1703u;
            vm->cpu.di = (uint16_t)(0x14BBu);
            pc = 0x1706u; break;
        case 0x1706u:
            vm->cpu.ip = 0x1706u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1707u; break;
        case 0x1707u:
            vm->cpu.ip = 0x1707u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1708u; break;
        case 0x1708u:
            vm->cpu.ip = 0x1708u;
            st = pr_vm_call_far(vm, 0x170Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x170Du:
            vm->cpu.ip = 0x170Du;
            st = pr_vm_call_far(vm, 0x1712u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1712u:
            vm->cpu.ip = 0x1712u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1714u; break;
        case 0x1714u:
            vm->cpu.ip = 0x1714u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1715u; break;
        case 0x1715u:
            vm->cpu.ip = 0x1715u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_14d0(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0077u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0077_14d0(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
