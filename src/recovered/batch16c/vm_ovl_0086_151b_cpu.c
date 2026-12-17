#include "poolrad/batch16c_vm.h"

/* OVL_0086_151B: canonical_seg=0x0086 entry=0x151B reachable_end=0x1650 (309 code B, 317 bound B) */
pr_vm_status pr_vm_body_ovl_0086_151b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x151Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x151Bu:
            vm->cpu.ip = 0x151Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x151Cu; break;
        case 0x151Cu:
            vm->cpu.ip = 0x151Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x151Eu; break;
        case 0x151Eu:
            vm->cpu.ip = 0x151Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x1521u; break;
        case 0x1521u:
            vm->cpu.ip = 0x1521u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6820u), (uint8_t)(0x01u));
            pc = 0x1526u; break;
        case 0x1526u:
            vm->cpu.ip = 0x1526u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1528u; break;
        case 0x1528u:
            vm->cpu.ip = 0x1528u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1529u; break;
        case 0x1529u:
            vm->cpu.ip = 0x1529u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x152Bu; break;
        case 0x152Bu:
            vm->cpu.ip = 0x152Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x152Cu; break;
        case 0x152Cu:
            vm->cpu.ip = 0x152Cu;
            st = pr_vm_call_far(vm, 0x1531u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1531u:
            vm->cpu.ip = 0x1531u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4844u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1534u; break;
        case 0x1534u:
            vm->cpu.ip = 0x1534u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x1537u; break;
        case 0x1537u:
            vm->cpu.ip = 0x1537u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x153Au; break;
        case 0x153Au:
            vm->cpu.ip = 0x153Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x153Cu; break;
        case 0x153Cu:
            vm->cpu.ip = 0x153Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x153Fu; break;
        case 0x153Fu:
            vm->cpu.ip = 0x153Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x1544u : 0x1541u; break;
        case 0x1541u:
            vm->cpu.ip = 0x1541u;
            pc = 0x1629u; break;
        case 0x1544u:
            vm->cpu.ip = 0x1544u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1547u; break;
        case 0x1547u:
            vm->cpu.ip = 0x1547u;
            pc = 0x154Cu; break;
        case 0x1549u:
            vm->cpu.ip = 0x1549u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x154Cu; break;
        case 0x154Cu:
            vm->cpu.ip = 0x154Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x154Fu; break;
        case 0x154Fu:
            vm->cpu.ip = 0x154Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1551u; break;
        case 0x1551u:
            vm->cpu.ip = 0x1551u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1553u; break;
        case 0x1553u:
            vm->cpu.ip = 0x1553u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1555u; break;
        case 0x1555u:
            vm->cpu.ip = 0x1555u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1557u; break;
        case 0x1557u:
            vm->cpu.ip = 0x1557u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x155Bu; break;
        case 0x155Bu:
            vm->cpu.ip = 0x155Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0073u))));
            pc = 0x155Fu; break;
        case 0x155Fu:
            vm->cpu.ip = 0x155Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1561u; break;
        case 0x1561u:
            vm->cpu.ip = 0x1561u;
            pc = pr_cc_l(&vm->cpu) ? 0x156Eu : 0x1563u; break;
        case 0x1563u:
            vm->cpu.ip = 0x1563u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1565u; break;
        case 0x1565u:
            vm->cpu.ip = 0x1565u;
            pc = pr_cc_g(&vm->cpu) ? 0x156Eu : 0x1567u; break;
        case 0x1567u:
            vm->cpu.ip = 0x1567u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x01u));
            pc = 0x156Cu; break;
        case 0x156Cu:
            vm->cpu.ip = 0x156Cu;
            pc = 0x15BCu; break;
        case 0x156Eu:
            vm->cpu.ip = 0x156Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1570u; break;
        case 0x1570u:
            vm->cpu.ip = 0x1570u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1579u : 0x1572u; break;
        case 0x1572u:
            vm->cpu.ip = 0x1572u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x02u));
            pc = 0x1577u; break;
        case 0x1577u:
            vm->cpu.ip = 0x1577u;
            pc = 0x15BCu; break;
        case 0x1579u:
            vm->cpu.ip = 0x1579u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x157Bu; break;
        case 0x157Bu:
            vm->cpu.ip = 0x157Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1584u : 0x157Du; break;
        case 0x157Du:
            vm->cpu.ip = 0x157Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x04u));
            pc = 0x1582u; break;
        case 0x1582u:
            vm->cpu.ip = 0x1582u;
            pc = 0x15BCu; break;
        case 0x1584u:
            vm->cpu.ip = 0x1584u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1586u; break;
        case 0x1586u:
            vm->cpu.ip = 0x1586u;
            pc = pr_cc_ne(&vm->cpu) ? 0x158Fu : 0x1588u; break;
        case 0x1588u:
            vm->cpu.ip = 0x1588u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x06u));
            pc = 0x158Du; break;
        case 0x158Du:
            vm->cpu.ip = 0x158Du;
            pc = 0x15BCu; break;
        case 0x158Fu:
            vm->cpu.ip = 0x158Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x1591u; break;
        case 0x1591u:
            vm->cpu.ip = 0x1591u;
            pc = pr_cc_ne(&vm->cpu) ? 0x15B7u : 0x1593u; break;
        case 0x1593u:
            vm->cpu.ip = 0x1593u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1596u; break;
        case 0x1596u:
            vm->cpu.ip = 0x1596u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1598u; break;
        case 0x1598u:
            vm->cpu.ip = 0x1598u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x159Au; break;
        case 0x159Au:
            vm->cpu.ip = 0x159Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x159Cu; break;
        case 0x159Cu:
            vm->cpu.ip = 0x159Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x159Eu; break;
        case 0x159Eu:
            vm->cpu.ip = 0x159Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x15A2u; break;
        case 0x15A2u:
            vm->cpu.ip = 0x15A2u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x15A7u; break;
        case 0x15A7u:
            vm->cpu.ip = 0x15A7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x15B0u : 0x15A9u; break;
        case 0x15A9u:
            vm->cpu.ip = 0x15A9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x0Au));
            pc = 0x15AEu; break;
        case 0x15AEu:
            vm->cpu.ip = 0x15AEu;
            pc = 0x15B5u; break;
        case 0x15B0u:
            vm->cpu.ip = 0x15B0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x14u));
            pc = 0x15B5u; break;
        case 0x15B5u:
            vm->cpu.ip = 0x15B5u;
            pc = 0x15BCu; break;
        case 0x15B7u:
            vm->cpu.ip = 0x15B7u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4845u), (uint8_t)(0x14u));
            pc = 0x15BCu; break;
        case 0x15BCu:
            vm->cpu.ip = 0x15BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x15BFu; break;
        case 0x15BFu:
            vm->cpu.ip = 0x15BFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15C1u; break;
        case 0x15C1u:
            vm->cpu.ip = 0x15C1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x15C3u; break;
        case 0x15C3u:
            vm->cpu.ip = 0x15C3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x15C5u; break;
        case 0x15C5u:
            vm->cpu.ip = 0x15C5u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x15C7u; break;
        case 0x15C7u:
            vm->cpu.ip = 0x15C7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x15CBu; break;
        case 0x15CBu:
            vm->cpu.ip = 0x15CBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x15D1u; break;
        case 0x15D1u:
            vm->cpu.ip = 0x15D1u;
            pc = pr_cc_e(&vm->cpu) ? 0x1609u : 0x15D3u; break;
        case 0x15D3u:
            vm->cpu.ip = 0x15D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x15D6u; break;
        case 0x15D6u:
            vm->cpu.ip = 0x15D6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15D8u; break;
        case 0x15D8u:
            vm->cpu.ip = 0x15D8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x15DAu; break;
        case 0x15DAu:
            vm->cpu.ip = 0x15DAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x15DCu; break;
        case 0x15DCu:
            vm->cpu.ip = 0x15DCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x15DEu; break;
        case 0x15DEu:
            vm->cpu.ip = 0x15DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u)));
            pc = 0x15E2u; break;
        case 0x15E2u:
            vm->cpu.ip = 0x15E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x15E6u; break;
        case 0x15E6u:
            vm->cpu.ip = 0x15E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x35u));
            pc = 0x15E8u; break;
        case 0x15E8u:
            vm->cpu.ip = 0x15E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15E9u; break;
        case 0x15E9u:
            vm->cpu.ip = 0x15E9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x15ECu; break;
        case 0x15ECu:
            vm->cpu.ip = 0x15ECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x15EDu; break;
        case 0x15EDu:
            vm->cpu.ip = 0x15EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15EEu; break;
        case 0x15EEu:
            vm->cpu.ip = 0x15EEu;
            st = pr_vm_call_far(vm, 0x15F3u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15F3u:
            vm->cpu.ip = 0x15F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x15F5u; break;
        case 0x15F5u:
            vm->cpu.ip = 0x15F5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1609u : 0x15F7u; break;
        case 0x15F7u:
            vm->cpu.ip = 0x15F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4844u))));
            pc = 0x15FAu; break;
        case 0x15FAu:
            vm->cpu.ip = 0x15FAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4845u)));
            pc = 0x15FEu; break;
        case 0x15FEu:
            vm->cpu.ip = 0x15FEu;
            pc = pr_cc_b(&vm->cpu) ? 0x1609u : 0x1600u; break;
        case 0x1600u:
            vm->cpu.ip = 0x1600u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4845u))));
            pc = 0x1603u; break;
        case 0x1603u:
            vm->cpu.ip = 0x1603u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4844u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x1607u; break;
        case 0x1607u:
            vm->cpu.ip = 0x1607u;
            pc = 0x161Eu; break;
        case 0x1609u:
            vm->cpu.ip = 0x1609u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x160Cu; break;
        case 0x160Cu:
            vm->cpu.ip = 0x160Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x160Eu; break;
        case 0x160Eu:
            vm->cpu.ip = 0x160Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1610u; break;
        case 0x1610u:
            vm->cpu.ip = 0x1610u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1612u; break;
        case 0x1612u:
            vm->cpu.ip = 0x1612u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1614u; break;
        case 0x1614u:
            vm->cpu.ip = 0x1614u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1616u; break;
        case 0x1616u:
            vm->cpu.ip = 0x1616u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u), (uint16_t)(vm->cpu.ax));
            pc = 0x161Au; break;
        case 0x161Au:
            vm->cpu.ip = 0x161Au;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u), (uint16_t)(vm->cpu.ax));
            pc = 0x161Eu; break;
        case 0x161Eu:
            vm->cpu.ip = 0x161Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1621u; break;
        case 0x1621u:
            vm->cpu.ip = 0x1621u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1624u; break;
        case 0x1624u:
            vm->cpu.ip = 0x1624u;
            pc = pr_cc_e(&vm->cpu) ? 0x1629u : 0x1626u; break;
        case 0x1626u:
            vm->cpu.ip = 0x1626u;
            pc = 0x1549u; break;
        case 0x1629u:
            vm->cpu.ip = 0x1629u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x162Cu; break;
        case 0x162Cu:
            vm->cpu.ip = 0x162Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x162Du; break;
        case 0x162Du:
            vm->cpu.ip = 0x162Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x162Fu; break;
        case 0x162Fu:
            vm->cpu.ip = 0x162Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1630u; break;
        case 0x1630u:
            vm->cpu.ip = 0x1630u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1632u; break;
        case 0x1632u:
            vm->cpu.ip = 0x1632u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1633u; break;
        case 0x1633u:
            vm->cpu.ip = 0x1633u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1635u; break;
        case 0x1635u:
            vm->cpu.ip = 0x1635u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1636u; break;
        case 0x1636u:
            vm->cpu.ip = 0x1636u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1638u; break;
        case 0x1638u:
            vm->cpu.ip = 0x1638u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1639u; break;
        case 0x1639u:
            vm->cpu.ip = 0x1639u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEEu));
            pc = 0x163Cu; break;
        case 0x163Cu:
            vm->cpu.ip = 0x163Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x163Du; break;
        case 0x163Du:
            vm->cpu.ip = 0x163Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x163Eu; break;
        case 0x163Eu:
            vm->cpu.ip = 0x163Eu;
            vm->cpu.di = (uint16_t)(0x150Eu);
            pc = 0x1641u; break;
        case 0x1641u:
            vm->cpu.ip = 0x1641u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1642u; break;
        case 0x1642u:
            vm->cpu.ip = 0x1642u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1643u; break;
        case 0x1643u:
            vm->cpu.ip = 0x1643u;
            st = pr_vm_call_far(vm, 0x1648u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1648u:
            vm->cpu.ip = 0x1648u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1649u; break;
        case 0x1649u:
            vm->cpu.ip = 0x1649u;
            st = pr_vm_call_near(vm, 0x164Cu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x164Cu:
            vm->cpu.ip = 0x164Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x164Eu; break;
        case 0x164Eu:
            vm->cpu.ip = 0x164Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x164Fu; break;
        case 0x164Fu:
            vm->cpu.ip = 0x164Fu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_151b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_151b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
