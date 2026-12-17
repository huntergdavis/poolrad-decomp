#include "poolrad/batch16b_vm.h"

/* OVL_0038_176F: canonical_seg=0x0038 entry=0x176F reachable_end=0x18B5 (326 code B, 326 bound B) */
pr_vm_status pr_vm_body_ovl_0038_176f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x176Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x176Fu:
            vm->cpu.ip = 0x176Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1770u; break;
        case 0x1770u:
            vm->cpu.ip = 0x1770u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1772u; break;
        case 0x1772u:
            vm->cpu.ip = 0x1772u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x1775u; break;
        case 0x1775u:
            vm->cpu.ip = 0x1775u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1778u; break;
        case 0x1778u:
            vm->cpu.ip = 0x1778u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x177Cu; break;
        case 0x177Cu:
            vm->cpu.ip = 0x177Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x177Eu; break;
        case 0x177Eu:
            vm->cpu.ip = 0x177Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1780u; break;
        case 0x1780u:
            vm->cpu.ip = 0x1780u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1782u; break;
        case 0x1782u:
            vm->cpu.ip = 0x1782u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x1784u; break;
        case 0x1784u:
            vm->cpu.ip = 0x1784u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x1788u; break;
        case 0x1788u:
            vm->cpu.ip = 0x1788u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x178Cu; break;
        case 0x178Cu:
            vm->cpu.ip = 0x178Cu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x178Fu; break;
        case 0x178Fu:
            vm->cpu.ip = 0x178Fu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x1793u; break;
        case 0x1793u:
            vm->cpu.ip = 0x1793u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1797u; break;
        case 0x1797u:
            vm->cpu.ip = 0x1797u;
            pc = pr_cc_ne(&vm->cpu) ? 0x17B0u : 0x1799u; break;
        case 0x1799u:
            vm->cpu.ip = 0x1799u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x179Cu; break;
        case 0x179Cu:
            vm->cpu.ip = 0x179Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17A2u; break;
        case 0x17A2u:
            vm->cpu.ip = 0x17A2u;
            pc = pr_cc_e(&vm->cpu) ? 0x17B0u : 0x17A4u; break;
        case 0x17A4u:
            vm->cpu.ip = 0x17A4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x17A8u; break;
        case 0x17A8u:
            vm->cpu.ip = 0x17A8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17AEu; break;
        case 0x17AEu:
            vm->cpu.ip = 0x17AEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x180Fu : 0x17B0u; break;
        case 0x17B0u:
            vm->cpu.ip = 0x17B0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x17B4u; break;
        case 0x17B4u:
            vm->cpu.ip = 0x17B4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x17B8u; break;
        case 0x17B8u:
            vm->cpu.ip = 0x17B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Au));
            pc = 0x17BAu; break;
        case 0x17BAu:
            vm->cpu.ip = 0x17BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17BBu; break;
        case 0x17BBu:
            vm->cpu.ip = 0x17BBu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x17BDu; break;
        case 0x17BDu:
            vm->cpu.ip = 0x17BDu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x17BFu; break;
        case 0x17BFu:
            vm->cpu.ip = 0x17BFu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x17C0u; break;
        case 0x17C0u:
            vm->cpu.ip = 0x17C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17C1u; break;
        case 0x17C1u:
            vm->cpu.ip = 0x17C1u;
            st = pr_vm_call_far(vm, 0x17C6u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17C6u:
            vm->cpu.ip = 0x17C6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17CAu; break;
        case 0x17CAu:
            vm->cpu.ip = 0x17CAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x17E8u : 0x17CCu; break;
        case 0x17CCu:
            vm->cpu.ip = 0x17CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x17CFu; break;
        case 0x17CFu:
            vm->cpu.ip = 0x17CFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x00u));
            pc = 0x17D4u; break;
        case 0x17D4u:
            vm->cpu.ip = 0x17D4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x17D7u; break;
        case 0x17D7u:
            vm->cpu.ip = 0x17D7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x17DAu; break;
        case 0x17DAu:
            vm->cpu.ip = 0x17DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Bu));
            pc = 0x17DCu; break;
        case 0x17DCu:
            vm->cpu.ip = 0x17DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17DDu; break;
        case 0x17DDu:
            vm->cpu.ip = 0x17DDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x17E0u; break;
        case 0x17E0u:
            vm->cpu.ip = 0x17E0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x17E3u; break;
        case 0x17E3u:
            vm->cpu.ip = 0x17E3u;
            st = pr_vm_call_far(vm, 0x17E8u, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17E8u:
            vm->cpu.ip = 0x17E8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x17EBu; break;
        case 0x17EBu:
            vm->cpu.ip = 0x17EBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17F1u; break;
        case 0x17F1u:
            vm->cpu.ip = 0x17F1u;
            pc = pr_cc_e(&vm->cpu) ? 0x180Cu : 0x17F3u; break;
        case 0x17F3u:
            vm->cpu.ip = 0x17F3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x17F7u; break;
        case 0x17F7u:
            vm->cpu.ip = 0x17F7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17FDu; break;
        case 0x17FDu:
            vm->cpu.ip = 0x17FDu;
            pc = pr_cc_e(&vm->cpu) ? 0x180Cu : 0x17FFu; break;
        case 0x17FFu:
            vm->cpu.ip = 0x17FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1802u; break;
        case 0x1802u:
            vm->cpu.ip = 0x1802u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1807u; break;
        case 0x1807u:
            vm->cpu.ip = 0x1807u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u), (uint8_t)(0x01u));
            pc = 0x180Cu; break;
        case 0x180Cu:
            vm->cpu.ip = 0x180Cu;
            pc = 0x18AFu; break;
        case 0x180Fu:
            vm->cpu.ip = 0x180Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1812u; break;
        case 0x1812u:
            vm->cpu.ip = 0x1812u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1815u; break;
        case 0x1815u:
            vm->cpu.ip = 0x1815u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x1818u; break;
        case 0x1818u:
            vm->cpu.ip = 0x1818u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1819u; break;
        case 0x1819u:
            vm->cpu.ip = 0x1819u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x181Au; break;
        case 0x181Au:
            vm->cpu.ip = 0x181Au;
            vm->cpu.di = (uint16_t)(0x175Eu);
            pc = 0x181Du; break;
        case 0x181Du:
            vm->cpu.ip = 0x181Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x181Eu; break;
        case 0x181Eu:
            vm->cpu.ip = 0x181Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x181Fu; break;
        case 0x181Fu:
            vm->cpu.ip = 0x181Fu;
            st = pr_vm_call_far(vm, 0x1824u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1824u:
            vm->cpu.ip = 0x1824u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1826u; break;
        case 0x1826u:
            vm->cpu.ip = 0x1826u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1827u; break;
        case 0x1827u:
            vm->cpu.ip = 0x1827u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1829u; break;
        case 0x1829u:
            vm->cpu.ip = 0x1829u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x182Au; break;
        case 0x182Au:
            vm->cpu.ip = 0x182Au;
            st = pr_vm_call_far(vm, 0x182Fu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x182Fu:
            vm->cpu.ip = 0x182Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1831u; break;
        case 0x1831u:
            vm->cpu.ip = 0x1831u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1832u; break;
        case 0x1832u:
            vm->cpu.ip = 0x1832u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1834u; break;
        case 0x1834u:
            vm->cpu.ip = 0x1834u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1835u; break;
        case 0x1835u:
            vm->cpu.ip = 0x1835u;
            st = pr_vm_call_far(vm, 0x183Au, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x183Au:
            vm->cpu.ip = 0x183Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x183Du; break;
        case 0x183Du:
            vm->cpu.ip = 0x183Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x00u));
            pc = 0x1842u; break;
        case 0x1842u:
            vm->cpu.ip = 0x1842u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1846u; break;
        case 0x1846u:
            vm->cpu.ip = 0x1846u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x184Au; break;
        case 0x184Au:
            vm->cpu.ip = 0x184Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x184Du; break;
        case 0x184Du:
            vm->cpu.ip = 0x184Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x184Eu; break;
        case 0x184Eu:
            vm->cpu.ip = 0x184Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1850u; break;
        case 0x1850u:
            vm->cpu.ip = 0x1850u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1851u; break;
        case 0x1851u:
            vm->cpu.ip = 0x1851u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1853u; break;
        case 0x1853u:
            vm->cpu.ip = 0x1853u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1854u; break;
        case 0x1854u:
            vm->cpu.ip = 0x1854u;
            st = pr_vm_call_far(vm, 0x1859u, 0x00B0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1859u:
            vm->cpu.ip = 0x1859u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x185Cu; break;
        case 0x185Cu:
            vm->cpu.ip = 0x185Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x185Fu; break;
        case 0x185Fu:
            vm->cpu.ip = 0x185Fu;
            st = pr_vm_call_far(vm, 0x1864u, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1864u:
            vm->cpu.ip = 0x1864u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1867u; break;
        case 0x1867u:
            vm->cpu.ip = 0x1867u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x186Bu; break;
        case 0x186Bu:
            vm->cpu.ip = 0x186Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1871u; break;
        case 0x1871u:
            vm->cpu.ip = 0x1871u;
            pc = pr_cc_e(&vm->cpu) ? 0x189Bu : 0x1873u; break;
        case 0x1873u:
            vm->cpu.ip = 0x1873u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1876u; break;
        case 0x1876u:
            vm->cpu.ip = 0x1876u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1878u; break;
        case 0x1878u:
            vm->cpu.ip = 0x1878u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x187Au; break;
        case 0x187Au:
            vm->cpu.ip = 0x187Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x187Du; break;
        case 0x187Du:
            vm->cpu.ip = 0x187Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u)));
            pc = 0x1881u; break;
        case 0x1881u:
            vm->cpu.ip = 0x1881u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1883u; break;
        case 0x1883u:
            vm->cpu.ip = 0x1883u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1885u; break;
        case 0x1885u:
            vm->cpu.ip = 0x1885u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x1887u; break;
        case 0x1887u:
            vm->cpu.ip = 0x1887u;
            pc = pr_cc_be(&vm->cpu) ? 0x189Bu : 0x1889u; break;
        case 0x1889u:
            vm->cpu.ip = 0x1889u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x188Cu; break;
        case 0x188Cu:
            vm->cpu.ip = 0x188Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x188Eu; break;
        case 0x188Eu:
            vm->cpu.ip = 0x188Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1890u; break;
        case 0x1890u:
            vm->cpu.ip = 0x1890u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1892u; break;
        case 0x1892u:
            vm->cpu.ip = 0x1892u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1895u; break;
        case 0x1895u:
            vm->cpu.ip = 0x1895u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_sub16(vm, pr_vm_rd16(vm, _s, _o), vm->cpu.ax))); }
            pc = 0x1899u; break;
        case 0x1899u:
            vm->cpu.ip = 0x1899u;
            pc = 0x18AFu; break;
        case 0x189Bu:
            vm->cpu.ip = 0x189Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x189Eu; break;
        case 0x189Eu:
            vm->cpu.ip = 0x189Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x18A1u; break;
        case 0x18A1u:
            vm->cpu.ip = 0x18A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Bu));
            pc = 0x18A3u; break;
        case 0x18A3u:
            vm->cpu.ip = 0x18A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18A4u; break;
        case 0x18A4u:
            vm->cpu.ip = 0x18A4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x18A7u; break;
        case 0x18A7u:
            vm->cpu.ip = 0x18A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x18AAu; break;
        case 0x18AAu:
            vm->cpu.ip = 0x18AAu;
            st = pr_vm_call_far(vm, 0x18AFu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18AFu:
            vm->cpu.ip = 0x18AFu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x18B1u; break;
        case 0x18B1u:
            vm->cpu.ip = 0x18B1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x18B2u; break;
        case 0x18B2u:
            vm->cpu.ip = 0x18B2u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_176f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_176f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
