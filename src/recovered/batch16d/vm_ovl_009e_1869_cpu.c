#include "poolrad/batch16d_vm.h"

/* OVL_009E_1869: canonical_seg=0x009E entry=0x1869 reachable_end=0x1932 (201 code B, 201 bound B) */
pr_vm_status pr_vm_body_ovl_009e_1869(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1869u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1869u:
            vm->cpu.ip = 0x1869u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x186Au; break;
        case 0x186Au:
            vm->cpu.ip = 0x186Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x186Cu; break;
        case 0x186Cu:
            vm->cpu.ip = 0x186Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x002Au));
            pc = 0x186Fu; break;
        case 0x186Fu:
            vm->cpu.ip = 0x186Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1872u; break;
        case 0x1872u:
            vm->cpu.ip = 0x1872u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1875u; break;
        case 0x1875u:
            vm->cpu.ip = 0x1875u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1878u; break;
        case 0x1878u:
            vm->cpu.ip = 0x1878u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x187Bu; break;
        case 0x187Bu:
            vm->cpu.ip = 0x187Bu;
            st = pr_vm_call_far(vm, 0x1880u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1880u:
            vm->cpu.ip = 0x1880u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1881u; break;
        case 0x1881u:
            vm->cpu.ip = 0x1881u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1884u; break;
        case 0x1884u:
            vm->cpu.ip = 0x1884u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1887u; break;
        case 0x1887u:
            vm->cpu.ip = 0x1887u;
            st = pr_vm_call_far(vm, 0x188Cu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x188Cu:
            vm->cpu.ip = 0x188Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x188Du; break;
        case 0x188Du:
            vm->cpu.ip = 0x188Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x188Fu; break;
        case 0x188Fu:
            vm->cpu.ip = 0x188Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1890u; break;
        case 0x1890u:
            vm->cpu.ip = 0x1890u;
            st = pr_vm_call_far(vm, 0x1895u, 0x03E0u, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1895u:
            vm->cpu.ip = 0x1895u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1897u; break;
        case 0x1897u:
            vm->cpu.ip = 0x1897u;
            pc = pr_cc_ne(&vm->cpu) ? 0x189Cu : 0x1899u; break;
        case 0x1899u:
            vm->cpu.ip = 0x1899u;
            pc = 0x1925u; break;
        case 0x189Cu:
            vm->cpu.ip = 0x189Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x189Fu; break;
        case 0x189Fu:
            vm->cpu.ip = 0x189Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x00u));
            pc = 0x18A5u; break;
        case 0x18A5u:
            vm->cpu.ip = 0x18A5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x18A8u; break;
        case 0x18A8u:
            vm->cpu.ip = 0x18A8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x01u));
            pc = 0x18AEu; break;
        case 0x18AEu:
            vm->cpu.ip = 0x18AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x18B1u; break;
        case 0x18B1u:
            vm->cpu.ip = 0x18B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x18B4u; break;
        case 0x18B4u:
            vm->cpu.ip = 0x18B4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x18B9u; break;
        case 0x18B9u:
            vm->cpu.ip = 0x18B9u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x18BEu; break;
        case 0x18BEu:
            vm->cpu.ip = 0x18BEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x18D1u : 0x18C0u; break;
        case 0x18C0u:
            vm->cpu.ip = 0x18C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x18C3u; break;
        case 0x18C3u:
            vm->cpu.ip = 0x18C3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x18C6u; break;
        case 0x18C6u:
            vm->cpu.ip = 0x18C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x18C8u; break;
        case 0x18C8u:
            vm->cpu.ip = 0x18C8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18C9u; break;
        case 0x18C9u:
            vm->cpu.ip = 0x18C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x18CBu; break;
        case 0x18CBu:
            vm->cpu.ip = 0x18CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18CCu; break;
        case 0x18CCu:
            vm->cpu.ip = 0x18CCu;
            st = pr_vm_call_far(vm, 0x18D1u, 0x03E0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18D1u:
            vm->cpu.ip = 0x18D1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x18D4u; break;
        case 0x18D4u:
            vm->cpu.ip = 0x18D4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x18DAu; break;
        case 0x18DAu:
            vm->cpu.ip = 0x18DAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x18F1u : 0x18DCu; break;
        case 0x18DCu:
            vm->cpu.ip = 0x18DCu;
            vm->cpu.di = (uint16_t)(0x1848u);
            pc = 0x18DFu; break;
        case 0x18DFu:
            vm->cpu.ip = 0x18DFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x18E0u; break;
        case 0x18E0u:
            vm->cpu.ip = 0x18E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18E1u; break;
        case 0x18E1u:
            vm->cpu.ip = 0x18E1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x18E4u; break;
        case 0x18E4u:
            vm->cpu.ip = 0x18E4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18E5u; break;
        case 0x18E5u:
            vm->cpu.ip = 0x18E5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18E6u; break;
        case 0x18E6u:
            vm->cpu.ip = 0x18E6u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x18E9u; break;
        case 0x18E9u:
            vm->cpu.ip = 0x18E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18EAu; break;
        case 0x18EAu:
            vm->cpu.ip = 0x18EAu;
            st = pr_vm_call_far(vm, 0x18EFu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18EFu:
            vm->cpu.ip = 0x18EFu;
            pc = 0x1904u; break;
        case 0x18F1u:
            vm->cpu.ip = 0x18F1u;
            vm->cpu.di = (uint16_t)(0x185Cu);
            pc = 0x18F4u; break;
        case 0x18F4u:
            vm->cpu.ip = 0x18F4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x18F5u; break;
        case 0x18F5u:
            vm->cpu.ip = 0x18F5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18F6u; break;
        case 0x18F6u:
            vm->cpu.ip = 0x18F6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x18F9u; break;
        case 0x18F9u:
            vm->cpu.ip = 0x18F9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x18FAu; break;
        case 0x18FAu:
            vm->cpu.ip = 0x18FAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x18FBu; break;
        case 0x18FBu:
            vm->cpu.ip = 0x18FBu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x18FEu; break;
        case 0x18FEu:
            vm->cpu.ip = 0x18FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18FFu; break;
        case 0x18FFu:
            vm->cpu.ip = 0x18FFu;
            st = pr_vm_call_far(vm, 0x1904u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1904u:
            vm->cpu.ip = 0x1904u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1907u; break;
        case 0x1907u:
            vm->cpu.ip = 0x1907u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x190Au; break;
        case 0x190Au:
            vm->cpu.ip = 0x190Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x190Du; break;
        case 0x190Du:
            vm->cpu.ip = 0x190Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x190Eu; break;
        case 0x190Eu:
            vm->cpu.ip = 0x190Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x190Fu; break;
        case 0x190Fu:
            vm->cpu.ip = 0x190Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1911u; break;
        case 0x1911u:
            vm->cpu.ip = 0x1911u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1912u; break;
        case 0x1912u:
            vm->cpu.ip = 0x1912u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1914u; break;
        case 0x1914u:
            vm->cpu.ip = 0x1914u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1915u; break;
        case 0x1915u:
            vm->cpu.ip = 0x1915u;
            st = pr_vm_call_far(vm, 0x191Au, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x191Au:
            vm->cpu.ip = 0x191Au;
            st = pr_vm_call_far(vm, 0x191Fu, 0x00BAu, 0x23DBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x191Fu:
            vm->cpu.ip = 0x191Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x1923u; break;
        case 0x1923u:
            vm->cpu.ip = 0x1923u;
            pc = 0x1929u; break;
        case 0x1925u:
            vm->cpu.ip = 0x1925u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x1929u; break;
        case 0x1929u:
            vm->cpu.ip = 0x1929u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x192Cu; break;
        case 0x192Cu:
            vm->cpu.ip = 0x192Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x192Eu; break;
        case 0x192Eu:
            vm->cpu.ip = 0x192Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x192Fu; break;
        case 0x192Fu:
            vm->cpu.ip = 0x192Fu;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_1869(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_009e_1869(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
