#include "poolrad/batch16a_vm.h"

/* OVL_0020_1527: canonical_seg=0x0020 entry=0x1527 reachable_end=0x1671 (330 code B, 330 bound B) */
pr_vm_status pr_vm_body_ovl_0020_1527(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1527u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1527u:
            vm->cpu.ip = 0x1527u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1528u; break;
        case 0x1528u:
            vm->cpu.ip = 0x1528u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x152Au; break;
        case 0x152Au:
            vm->cpu.ip = 0x152Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x003Eu));
            pc = 0x152Du; break;
        case 0x152Du:
            vm->cpu.ip = 0x152Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1531u; break;
        case 0x1531u:
            vm->cpu.ip = 0x1531u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1533u; break;
        case 0x1533u:
            vm->cpu.ip = 0x1533u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x058Eu), (uint16_t)(vm->cpu.ax));
            pc = 0x1538u; break;
        case 0x1538u:
            vm->cpu.ip = 0x1538u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x443Au), (uint8_t)(0x00u));
            pc = 0x153Du; break;
        case 0x153Du:
            vm->cpu.ip = 0x153Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x06u));
            pc = 0x1542u; break;
        case 0x1542u:
            vm->cpu.ip = 0x1542u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1543u; break;
        case 0x1543u:
            vm->cpu.ip = 0x1543u;
            st = pr_vm_call_near(vm, 0x1546u, 0x04C9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1546u:
            vm->cpu.ip = 0x1546u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1547u; break;
        case 0x1547u:
            vm->cpu.ip = 0x1547u;
            st = pr_vm_call_near(vm, 0x154Au, 0x11ACu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x154Au:
            vm->cpu.ip = 0x154Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x154Fu; break;
        case 0x154Fu:
            vm->cpu.ip = 0x154Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x1558u : 0x1551u; break;
        case 0x1551u:
            vm->cpu.ip = 0x1551u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1556u; break;
        case 0x1556u:
            vm->cpu.ip = 0x1556u;
            pc = pr_cc_e(&vm->cpu) ? 0x15B9u : 0x1558u; break;
        case 0x1558u:
            vm->cpu.ip = 0x1558u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1559u; break;
        case 0x1559u:
            vm->cpu.ip = 0x1559u;
            st = pr_vm_call_near(vm, 0x155Cu, 0x12E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x155Cu:
            vm->cpu.ip = 0x155Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x84D8u)));
            pc = 0x1560u; break;
        case 0x1560u:
            vm->cpu.ip = 0x1560u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x84D6u)));
            pc = 0x1564u; break;
        case 0x1564u:
            vm->cpu.ip = 0x1564u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1565u; break;
        case 0x1565u:
            vm->cpu.ip = 0x1565u;
            st = pr_vm_call_near(vm, 0x1568u, 0x0916u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1568u:
            vm->cpu.ip = 0x1568u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1569u; break;
        case 0x1569u:
            vm->cpu.ip = 0x1569u;
            st = pr_vm_call_near(vm, 0x156Cu, 0x0ECDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x156Cu:
            vm->cpu.ip = 0x156Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6810u)));
            pc = 0x156Fu; break;
        case 0x156Fu:
            vm->cpu.ip = 0x156Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6812u)));
            pc = 0x1573u; break;
        case 0x1573u:
            vm->cpu.ip = 0x1573u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1576u; break;
        case 0x1576u:
            vm->cpu.ip = 0x1576u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1579u; break;
        case 0x1579u:
            vm->cpu.ip = 0x1579u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x157Cu; break;
        case 0x157Cu:
            vm->cpu.ip = 0x157Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x157Fu; break;
        case 0x157Fu:
            vm->cpu.ip = 0x157Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x15AFu : 0x1581u; break;
        case 0x1581u:
            vm->cpu.ip = 0x1581u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1584u; break;
        case 0x1584u:
            vm->cpu.ip = 0x1584u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1587u; break;
        case 0x1587u:
            vm->cpu.ip = 0x1587u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x158Au; break;
        case 0x158Au:
            vm->cpu.ip = 0x158Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x158Du; break;
        case 0x158Du:
            vm->cpu.ip = 0x158Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1590u; break;
        case 0x1590u:
            vm->cpu.ip = 0x1590u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x1594u; break;
        case 0x1594u:
            vm->cpu.ip = 0x1594u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x1598u; break;
        case 0x1598u:
            vm->cpu.ip = 0x1598u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x159Bu; break;
        case 0x159Bu:
            vm->cpu.ip = 0x159Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x159Eu; break;
        case 0x159Eu:
            vm->cpu.ip = 0x159Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x15A1u; break;
        case 0x15A1u:
            vm->cpu.ip = 0x15A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x15A4u; break;
        case 0x15A4u:
            vm->cpu.ip = 0x15A4u;
            vm->cpu.ax = (uint16_t)(0x003Fu);
            pc = 0x15A7u; break;
        case 0x15A7u:
            vm->cpu.ip = 0x15A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15A8u; break;
        case 0x15A8u:
            vm->cpu.ip = 0x15A8u;
            st = pr_vm_call_far(vm, 0x15ADu, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15ADu:
            vm->cpu.ip = 0x15ADu;
            pc = 0x1579u; break;
        case 0x15AFu:
            vm->cpu.ip = 0x15AFu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x15B1u; break;
        case 0x15B1u:
            vm->cpu.ip = 0x15B1u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6810u), (uint16_t)(vm->cpu.ax));
            pc = 0x15B4u; break;
        case 0x15B4u:
            vm->cpu.ip = 0x15B4u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6812u), (uint16_t)(vm->cpu.ax));
            pc = 0x15B7u; break;
        case 0x15B7u:
            vm->cpu.ip = 0x15B7u;
            pc = 0x1631u; break;
        case 0x15B9u:
            vm->cpu.ip = 0x15B9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x15BDu; break;
        case 0x15BDu:
            vm->cpu.ip = 0x15BDu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x058Eu), (uint16_t)(0x0080u));
            pc = 0x15C4u; break;
        case 0x15C4u:
            vm->cpu.ip = 0x15C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x15C6u; break;
        case 0x15C6u:
            vm->cpu.ip = 0x15C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15C7u; break;
        case 0x15C7u:
            vm->cpu.ip = 0x15C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x15C9u; break;
        case 0x15C9u:
            vm->cpu.ip = 0x15C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15CAu; break;
        case 0x15CAu:
            vm->cpu.ip = 0x15CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x15CCu; break;
        case 0x15CCu:
            vm->cpu.ip = 0x15CCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15CDu; break;
        case 0x15CDu:
            vm->cpu.ip = 0x15CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x15CFu; break;
        case 0x15CFu:
            vm->cpu.ip = 0x15CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15D0u; break;
        case 0x15D0u:
            vm->cpu.ip = 0x15D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x15D2u; break;
        case 0x15D2u:
            vm->cpu.ip = 0x15D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15D3u; break;
        case 0x15D3u:
            vm->cpu.ip = 0x15D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x15D5u; break;
        case 0x15D5u:
            vm->cpu.ip = 0x15D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15D6u; break;
        case 0x15D6u:
            vm->cpu.ip = 0x15D6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x15D9u; break;
        case 0x15D9u:
            vm->cpu.ip = 0x15D9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x15DAu; break;
        case 0x15DAu:
            vm->cpu.ip = 0x15DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15DBu; break;
        case 0x15DBu:
            vm->cpu.ip = 0x15DBu;
            vm->cpu.di = (uint16_t)(0x14CEu);
            pc = 0x15DEu; break;
        case 0x15DEu:
            vm->cpu.ip = 0x15DEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x15DFu; break;
        case 0x15DFu:
            vm->cpu.ip = 0x15DFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15E0u; break;
        case 0x15E0u:
            vm->cpu.ip = 0x15E0u;
            st = pr_vm_call_far(vm, 0x15E5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15E5u:
            vm->cpu.ip = 0x15E5u;
            st = pr_vm_call_far(vm, 0x15EAu, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15EAu:
            vm->cpu.ip = 0x15EAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E24u), (uint8_t)(0x02u));
            pc = 0x15EFu; break;
        case 0x15EFu:
            vm->cpu.ip = 0x15EFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E25u), (uint8_t)(0x06u));
            pc = 0x15F4u; break;
        case 0x15F4u:
            vm->cpu.ip = 0x15F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x15F6u; break;
        case 0x15F6u:
            vm->cpu.ip = 0x15F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15F7u; break;
        case 0x15F7u:
            vm->cpu.ip = 0x15F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x15F9u; break;
        case 0x15F9u:
            vm->cpu.ip = 0x15F9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15FAu; break;
        case 0x15FAu:
            vm->cpu.ip = 0x15FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x25u));
            pc = 0x15FCu; break;
        case 0x15FCu:
            vm->cpu.ip = 0x15FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15FDu; break;
        case 0x15FDu:
            vm->cpu.ip = 0x15FDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x15FFu; break;
        case 0x15FFu:
            vm->cpu.ip = 0x15FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1600u; break;
        case 0x1600u:
            vm->cpu.ip = 0x1600u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1602u; break;
        case 0x1602u:
            vm->cpu.ip = 0x1602u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1603u; break;
        case 0x1603u:
            vm->cpu.ip = 0x1603u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1605u; break;
        case 0x1605u:
            vm->cpu.ip = 0x1605u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1606u; break;
        case 0x1606u:
            vm->cpu.ip = 0x1606u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC2u));
            pc = 0x1609u; break;
        case 0x1609u:
            vm->cpu.ip = 0x1609u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x160Au; break;
        case 0x160Au:
            vm->cpu.ip = 0x160Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x160Bu; break;
        case 0x160Bu:
            vm->cpu.ip = 0x160Bu;
            vm->cpu.di = (uint16_t)(0x14D7u);
            pc = 0x160Eu; break;
        case 0x160Eu:
            vm->cpu.ip = 0x160Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x160Fu; break;
        case 0x160Fu:
            vm->cpu.ip = 0x160Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1610u; break;
        case 0x1610u:
            vm->cpu.ip = 0x1610u;
            st = pr_vm_call_far(vm, 0x1615u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1615u:
            vm->cpu.ip = 0x1615u;
            st = pr_vm_call_far(vm, 0x161Au, 0x0709u, 0x0768u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x161Au:
            vm->cpu.ip = 0x161Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x161Cu; break;
        case 0x161Cu:
            vm->cpu.ip = 0x161Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x161Du; break;
        case 0x161Du:
            vm->cpu.ip = 0x161Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDEu));
            pc = 0x1620u; break;
        case 0x1620u:
            vm->cpu.ip = 0x1620u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1621u; break;
        case 0x1621u:
            vm->cpu.ip = 0x1621u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1622u; break;
        case 0x1622u:
            vm->cpu.ip = 0x1622u;
            vm->cpu.di = (uint16_t)(0x150Du);
            pc = 0x1625u; break;
        case 0x1625u:
            vm->cpu.ip = 0x1625u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1626u; break;
        case 0x1626u:
            vm->cpu.ip = 0x1626u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1627u; break;
        case 0x1627u:
            vm->cpu.ip = 0x1627u;
            st = pr_vm_call_far(vm, 0x162Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x162Cu:
            vm->cpu.ip = 0x162Cu;
            st = pr_vm_call_far(vm, 0x1631u, 0x0709u, 0x0BF5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1631u:
            vm->cpu.ip = 0x1631u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4A00u), (uint8_t)(0x01u));
            pc = 0x1636u; break;
        case 0x1636u:
            vm->cpu.ip = 0x1636u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x163Au; break;
        case 0x163Au:
            vm->cpu.ip = 0x163Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x163Cu; break;
        case 0x163Cu:
            vm->cpu.ip = 0x163Cu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x06E0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1641u; break;
        case 0x1641u:
            vm->cpu.ip = 0x1641u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1645u; break;
        case 0x1645u:
            vm->cpu.ip = 0x1645u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1647u; break;
        case 0x1647u:
            vm->cpu.ip = 0x1647u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x06E2u), (uint16_t)(vm->cpu.ax));
            pc = 0x164Cu; break;
        case 0x164Cu:
            vm->cpu.ip = 0x164Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1650u; break;
        case 0x1650u:
            vm->cpu.ip = 0x1650u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1652u; break;
        case 0x1652u:
            vm->cpu.ip = 0x1652u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x06E4u), (uint16_t)(vm->cpu.ax));
            pc = 0x1657u; break;
        case 0x1657u:
            vm->cpu.ip = 0x1657u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x165Bu; break;
        case 0x165Bu:
            vm->cpu.ip = 0x165Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x165Du; break;
        case 0x165Du:
            vm->cpu.ip = 0x165Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05C6u), (uint16_t)(vm->cpu.ax));
            pc = 0x1662u; break;
        case 0x1662u:
            vm->cpu.ip = 0x1662u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1666u; break;
        case 0x1666u:
            vm->cpu.ip = 0x1666u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1668u; break;
        case 0x1668u:
            vm->cpu.ip = 0x1668u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05CCu), (uint16_t)(vm->cpu.ax));
            pc = 0x166Du; break;
        case 0x166Du:
            vm->cpu.ip = 0x166Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x166Fu; break;
        case 0x166Fu:
            vm->cpu.ip = 0x166Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1670u; break;
        case 0x1670u:
            vm->cpu.ip = 0x1670u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0020_1527(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0020_1527(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
