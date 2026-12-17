#include "poolrad/batch16c_vm.h"

/* OVL_0077_1734: canonical_seg=0x0077 entry=0x1734 reachable_end=0x17DC (168 code B, 185 bound B) */
pr_vm_status pr_vm_body_ovl_0077_1734(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1734u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1734u:
            vm->cpu.ip = 0x1734u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1735u; break;
        case 0x1735u:
            vm->cpu.ip = 0x1735u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1737u; break;
        case 0x1737u:
            vm->cpu.ip = 0x1737u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0016u));
            pc = 0x173Au; break;
        case 0x173Au:
            vm->cpu.ip = 0x173Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x471Au)));
            pc = 0x173Du; break;
        case 0x173Du:
            vm->cpu.ip = 0x173Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x471Cu)));
            pc = 0x1741u; break;
        case 0x1741u:
            vm->cpu.ip = 0x1741u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1744u; break;
        case 0x1744u:
            vm->cpu.ip = 0x1744u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1747u; break;
        case 0x1747u:
            vm->cpu.ip = 0x1747u;
            st = pr_vm_call_far(vm, 0x174Cu, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x174Cu:
            vm->cpu.ip = 0x174Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x174Fu; break;
        case 0x174Fu:
            vm->cpu.ip = 0x174Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1750u; break;
        case 0x1750u:
            vm->cpu.ip = 0x1750u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1751u; break;
        case 0x1751u:
            vm->cpu.ip = 0x1751u;
            vm->cpu.di = (uint16_t)(0x1718u);
            pc = 0x1754u; break;
        case 0x1754u:
            vm->cpu.ip = 0x1754u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1755u; break;
        case 0x1755u:
            vm->cpu.ip = 0x1755u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1756u; break;
        case 0x1756u:
            vm->cpu.ip = 0x1756u;
            st = pr_vm_call_far(vm, 0x175Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x175Bu:
            vm->cpu.ip = 0x175Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x175Du; break;
        case 0x175Du:
            vm->cpu.ip = 0x175Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x175Eu; break;
        case 0x175Eu:
            vm->cpu.ip = 0x175Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x1761u; break;
        case 0x1761u:
            vm->cpu.ip = 0x1761u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1762u; break;
        case 0x1762u:
            vm->cpu.ip = 0x1762u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1763u; break;
        case 0x1763u:
            vm->cpu.ip = 0x1763u;
            st = pr_vm_call_far(vm, 0x1768u, 0x00BAu, 0x2C48u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1768u:
            vm->cpu.ip = 0x1768u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x176Bu; break;
        case 0x176Bu:
            vm->cpu.ip = 0x176Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x176Eu; break;
        case 0x176Eu:
            vm->cpu.ip = 0x176Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x17D6u : 0x1770u; break;
        case 0x1770u:
            vm->cpu.ip = 0x1770u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1773u; break;
        case 0x1773u:
            vm->cpu.ip = 0x1773u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1776u; break;
        case 0x1776u:
            vm->cpu.ip = 0x1776u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x471Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1779u; break;
        case 0x1779u:
            vm->cpu.ip = 0x1779u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x471Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x177Du; break;
        case 0x177Du:
            vm->cpu.ip = 0x177Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1780u; break;
        case 0x1780u:
            vm->cpu.ip = 0x1780u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1783u; break;
        case 0x1783u:
            vm->cpu.ip = 0x1783u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1786u; break;
        case 0x1786u:
            vm->cpu.ip = 0x1786u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1789u; break;
        case 0x1789u:
            vm->cpu.ip = 0x1789u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x178Au; break;
        case 0x178Au:
            vm->cpu.ip = 0x178Au;
            st = pr_vm_call_near(vm, 0x178Du, 0x275Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x178Du:
            vm->cpu.ip = 0x178Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x178Fu; break;
        case 0x178Fu:
            vm->cpu.ip = 0x178Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x17A7u : 0x1791u; break;
        case 0x1791u:
            vm->cpu.ip = 0x1791u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x1794u; break;
        case 0x1794u:
            vm->cpu.ip = 0x1794u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1795u; break;
        case 0x1795u:
            vm->cpu.ip = 0x1795u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1796u; break;
        case 0x1796u:
            vm->cpu.ip = 0x1796u;
            vm->cpu.di = (uint16_t)(0x1729u);
            pc = 0x1799u; break;
        case 0x1799u:
            vm->cpu.ip = 0x1799u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x179Au; break;
        case 0x179Au:
            vm->cpu.ip = 0x179Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x179Bu; break;
        case 0x179Bu:
            vm->cpu.ip = 0x179Bu;
            st = pr_vm_call_far(vm, 0x17A0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17A0u:
            vm->cpu.ip = 0x17A0u;
            st = pr_vm_call_far(vm, 0x17A5u, 0x00BAu, 0x1693u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17A5u:
            vm->cpu.ip = 0x17A5u;
            pc = 0x17D6u; break;
        case 0x17A7u:
            vm->cpu.ip = 0x17A7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x17AAu; break;
        case 0x17AAu:
            vm->cpu.ip = 0x17AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x17ADu; break;
        case 0x17ADu:
            vm->cpu.ip = 0x17ADu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x17B0u; break;
        case 0x17B0u:
            vm->cpu.ip = 0x17B0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17B3u; break;
        case 0x17B3u:
            vm->cpu.ip = 0x17B3u;
            st = pr_vm_call_far(vm, 0x17B8u, 0x00BAu, 0x15F7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17B8u:
            vm->cpu.ip = 0x17B8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x17BCu; break;
        case 0x17BCu:
            vm->cpu.ip = 0x17BCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x17C0u; break;
        case 0x17C0u:
            vm->cpu.ip = 0x17C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x17C3u; break;
        case 0x17C3u:
            vm->cpu.ip = 0x17C3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17C6u; break;
        case 0x17C6u:
            vm->cpu.ip = 0x17C6u;
            st = pr_vm_call_far(vm, 0x17CBu, 0x00BAu, 0x1509u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17CBu:
            vm->cpu.ip = 0x17CBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x17CEu; break;
        case 0x17CEu:
            vm->cpu.ip = 0x17CEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x17D1u; break;
        case 0x17D1u:
            vm->cpu.ip = 0x17D1u;
            st = pr_vm_call_far(vm, 0x17D6u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17D6u:
            vm->cpu.ip = 0x17D6u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x17D8u; break;
        case 0x17D8u:
            vm->cpu.ip = 0x17D8u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x17D9u; break;
        case 0x17D9u:
            vm->cpu.ip = 0x17D9u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0077_1734(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0077u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0077_1734(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
