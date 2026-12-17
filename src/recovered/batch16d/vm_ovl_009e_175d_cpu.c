#include "poolrad/batch16d_vm.h"

/* OVL_009E_175D: canonical_seg=0x009E entry=0x175D reachable_end=0x1848 (235 code B, 268 bound B) */
pr_vm_status pr_vm_body_ovl_009e_175d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x175Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x175Du:
            vm->cpu.ip = 0x175Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x175Eu; break;
        case 0x175Eu:
            vm->cpu.ip = 0x175Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1760u; break;
        case 0x1760u:
            vm->cpu.ip = 0x1760u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x1763u; break;
        case 0x1763u:
            vm->cpu.ip = 0x1763u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x1767u; break;
        case 0x1767u:
            vm->cpu.ip = 0x1767u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x176Au; break;
        case 0x176Au:
            vm->cpu.ip = 0x176Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu))));
            pc = 0x176Fu; break;
        case 0x176Fu:
            vm->cpu.ip = 0x176Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1770u; break;
        case 0x1770u:
            vm->cpu.ip = 0x1770u;
            vm->cpu.di = (uint16_t)(0x173Du);
            pc = 0x1773u; break;
        case 0x1773u:
            vm->cpu.ip = 0x1773u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1774u; break;
        case 0x1774u:
            vm->cpu.ip = 0x1774u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1775u; break;
        case 0x1775u:
            vm->cpu.ip = 0x1775u;
            st = pr_vm_call_far(vm, 0x177Au, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x177Au:
            vm->cpu.ip = 0x177Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x177Fu : 0x177Cu; break;
        case 0x177Cu:
            vm->cpu.ip = 0x177Cu;
            pc = 0x183Fu; break;
        case 0x177Fu:
            vm->cpu.ip = 0x177Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1782u; break;
        case 0x1782u:
            vm->cpu.ip = 0x1782u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x1787u; break;
        case 0x1787u:
            vm->cpu.ip = 0x1787u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x178Au; break;
        case 0x178Au:
            vm->cpu.ip = 0x178Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u)));
            pc = 0x178Eu; break;
        case 0x178Eu:
            vm->cpu.ip = 0x178Eu;
            pc = pr_cc_ae(&vm->cpu) ? 0x1796u : 0x1790u; break;
        case 0x1790u:
            vm->cpu.ip = 0x1790u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1794u; break;
        case 0x1794u:
            vm->cpu.ip = 0x1794u;
            pc = pr_cc_ne(&vm->cpu) ? 0x17B9u : 0x1796u; break;
        case 0x1796u:
            vm->cpu.ip = 0x1796u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1799u; break;
        case 0x1799u:
            vm->cpu.ip = 0x1799u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x179Cu; break;
        case 0x179Cu:
            vm->cpu.ip = 0x179Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x32u));
            pc = 0x179Eu; break;
        case 0x179Eu:
            vm->cpu.ip = 0x179Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x179Fu; break;
        case 0x179Fu:
            vm->cpu.ip = 0x179Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x17A2u; break;
        case 0x17A2u:
            vm->cpu.ip = 0x17A2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17A3u; break;
        case 0x17A3u:
            vm->cpu.ip = 0x17A3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17A4u; break;
        case 0x17A4u:
            vm->cpu.ip = 0x17A4u;
            st = pr_vm_call_far(vm, 0x17A9u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17A9u:
            vm->cpu.ip = 0x17A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x17ABu; break;
        case 0x17ABu:
            vm->cpu.ip = 0x17ABu;
            pc = pr_cc_e(&vm->cpu) ? 0x17B0u : 0x17ADu; break;
        case 0x17ADu:
            vm->cpu.ip = 0x17ADu;
            pc = 0x183Fu; break;
        case 0x17B0u:
            vm->cpu.ip = 0x17B0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17B4u; break;
        case 0x17B4u:
            vm->cpu.ip = 0x17B4u;
            pc = pr_cc_e(&vm->cpu) ? 0x17B9u : 0x17B6u; break;
        case 0x17B6u:
            vm->cpu.ip = 0x17B6u;
            pc = 0x183Fu; break;
        case 0x17B9u:
            vm->cpu.ip = 0x17B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x17BCu; break;
        case 0x17BCu:
            vm->cpu.ip = 0x17BCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x17BEu; break;
        case 0x17BEu:
            vm->cpu.ip = 0x17BEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x17C0u; break;
        case 0x17C0u:
            vm->cpu.ip = 0x17C0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x17C3u; break;
        case 0x17C3u:
            vm->cpu.ip = 0x17C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x17C8u; break;
        case 0x17C8u:
            vm->cpu.ip = 0x17C8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x17CAu; break;
        case 0x17CAu:
            vm->cpu.ip = 0x17CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x17CCu; break;
        case 0x17CCu:
            vm->cpu.ip = 0x17CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x17CFu; break;
        case 0x17CFu:
            vm->cpu.ip = 0x17CFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x17D4u; break;
        case 0x17D4u:
            vm->cpu.ip = 0x17D4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x17D7u; break;
        case 0x17D7u:
            vm->cpu.ip = 0x17D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x17DCu; break;
        case 0x17DCu:
            vm->cpu.ip = 0x17DCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x17DFu; break;
        case 0x17DFu:
            vm->cpu.ip = 0x17DFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u)));
            pc = 0x17E3u; break;
        case 0x17E3u:
            vm->cpu.ip = 0x17E3u;
            pc = pr_cc_be(&vm->cpu) ? 0x17F4u : 0x17E5u; break;
        case 0x17E5u:
            vm->cpu.ip = 0x17E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x17E8u; break;
        case 0x17E8u:
            vm->cpu.ip = 0x17E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x17ECu; break;
        case 0x17ECu:
            vm->cpu.ip = 0x17ECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x17EFu; break;
        case 0x17EFu:
            vm->cpu.ip = 0x17EFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x17F4u; break;
        case 0x17F4u:
            vm->cpu.ip = 0x17F4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x17F7u; break;
        case 0x17F7u:
            vm->cpu.ip = 0x17F7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17FDu; break;
        case 0x17FDu:
            vm->cpu.ip = 0x17FDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x183Bu : 0x17FFu; break;
        case 0x17FFu:
            vm->cpu.ip = 0x17FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1802u; break;
        case 0x1802u:
            vm->cpu.ip = 0x1802u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1808u; break;
        case 0x1808u:
            vm->cpu.ip = 0x1808u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1813u : 0x180Au; break;
        case 0x180Au:
            vm->cpu.ip = 0x180Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x180Du; break;
        case 0x180Du:
            vm->cpu.ip = 0x180Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x04u));
            pc = 0x1813u; break;
        case 0x1813u:
            vm->cpu.ip = 0x1813u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1816u; break;
        case 0x1816u:
            vm->cpu.ip = 0x1816u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x181Cu; break;
        case 0x181Cu:
            vm->cpu.ip = 0x181Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x183Bu : 0x181Eu; break;
        case 0x181Eu:
            vm->cpu.ip = 0x181Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x1823u; break;
        case 0x1823u:
            vm->cpu.ip = 0x1823u;
            pc = pr_cc_e(&vm->cpu) ? 0x183Bu : 0x1825u; break;
        case 0x1825u:
            vm->cpu.ip = 0x1825u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Eu));
            pc = 0x1827u; break;
        case 0x1827u:
            vm->cpu.ip = 0x1827u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1828u; break;
        case 0x1828u:
            vm->cpu.ip = 0x1828u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x182Bu; break;
        case 0x182Bu:
            vm->cpu.ip = 0x182Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x182Eu; break;
        case 0x182Eu:
            vm->cpu.ip = 0x182Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1830u; break;
        case 0x1830u:
            vm->cpu.ip = 0x1830u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1832u; break;
        case 0x1832u:
            vm->cpu.ip = 0x1832u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1833u; break;
        case 0x1833u:
            vm->cpu.ip = 0x1833u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1834u; break;
        case 0x1834u:
            vm->cpu.ip = 0x1834u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1836u; break;
        case 0x1836u:
            vm->cpu.ip = 0x1836u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1837u; break;
        case 0x1837u:
            vm->cpu.ip = 0x1837u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1838u; break;
        case 0x1838u:
            vm->cpu.ip = 0x1838u;
            st = pr_vm_call_near(vm, 0x183Bu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x183Bu:
            vm->cpu.ip = 0x183Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x183Fu; break;
        case 0x183Fu:
            vm->cpu.ip = 0x183Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1842u; break;
        case 0x1842u:
            vm->cpu.ip = 0x1842u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1844u; break;
        case 0x1844u:
            vm->cpu.ip = 0x1844u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1845u; break;
        case 0x1845u:
            vm->cpu.ip = 0x1845u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_175d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_175d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
