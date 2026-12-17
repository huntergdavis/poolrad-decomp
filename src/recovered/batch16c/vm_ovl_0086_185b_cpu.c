#include "poolrad/batch16c_vm.h"

/* OVL_0086_185B: canonical_seg=0x0086 entry=0x185B reachable_end=0x1904 (169 code B, 180 bound B) */
pr_vm_status pr_vm_body_ovl_0086_185b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x185Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x185Bu:
            vm->cpu.ip = 0x185Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x185Cu; break;
        case 0x185Cu:
            vm->cpu.ip = 0x185Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x185Eu; break;
        case 0x185Eu:
            vm->cpu.ip = 0x185Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x1861u; break;
        case 0x1861u:
            vm->cpu.ip = 0x1861u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x1864u; break;
        case 0x1864u:
            vm->cpu.ip = 0x1864u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x1868u; break;
        case 0x1868u:
            vm->cpu.ip = 0x1868u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x186Bu; break;
        case 0x186Bu:
            vm->cpu.ip = 0x186Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x186Eu; break;
        case 0x186Eu:
            vm->cpu.ip = 0x186Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1871u; break;
        case 0x1871u:
            vm->cpu.ip = 0x1871u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1877u; break;
        case 0x1877u:
            vm->cpu.ip = 0x1877u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1883u : 0x1879u; break;
        case 0x1879u:
            vm->cpu.ip = 0x1879u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x187Bu; break;
        case 0x187Bu:
            vm->cpu.ip = 0x187Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C95u), (uint16_t)(vm->cpu.ax));
            pc = 0x187Eu; break;
        case 0x187Eu:
            vm->cpu.ip = 0x187Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C97u), (uint16_t)(vm->cpu.ax));
            pc = 0x1881u; break;
        case 0x1881u:
            vm->cpu.ip = 0x1881u;
            pc = 0x1900u; break;
        case 0x1883u:
            vm->cpu.ip = 0x1883u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1886u; break;
        case 0x1886u:
            vm->cpu.ip = 0x1886u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1889u; break;
        case 0x1889u:
            vm->cpu.ip = 0x1889u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x37u));
            pc = 0x188Bu; break;
        case 0x188Bu:
            vm->cpu.ip = 0x188Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x188Cu; break;
        case 0x188Cu:
            vm->cpu.ip = 0x188Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x188Fu; break;
        case 0x188Fu:
            vm->cpu.ip = 0x188Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1890u; break;
        case 0x1890u:
            vm->cpu.ip = 0x1890u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1891u; break;
        case 0x1891u:
            vm->cpu.ip = 0x1891u;
            st = pr_vm_call_far(vm, 0x1896u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1896u:
            vm->cpu.ip = 0x1896u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1898u; break;
        case 0x1898u:
            vm->cpu.ip = 0x1898u;
            pc = pr_cc_e(&vm->cpu) ? 0x1900u : 0x189Au; break;
        case 0x189Au:
            vm->cpu.ip = 0x189Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x189Du; break;
        case 0x189Du:
            vm->cpu.ip = 0x189Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x011Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x18A3u; break;
        case 0x18A3u:
            vm->cpu.ip = 0x18A3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x18AEu : 0x18A5u; break;
        case 0x18A5u:
            vm->cpu.ip = 0x18A5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x18A8u; break;
        case 0x18A8u:
            vm->cpu.ip = 0x18A8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(0x01u));
            pc = 0x18AEu; break;
        case 0x18AEu:
            vm->cpu.ip = 0x18AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x18B1u; break;
        case 0x18B1u:
            vm->cpu.ip = 0x18B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18B2u; break;
        case 0x18B2u:
            vm->cpu.ip = 0x18B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x18B4u; break;
        case 0x18B4u:
            vm->cpu.ip = 0x18B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18B5u; break;
        case 0x18B5u:
            vm->cpu.ip = 0x18B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x18B7u; break;
        case 0x18B7u:
            vm->cpu.ip = 0x18B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18B8u; break;
        case 0x18B8u:
            vm->cpu.ip = 0x18B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x18BAu; break;
        case 0x18BAu:
            vm->cpu.ip = 0x18BAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18BBu; break;
        case 0x18BBu:
            vm->cpu.ip = 0x18BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x18BDu; break;
        case 0x18BDu:
            vm->cpu.ip = 0x18BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18BEu; break;
        case 0x18BEu:
            vm->cpu.ip = 0x18BEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFECu));
            pc = 0x18C1u; break;
        case 0x18C1u:
            vm->cpu.ip = 0x18C1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18C2u; break;
        case 0x18C2u:
            vm->cpu.ip = 0x18C2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18C3u; break;
        case 0x18C3u:
            vm->cpu.ip = 0x18C3u;
            vm->cpu.di = (uint16_t)(0x184Fu);
            pc = 0x18C6u; break;
        case 0x18C6u:
            vm->cpu.ip = 0x18C6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x18C7u; break;
        case 0x18C7u:
            vm->cpu.ip = 0x18C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18C8u; break;
        case 0x18C8u:
            vm->cpu.ip = 0x18C8u;
            st = pr_vm_call_far(vm, 0x18CDu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18CDu:
            vm->cpu.ip = 0x18CDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x18CEu; break;
        case 0x18CEu:
            vm->cpu.ip = 0x18CEu;
            st = pr_vm_call_near(vm, 0x18D1u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18D1u:
            vm->cpu.ip = 0x18D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Eu));
            pc = 0x18D3u; break;
        case 0x18D3u:
            vm->cpu.ip = 0x18D3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18D4u; break;
        case 0x18D4u:
            vm->cpu.ip = 0x18D4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x18D7u; break;
        case 0x18D7u:
            vm->cpu.ip = 0x18D7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x18DAu; break;
        case 0x18DAu:
            vm->cpu.ip = 0x18DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x18DCu; break;
        case 0x18DCu:
            vm->cpu.ip = 0x18DCu;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x18DEu; break;
        case 0x18DEu:
            vm->cpu.ip = 0x18DEu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x18DFu; break;
        case 0x18DFu:
            vm->cpu.ip = 0x18DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18E0u; break;
        case 0x18E0u:
            vm->cpu.ip = 0x18E0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x18E2u; break;
        case 0x18E2u:
            vm->cpu.ip = 0x18E2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18E3u; break;
        case 0x18E3u:
            vm->cpu.ip = 0x18E3u;
            st = pr_vm_call_far(vm, 0x18E8u, 0x00B0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18E8u:
            vm->cpu.ip = 0x18E8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x18EBu; break;
        case 0x18EBu:
            vm->cpu.ip = 0x18EBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x18EEu; break;
        case 0x18EEu:
            vm->cpu.ip = 0x18EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x18F0u; break;
        case 0x18F0u:
            vm->cpu.ip = 0x18F0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18F1u; break;
        case 0x18F1u:
            vm->cpu.ip = 0x18F1u;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x18F4u; break;
        case 0x18F4u:
            vm->cpu.ip = 0x18F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18F5u; break;
        case 0x18F5u:
            vm->cpu.ip = 0x18F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x18F7u; break;
        case 0x18F7u:
            vm->cpu.ip = 0x18F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18F8u; break;
        case 0x18F8u:
            vm->cpu.ip = 0x18F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x18FAu; break;
        case 0x18FAu:
            vm->cpu.ip = 0x18FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18FBu; break;
        case 0x18FBu:
            vm->cpu.ip = 0x18FBu;
            st = pr_vm_call_far(vm, 0x1900u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1900u:
            vm->cpu.ip = 0x1900u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1902u; break;
        case 0x1902u:
            vm->cpu.ip = 0x1902u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1903u; break;
        case 0x1903u:
            vm->cpu.ip = 0x1903u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_185b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_185b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
