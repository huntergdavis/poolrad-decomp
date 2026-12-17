#include "poolrad/batch16c_vm.h"

/* OVL_0086_1658: canonical_seg=0x0086 entry=0x1658 reachable_end=0x17D7 (383 code B, 401 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1658(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1658u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1658u:
            vm->cpu.ip = 0x1658u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1659u; break;
        case 0x1659u:
            vm->cpu.ip = 0x1659u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x165Bu; break;
        case 0x165Bu:
            vm->cpu.ip = 0x165Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0010u));
            pc = 0x165Eu; break;
        case 0x165Eu:
            vm->cpu.ip = 0x165Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x1661u; break;
        case 0x1661u:
            vm->cpu.ip = 0x1661u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1663u; break;
        case 0x1663u:
            vm->cpu.ip = 0x1663u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1678u : 0x1665u; break;
        case 0x1665u:
            vm->cpu.ip = 0x1665u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x681Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x17u); }
            pc = 0x166Au; break;
        case 0x166Au:
            vm->cpu.ip = 0x166Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1672u : 0x166Cu; break;
        case 0x166Cu:
            vm->cpu.ip = 0x166Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0xFEu));
            pc = 0x1670u; break;
        case 0x1670u:
            vm->cpu.ip = 0x1670u;
            pc = 0x1676u; break;
        case 0x1672u:
            vm->cpu.ip = 0x1672u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0xFDu));
            pc = 0x1676u; break;
        case 0x1676u:
            vm->cpu.ip = 0x1676u;
            pc = 0x168Eu; break;
        case 0x1678u:
            vm->cpu.ip = 0x1678u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x167Au; break;
        case 0x167Au:
            vm->cpu.ip = 0x167Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1682u : 0x167Cu; break;
        case 0x167Cu:
            vm->cpu.ip = 0x167Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0xFFu));
            pc = 0x1680u; break;
        case 0x1680u:
            vm->cpu.ip = 0x1680u;
            pc = 0x168Eu; break;
        case 0x1682u:
            vm->cpu.ip = 0x1682u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x1684u; break;
        case 0x1684u:
            vm->cpu.ip = 0x1684u;
            pc = pr_cc_e(&vm->cpu) ? 0x168Au : 0x1686u; break;
        case 0x1686u:
            vm->cpu.ip = 0x1686u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1688u; break;
        case 0x1688u:
            vm->cpu.ip = 0x1688u;
            pc = pr_cc_ne(&vm->cpu) ? 0x168Eu : 0x168Au; break;
        case 0x168Au:
            vm->cpu.ip = 0x168Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x00u));
            pc = 0x168Eu; break;
        case 0x168Eu:
            vm->cpu.ip = 0x168Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u))));
            pc = 0x1691u; break;
        case 0x1691u:
            vm->cpu.ip = 0x1691u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1693u; break;
        case 0x1693u:
            vm->cpu.ip = 0x1693u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1698u : 0x1695u; break;
        case 0x1695u:
            vm->cpu.ip = 0x1695u;
            pc = 0x17D3u; break;
        case 0x1698u:
            vm->cpu.ip = 0x1698u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x169Bu; break;
        case 0x169Bu:
            vm->cpu.ip = 0x169Bu;
            pc = 0x16A0u; break;
        case 0x169Du:
            vm->cpu.ip = 0x169Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x16A0u; break;
        case 0x16A0u:
            vm->cpu.ip = 0x16A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x16A3u; break;
        case 0x16A3u:
            vm->cpu.ip = 0x16A3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x16A5u; break;
        case 0x16A5u:
            vm->cpu.ip = 0x16A5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x16A7u; break;
        case 0x16A7u:
            vm->cpu.ip = 0x16A7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x16A9u; break;
        case 0x16A9u:
            vm->cpu.ip = 0x16A9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x16ABu; break;
        case 0x16ABu:
            vm->cpu.ip = 0x16ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x16AFu; break;
        case 0x16AFu:
            vm->cpu.ip = 0x16AFu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u))));
            pc = 0x16B3u; break;
        case 0x16B3u:
            vm->cpu.ip = 0x16B3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x16B8u : 0x16B5u; break;
        case 0x16B5u:
            vm->cpu.ip = 0x16B5u;
            pc = 0x17CAu; break;
        case 0x16B8u:
            vm->cpu.ip = 0x16B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x16BBu; break;
        case 0x16BBu:
            vm->cpu.ip = 0x16BBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x16BDu; break;
        case 0x16BDu:
            vm->cpu.ip = 0x16BDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x16BFu; break;
        case 0x16BFu:
            vm->cpu.ip = 0x16BFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x16C1u; break;
        case 0x16C1u:
            vm->cpu.ip = 0x16C1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x16C3u; break;
        case 0x16C3u:
            vm->cpu.ip = 0x16C3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C91u)));
            pc = 0x16C7u; break;
        case 0x16C7u:
            vm->cpu.ip = 0x16C7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6C93u)));
            pc = 0x16CBu; break;
        case 0x16CBu:
            vm->cpu.ip = 0x16CBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x16CEu; break;
        case 0x16CEu:
            vm->cpu.ip = 0x16CEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x16D1u; break;
        case 0x16D1u:
            vm->cpu.ip = 0x16D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x16D4u; break;
        case 0x16D4u:
            vm->cpu.ip = 0x16D4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6C94u)));
            pc = 0x16D8u; break;
        case 0x16D8u:
            vm->cpu.ip = 0x16D8u;
            pc = pr_cc_ae(&vm->cpu) ? 0x173Bu : 0x16DAu; break;
        case 0x16DAu:
            vm->cpu.ip = 0x16DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x16DCu; break;
        case 0x16DCu:
            vm->cpu.ip = 0x16DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16DDu; break;
        case 0x16DDu:
            vm->cpu.ip = 0x16DDu;
            st = pr_vm_call_far(vm, 0x16E2u, 0x08AEu, 0x01A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16E2u:
            vm->cpu.ip = 0x16E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2618u)));
            pc = 0x16E6u; break;
        case 0x16E6u:
            vm->cpu.ip = 0x16E6u;
            st = pr_vm_call_far(vm, 0x16EBu, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16EBu:
            vm->cpu.ip = 0x16EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x16EDu; break;
        case 0x16EDu:
            vm->cpu.ip = 0x16EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16EEu; break;
        case 0x16EEu:
            vm->cpu.ip = 0x16EEu;
            st = pr_vm_call_far(vm, 0x16F3u, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16F3u:
            vm->cpu.ip = 0x16F3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x16F7u; break;
        case 0x16F7u:
            vm->cpu.ip = 0x16F7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x16FBu; break;
        case 0x16FBu:
            vm->cpu.ip = 0x16FBu;
            st = pr_vm_call_far(vm, 0x1700u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1700u:
            vm->cpu.ip = 0x1700u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1701u; break;
        case 0x1701u:
            vm->cpu.ip = 0x1701u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1705u; break;
        case 0x1705u:
            vm->cpu.ip = 0x1705u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1709u; break;
        case 0x1709u:
            vm->cpu.ip = 0x1709u;
            st = pr_vm_call_far(vm, 0x170Eu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x170Eu:
            vm->cpu.ip = 0x170Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x170Fu; break;
        case 0x170Fu:
            vm->cpu.ip = 0x170Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1712u; break;
        case 0x1712u:
            vm->cpu.ip = 0x1712u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1715u; break;
        case 0x1715u:
            vm->cpu.ip = 0x1715u;
            st = pr_vm_call_far(vm, 0x171Au, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x171Au:
            vm->cpu.ip = 0x171Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x171Bu; break;
        case 0x171Bu:
            vm->cpu.ip = 0x171Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x171Eu; break;
        case 0x171Eu:
            vm->cpu.ip = 0x171Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1721u; break;
        case 0x1721u:
            vm->cpu.ip = 0x1721u;
            st = pr_vm_call_far(vm, 0x1726u, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1726u:
            vm->cpu.ip = 0x1726u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1727u; break;
        case 0x1727u:
            vm->cpu.ip = 0x1727u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1729u; break;
        case 0x1729u:
            vm->cpu.ip = 0x1729u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x172Au; break;
        case 0x172Au:
            vm->cpu.ip = 0x172Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Eu));
            pc = 0x172Cu; break;
        case 0x172Cu:
            vm->cpu.ip = 0x172Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x172Du; break;
        case 0x172Du:
            vm->cpu.ip = 0x172Du;
            st = pr_vm_call_far(vm, 0x1732u, 0x00BAu, 0x1A29u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1732u:
            vm->cpu.ip = 0x1732u;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x1735u; break;
        case 0x1735u:
            vm->cpu.ip = 0x1735u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1736u; break;
        case 0x1736u:
            vm->cpu.ip = 0x1736u;
            st = pr_vm_call_far(vm, 0x173Bu, 0x08AEu, 0x01A5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x173Bu:
            vm->cpu.ip = 0x173Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x173Eu; break;
        case 0x173Eu:
            vm->cpu.ip = 0x173Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1741u; break;
        case 0x1741u:
            vm->cpu.ip = 0x1741u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1744u; break;
        case 0x1744u:
            vm->cpu.ip = 0x1744u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1746u; break;
        case 0x1746u:
            vm->cpu.ip = 0x1746u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1748u; break;
        case 0x1748u:
            vm->cpu.ip = 0x1748u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x174Au; break;
        case 0x174Au:
            vm->cpu.ip = 0x174Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x174Cu; break;
        case 0x174Cu:
            vm->cpu.ip = 0x174Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3203u))));
            pc = 0x1750u; break;
        case 0x1750u:
            vm->cpu.ip = 0x1750u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1751u; break;
        case 0x1751u:
            vm->cpu.ip = 0x1751u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x1754u; break;
        case 0x1754u:
            vm->cpu.ip = 0x1754u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1755u; break;
        case 0x1755u:
            vm->cpu.ip = 0x1755u;
            st = pr_vm_call_far(vm, 0x175Au, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x175Au:
            vm->cpu.ip = 0x175Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x175Du; break;
        case 0x175Du:
            vm->cpu.ip = 0x175Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1760u; break;
        case 0x1760u:
            vm->cpu.ip = 0x1760u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x009Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1766u; break;
        case 0x1766u:
            vm->cpu.ip = 0x1766u;
            pc = pr_cc_a(&vm->cpu) ? 0x1772u : 0x1768u; break;
        case 0x1768u:
            vm->cpu.ip = 0x1768u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x176Bu; break;
        case 0x176Bu:
            vm->cpu.ip = 0x176Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x006Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1770u; break;
        case 0x1770u:
            vm->cpu.ip = 0x1770u;
            pc = pr_cc_be(&vm->cpu) ? 0x1776u : 0x1772u; break;
        case 0x1772u:
            vm->cpu.ip = 0x1772u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x1776u; break;
        case 0x1776u:
            vm->cpu.ip = 0x1776u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1779u; break;
        case 0x1779u:
            vm->cpu.ip = 0x1779u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x177Cu; break;
        case 0x177Cu:
            vm->cpu.ip = 0x177Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x177Fu; break;
        case 0x177Fu:
            vm->cpu.ip = 0x177Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1781u; break;
        case 0x1781u:
            vm->cpu.ip = 0x1781u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1783u; break;
        case 0x1783u:
            vm->cpu.ip = 0x1783u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1785u; break;
        case 0x1785u:
            vm->cpu.ip = 0x1785u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1787u; break;
        case 0x1787u:
            vm->cpu.ip = 0x1787u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3204u))));
            pc = 0x178Bu; break;
        case 0x178Bu:
            vm->cpu.ip = 0x178Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x178Cu; break;
        case 0x178Cu:
            vm->cpu.ip = 0x178Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x178Fu; break;
        case 0x178Fu:
            vm->cpu.ip = 0x178Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1790u; break;
        case 0x1790u:
            vm->cpu.ip = 0x1790u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1791u; break;
        case 0x1791u:
            vm->cpu.ip = 0x1791u;
            st = pr_vm_call_near(vm, 0x1794u, 0x07D6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1794u:
            vm->cpu.ip = 0x1794u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1795u; break;
        case 0x1795u:
            vm->cpu.ip = 0x1795u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1798u; break;
        case 0x1798u:
            vm->cpu.ip = 0x1798u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1799u; break;
        case 0x1799u:
            vm->cpu.ip = 0x1799u;
            st = pr_vm_call_far(vm, 0x179Eu, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x179Eu:
            vm->cpu.ip = 0x179Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x179Fu; break;
        case 0x179Fu:
            vm->cpu.ip = 0x179Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x17A1u; break;
        case 0x17A1u:
            vm->cpu.ip = 0x17A1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17A2u; break;
        case 0x17A2u:
            vm->cpu.ip = 0x17A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x17A5u; break;
        case 0x17A5u:
            vm->cpu.ip = 0x17A5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x17A7u; break;
        case 0x17A7u:
            vm->cpu.ip = 0x17A7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x17A9u; break;
        case 0x17A9u:
            vm->cpu.ip = 0x17A9u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x17ABu; break;
        case 0x17ABu:
            vm->cpu.ip = 0x17ABu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x17ADu; break;
        case 0x17ADu:
            vm->cpu.ip = 0x17ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x3202u))));
            pc = 0x17B1u; break;
        case 0x17B1u:
            vm->cpu.ip = 0x17B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17B2u; break;
        case 0x17B2u:
            vm->cpu.ip = 0x17B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x17B5u; break;
        case 0x17B5u:
            vm->cpu.ip = 0x17B5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17B6u; break;
        case 0x17B6u:
            vm->cpu.ip = 0x17B6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x17B9u; break;
        case 0x17B9u:
            vm->cpu.ip = 0x17B9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17BAu; break;
        case 0x17BAu:
            vm->cpu.ip = 0x17BAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17BBu; break;
        case 0x17BBu:
            vm->cpu.ip = 0x17BBu;
            vm->cpu.di = (uint16_t)(0x1650u);
            pc = 0x17BEu; break;
        case 0x17BEu:
            vm->cpu.ip = 0x17BEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x17BFu; break;
        case 0x17BFu:
            vm->cpu.ip = 0x17BFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17C0u; break;
        case 0x17C0u:
            vm->cpu.ip = 0x17C0u;
            st = pr_vm_call_far(vm, 0x17C5u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17C5u:
            vm->cpu.ip = 0x17C5u;
            st = pr_vm_call_far(vm, 0x17CAu, 0x00B0u, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17CAu:
            vm->cpu.ip = 0x17CAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x17CEu; break;
        case 0x17CEu:
            vm->cpu.ip = 0x17CEu;
            pc = pr_cc_e(&vm->cpu) ? 0x17D3u : 0x17D0u; break;
        case 0x17D0u:
            vm->cpu.ip = 0x17D0u;
            pc = 0x169Du; break;
        case 0x17D3u:
            vm->cpu.ip = 0x17D3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x17D5u; break;
        case 0x17D5u:
            vm->cpu.ip = 0x17D5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x17D6u; break;
        case 0x17D6u:
            vm->cpu.ip = 0x17D6u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1658(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1658(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
