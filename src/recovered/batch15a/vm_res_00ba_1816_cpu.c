#include "poolrad/batch15a_vm.h"

/* RES_00BA_1816: canonical_seg=0x00BA entry=0x1816 reachable_end=0x1892 (124 code B, 124 bound B) */
pr_vm_status pr_vm_body_res_00ba_1816(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1816u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1816u:
            vm->cpu.ip = 0x1816u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1817u; break;
        case 0x1817u:
            vm->cpu.ip = 0x1817u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1819u; break;
        case 0x1819u:
            vm->cpu.ip = 0x1819u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x181Cu; break;
        case 0x181Cu:
            vm->cpu.ip = 0x181Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x181Fu; break;
        case 0x181Fu:
            vm->cpu.ip = 0x181Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1825u; break;
        case 0x1825u:
            vm->cpu.ip = 0x1825u;
            pc = pr_cc_ne(&vm->cpu) ? 0x182Du : 0x1827u; break;
        case 0x1827u:
            vm->cpu.ip = 0x1827u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x0Cu));
            pc = 0x182Bu; break;
        case 0x182Bu:
            vm->cpu.ip = 0x182Bu;
            pc = 0x1842u; break;
        case 0x182Du:
            vm->cpu.ip = 0x182Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1830u; break;
        case 0x1830u:
            vm->cpu.ip = 0x1830u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1836u; break;
        case 0x1836u:
            vm->cpu.ip = 0x1836u;
            pc = pr_cc_ne(&vm->cpu) ? 0x183Eu : 0x1838u; break;
        case 0x1838u:
            vm->cpu.ip = 0x1838u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x0Eu));
            pc = 0x183Cu; break;
        case 0x183Cu:
            vm->cpu.ip = 0x183Cu;
            pc = 0x1842u; break;
        case 0x183Eu:
            vm->cpu.ip = 0x183Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x0Bu));
            pc = 0x1842u; break;
        case 0x1842u:
            vm->cpu.ip = 0x1842u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x1845u; break;
        case 0x1845u:
            vm->cpu.ip = 0x1845u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1846u; break;
        case 0x1846u:
            vm->cpu.ip = 0x1846u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x1849u; break;
        case 0x1849u:
            vm->cpu.ip = 0x1849u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x184Au; break;
        case 0x184Au:
            vm->cpu.ip = 0x184Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x184Du; break;
        case 0x184Du:
            vm->cpu.ip = 0x184Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x184Eu; break;
        case 0x184Eu:
            vm->cpu.ip = 0x184Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1851u; break;
        case 0x1851u:
            vm->cpu.ip = 0x1851u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1852u; break;
        case 0x1852u:
            vm->cpu.ip = 0x1852u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1853u; break;
        case 0x1853u:
            vm->cpu.ip = 0x1853u;
            st = pr_vm_call_far(vm, 0x1858u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1858u:
            vm->cpu.ip = 0x1858u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x185Cu; break;
        case 0x185Cu:
            vm->cpu.ip = 0x185Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x188Cu : 0x185Eu; break;
        case 0x185Eu:
            vm->cpu.ip = 0x185Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1861u; break;
        case 0x1861u:
            vm->cpu.ip = 0x1861u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1864u; break;
        case 0x1864u:
            vm->cpu.ip = 0x1864u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1866u; break;
        case 0x1866u:
            vm->cpu.ip = 0x1866u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1868u; break;
        case 0x1868u:
            vm->cpu.ip = 0x1868u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x186Bu; break;
        case 0x186Bu:
            vm->cpu.ip = 0x186Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x186Du; break;
        case 0x186Du:
            vm->cpu.ip = 0x186Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x186Fu; break;
        case 0x186Fu:
            vm->cpu.ip = 0x186Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1870u; break;
        case 0x1870u:
            vm->cpu.ip = 0x1870u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x1873u; break;
        case 0x1873u:
            vm->cpu.ip = 0x1873u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1874u; break;
        case 0x1874u:
            vm->cpu.ip = 0x1874u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1877u; break;
        case 0x1877u:
            vm->cpu.ip = 0x1877u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1878u; break;
        case 0x1878u:
            vm->cpu.ip = 0x1878u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x187Bu; break;
        case 0x187Bu:
            vm->cpu.ip = 0x187Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x187Cu; break;
        case 0x187Cu:
            vm->cpu.ip = 0x187Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x187Du; break;
        case 0x187Du:
            vm->cpu.ip = 0x187Du;
            vm->cpu.di = (uint16_t)(0x1813u);
            pc = 0x1880u; break;
        case 0x1880u:
            vm->cpu.ip = 0x1880u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1881u; break;
        case 0x1881u:
            vm->cpu.ip = 0x1881u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1882u; break;
        case 0x1882u:
            vm->cpu.ip = 0x1882u;
            st = pr_vm_call_far(vm, 0x1887u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1887u:
            vm->cpu.ip = 0x1887u;
            st = pr_vm_call_far(vm, 0x188Cu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x188Cu:
            vm->cpu.ip = 0x188Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x188Eu; break;
        case 0x188Eu:
            vm->cpu.ip = 0x188Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x188Fu; break;
        case 0x188Fu:
            vm->cpu.ip = 0x188Fu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_1816(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_1816(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
