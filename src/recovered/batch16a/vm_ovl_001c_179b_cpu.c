#include "poolrad/batch16a_vm.h"

/* OVL_001C_179B: canonical_seg=0x001C entry=0x179B reachable_end=0x18F8 (349 code B, 349 bound B) */
pr_vm_status pr_vm_body_ovl_001c_179b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x179Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x179Bu:
            vm->cpu.ip = 0x179Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x179Cu; break;
        case 0x179Cu:
            vm->cpu.ip = 0x179Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x179Eu; break;
        case 0x179Eu:
            vm->cpu.ip = 0x179Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x17A1u; break;
        case 0x17A1u:
            vm->cpu.ip = 0x17A1u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49EDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x17A5u; break;
        case 0x17A5u:
            vm->cpu.ip = 0x17A5u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17AAu; break;
        case 0x17AAu:
            vm->cpu.ip = 0x17AAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x17F7u : 0x17ACu; break;
        case 0x17ACu:
            vm->cpu.ip = 0x17ACu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17B1u; break;
        case 0x17B1u:
            vm->cpu.ip = 0x17B1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x17F7u : 0x17B3u; break;
        case 0x17B3u:
            vm->cpu.ip = 0x17B3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x17B7u; break;
        case 0x17B7u:
            vm->cpu.ip = 0x17B7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x06D8u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0001u); }
            pc = 0x17BDu; break;
        case 0x17BDu:
            vm->cpu.ip = 0x17BDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x17D1u : 0x17BFu; break;
        case 0x17BFu:
            vm->cpu.ip = 0x17BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x17C3u; break;
        case 0x17C3u:
            vm->cpu.ip = 0x17C3u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x17C5u; break;
        case 0x17C5u:
            vm->cpu.ip = 0x17C5u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x06D8u), (uint16_t)(vm->cpu.ax));
            pc = 0x17CAu; break;
        case 0x17CAu:
            vm->cpu.ip = 0x17CAu;
            st = pr_vm_call_far(vm, 0x17CFu, 0x0028u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17CFu:
            vm->cpu.ip = 0x17CFu;
            pc = 0x17F4u; break;
        case 0x17D1u:
            vm->cpu.ip = 0x17D1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x17D5u; break;
        case 0x17D5u:
            vm->cpu.ip = 0x17D5u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x05C4u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0001u); }
            pc = 0x17DBu; break;
        case 0x17DBu:
            vm->cpu.ip = 0x17DBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x17EFu : 0x17DDu; break;
        case 0x17DDu:
            vm->cpu.ip = 0x17DDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x17E1u; break;
        case 0x17E1u:
            vm->cpu.ip = 0x17E1u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x17E3u; break;
        case 0x17E3u:
            vm->cpu.ip = 0x17E3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05C4u), (uint16_t)(vm->cpu.ax));
            pc = 0x17E8u; break;
        case 0x17E8u:
            vm->cpu.ip = 0x17E8u;
            st = pr_vm_call_far(vm, 0x17EDu, 0x0022u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17EDu:
            vm->cpu.ip = 0x17EDu;
            pc = 0x17F4u; break;
        case 0x17EFu:
            vm->cpu.ip = 0x17EFu;
            st = pr_vm_call_far(vm, 0x17F4u, 0x0025u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17F4u:
            vm->cpu.ip = 0x17F4u;
            pc = 0x18B1u; break;
        case 0x17F7u:
            vm->cpu.ip = 0x17F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AADu))));
            pc = 0x17FAu; break;
        case 0x17FAu:
            vm->cpu.ip = 0x17FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17FBu; break;
        case 0x17FBu:
            vm->cpu.ip = 0x17FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAEu))));
            pc = 0x17FEu; break;
        case 0x17FEu:
            vm->cpu.ip = 0x17FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17FFu; break;
        case 0x17FFu:
            vm->cpu.ip = 0x17FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6AAFu))));
            pc = 0x1802u; break;
        case 0x1802u:
            vm->cpu.ip = 0x1802u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1803u; break;
        case 0x1803u:
            vm->cpu.ip = 0x1803u;
            st = pr_vm_call_far(vm, 0x1808u, 0x002Bu, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1808u:
            vm->cpu.ip = 0x1808u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x180Au; break;
        case 0x180Au:
            vm->cpu.ip = 0x180Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x180Du; break;
        case 0x180Du:
            vm->cpu.ip = 0x180Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1810u; break;
        case 0x1810u:
            vm->cpu.ip = 0x1810u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1814u; break;
        case 0x1814u:
            vm->cpu.ip = 0x1814u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u)));
            pc = 0x1819u; break;
        case 0x1819u:
            vm->cpu.ip = 0x1819u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1827u : 0x181Bu; break;
        case 0x181Bu:
            vm->cpu.ip = 0x181Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x181Eu; break;
        case 0x181Eu:
            vm->cpu.ip = 0x181Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x1822u; break;
        case 0x1822u:
            vm->cpu.ip = 0x1822u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u), (uint16_t)(vm->cpu.ax));
            pc = 0x1827u; break;
        case 0x1827u:
            vm->cpu.ip = 0x1827u;
            st = pr_vm_call_far(vm, 0x182Cu, 0x0035u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x182Cu:
            vm->cpu.ip = 0x182Cu;
            st = pr_vm_call_far(vm, 0x1831u, 0x0025u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1831u:
            vm->cpu.ip = 0x1831u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x1835u; break;
        case 0x1835u:
            vm->cpu.ip = 0x1835u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x183Bu; break;
        case 0x183Bu:
            vm->cpu.ip = 0x183Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x18A5u : 0x183Du; break;
        case 0x183Du:
            vm->cpu.ip = 0x183Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x1840u; break;
        case 0x1840u:
            vm->cpu.ip = 0x1840u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1841u; break;
        case 0x1841u:
            vm->cpu.ip = 0x1841u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1842u; break;
        case 0x1842u:
            vm->cpu.ip = 0x1842u;
            vm->cpu.di = (uint16_t)(0x178Fu);
            pc = 0x1845u; break;
        case 0x1845u:
            vm->cpu.ip = 0x1845u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1846u; break;
        case 0x1846u:
            vm->cpu.ip = 0x1846u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1847u; break;
        case 0x1847u:
            vm->cpu.ip = 0x1847u;
            st = pr_vm_call_far(vm, 0x184Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x184Cu:
            vm->cpu.ip = 0x184Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x184Eu; break;
        case 0x184Eu:
            vm->cpu.ip = 0x184Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x184Fu; break;
        case 0x184Fu:
            vm->cpu.ip = 0x184Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x28u));
            pc = 0x1851u; break;
        case 0x1851u:
            vm->cpu.ip = 0x1851u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1852u; break;
        case 0x1852u:
            vm->cpu.ip = 0x1852u;
            st = pr_vm_call_far(vm, 0x1857u, 0x03E9u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1857u:
            vm->cpu.ip = 0x1857u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x185Au; break;
        case 0x185Au:
            vm->cpu.ip = 0x185Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x185Bu; break;
        case 0x185Bu:
            vm->cpu.ip = 0x185Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x185Cu; break;
        case 0x185Cu:
            vm->cpu.ip = 0x185Cu;
            vm->cpu.di = (uint16_t)(0x1796u);
            pc = 0x185Fu; break;
        case 0x185Fu:
            vm->cpu.ip = 0x185Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1860u; break;
        case 0x1860u:
            vm->cpu.ip = 0x1860u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1861u; break;
        case 0x1861u:
            vm->cpu.ip = 0x1861u;
            st = pr_vm_call_far(vm, 0x1866u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1866u:
            vm->cpu.ip = 0x1866u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1868u; break;
        case 0x1868u:
            vm->cpu.ip = 0x1868u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1869u; break;
        case 0x1869u:
            vm->cpu.ip = 0x1869u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x186Bu; break;
        case 0x186Bu:
            vm->cpu.ip = 0x186Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x186Cu; break;
        case 0x186Cu:
            vm->cpu.ip = 0x186Cu;
            st = pr_vm_call_far(vm, 0x1871u, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1871u:
            vm->cpu.ip = 0x1871u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x1874u; break;
        case 0x1874u:
            vm->cpu.ip = 0x1874u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1875u; break;
        case 0x1875u:
            vm->cpu.ip = 0x1875u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1876u; break;
        case 0x1876u:
            vm->cpu.ip = 0x1876u;
            vm->cpu.di = (uint16_t)(0x1796u);
            pc = 0x1879u; break;
        case 0x1879u:
            vm->cpu.ip = 0x1879u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x187Au; break;
        case 0x187Au:
            vm->cpu.ip = 0x187Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x187Bu; break;
        case 0x187Bu:
            vm->cpu.ip = 0x187Bu;
            st = pr_vm_call_far(vm, 0x1880u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1880u:
            vm->cpu.ip = 0x1880u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1882u; break;
        case 0x1882u:
            vm->cpu.ip = 0x1882u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1883u; break;
        case 0x1883u:
            vm->cpu.ip = 0x1883u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1885u; break;
        case 0x1885u:
            vm->cpu.ip = 0x1885u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1886u; break;
        case 0x1886u:
            vm->cpu.ip = 0x1886u;
            st = pr_vm_call_far(vm, 0x188Bu, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x188Bu:
            vm->cpu.ip = 0x188Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x188Eu; break;
        case 0x188Eu:
            vm->cpu.ip = 0x188Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x188Fu; break;
        case 0x188Fu:
            vm->cpu.ip = 0x188Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1890u; break;
        case 0x1890u:
            vm->cpu.ip = 0x1890u;
            vm->cpu.di = (uint16_t)(0x1796u);
            pc = 0x1893u; break;
        case 0x1893u:
            vm->cpu.ip = 0x1893u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1894u; break;
        case 0x1894u:
            vm->cpu.ip = 0x1894u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1895u; break;
        case 0x1895u:
            vm->cpu.ip = 0x1895u;
            st = pr_vm_call_far(vm, 0x189Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x189Au:
            vm->cpu.ip = 0x189Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x189Cu; break;
        case 0x189Cu:
            vm->cpu.ip = 0x189Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x189Du; break;
        case 0x189Du:
            vm->cpu.ip = 0x189Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x189Fu; break;
        case 0x189Fu:
            vm->cpu.ip = 0x189Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18A0u; break;
        case 0x18A0u:
            vm->cpu.ip = 0x18A0u;
            st = pr_vm_call_far(vm, 0x18A5u, 0x03E9u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18A5u:
            vm->cpu.ip = 0x18A5u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x18AAu; break;
        case 0x18AAu:
            vm->cpu.ip = 0x18AAu;
            pc = pr_cc_e(&vm->cpu) ? 0x18B1u : 0x18ACu; break;
        case 0x18ACu:
            vm->cpu.ip = 0x18ACu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84D4u), (uint8_t)(0x00u));
            pc = 0x18B1u; break;
        case 0x18B1u:
            vm->cpu.ip = 0x18B1u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x18B6u; break;
        case 0x18B6u:
            vm->cpu.ip = 0x18B6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x18BFu : 0x18B8u; break;
        case 0x18B8u:
            vm->cpu.ip = 0x18B8u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x04u));
            pc = 0x18BDu; break;
        case 0x18BDu:
            vm->cpu.ip = 0x18BDu;
            pc = 0x18C4u; break;
        case 0x18BFu:
            vm->cpu.ip = 0x18BFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x03u));
            pc = 0x18C4u; break;
        case 0x18C4u:
            vm->cpu.ip = 0x18C4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x18C8u; break;
        case 0x18C8u:
            vm->cpu.ip = 0x18C8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u)));
            pc = 0x18CDu; break;
        case 0x18CDu:
            vm->cpu.ip = 0x18CDu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x18D0u; break;
        case 0x18D0u:
            vm->cpu.ip = 0x18D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x18D4u; break;
        case 0x18D4u:
            vm->cpu.ip = 0x18D4u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0594u), (uint16_t)(vm->cpu.ax));
            pc = 0x18D9u; break;
        case 0x18D9u:
            vm->cpu.ip = 0x18D9u;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x18DCu; break;
        case 0x18DCu:
            vm->cpu.ip = 0x18DCu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x18DDu; break;
        case 0x18DDu:
            vm->cpu.ip = 0x18DDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18DEu; break;
        case 0x18DEu:
            vm->cpu.ip = 0x18DEu;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x18E1u; break;
        case 0x18E1u:
            vm->cpu.ip = 0x18E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18E2u; break;
        case 0x18E2u:
            vm->cpu.ip = 0x18E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x18E4u; break;
        case 0x18E4u:
            vm->cpu.ip = 0x18E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18E5u; break;
        case 0x18E5u:
            vm->cpu.ip = 0x18E5u;
            st = pr_vm_call_far(vm, 0x18EAu, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18EAu:
            vm->cpu.ip = 0x18EAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E0u), (uint8_t)(0x00u));
            pc = 0x18EFu; break;
        case 0x18EFu:
            vm->cpu.ip = 0x18EFu;
            st = pr_vm_call_far(vm, 0x18F4u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18F4u:
            vm->cpu.ip = 0x18F4u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x18F6u; break;
        case 0x18F6u:
            vm->cpu.ip = 0x18F6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x18F7u; break;
        case 0x18F7u:
            vm->cpu.ip = 0x18F7u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_179b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_179b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
