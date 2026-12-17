#include "poolrad/batch16c_vm.h"

/* OVL_006F_1602: canonical_seg=0x006F entry=0x1602 reachable_end=0x1CC5 (1731 code B, 1878 bound B) */
pr_vm_status pr_vm_body_ovl_006f_1602(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1602u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1602u:
            vm->cpu.ip = 0x1602u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1603u; break;
        case 0x1603u:
            vm->cpu.ip = 0x1603u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1605u; break;
        case 0x1605u:
            vm->cpu.ip = 0x1605u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0612u));
            pc = 0x1609u; break;
        case 0x1609u:
            vm->cpu.ip = 0x1609u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x160Au; break;
        case 0x160Au:
            vm->cpu.ip = 0x160Au;
            st = pr_vm_call_near(vm, 0x160Du, 0x02AEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x160Du:
            vm->cpu.ip = 0x160Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDEFu), (uint8_t)(0x00u));
            pc = 0x1612u; break;
        case 0x1612u:
            vm->cpu.ip = 0x1612u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE05u), (uint8_t)(0x41u));
            pc = 0x1617u; break;
        case 0x1617u:
            vm->cpu.ip = 0x1617u;
            pc = 0x161Du; break;
        case 0x1619u:
            vm->cpu.ip = 0x1619u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE05u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x161Du; break;
        case 0x161Du:
            vm->cpu.ip = 0x161Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCEFu));
            pc = 0x1621u; break;
        case 0x1621u:
            vm->cpu.ip = 0x1621u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1622u; break;
        case 0x1622u:
            vm->cpu.ip = 0x1622u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1623u; break;
        case 0x1623u:
            vm->cpu.ip = 0x1623u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x1626u; break;
        case 0x1626u:
            vm->cpu.ip = 0x1626u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1627u; break;
        case 0x1627u:
            vm->cpu.ip = 0x1627u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1628u; break;
        case 0x1628u:
            vm->cpu.ip = 0x1628u;
            st = pr_vm_call_far(vm, 0x162Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x162Du:
            vm->cpu.ip = 0x162Du;
            vm->cpu.di = (uint16_t)(0x157Fu);
            pc = 0x1630u; break;
        case 0x1630u:
            vm->cpu.ip = 0x1630u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1631u; break;
        case 0x1631u:
            vm->cpu.ip = 0x1631u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1632u; break;
        case 0x1632u:
            vm->cpu.ip = 0x1632u;
            st = pr_vm_call_far(vm, 0x1637u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1637u:
            vm->cpu.ip = 0x1637u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBEFu));
            pc = 0x163Bu; break;
        case 0x163Bu:
            vm->cpu.ip = 0x163Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x163Cu; break;
        case 0x163Cu:
            vm->cpu.ip = 0x163Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x163Du; break;
        case 0x163Du:
            vm->cpu.ip = 0x163Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE05u))));
            pc = 0x1641u; break;
        case 0x1641u:
            vm->cpu.ip = 0x1641u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1642u; break;
        case 0x1642u:
            vm->cpu.ip = 0x1642u;
            st = pr_vm_call_far(vm, 0x1647u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1647u:
            vm->cpu.ip = 0x1647u;
            st = pr_vm_call_far(vm, 0x164Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x164Cu:
            vm->cpu.ip = 0x164Cu;
            vm->cpu.di = (uint16_t)(0x1586u);
            pc = 0x164Fu; break;
        case 0x164Fu:
            vm->cpu.ip = 0x164Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1650u; break;
        case 0x1650u:
            vm->cpu.ip = 0x1650u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1651u; break;
        case 0x1651u:
            vm->cpu.ip = 0x1651u;
            st = pr_vm_call_far(vm, 0x1656u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1656u:
            vm->cpu.ip = 0x1656u;
            st = pr_vm_call_far(vm, 0x165Bu, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x165Bu:
            vm->cpu.ip = 0x165Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x165Du; break;
        case 0x165Du:
            vm->cpu.ip = 0x165Du;
            pc = pr_cc_e(&vm->cpu) ? 0x169Eu : 0x165Fu; break;
        case 0x165Fu:
            vm->cpu.ip = 0x165Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xF9EFu));
            pc = 0x1663u; break;
        case 0x1663u:
            vm->cpu.ip = 0x1663u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1664u; break;
        case 0x1664u:
            vm->cpu.ip = 0x1664u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1665u; break;
        case 0x1665u:
            vm->cpu.ip = 0x1665u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDEFu));
            pc = 0x1669u; break;
        case 0x1669u:
            vm->cpu.ip = 0x1669u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x166Au; break;
        case 0x166Au:
            vm->cpu.ip = 0x166Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x166Bu; break;
        case 0x166Bu:
            vm->cpu.ip = 0x166Bu;
            st = pr_vm_call_far(vm, 0x1670u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1670u:
            vm->cpu.ip = 0x1670u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFAEFu));
            pc = 0x1674u; break;
        case 0x1674u:
            vm->cpu.ip = 0x1674u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1675u; break;
        case 0x1675u:
            vm->cpu.ip = 0x1675u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1676u; break;
        case 0x1676u:
            vm->cpu.ip = 0x1676u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE05u))));
            pc = 0x167Au; break;
        case 0x167Au:
            vm->cpu.ip = 0x167Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x167Bu; break;
        case 0x167Bu:
            vm->cpu.ip = 0x167Bu;
            st = pr_vm_call_far(vm, 0x1680u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1680u:
            vm->cpu.ip = 0x1680u;
            st = pr_vm_call_far(vm, 0x1685u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1685u:
            vm->cpu.ip = 0x1685u;
            vm->cpu.di = (uint16_t)(0x158Bu);
            pc = 0x1688u; break;
        case 0x1688u:
            vm->cpu.ip = 0x1688u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1689u; break;
        case 0x1689u:
            vm->cpu.ip = 0x1689u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x168Au; break;
        case 0x168Au:
            vm->cpu.ip = 0x168Au;
            st = pr_vm_call_far(vm, 0x168Fu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x168Fu:
            vm->cpu.ip = 0x168Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDEFu));
            pc = 0x1693u; break;
        case 0x1693u:
            vm->cpu.ip = 0x1693u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1694u; break;
        case 0x1694u:
            vm->cpu.ip = 0x1694u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1695u; break;
        case 0x1695u:
            vm->cpu.ip = 0x1695u;
            vm->cpu.ax = (uint16_t)(0x0014u);
            pc = 0x1698u; break;
        case 0x1698u:
            vm->cpu.ip = 0x1698u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1699u; break;
        case 0x1699u:
            vm->cpu.ip = 0x1699u;
            st = pr_vm_call_far(vm, 0x169Eu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x169Eu:
            vm->cpu.ip = 0x169Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE05u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x4Au); }
            pc = 0x16A3u; break;
        case 0x16A3u:
            vm->cpu.ip = 0x16A3u;
            pc = pr_cc_e(&vm->cpu) ? 0x16A8u : 0x16A5u; break;
        case 0x16A5u:
            vm->cpu.ip = 0x16A5u;
            pc = 0x1619u; break;
        case 0x16A8u:
            vm->cpu.ip = 0x16A8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFDEFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x16ADu; break;
        case 0x16ADu:
            vm->cpu.ip = 0x16ADu;
            pc = pr_cc_ne(&vm->cpu) ? 0x16B2u : 0x16AFu; break;
        case 0x16AFu:
            vm->cpu.ip = 0x16AFu;
            pc = 0x1CC1u; break;
        case 0x16B2u:
            vm->cpu.ip = 0x16B2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDDDu));
            pc = 0x16B6u; break;
        case 0x16B6u:
            vm->cpu.ip = 0x16B6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16B7u; break;
        case 0x16B7u:
            vm->cpu.ip = 0x16B7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16B8u; break;
        case 0x16B8u:
            vm->cpu.ip = 0x16B8u;
            vm->cpu.di = (uint16_t)(0x158Du);
            pc = 0x16BBu; break;
        case 0x16BBu:
            vm->cpu.ip = 0x16BBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x16BCu; break;
        case 0x16BCu:
            vm->cpu.ip = 0x16BCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16BDu; break;
        case 0x16BDu:
            vm->cpu.ip = 0x16BDu;
            st = pr_vm_call_far(vm, 0x16C2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16C2u:
            vm->cpu.ip = 0x16C2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDEFu));
            pc = 0x16C6u; break;
        case 0x16C6u:
            vm->cpu.ip = 0x16C6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16C7u; break;
        case 0x16C7u:
            vm->cpu.ip = 0x16C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16C8u; break;
        case 0x16C8u:
            vm->cpu.ip = 0x16C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x16CAu; break;
        case 0x16CAu:
            vm->cpu.ip = 0x16CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16CBu; break;
        case 0x16CBu:
            vm->cpu.ip = 0x16CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x16CDu; break;
        case 0x16CDu:
            vm->cpu.ip = 0x16CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16CEu; break;
        case 0x16CEu:
            vm->cpu.ip = 0x16CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x16D0u; break;
        case 0x16D0u:
            vm->cpu.ip = 0x16D0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16D1u; break;
        case 0x16D1u:
            vm->cpu.ip = 0x16D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x16D3u; break;
        case 0x16D3u:
            vm->cpu.ip = 0x16D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16D4u; break;
        case 0x16D4u:
            vm->cpu.ip = 0x16D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x16D6u; break;
        case 0x16D6u:
            vm->cpu.ip = 0x16D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16D7u; break;
        case 0x16D7u:
            vm->cpu.ip = 0x16D7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE04u));
            pc = 0x16DBu; break;
        case 0x16DBu:
            vm->cpu.ip = 0x16DBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16DCu; break;
        case 0x16DCu:
            vm->cpu.ip = 0x16DCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16DDu; break;
        case 0x16DDu:
            vm->cpu.ip = 0x16DDu;
            st = pr_vm_call_far(vm, 0x16E2u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16E2u:
            vm->cpu.ip = 0x16E2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE05u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x16E6u; break;
        case 0x16E6u:
            vm->cpu.ip = 0x16E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE05u))));
            pc = 0x16EAu; break;
        case 0x16EAu:
            vm->cpu.ip = 0x16EAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16EBu; break;
        case 0x16EBu:
            vm->cpu.ip = 0x16EBu;
            vm->cpu.di = (uint16_t)(0x159Fu);
            pc = 0x16EEu; break;
        case 0x16EEu:
            vm->cpu.ip = 0x16EEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x16EFu; break;
        case 0x16EFu:
            vm->cpu.ip = 0x16EFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16F0u; break;
        case 0x16F0u:
            vm->cpu.ip = 0x16F0u;
            st = pr_vm_call_far(vm, 0x16F5u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16F5u:
            vm->cpu.ip = 0x16F5u;
            pc = pr_cc_e(&vm->cpu) ? 0x1739u : 0x16F7u; break;
        case 0x16F7u:
            vm->cpu.ip = 0x16F7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCEFu));
            pc = 0x16FBu; break;
        case 0x16FBu:
            vm->cpu.ip = 0x16FBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16FCu; break;
        case 0x16FCu:
            vm->cpu.ip = 0x16FCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16FDu; break;
        case 0x16FDu:
            vm->cpu.ip = 0x16FDu;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x1700u; break;
        case 0x1700u:
            vm->cpu.ip = 0x1700u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1701u; break;
        case 0x1701u:
            vm->cpu.ip = 0x1701u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1702u; break;
        case 0x1702u:
            vm->cpu.ip = 0x1702u;
            st = pr_vm_call_far(vm, 0x1707u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1707u:
            vm->cpu.ip = 0x1707u;
            vm->cpu.di = (uint16_t)(0x157Fu);
            pc = 0x170Au; break;
        case 0x170Au:
            vm->cpu.ip = 0x170Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x170Bu; break;
        case 0x170Bu:
            vm->cpu.ip = 0x170Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x170Cu; break;
        case 0x170Cu:
            vm->cpu.ip = 0x170Cu;
            st = pr_vm_call_far(vm, 0x1711u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1711u:
            vm->cpu.ip = 0x1711u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBEFu));
            pc = 0x1715u; break;
        case 0x1715u:
            vm->cpu.ip = 0x1715u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1716u; break;
        case 0x1716u:
            vm->cpu.ip = 0x1716u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1717u; break;
        case 0x1717u:
            vm->cpu.ip = 0x1717u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE05u))));
            pc = 0x171Bu; break;
        case 0x171Bu:
            vm->cpu.ip = 0x171Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x171Cu; break;
        case 0x171Cu:
            vm->cpu.ip = 0x171Cu;
            st = pr_vm_call_far(vm, 0x1721u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1721u:
            vm->cpu.ip = 0x1721u;
            st = pr_vm_call_far(vm, 0x1726u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1726u:
            vm->cpu.ip = 0x1726u;
            vm->cpu.di = (uint16_t)(0x1586u);
            pc = 0x1729u; break;
        case 0x1729u:
            vm->cpu.ip = 0x1729u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x172Au; break;
        case 0x172Au:
            vm->cpu.ip = 0x172Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x172Bu; break;
        case 0x172Bu:
            vm->cpu.ip = 0x172Bu;
            st = pr_vm_call_far(vm, 0x1730u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1730u:
            vm->cpu.ip = 0x1730u;
            st = pr_vm_call_far(vm, 0x1735u, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1735u:
            vm->cpu.ip = 0x1735u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1737u; break;
        case 0x1737u:
            vm->cpu.ip = 0x1737u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1743u : 0x1739u; break;
        case 0x1739u:
            vm->cpu.ip = 0x1739u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE05u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x173Eu; break;
        case 0x173Eu:
            vm->cpu.ip = 0x173Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x1743u : 0x1740u; break;
        case 0x1740u:
            vm->cpu.ip = 0x1740u;
            pc = 0x16B2u; break;
        case 0x1743u:
            vm->cpu.ip = 0x1743u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE05u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1748u; break;
        case 0x1748u:
            vm->cpu.ip = 0x1748u;
            pc = pr_cc_ne(&vm->cpu) ? 0x174Du : 0x174Au; break;
        case 0x174Au:
            vm->cpu.ip = 0x174Au;
            pc = 0x1CC1u; break;
        case 0x174Du:
            vm->cpu.ip = 0x174Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCEFu));
            pc = 0x1751u; break;
        case 0x1751u:
            vm->cpu.ip = 0x1751u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1752u; break;
        case 0x1752u:
            vm->cpu.ip = 0x1752u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1753u; break;
        case 0x1753u:
            vm->cpu.ip = 0x1753u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x1756u; break;
        case 0x1756u:
            vm->cpu.ip = 0x1756u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1757u; break;
        case 0x1757u:
            vm->cpu.ip = 0x1757u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1758u; break;
        case 0x1758u:
            vm->cpu.ip = 0x1758u;
            st = pr_vm_call_far(vm, 0x175Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x175Du:
            vm->cpu.ip = 0x175Du;
            vm->cpu.di = (uint16_t)(0x157Fu);
            pc = 0x1760u; break;
        case 0x1760u:
            vm->cpu.ip = 0x1760u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1761u; break;
        case 0x1761u:
            vm->cpu.ip = 0x1761u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1762u; break;
        case 0x1762u:
            vm->cpu.ip = 0x1762u;
            st = pr_vm_call_far(vm, 0x1767u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1767u:
            vm->cpu.ip = 0x1767u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBEFu));
            pc = 0x176Bu; break;
        case 0x176Bu:
            vm->cpu.ip = 0x176Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x176Cu; break;
        case 0x176Cu:
            vm->cpu.ip = 0x176Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x176Du; break;
        case 0x176Du:
            vm->cpu.ip = 0x176Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE05u))));
            pc = 0x1771u; break;
        case 0x1771u:
            vm->cpu.ip = 0x1771u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1772u; break;
        case 0x1772u:
            vm->cpu.ip = 0x1772u;
            st = pr_vm_call_far(vm, 0x1777u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1777u:
            vm->cpu.ip = 0x1777u;
            st = pr_vm_call_far(vm, 0x177Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x177Cu:
            vm->cpu.ip = 0x177Cu;
            vm->cpu.di = (uint16_t)(0x1586u);
            pc = 0x177Fu; break;
        case 0x177Fu:
            vm->cpu.ip = 0x177Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1780u; break;
        case 0x1780u:
            vm->cpu.ip = 0x1780u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1781u; break;
        case 0x1781u:
            vm->cpu.ip = 0x1781u;
            st = pr_vm_call_far(vm, 0x1786u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1786u:
            vm->cpu.ip = 0x1786u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFAEFu));
            pc = 0x178Au; break;
        case 0x178Au:
            vm->cpu.ip = 0x178Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x178Bu; break;
        case 0x178Bu:
            vm->cpu.ip = 0x178Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x178Cu; break;
        case 0x178Cu:
            vm->cpu.ip = 0x178Cu;
            vm->cpu.di = (uint16_t)(0x15BFu);
            pc = 0x178Fu; break;
        case 0x178Fu:
            vm->cpu.ip = 0x178Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1790u; break;
        case 0x1790u:
            vm->cpu.ip = 0x1790u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1791u; break;
        case 0x1791u:
            vm->cpu.ip = 0x1791u;
            st = pr_vm_call_far(vm, 0x1796u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1796u:
            vm->cpu.ip = 0x1796u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x1799u; break;
        case 0x1799u:
            vm->cpu.ip = 0x1799u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x179Au; break;
        case 0x179Au:
            vm->cpu.ip = 0x179Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x179Bu; break;
        case 0x179Bu:
            vm->cpu.ip = 0x179Bu;
            st = pr_vm_call_far(vm, 0x17A0u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17A0u:
            vm->cpu.ip = 0x17A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x17A2u; break;
        case 0x17A2u:
            vm->cpu.ip = 0x17A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17A3u; break;
        case 0x17A3u:
            vm->cpu.ip = 0x17A3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x17A7u; break;
        case 0x17A7u:
            vm->cpu.ip = 0x17A7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17A8u; break;
        case 0x17A8u:
            vm->cpu.ip = 0x17A8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17A9u; break;
        case 0x17A9u:
            vm->cpu.ip = 0x17A9u;
            st = pr_vm_call_far(vm, 0x17AEu, 0x0802u, 0x025Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17AEu:
            vm->cpu.ip = 0x17AEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE06u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x17B2u; break;
        case 0x17B2u:
            vm->cpu.ip = 0x17B2u;
            st = pr_vm_call_far(vm, 0x17B7u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17B7u:
            vm->cpu.ip = 0x17B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x17B9u; break;
        case 0x17B9u:
            vm->cpu.ip = 0x17B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17BAu; break;
        case 0x17BAu:
            vm->cpu.ip = 0x17BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x17BCu; break;
        case 0x17BCu:
            vm->cpu.ip = 0x17BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17BDu; break;
        case 0x17BDu:
            vm->cpu.ip = 0x17BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x17BFu; break;
        case 0x17BFu:
            vm->cpu.ip = 0x17BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17C0u; break;
        case 0x17C0u:
            vm->cpu.ip = 0x17C0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDD9u));
            pc = 0x17C4u; break;
        case 0x17C4u:
            vm->cpu.ip = 0x17C4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17C5u; break;
        case 0x17C5u:
            vm->cpu.ip = 0x17C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17C6u; break;
        case 0x17C6u:
            vm->cpu.ip = 0x17C6u;
            vm->cpu.di = (uint16_t)(0x15D1u);
            pc = 0x17C9u; break;
        case 0x17C9u:
            vm->cpu.ip = 0x17C9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x17CAu; break;
        case 0x17CAu:
            vm->cpu.ip = 0x17CAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17CBu; break;
        case 0x17CBu:
            vm->cpu.ip = 0x17CBu;
            st = pr_vm_call_far(vm, 0x17D0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17D0u:
            vm->cpu.ip = 0x17D0u;
            st = pr_vm_call_far(vm, 0x17D5u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17D5u:
            vm->cpu.ip = 0x17D5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x17D9u; break;
        case 0x17D9u:
            vm->cpu.ip = 0x17D9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17DAu; break;
        case 0x17DAu:
            vm->cpu.ip = 0x17DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17DBu; break;
        case 0x17DBu:
            vm->cpu.ip = 0x17DBu;
            vm->cpu.di = (uint16_t)(0x5376u);
            pc = 0x17DEu; break;
        case 0x17DEu:
            vm->cpu.ip = 0x17DEu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x17DFu; break;
        case 0x17DFu:
            vm->cpu.ip = 0x17DFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17E0u; break;
        case 0x17E0u:
            vm->cpu.ip = 0x17E0u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x17E3u; break;
        case 0x17E3u:
            vm->cpu.ip = 0x17E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17E4u; break;
        case 0x17E4u:
            vm->cpu.ip = 0x17E4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x17E8u; break;
        case 0x17E8u:
            vm->cpu.ip = 0x17E8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17E9u; break;
        case 0x17E9u:
            vm->cpu.ip = 0x17E9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17EAu; break;
        case 0x17EAu:
            vm->cpu.ip = 0x17EAu;
            st = pr_vm_call_far(vm, 0x17EFu, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17EFu:
            vm->cpu.ip = 0x17EFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x17F3u; break;
        case 0x17F3u:
            vm->cpu.ip = 0x17F3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17F4u; break;
        case 0x17F4u:
            vm->cpu.ip = 0x17F4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17F5u; break;
        case 0x17F5u:
            vm->cpu.ip = 0x17F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x17F9u; break;
        case 0x17F9u:
            vm->cpu.ip = 0x17F9u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x17FAu; break;
        case 0x17FAu:
            vm->cpu.ip = 0x17FAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17FBu; break;
        case 0x17FBu:
            vm->cpu.ip = 0x17FBu;
            vm->cpu.ax = (uint16_t)(0x0800u);
            pc = 0x17FEu; break;
        case 0x17FEu:
            vm->cpu.ip = 0x17FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17FFu; break;
        case 0x17FFu:
            vm->cpu.ip = 0x17FFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x1803u; break;
        case 0x1803u:
            vm->cpu.ip = 0x1803u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1804u; break;
        case 0x1804u:
            vm->cpu.ip = 0x1804u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1805u; break;
        case 0x1805u:
            vm->cpu.ip = 0x1805u;
            st = pr_vm_call_far(vm, 0x180Au, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x180Au:
            vm->cpu.ip = 0x180Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x180Eu; break;
        case 0x180Eu:
            vm->cpu.ip = 0x180Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x180Fu; break;
        case 0x180Fu:
            vm->cpu.ip = 0x180Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1810u; break;
        case 0x1810u:
            vm->cpu.ip = 0x1810u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1814u; break;
        case 0x1814u:
            vm->cpu.ip = 0x1814u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1815u; break;
        case 0x1815u:
            vm->cpu.ip = 0x1815u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1816u; break;
        case 0x1816u:
            vm->cpu.ip = 0x1816u;
            vm->cpu.ax = (uint16_t)(0x0800u);
            pc = 0x1819u; break;
        case 0x1819u:
            vm->cpu.ip = 0x1819u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x181Au; break;
        case 0x181Au:
            vm->cpu.ip = 0x181Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x181Eu; break;
        case 0x181Eu:
            vm->cpu.ip = 0x181Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x181Fu; break;
        case 0x181Fu:
            vm->cpu.ip = 0x181Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1820u; break;
        case 0x1820u:
            vm->cpu.ip = 0x1820u;
            st = pr_vm_call_far(vm, 0x1825u, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1825u:
            vm->cpu.ip = 0x1825u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1829u; break;
        case 0x1829u:
            vm->cpu.ip = 0x1829u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x182Au; break;
        case 0x182Au:
            vm->cpu.ip = 0x182Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x182Bu; break;
        case 0x182Bu:
            vm->cpu.ip = 0x182Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DAu)));
            pc = 0x182Fu; break;
        case 0x182Fu:
            vm->cpu.ip = 0x182Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1830u; break;
        case 0x1830u:
            vm->cpu.ip = 0x1830u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1831u; break;
        case 0x1831u:
            vm->cpu.ip = 0x1831u;
            vm->cpu.ax = (uint16_t)(0x0400u);
            pc = 0x1834u; break;
        case 0x1834u:
            vm->cpu.ip = 0x1834u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1835u; break;
        case 0x1835u:
            vm->cpu.ip = 0x1835u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x1839u; break;
        case 0x1839u:
            vm->cpu.ip = 0x1839u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x183Au; break;
        case 0x183Au:
            vm->cpu.ip = 0x183Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x183Bu; break;
        case 0x183Bu:
            vm->cpu.ip = 0x183Bu;
            st = pr_vm_call_far(vm, 0x1840u, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1840u:
            vm->cpu.ip = 0x1840u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1844u; break;
        case 0x1844u:
            vm->cpu.ip = 0x1844u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1845u; break;
        case 0x1845u:
            vm->cpu.ip = 0x1845u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1846u; break;
        case 0x1846u:
            vm->cpu.ip = 0x1846u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49DEu)));
            pc = 0x184Au; break;
        case 0x184Au:
            vm->cpu.ip = 0x184Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x184Bu; break;
        case 0x184Bu:
            vm->cpu.ip = 0x184Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x184Cu; break;
        case 0x184Cu:
            vm->cpu.ip = 0x184Cu;
            vm->cpu.ax = (uint16_t)(0x1E00u);
            pc = 0x184Fu; break;
        case 0x184Fu:
            vm->cpu.ip = 0x184Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1850u; break;
        case 0x1850u:
            vm->cpu.ip = 0x1850u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x1854u; break;
        case 0x1854u:
            vm->cpu.ip = 0x1854u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1855u; break;
        case 0x1855u:
            vm->cpu.ip = 0x1855u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1856u; break;
        case 0x1856u:
            vm->cpu.ip = 0x1856u;
            st = pr_vm_call_far(vm, 0x185Bu, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x185Bu:
            vm->cpu.ip = 0x185Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x185Fu; break;
        case 0x185Fu:
            vm->cpu.ip = 0x185Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1860u; break;
        case 0x1860u:
            vm->cpu.ip = 0x1860u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1861u; break;
        case 0x1861u:
            vm->cpu.ip = 0x1861u;
            vm->cpu.di = (uint16_t)(0x6AADu);
            pc = 0x1864u; break;
        case 0x1864u:
            vm->cpu.ip = 0x1864u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1865u; break;
        case 0x1865u:
            vm->cpu.ip = 0x1865u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1866u; break;
        case 0x1866u:
            vm->cpu.ip = 0x1866u;
            vm->cpu.ax = (uint16_t)(0x0005u);
            pc = 0x1869u; break;
        case 0x1869u:
            vm->cpu.ip = 0x1869u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x186Au; break;
        case 0x186Au:
            vm->cpu.ip = 0x186Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x186Eu; break;
        case 0x186Eu:
            vm->cpu.ip = 0x186Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x186Fu; break;
        case 0x186Fu:
            vm->cpu.ip = 0x186Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1870u; break;
        case 0x1870u:
            vm->cpu.ip = 0x1870u;
            st = pr_vm_call_far(vm, 0x1875u, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1875u:
            vm->cpu.ip = 0x1875u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1879u; break;
        case 0x1879u:
            vm->cpu.ip = 0x1879u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x187Au; break;
        case 0x187Au:
            vm->cpu.ip = 0x187Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x187Bu; break;
        case 0x187Bu:
            vm->cpu.ip = 0x187Bu;
            vm->cpu.di = (uint16_t)(0x49FAu);
            pc = 0x187Eu; break;
        case 0x187Eu:
            vm->cpu.ip = 0x187Eu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x187Fu; break;
        case 0x187Fu:
            vm->cpu.ip = 0x187Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1880u; break;
        case 0x1880u:
            vm->cpu.ip = 0x1880u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x1883u; break;
        case 0x1883u:
            vm->cpu.ip = 0x1883u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1884u; break;
        case 0x1884u:
            vm->cpu.ip = 0x1884u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x1888u; break;
        case 0x1888u:
            vm->cpu.ip = 0x1888u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1889u; break;
        case 0x1889u:
            vm->cpu.ip = 0x1889u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x188Au; break;
        case 0x188Au:
            vm->cpu.ip = 0x188Au;
            st = pr_vm_call_far(vm, 0x188Fu, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x188Fu:
            vm->cpu.ip = 0x188Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1893u; break;
        case 0x1893u:
            vm->cpu.ip = 0x1893u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1894u; break;
        case 0x1894u:
            vm->cpu.ip = 0x1894u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1895u; break;
        case 0x1895u:
            vm->cpu.ip = 0x1895u;
            vm->cpu.di = (uint16_t)(0x49F3u);
            pc = 0x1898u; break;
        case 0x1898u:
            vm->cpu.ip = 0x1898u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1899u; break;
        case 0x1899u:
            vm->cpu.ip = 0x1899u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x189Au; break;
        case 0x189Au:
            vm->cpu.ip = 0x189Au;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x189Du; break;
        case 0x189Du:
            vm->cpu.ip = 0x189Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x189Eu; break;
        case 0x189Eu:
            vm->cpu.ip = 0x189Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x18A2u; break;
        case 0x18A2u:
            vm->cpu.ip = 0x18A2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18A3u; break;
        case 0x18A3u:
            vm->cpu.ip = 0x18A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18A4u; break;
        case 0x18A4u:
            vm->cpu.ip = 0x18A4u;
            st = pr_vm_call_far(vm, 0x18A9u, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18A9u:
            vm->cpu.ip = 0x18A9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x18ADu; break;
        case 0x18ADu:
            vm->cpu.ip = 0x18ADu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18AEu; break;
        case 0x18AEu:
            vm->cpu.ip = 0x18AEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18AFu; break;
        case 0x18AFu:
            vm->cpu.ip = 0x18AFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE07u));
            pc = 0x18B3u; break;
        case 0x18B3u:
            vm->cpu.ip = 0x18B3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18B4u; break;
        case 0x18B4u:
            vm->cpu.ip = 0x18B4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18B5u; break;
        case 0x18B5u:
            vm->cpu.ip = 0x18B5u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x18B8u; break;
        case 0x18B8u:
            vm->cpu.ip = 0x18B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18B9u; break;
        case 0x18B9u:
            vm->cpu.ip = 0x18B9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x18BDu; break;
        case 0x18BDu:
            vm->cpu.ip = 0x18BDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18BEu; break;
        case 0x18BEu:
            vm->cpu.ip = 0x18BEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18BFu; break;
        case 0x18BFu:
            vm->cpu.ip = 0x18BFu;
            st = pr_vm_call_far(vm, 0x18C4u, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18C4u:
            vm->cpu.ip = 0x18C4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x18C8u; break;
        case 0x18C8u:
            vm->cpu.ip = 0x18C8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18C9u; break;
        case 0x18C9u:
            vm->cpu.ip = 0x18C9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18CAu; break;
        case 0x18CAu:
            vm->cpu.ip = 0x18CAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEB8u));
            pc = 0x18CEu; break;
        case 0x18CEu:
            vm->cpu.ip = 0x18CEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18CFu; break;
        case 0x18CFu:
            vm->cpu.ip = 0x18CFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18D0u; break;
        case 0x18D0u:
            vm->cpu.ip = 0x18D0u;
            vm->cpu.ax = (uint16_t)(0x0148u);
            pc = 0x18D3u; break;
        case 0x18D3u:
            vm->cpu.ip = 0x18D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18D4u; break;
        case 0x18D4u:
            vm->cpu.ip = 0x18D4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE08u));
            pc = 0x18D8u; break;
        case 0x18D8u:
            vm->cpu.ip = 0x18D8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18D9u; break;
        case 0x18D9u:
            vm->cpu.ip = 0x18D9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18DAu; break;
        case 0x18DAu:
            vm->cpu.ip = 0x18DAu;
            st = pr_vm_call_far(vm, 0x18DFu, 0x0AF8u, 0x14FBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18DFu:
            vm->cpu.ip = 0x18DFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x18E3u; break;
        case 0x18E3u:
            vm->cpu.ip = 0x18E3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18E4u; break;
        case 0x18E4u:
            vm->cpu.ip = 0x18E4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18E5u; break;
        case 0x18E5u:
            vm->cpu.ip = 0x18E5u;
            st = pr_vm_call_far(vm, 0x18EAu, 0x0AF8u, 0x1491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18EAu:
            vm->cpu.ip = 0x18EAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x18EEu; break;
        case 0x18EEu:
            vm->cpu.ip = 0x18EEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01FEu)));
            pc = 0x18F3u; break;
        case 0x18F3u:
            vm->cpu.ip = 0x18F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x18F5u; break;
        case 0x18F5u:
            vm->cpu.ip = 0x18F5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x18F8u; break;
        case 0x18F8u:
            vm->cpu.ip = 0x18F8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x18FCu; break;
        case 0x18FCu:
            vm->cpu.ip = 0x18FCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01FEu)));
            pc = 0x1901u; break;
        case 0x1901u:
            vm->cpu.ip = 0x1901u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x1904u; break;
        case 0x1904u:
            vm->cpu.ip = 0x1904u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1907u; break;
        case 0x1907u:
            vm->cpu.ip = 0x1907u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x190Bu; break;
        case 0x190Bu:
            vm->cpu.ip = 0x190Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01F8u))));
            pc = 0x1910u; break;
        case 0x1910u:
            vm->cpu.ip = 0x1910u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49E2u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1913u; break;
        case 0x1913u:
            vm->cpu.ip = 0x1913u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1917u; break;
        case 0x1917u:
            vm->cpu.ip = 0x1917u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1919u; break;
        case 0x1919u:
            vm->cpu.ip = 0x1919u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x067Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x191Eu; break;
        case 0x191Eu:
            vm->cpu.ip = 0x191Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE07u))));
            pc = 0x1922u; break;
        case 0x1922u:
            vm->cpu.ip = 0x1922u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDEEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1926u; break;
        case 0x1926u:
            vm->cpu.ip = 0x1926u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1928u; break;
        case 0x1928u:
            vm->cpu.ip = 0x1928u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDEEu)));
            pc = 0x192Cu; break;
        case 0x192Cu:
            vm->cpu.ip = 0x192Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x1931u : 0x192Eu; break;
        case 0x192Eu:
            vm->cpu.ip = 0x192Eu;
            pc = 0x19F7u; break;
        case 0x1931u:
            vm->cpu.ip = 0x1931u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1935u; break;
        case 0x1935u:
            vm->cpu.ip = 0x1935u;
            pc = 0x193Bu; break;
        case 0x1937u:
            vm->cpu.ip = 0x1937u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE37u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x193Bu; break;
        case 0x193Bu:
            vm->cpu.ip = 0x193Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBECu));
            pc = 0x193Fu; break;
        case 0x193Fu:
            vm->cpu.ip = 0x193Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1940u; break;
        case 0x1940u:
            vm->cpu.ip = 0x1940u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1941u; break;
        case 0x1941u:
            vm->cpu.ip = 0x1941u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCECu));
            pc = 0x1945u; break;
        case 0x1945u:
            vm->cpu.ip = 0x1945u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1946u; break;
        case 0x1946u:
            vm->cpu.ip = 0x1946u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1947u; break;
        case 0x1947u:
            vm->cpu.ip = 0x1947u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x194Bu; break;
        case 0x194Bu:
            vm->cpu.ip = 0x194Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x194Du; break;
        case 0x194Du:
            vm->cpu.ip = 0x194Du;
            vm->cpu.dx = (uint16_t)(0x0029u);
            pc = 0x1950u; break;
        case 0x1950u:
            vm->cpu.ip = 0x1950u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1952u; break;
        case 0x1952u:
            vm->cpu.ip = 0x1952u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1954u; break;
        case 0x1954u:
            vm->cpu.ip = 0x1954u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFE8Fu));
            pc = 0x1958u; break;
        case 0x1958u:
            vm->cpu.ip = 0x1958u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1959u; break;
        case 0x1959u:
            vm->cpu.ip = 0x1959u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x195Au; break;
        case 0x195Au:
            vm->cpu.ip = 0x195Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDECu));
            pc = 0x195Eu; break;
        case 0x195Eu:
            vm->cpu.ip = 0x195Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x195Fu; break;
        case 0x195Fu:
            vm->cpu.ip = 0x195Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1960u; break;
        case 0x1960u:
            vm->cpu.ip = 0x1960u;
            vm->cpu.di = (uint16_t)(0x15E7u);
            pc = 0x1963u; break;
        case 0x1963u:
            vm->cpu.ip = 0x1963u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1964u; break;
        case 0x1964u:
            vm->cpu.ip = 0x1964u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1965u; break;
        case 0x1965u:
            vm->cpu.ip = 0x1965u;
            st = pr_vm_call_far(vm, 0x196Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x196Au:
            vm->cpu.ip = 0x196Au;
            st = pr_vm_call_far(vm, 0x196Fu, 0x0802u, 0x0356u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x196Fu:
            vm->cpu.ip = 0x196Fu;
            st = pr_vm_call_far(vm, 0x1974u, 0x0802u, 0x0425u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1974u:
            vm->cpu.ip = 0x1974u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x1978u; break;
        case 0x1978u:
            vm->cpu.ip = 0x1978u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1979u; break;
        case 0x1979u:
            vm->cpu.ip = 0x1979u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x197Au; break;
        case 0x197Au:
            vm->cpu.ip = 0x197Au;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x197Du; break;
        case 0x197Du:
            vm->cpu.ip = 0x197Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x197Eu; break;
        case 0x197Eu:
            vm->cpu.ip = 0x197Eu;
            st = pr_vm_call_far(vm, 0x1983u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1983u:
            vm->cpu.ip = 0x1983u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCEEu));
            pc = 0x1987u; break;
        case 0x1987u:
            vm->cpu.ip = 0x1987u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1988u; break;
        case 0x1988u:
            vm->cpu.ip = 0x1988u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1989u; break;
        case 0x1989u:
            vm->cpu.ip = 0x1989u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x198Cu; break;
        case 0x198Cu:
            vm->cpu.ip = 0x198Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x198Du; break;
        case 0x198Du:
            vm->cpu.ip = 0x198Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x198Eu; break;
        case 0x198Eu:
            vm->cpu.ip = 0x198Eu;
            st = pr_vm_call_far(vm, 0x1993u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1993u:
            vm->cpu.ip = 0x1993u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x1997u; break;
        case 0x1997u:
            vm->cpu.ip = 0x1997u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1998u; break;
        case 0x1998u:
            vm->cpu.ip = 0x1998u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1999u; break;
        case 0x1999u:
            vm->cpu.ip = 0x1999u;
            st = pr_vm_call_far(vm, 0x199Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x199Eu:
            vm->cpu.ip = 0x199Eu;
            vm->cpu.di = (uint16_t)(0x15E9u);
            pc = 0x19A1u; break;
        case 0x19A1u:
            vm->cpu.ip = 0x19A1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19A2u; break;
        case 0x19A2u:
            vm->cpu.ip = 0x19A2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19A3u; break;
        case 0x19A3u:
            vm->cpu.ip = 0x19A3u;
            st = pr_vm_call_far(vm, 0x19A8u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19A8u:
            vm->cpu.ip = 0x19A8u;
            st = pr_vm_call_far(vm, 0x19ADu, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19ADu:
            vm->cpu.ip = 0x19ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x19AFu; break;
        case 0x19AFu:
            vm->cpu.ip = 0x19AFu;
            pc = pr_cc_e(&vm->cpu) ? 0x19EAu : 0x19B1u; break;
        case 0x19B1u:
            vm->cpu.ip = 0x19B1u;
            vm->cpu.ax = (uint16_t)(0x011Du);
            pc = 0x19B4u; break;
        case 0x19B4u:
            vm->cpu.ip = 0x19B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19B5u; break;
        case 0x19B5u:
            vm->cpu.ip = 0x19B5u;
            st = pr_vm_call_far(vm, 0x19BAu, 0x0AF8u, 0x023Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19BAu:
            vm->cpu.ip = 0x19BAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u), (uint16_t)(vm->cpu.ax));
            pc = 0x19BEu; break;
        case 0x19BEu:
            vm->cpu.ip = 0x19BEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u), (uint16_t)(vm->cpu.dx));
            pc = 0x19C2u; break;
        case 0x19C2u:
            vm->cpu.ip = 0x19C2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x19C6u; break;
        case 0x19C6u:
            vm->cpu.ip = 0x19C6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x19C7u; break;
        case 0x19C7u:
            vm->cpu.ip = 0x19C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x19C8u; break;
        case 0x19C8u:
            vm->cpu.ip = 0x19C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u)));
            pc = 0x19CCu; break;
        case 0x19CCu:
            vm->cpu.ip = 0x19CCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x19D0u; break;
        case 0x19D0u:
            vm->cpu.ip = 0x19D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x19D2u; break;
        case 0x19D2u:
            vm->cpu.ip = 0x19D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19D3u; break;
        case 0x19D3u:
            vm->cpu.ip = 0x19D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x19D5u; break;
        case 0x19D5u:
            vm->cpu.ip = 0x19D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x19D6u; break;
        case 0x19D6u:
            vm->cpu.ip = 0x19D6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19D7u; break;
        case 0x19D7u:
            vm->cpu.ip = 0x19D7u;
            st = pr_vm_call_near(vm, 0x19DAu, 0x0AECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19DAu:
            vm->cpu.ip = 0x19DAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u)));
            pc = 0x19DEu; break;
        case 0x19DEu:
            vm->cpu.ip = 0x19DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x19E2u; break;
        case 0x19E2u:
            vm->cpu.ip = 0x19E2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19E3u; break;
        case 0x19E3u:
            vm->cpu.ip = 0x19E3u;
            st = pr_vm_call_near(vm, 0x19E6u, 0x1446u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19E6u:
            vm->cpu.ip = 0x19E6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x19E7u; break;
        case 0x19E7u:
            vm->cpu.ip = 0x19E7u;
            st = pr_vm_call_near(vm, 0x19EAu, 0x02AEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x19EAu:
            vm->cpu.ip = 0x19EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x19EEu; break;
        case 0x19EEu:
            vm->cpu.ip = 0x19EEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDEEu)));
            pc = 0x19F2u; break;
        case 0x19F2u:
            vm->cpu.ip = 0x19F2u;
            pc = pr_cc_e(&vm->cpu) ? 0x19F7u : 0x19F4u; break;
        case 0x19F4u:
            vm->cpu.ip = 0x19F4u;
            pc = 0x1937u; break;
        case 0x19F7u:
            vm->cpu.ip = 0x19F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x19FAu; break;
        case 0x19FAu:
            vm->cpu.ip = 0x19FAu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x19FEu; break;
        case 0x19FEu:
            vm->cpu.ip = 0x19FEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u), (uint16_t)(vm->cpu.ax));
            pc = 0x1A02u; break;
        case 0x1A02u:
            vm->cpu.ip = 0x1A02u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u), (uint16_t)(vm->cpu.dx));
            pc = 0x1A06u; break;
        case 0x1A06u:
            vm->cpu.ip = 0x1A06u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x1A0Au; break;
        case 0x1A0Au:
            vm->cpu.ip = 0x1A0Au;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u))));
            pc = 0x1A0Eu; break;
        case 0x1A0Eu:
            vm->cpu.ip = 0x1A0Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A13u : 0x1A10u; break;
        case 0x1A10u:
            vm->cpu.ip = 0x1A10u;
            pc = 0x1B7Eu; break;
        case 0x1A13u:
            vm->cpu.ip = 0x1A13u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFAEDu));
            pc = 0x1A17u; break;
        case 0x1A17u:
            vm->cpu.ip = 0x1A17u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A18u; break;
        case 0x1A18u:
            vm->cpu.ip = 0x1A18u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A19u; break;
        case 0x1A19u:
            vm->cpu.ip = 0x1A19u;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x1A1Cu; break;
        case 0x1A1Cu:
            vm->cpu.ip = 0x1A1Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1A1Du; break;
        case 0x1A1Du:
            vm->cpu.ip = 0x1A1Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A1Eu; break;
        case 0x1A1Eu:
            vm->cpu.ip = 0x1A1Eu;
            st = pr_vm_call_far(vm, 0x1A23u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A23u:
            vm->cpu.ip = 0x1A23u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBEDu));
            pc = 0x1A27u; break;
        case 0x1A27u:
            vm->cpu.ip = 0x1A27u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A28u; break;
        case 0x1A28u:
            vm->cpu.ip = 0x1A28u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A29u; break;
        case 0x1A29u:
            vm->cpu.ip = 0x1A29u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCEDu));
            pc = 0x1A2Du; break;
        case 0x1A2Du:
            vm->cpu.ip = 0x1A2Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A2Eu; break;
        case 0x1A2Eu:
            vm->cpu.ip = 0x1A2Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A2Fu; break;
        case 0x1A2Fu:
            vm->cpu.ip = 0x1A2Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x1A33u; break;
        case 0x1A33u:
            vm->cpu.ip = 0x1A33u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1A34u; break;
        case 0x1A34u:
            vm->cpu.ip = 0x1A34u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A35u; break;
        case 0x1A35u:
            vm->cpu.ip = 0x1A35u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDEDu));
            pc = 0x1A39u; break;
        case 0x1A39u:
            vm->cpu.ip = 0x1A39u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A3Au; break;
        case 0x1A3Au:
            vm->cpu.ip = 0x1A3Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A3Bu; break;
        case 0x1A3Bu:
            vm->cpu.ip = 0x1A3Bu;
            vm->cpu.di = (uint16_t)(0x15E7u);
            pc = 0x1A3Eu; break;
        case 0x1A3Eu:
            vm->cpu.ip = 0x1A3Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A3Fu; break;
        case 0x1A3Fu:
            vm->cpu.ip = 0x1A3Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A40u; break;
        case 0x1A40u:
            vm->cpu.ip = 0x1A40u;
            st = pr_vm_call_far(vm, 0x1A45u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A45u:
            vm->cpu.ip = 0x1A45u;
            st = pr_vm_call_far(vm, 0x1A4Au, 0x0802u, 0x0356u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A4Au:
            vm->cpu.ip = 0x1A4Au;
            st = pr_vm_call_far(vm, 0x1A4Fu, 0x0802u, 0x0425u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A4Fu:
            vm->cpu.ip = 0x1A4Fu;
            st = pr_vm_call_far(vm, 0x1A54u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A54u:
            vm->cpu.ip = 0x1A54u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x1A58u; break;
        case 0x1A58u:
            vm->cpu.ip = 0x1A58u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A59u; break;
        case 0x1A59u:
            vm->cpu.ip = 0x1A59u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A5Au; break;
        case 0x1A5Au:
            vm->cpu.ip = 0x1A5Au;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1A5Du; break;
        case 0x1A5Du:
            vm->cpu.ip = 0x1A5Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1A5Eu; break;
        case 0x1A5Eu:
            vm->cpu.ip = 0x1A5Eu;
            st = pr_vm_call_far(vm, 0x1A63u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A63u:
            vm->cpu.ip = 0x1A63u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCEFu));
            pc = 0x1A67u; break;
        case 0x1A67u:
            vm->cpu.ip = 0x1A67u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A68u; break;
        case 0x1A68u:
            vm->cpu.ip = 0x1A68u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A69u; break;
        case 0x1A69u:
            vm->cpu.ip = 0x1A69u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x1A6Du; break;
        case 0x1A6Du:
            vm->cpu.ip = 0x1A6Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A6Eu; break;
        case 0x1A6Eu:
            vm->cpu.ip = 0x1A6Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A6Fu; break;
        case 0x1A6Fu:
            vm->cpu.ip = 0x1A6Fu;
            st = pr_vm_call_far(vm, 0x1A74u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A74u:
            vm->cpu.ip = 0x1A74u;
            vm->cpu.di = (uint16_t)(0x15EEu);
            pc = 0x1A77u; break;
        case 0x1A77u:
            vm->cpu.ip = 0x1A77u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1A78u; break;
        case 0x1A78u:
            vm->cpu.ip = 0x1A78u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A79u; break;
        case 0x1A79u:
            vm->cpu.ip = 0x1A79u;
            st = pr_vm_call_far(vm, 0x1A7Eu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A7Eu:
            vm->cpu.ip = 0x1A7Eu;
            st = pr_vm_call_far(vm, 0x1A83u, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1A83u:
            vm->cpu.ip = 0x1A83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1A85u; break;
        case 0x1A85u:
            vm->cpu.ip = 0x1A85u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1A8Au : 0x1A87u; break;
        case 0x1A87u:
            vm->cpu.ip = 0x1A87u;
            pc = 0x1B65u; break;
        case 0x1A8Au:
            vm->cpu.ip = 0x1A8Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1A8Eu; break;
        case 0x1A8Eu:
            vm->cpu.ip = 0x1A8Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A8Fu; break;
        case 0x1A8Fu:
            vm->cpu.ip = 0x1A8Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A90u; break;
        case 0x1A90u:
            vm->cpu.ip = 0x1A90u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBEFu));
            pc = 0x1A94u; break;
        case 0x1A94u:
            vm->cpu.ip = 0x1A94u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A95u; break;
        case 0x1A95u:
            vm->cpu.ip = 0x1A95u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A96u; break;
        case 0x1A96u:
            vm->cpu.ip = 0x1A96u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x1A9Au; break;
        case 0x1A9Au:
            vm->cpu.ip = 0x1A9Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1A9Bu; break;
        case 0x1A9Bu:
            vm->cpu.ip = 0x1A9Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1A9Cu; break;
        case 0x1A9Cu:
            vm->cpu.ip = 0x1A9Cu;
            st = pr_vm_call_far(vm, 0x1AA1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AA1u:
            vm->cpu.ip = 0x1AA1u;
            vm->cpu.di = (uint16_t)(0x15EEu);
            pc = 0x1AA4u; break;
        case 0x1AA4u:
            vm->cpu.ip = 0x1AA4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AA5u; break;
        case 0x1AA5u:
            vm->cpu.ip = 0x1AA5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AA6u; break;
        case 0x1AA6u:
            vm->cpu.ip = 0x1AA6u;
            st = pr_vm_call_far(vm, 0x1AABu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AABu:
            vm->cpu.ip = 0x1AABu;
            st = pr_vm_call_far(vm, 0x1AB0u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AB0u:
            vm->cpu.ip = 0x1AB0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1AB4u; break;
        case 0x1AB4u:
            vm->cpu.ip = 0x1AB4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AB5u; break;
        case 0x1AB5u:
            vm->cpu.ip = 0x1AB5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AB6u; break;
        case 0x1AB6u:
            vm->cpu.ip = 0x1AB6u;
            st = pr_vm_call_far(vm, 0x1ABBu, 0x0AF8u, 0x161Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ABBu:
            vm->cpu.ip = 0x1ABBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBEFu));
            pc = 0x1ABFu; break;
        case 0x1ABFu:
            vm->cpu.ip = 0x1ABFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AC0u; break;
        case 0x1AC0u:
            vm->cpu.ip = 0x1AC0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AC1u; break;
        case 0x1AC1u:
            vm->cpu.ip = 0x1AC1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x1AC5u; break;
        case 0x1AC5u:
            vm->cpu.ip = 0x1AC5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AC6u; break;
        case 0x1AC6u:
            vm->cpu.ip = 0x1AC6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AC7u; break;
        case 0x1AC7u:
            vm->cpu.ip = 0x1AC7u;
            st = pr_vm_call_far(vm, 0x1ACCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ACCu:
            vm->cpu.ip = 0x1ACCu;
            vm->cpu.di = (uint16_t)(0x15F3u);
            pc = 0x1ACFu; break;
        case 0x1ACFu:
            vm->cpu.ip = 0x1ACFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AD0u; break;
        case 0x1AD0u:
            vm->cpu.ip = 0x1AD0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AD1u; break;
        case 0x1AD1u:
            vm->cpu.ip = 0x1AD1u;
            st = pr_vm_call_far(vm, 0x1AD6u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AD6u:
            vm->cpu.ip = 0x1AD6u;
            st = pr_vm_call_far(vm, 0x1ADBu, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1ADBu:
            vm->cpu.ip = 0x1ADBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1ADDu; break;
        case 0x1ADDu:
            vm->cpu.ip = 0x1ADDu;
            pc = pr_cc_e(&vm->cpu) ? 0x1B10u : 0x1ADFu; break;
        case 0x1ADFu:
            vm->cpu.ip = 0x1ADFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1AE3u; break;
        case 0x1AE3u:
            vm->cpu.ip = 0x1AE3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AE4u; break;
        case 0x1AE4u:
            vm->cpu.ip = 0x1AE4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AE5u; break;
        case 0x1AE5u:
            vm->cpu.ip = 0x1AE5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFAEFu));
            pc = 0x1AE9u; break;
        case 0x1AE9u:
            vm->cpu.ip = 0x1AE9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AEAu; break;
        case 0x1AEAu:
            vm->cpu.ip = 0x1AEAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AEBu; break;
        case 0x1AEBu:
            vm->cpu.ip = 0x1AEBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x1AEFu; break;
        case 0x1AEFu:
            vm->cpu.ip = 0x1AEFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1AF0u; break;
        case 0x1AF0u:
            vm->cpu.ip = 0x1AF0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AF1u; break;
        case 0x1AF1u:
            vm->cpu.ip = 0x1AF1u;
            st = pr_vm_call_far(vm, 0x1AF6u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1AF6u:
            vm->cpu.ip = 0x1AF6u;
            vm->cpu.di = (uint16_t)(0x15F3u);
            pc = 0x1AF9u; break;
        case 0x1AF9u:
            vm->cpu.ip = 0x1AF9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1AFAu; break;
        case 0x1AFAu:
            vm->cpu.ip = 0x1AFAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1AFBu; break;
        case 0x1AFBu:
            vm->cpu.ip = 0x1AFBu;
            st = pr_vm_call_far(vm, 0x1B00u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B00u:
            vm->cpu.ip = 0x1B00u;
            st = pr_vm_call_far(vm, 0x1B05u, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B05u:
            vm->cpu.ip = 0x1B05u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1B09u; break;
        case 0x1B09u:
            vm->cpu.ip = 0x1B09u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B0Au; break;
        case 0x1B0Au:
            vm->cpu.ip = 0x1B0Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B0Bu; break;
        case 0x1B0Bu:
            vm->cpu.ip = 0x1B0Bu;
            st = pr_vm_call_far(vm, 0x1B10u, 0x0AF8u, 0x161Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B10u:
            vm->cpu.ip = 0x1B10u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFBEFu));
            pc = 0x1B14u; break;
        case 0x1B14u:
            vm->cpu.ip = 0x1B14u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B15u; break;
        case 0x1B15u:
            vm->cpu.ip = 0x1B15u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B16u; break;
        case 0x1B16u:
            vm->cpu.ip = 0x1B16u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x1B1Au; break;
        case 0x1B1Au:
            vm->cpu.ip = 0x1B1Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B1Bu; break;
        case 0x1B1Bu:
            vm->cpu.ip = 0x1B1Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B1Cu; break;
        case 0x1B1Cu:
            vm->cpu.ip = 0x1B1Cu;
            st = pr_vm_call_far(vm, 0x1B21u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B21u:
            vm->cpu.ip = 0x1B21u;
            vm->cpu.di = (uint16_t)(0x15F8u);
            pc = 0x1B24u; break;
        case 0x1B24u:
            vm->cpu.ip = 0x1B24u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B25u; break;
        case 0x1B25u:
            vm->cpu.ip = 0x1B25u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B26u; break;
        case 0x1B26u:
            vm->cpu.ip = 0x1B26u;
            st = pr_vm_call_far(vm, 0x1B2Bu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B2Bu:
            vm->cpu.ip = 0x1B2Bu;
            st = pr_vm_call_far(vm, 0x1B30u, 0x0802u, 0x02EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B30u:
            vm->cpu.ip = 0x1B30u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1B32u; break;
        case 0x1B32u:
            vm->cpu.ip = 0x1B32u;
            pc = pr_cc_e(&vm->cpu) ? 0x1B65u : 0x1B34u; break;
        case 0x1B34u:
            vm->cpu.ip = 0x1B34u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1B38u; break;
        case 0x1B38u:
            vm->cpu.ip = 0x1B38u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B39u; break;
        case 0x1B39u:
            vm->cpu.ip = 0x1B39u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B3Au; break;
        case 0x1B3Au:
            vm->cpu.ip = 0x1B3Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFAEFu));
            pc = 0x1B3Eu; break;
        case 0x1B3Eu:
            vm->cpu.ip = 0x1B3Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B3Fu; break;
        case 0x1B3Fu:
            vm->cpu.ip = 0x1B3Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B40u; break;
        case 0x1B40u:
            vm->cpu.ip = 0x1B40u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE0Au));
            pc = 0x1B44u; break;
        case 0x1B44u:
            vm->cpu.ip = 0x1B44u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B45u; break;
        case 0x1B45u:
            vm->cpu.ip = 0x1B45u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B46u; break;
        case 0x1B46u:
            vm->cpu.ip = 0x1B46u;
            st = pr_vm_call_far(vm, 0x1B4Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B4Bu:
            vm->cpu.ip = 0x1B4Bu;
            vm->cpu.di = (uint16_t)(0x15F8u);
            pc = 0x1B4Eu; break;
        case 0x1B4Eu:
            vm->cpu.ip = 0x1B4Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B4Fu; break;
        case 0x1B4Fu:
            vm->cpu.ip = 0x1B4Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B50u; break;
        case 0x1B50u:
            vm->cpu.ip = 0x1B50u;
            st = pr_vm_call_far(vm, 0x1B55u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B55u:
            vm->cpu.ip = 0x1B55u;
            st = pr_vm_call_far(vm, 0x1B5Au, 0x0AF8u, 0x13E2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B5Au:
            vm->cpu.ip = 0x1B5Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE38u));
            pc = 0x1B5Eu; break;
        case 0x1B5Eu:
            vm->cpu.ip = 0x1B5Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1B5Fu; break;
        case 0x1B5Fu:
            vm->cpu.ip = 0x1B5Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1B60u; break;
        case 0x1B60u:
            vm->cpu.ip = 0x1B60u;
            st = pr_vm_call_far(vm, 0x1B65u, 0x0AF8u, 0x161Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B65u:
            vm->cpu.ip = 0x1B65u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u)));
            pc = 0x1B69u; break;
        case 0x1B69u:
            vm->cpu.ip = 0x1B69u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1B6Eu; break;
        case 0x1B6Eu:
            vm->cpu.ip = 0x1B6Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1B73u; break;
        case 0x1B73u:
            vm->cpu.ip = 0x1B73u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE33u), (uint16_t)(vm->cpu.ax));
            pc = 0x1B77u; break;
        case 0x1B77u:
            vm->cpu.ip = 0x1B77u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE35u), (uint16_t)(vm->cpu.dx));
            pc = 0x1B7Bu; break;
        case 0x1B7Bu:
            vm->cpu.ip = 0x1B7Bu;
            pc = 0x1A06u; break;
        case 0x1B7Eu:
            vm->cpu.ip = 0x1B7Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1B81u; break;
        case 0x1B81u:
            vm->cpu.ip = 0x1B81u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1B85u; break;
        case 0x1B85u:
            vm->cpu.ip = 0x1B85u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x1B88u; break;
        case 0x1B88u:
            vm->cpu.ip = 0x1B88u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x1B8Cu; break;
        case 0x1B8Cu:
            vm->cpu.ip = 0x1B8Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1B8Fu; break;
        case 0x1B8Fu:
            vm->cpu.ip = 0x1B8Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u))));
            pc = 0x1B93u; break;
        case 0x1B93u:
            vm->cpu.ip = 0x1B93u;
            pc = pr_cc_e(&vm->cpu) ? 0x1BB3u : 0x1B95u; break;
        case 0x1B95u:
            vm->cpu.ip = 0x1B95u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1B97u; break;
        case 0x1B97u:
            vm->cpu.ip = 0x1B97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1B98u; break;
        case 0x1B98u:
            vm->cpu.ip = 0x1B98u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1B99u; break;
        case 0x1B99u:
            vm->cpu.ip = 0x1B99u;
            st = pr_vm_call_near(vm, 0x1B9Cu, 0x0482u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1B9Cu:
            vm->cpu.ip = 0x1B9Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1BA0u; break;
        case 0x1BA0u:
            vm->cpu.ip = 0x1BA0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1BA5u; break;
        case 0x1BA5u:
            vm->cpu.ip = 0x1BA5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1BAAu; break;
        case 0x1BAAu:
            vm->cpu.ip = 0x1BAAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x1BADu; break;
        case 0x1BADu:
            vm->cpu.ip = 0x1BADu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x1BB1u; break;
        case 0x1BB1u:
            vm->cpu.ip = 0x1BB1u;
            pc = 0x1B8Cu; break;
        case 0x1BB3u:
            vm->cpu.ip = 0x1BB3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1BB6u; break;
        case 0x1BB6u:
            vm->cpu.ip = 0x1BB6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1BBAu; break;
        case 0x1BBAu:
            vm->cpu.ip = 0x1BBAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x1BBDu; break;
        case 0x1BBDu:
            vm->cpu.ip = 0x1BBDu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x1BC1u; break;
        case 0x1BC1u:
            vm->cpu.ip = 0x1BC1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1BC5u; break;
        case 0x1BC5u:
            vm->cpu.ip = 0x1BC5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0624u))));
            pc = 0x1BCAu; break;
        case 0x1BCAu:
            vm->cpu.ip = 0x1BCAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5376u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1BCDu; break;
        case 0x1BCDu:
            vm->cpu.ip = 0x1BCDu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x1BD2u; break;
        case 0x1BD2u:
            vm->cpu.ip = 0x1BD2u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1BE3u : 0x1BD4u; break;
        case 0x1BD4u:
            vm->cpu.ip = 0x1BD4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1BD8u; break;
        case 0x1BD8u:
            vm->cpu.ip = 0x1BD8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x018Au))));
            pc = 0x1BDDu; break;
        case 0x1BDDu:
            vm->cpu.ip = 0x1BDDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BDEu; break;
        case 0x1BDEu:
            vm->cpu.ip = 0x1BDEu;
            st = pr_vm_call_far(vm, 0x1BE3u, 0x03D5u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BE3u:
            vm->cpu.ip = 0x1BE3u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1BE8u; break;
        case 0x1BE8u:
            vm->cpu.ip = 0x1BE8u;
            pc = pr_cc_be(&vm->cpu) ? 0x1C08u : 0x1BEAu; break;
        case 0x1BEAu:
            vm->cpu.ip = 0x1BEAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDEAu));
            pc = 0x1BEEu; break;
        case 0x1BEEu:
            vm->cpu.ip = 0x1BEEu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1BEFu; break;
        case 0x1BEFu:
            vm->cpu.ip = 0x1BEFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BF0u; break;
        case 0x1BF0u:
            vm->cpu.ip = 0x1BF0u;
            vm->cpu.di = (uint16_t)(0x15FDu);
            pc = 0x1BF3u; break;
        case 0x1BF3u:
            vm->cpu.ip = 0x1BF3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1BF4u; break;
        case 0x1BF4u:
            vm->cpu.ip = 0x1BF4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1BF5u; break;
        case 0x1BF5u:
            vm->cpu.ip = 0x1BF5u;
            st = pr_vm_call_far(vm, 0x1BFAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1BFAu:
            vm->cpu.ip = 0x1BFAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1BFCu; break;
        case 0x1BFCu:
            vm->cpu.ip = 0x1BFCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1BFDu; break;
        case 0x1BFDu:
            vm->cpu.ip = 0x1BFDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x1BFFu; break;
        case 0x1BFFu:
            vm->cpu.ip = 0x1BFFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C00u; break;
        case 0x1C00u:
            vm->cpu.ip = 0x1C00u;
            st = pr_vm_call_far(vm, 0x1C05u, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C05u:
            vm->cpu.ip = 0x1C05u;
            pc = 0x1CA3u; break;
        case 0x1C08u:
            vm->cpu.ip = 0x1C08u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u), (uint8_t)(0x01u));
            pc = 0x1C0Du; break;
        case 0x1C0Du:
            vm->cpu.ip = 0x1C0Du;
            pc = 0x1C13u; break;
        case 0x1C0Fu:
            vm->cpu.ip = 0x1C0Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE37u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1C13u; break;
        case 0x1C13u:
            vm->cpu.ip = 0x1C13u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1C17u; break;
        case 0x1C17u:
            vm->cpu.ip = 0x1C17u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C19u; break;
        case 0x1C19u:
            vm->cpu.ip = 0x1C19u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x4AF9u));
            pc = 0x1C1Cu; break;
        case 0x1C1Cu:
            vm->cpu.ip = 0x1C1Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1C1Eu; break;
        case 0x1C1Eu:
            vm->cpu.ip = 0x1C1Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1C22u; break;
        case 0x1C22u:
            vm->cpu.ip = 0x1C22u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1C24u; break;
        case 0x1C24u:
            vm->cpu.ip = 0x1C24u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x6E00u)));
            pc = 0x1C29u; break;
        case 0x1C29u:
            vm->cpu.ip = 0x1C29u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1C2Du; break;
        case 0x1C2Du:
            vm->cpu.ip = 0x1C2Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C2Fu; break;
        case 0x1C2Fu:
            vm->cpu.ip = 0x1C2Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C31u; break;
        case 0x1C31u:
            vm->cpu.ip = 0x1C31u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C33u; break;
        case 0x1C33u:
            vm->cpu.ip = 0x1C33u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C35u; break;
        case 0x1C35u:
            vm->cpu.ip = 0x1C35u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AAEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1C39u; break;
        case 0x1C39u:
            vm->cpu.ip = 0x1C39u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1C3Du; break;
        case 0x1C3Du:
            vm->cpu.ip = 0x1C3Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C3Fu; break;
        case 0x1C3Fu:
            vm->cpu.ip = 0x1C3Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x4AFCu));
            pc = 0x1C42u; break;
        case 0x1C42u:
            vm->cpu.ip = 0x1C42u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1C44u; break;
        case 0x1C44u:
            vm->cpu.ip = 0x1C44u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1C48u; break;
        case 0x1C48u:
            vm->cpu.ip = 0x1C48u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1C4Au; break;
        case 0x1C4Au:
            vm->cpu.ip = 0x1C4Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x6E00u)));
            pc = 0x1C4Fu; break;
        case 0x1C4Fu:
            vm->cpu.ip = 0x1C4Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1C53u; break;
        case 0x1C53u:
            vm->cpu.ip = 0x1C53u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C55u; break;
        case 0x1C55u:
            vm->cpu.ip = 0x1C55u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C57u; break;
        case 0x1C57u:
            vm->cpu.ip = 0x1C57u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C59u; break;
        case 0x1C59u:
            vm->cpu.ip = 0x1C59u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C5Bu; break;
        case 0x1C5Bu:
            vm->cpu.ip = 0x1C5Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AB0u), (uint16_t)(vm->cpu.dx));
            pc = 0x1C5Fu; break;
        case 0x1C5Fu:
            vm->cpu.ip = 0x1C5Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1C63u; break;
        case 0x1C63u:
            vm->cpu.ip = 0x1C63u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C65u; break;
        case 0x1C65u:
            vm->cpu.ip = 0x1C65u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C67u; break;
        case 0x1C67u:
            vm->cpu.ip = 0x1C67u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C69u; break;
        case 0x1C69u:
            vm->cpu.ip = 0x1C69u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C6Bu; break;
        case 0x1C6Bu:
            vm->cpu.ip = 0x1C6Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6AAEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1C70u; break;
        case 0x1C70u:
            vm->cpu.ip = 0x1C70u;
            pc = pr_cc_l(&vm->cpu) ? 0x1C99u : 0x1C72u; break;
        case 0x1C72u:
            vm->cpu.ip = 0x1C72u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1C76u; break;
        case 0x1C76u:
            vm->cpu.ip = 0x1C76u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C78u; break;
        case 0x1C78u:
            vm->cpu.ip = 0x1C78u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C7Au; break;
        case 0x1C7Au:
            vm->cpu.ip = 0x1C7Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C7Cu; break;
        case 0x1C7Cu:
            vm->cpu.ip = 0x1C7Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C7Eu; break;
        case 0x1C7Eu:
            vm->cpu.ip = 0x1C7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AAEu))));
            pc = 0x1C82u; break;
        case 0x1C82u:
            vm->cpu.ip = 0x1C82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C83u; break;
        case 0x1C83u:
            vm->cpu.ip = 0x1C83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE37u))));
            pc = 0x1C87u; break;
        case 0x1C87u:
            vm->cpu.ip = 0x1C87u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1C89u; break;
        case 0x1C89u:
            vm->cpu.ip = 0x1C89u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1C8Bu; break;
        case 0x1C8Bu:
            vm->cpu.ip = 0x1C8Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C8Du; break;
        case 0x1C8Du:
            vm->cpu.ip = 0x1C8Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1C8Fu; break;
        case 0x1C8Fu:
            vm->cpu.ip = 0x1C8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AB0u))));
            pc = 0x1C93u; break;
        case 0x1C93u:
            vm->cpu.ip = 0x1C93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1C94u; break;
        case 0x1C94u:
            vm->cpu.ip = 0x1C94u;
            st = pr_vm_call_far(vm, 0x1C99u, 0x03D5u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1C99u:
            vm->cpu.ip = 0x1C99u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFE37u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x1C9Eu; break;
        case 0x1C9Eu:
            vm->cpu.ip = 0x1C9Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x1CA3u : 0x1CA0u; break;
        case 0x1CA0u:
            vm->cpu.ip = 0x1CA0u;
            pc = 0x1C0Fu; break;
        case 0x1CA3u:
            vm->cpu.ip = 0x1CA3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1CA7u; break;
        case 0x1CA7u:
            vm->cpu.ip = 0x1CA7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0344u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x1CADu; break;
        case 0x1CADu:
            vm->cpu.ip = 0x1CADu;
            pc = pr_cc_e(&vm->cpu) ? 0x1CB7u : 0x1CAFu; break;
        case 0x1CAFu:
            vm->cpu.ip = 0x1CAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1CB1u; break;
        case 0x1CB1u:
            vm->cpu.ip = 0x1CB1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1CB2u; break;
        case 0x1CB2u:
            vm->cpu.ip = 0x1CB2u;
            st = pr_vm_call_far(vm, 0x1CB7u, 0x0082u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CB7u:
            vm->cpu.ip = 0x1CB7u;
            st = pr_vm_call_far(vm, 0x1CBCu, 0x0899u, 0x0104u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CBCu:
            vm->cpu.ip = 0x1CBCu;
            st = pr_vm_call_far(vm, 0x1CC1u, 0x03C5u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1CC1u:
            vm->cpu.ip = 0x1CC1u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1CC3u; break;
        case 0x1CC3u:
            vm->cpu.ip = 0x1CC3u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1CC4u; break;
        case 0x1CC4u:
            vm->cpu.ip = 0x1CC4u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_1602(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_006f_1602(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
