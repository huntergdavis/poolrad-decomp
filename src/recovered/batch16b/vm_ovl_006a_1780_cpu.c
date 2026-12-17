#include "poolrad/batch16b_vm.h"

/* OVL_006A_1780: canonical_seg=0x006A entry=0x1780 reachable_end=0x1877 (247 code B, 357 bound B) */
pr_vm_status pr_vm_body_ovl_006a_1780(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1780u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1780u:
            vm->cpu.ip = 0x1780u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1781u; break;
        case 0x1781u:
            vm->cpu.ip = 0x1781u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1783u; break;
        case 0x1783u:
            vm->cpu.ip = 0x1783u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0016u));
            pc = 0x1786u; break;
        case 0x1786u:
            vm->cpu.ip = 0x1786u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x178Au; break;
        case 0x178Au:
            vm->cpu.ip = 0x178Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x20u));
            pc = 0x178Eu; break;
        case 0x178Eu:
            vm->cpu.ip = 0x178Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1791u; break;
        case 0x1791u:
            vm->cpu.ip = 0x1791u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1792u; break;
        case 0x1792u:
            vm->cpu.ip = 0x1792u;
            vm->cpu.di = (uint16_t)(0x1720u);
            pc = 0x1795u; break;
        case 0x1795u:
            vm->cpu.ip = 0x1795u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1796u; break;
        case 0x1796u:
            vm->cpu.ip = 0x1796u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1797u; break;
        case 0x1797u:
            vm->cpu.ip = 0x1797u;
            st = pr_vm_call_far(vm, 0x179Cu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x179Cu:
            vm->cpu.ip = 0x179Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x17A1u : 0x179Eu; break;
        case 0x179Eu:
            vm->cpu.ip = 0x179Eu;
            pc = 0x1873u; break;
        case 0x17A1u:
            vm->cpu.ip = 0x17A1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x17A4u; break;
        case 0x17A4u:
            vm->cpu.ip = 0x17A4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17A5u; break;
        case 0x17A5u:
            vm->cpu.ip = 0x17A5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17A6u; break;
        case 0x17A6u:
            vm->cpu.ip = 0x17A6u;
            vm->cpu.di = (uint16_t)(0x1740u);
            pc = 0x17A9u; break;
        case 0x17A9u:
            vm->cpu.ip = 0x17A9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x17AAu; break;
        case 0x17AAu:
            vm->cpu.ip = 0x17AAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17ABu; break;
        case 0x17ABu:
            vm->cpu.ip = 0x17ABu;
            st = pr_vm_call_far(vm, 0x17B0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17B0u:
            vm->cpu.ip = 0x17B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x17B3u; break;
        case 0x17B3u:
            vm->cpu.ip = 0x17B3u;
            pr_vm_cbw(vm);
            pc = 0x17B4u; break;
        case 0x17B4u:
            vm->cpu.ip = 0x17B4u;
            vm->cpu.dx = (uint16_t)(0x0029u);
            pc = 0x17B7u; break;
        case 0x17B7u:
            vm->cpu.ip = 0x17B7u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x17B9u; break;
        case 0x17B9u:
            vm->cpu.ip = 0x17B9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x17BBu; break;
        case 0x17BBu:
            vm->cpu.ip = 0x17BBu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x0584u));
            pc = 0x17BFu; break;
        case 0x17BFu:
            vm->cpu.ip = 0x17BFu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x17C0u; break;
        case 0x17C0u:
            vm->cpu.ip = 0x17C0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17C1u; break;
        case 0x17C1u:
            vm->cpu.ip = 0x17C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x17C3u; break;
        case 0x17C3u:
            vm->cpu.ip = 0x17C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17C4u; break;
        case 0x17C4u:
            vm->cpu.ip = 0x17C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x17C6u; break;
        case 0x17C6u:
            vm->cpu.ip = 0x17C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17C7u; break;
        case 0x17C7u:
            vm->cpu.ip = 0x17C7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x17C9u; break;
        case 0x17C9u:
            vm->cpu.ip = 0x17C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17CAu; break;
        case 0x17CAu:
            vm->cpu.ip = 0x17CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x17CCu; break;
        case 0x17CCu:
            vm->cpu.ip = 0x17CCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17CDu; break;
        case 0x17CDu:
            vm->cpu.ip = 0x17CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x17CFu; break;
        case 0x17CFu:
            vm->cpu.ip = 0x17CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17D0u; break;
        case 0x17D0u:
            vm->cpu.ip = 0x17D0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x17D3u; break;
        case 0x17D3u:
            vm->cpu.ip = 0x17D3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17D4u; break;
        case 0x17D4u:
            vm->cpu.ip = 0x17D4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17D5u; break;
        case 0x17D5u:
            vm->cpu.ip = 0x17D5u;
            st = pr_vm_call_far(vm, 0x17DAu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17DAu:
            vm->cpu.ip = 0x17DAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x17DDu; break;
        case 0x17DDu:
            vm->cpu.ip = 0x17DDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17E1u; break;
        case 0x17E1u:
            vm->cpu.ip = 0x17E1u;
            pc = pr_cc_e(&vm->cpu) ? 0x1825u : 0x17E3u; break;
        case 0x17E3u:
            vm->cpu.ip = 0x17E3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17E7u; break;
        case 0x17E7u:
            vm->cpu.ip = 0x17E7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1801u : 0x17E9u; break;
        case 0x17E9u:
            vm->cpu.ip = 0x17E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x17ECu; break;
        case 0x17ECu:
            vm->cpu.ip = 0x17ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17EDu; break;
        case 0x17EDu:
            vm->cpu.ip = 0x17EDu;
            st = pr_vm_call_far(vm, 0x17F2u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17F2u:
            vm->cpu.ip = 0x17F2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x17F6u; break;
        case 0x17F6u:
            vm->cpu.ip = 0x17F6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x17FAu; break;
        case 0x17FAu:
            vm->cpu.ip = 0x17FAu;
            st = pr_vm_call_far(vm, 0x17FFu, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17FFu:
            vm->cpu.ip = 0x17FFu;
            pc = 0x1823u; break;
        case 0x1801u:
            vm->cpu.ip = 0x1801u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1804u; break;
        case 0x1804u:
            vm->cpu.ip = 0x1804u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x47u);
            pc = 0x1806u; break;
        case 0x1806u:
            vm->cpu.ip = 0x1806u;
            pc = pr_cc_ne(&vm->cpu) ? 0x180Eu : 0x1808u; break;
        case 0x1808u:
            vm->cpu.ip = 0x1808u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1809u; break;
        case 0x1809u:
            vm->cpu.ip = 0x1809u;
            st = pr_vm_call_near(vm, 0x180Cu, 0x14A9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x180Cu:
            vm->cpu.ip = 0x180Cu;
            pc = 0x1816u; break;
        case 0x180Eu:
            vm->cpu.ip = 0x180Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x1810u; break;
        case 0x1810u:
            vm->cpu.ip = 0x1810u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1816u : 0x1812u; break;
        case 0x1812u:
            vm->cpu.ip = 0x1812u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1813u; break;
        case 0x1813u:
            vm->cpu.ip = 0x1813u;
            st = pr_vm_call_near(vm, 0x1816u, 0x1601u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1816u:
            vm->cpu.ip = 0x1816u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x181Au; break;
        case 0x181Au:
            vm->cpu.ip = 0x181Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x181Eu; break;
        case 0x181Eu:
            vm->cpu.ip = 0x181Eu;
            st = pr_vm_call_far(vm, 0x1823u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1823u:
            vm->cpu.ip = 0x1823u;
            pc = 0x1870u; break;
        case 0x1825u:
            vm->cpu.ip = 0x1825u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1828u; break;
        case 0x1828u:
            vm->cpu.ip = 0x1828u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1829u; break;
        case 0x1829u:
            vm->cpu.ip = 0x1829u;
            vm->cpu.di = (uint16_t)(0x174Eu);
            pc = 0x182Cu; break;
        case 0x182Cu:
            vm->cpu.ip = 0x182Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x182Du; break;
        case 0x182Du:
            vm->cpu.ip = 0x182Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x182Eu; break;
        case 0x182Eu:
            vm->cpu.ip = 0x182Eu;
            st = pr_vm_call_far(vm, 0x1833u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1833u:
            vm->cpu.ip = 0x1833u;
            pc = pr_cc_e(&vm->cpu) ? 0x1870u : 0x1835u; break;
        case 0x1835u:
            vm->cpu.ip = 0x1835u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1839u; break;
        case 0x1839u:
            vm->cpu.ip = 0x1839u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x183Bu; break;
        case 0x183Bu:
            vm->cpu.ip = 0x183Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x183Eu : 0x183Du; break;
        case 0x183Du:
            vm->cpu.ip = 0x183Du;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x183Eu; break;
        case 0x183Eu:
            vm->cpu.ip = 0x183Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1841u; break;
        case 0x1841u:
            vm->cpu.ip = 0x1841u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1845u; break;
        case 0x1845u:
            vm->cpu.ip = 0x1845u;
            pc = pr_cc_e(&vm->cpu) ? 0x186Bu : 0x1847u; break;
        case 0x1847u:
            vm->cpu.ip = 0x1847u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x184Bu; break;
        case 0x184Bu:
            vm->cpu.ip = 0x184Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x184Fu; break;
        case 0x184Fu:
            vm->cpu.ip = 0x184Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x1852u; break;
        case 0x1852u:
            vm->cpu.ip = 0x1852u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1853u; break;
        case 0x1853u:
            vm->cpu.ip = 0x1853u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1854u; break;
        case 0x1854u:
            vm->cpu.ip = 0x1854u;
            vm->cpu.di = (uint16_t)(0x176Eu);
            pc = 0x1857u; break;
        case 0x1857u:
            vm->cpu.ip = 0x1857u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1858u; break;
        case 0x1858u:
            vm->cpu.ip = 0x1858u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1859u; break;
        case 0x1859u:
            vm->cpu.ip = 0x1859u;
            st = pr_vm_call_far(vm, 0x185Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x185Eu:
            vm->cpu.ip = 0x185Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1860u; break;
        case 0x1860u:
            vm->cpu.ip = 0x1860u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1861u; break;
        case 0x1861u:
            vm->cpu.ip = 0x1861u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1863u; break;
        case 0x1863u:
            vm->cpu.ip = 0x1863u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1864u; break;
        case 0x1864u:
            vm->cpu.ip = 0x1864u;
            st = pr_vm_call_far(vm, 0x1869u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1869u:
            vm->cpu.ip = 0x1869u;
            pc = 0x1870u; break;
        case 0x186Bu:
            vm->cpu.ip = 0x186Bu;
            st = pr_vm_call_far(vm, 0x1870u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1870u:
            vm->cpu.ip = 0x1870u;
            pc = 0x178Eu; break;
        case 0x1873u:
            vm->cpu.ip = 0x1873u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1875u; break;
        case 0x1875u:
            vm->cpu.ip = 0x1875u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1876u; break;
        case 0x1876u:
            vm->cpu.ip = 0x1876u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_1780(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_1780(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
