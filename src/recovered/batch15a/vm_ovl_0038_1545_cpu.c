#include "poolrad/batch15a_vm.h"

/* OVL_0038_1545: canonical_seg=0x0038 entry=0x1545 reachable_end=0x15DE (153 code B, 166 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1545(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1545u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1545u:
            vm->cpu.ip = 0x1545u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1546u; break;
        case 0x1546u:
            vm->cpu.ip = 0x1546u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1548u; break;
        case 0x1548u:
            vm->cpu.ip = 0x1548u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x154Bu; break;
        case 0x154Bu:
            vm->cpu.ip = 0x154Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x154Eu; break;
        case 0x154Eu:
            vm->cpu.ip = 0x154Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1553u; break;
        case 0x1553u:
            vm->cpu.ip = 0x1553u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x1557u; break;
        case 0x1557u:
            vm->cpu.ip = 0x1557u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x155Bu; break;
        case 0x155Bu:
            vm->cpu.ip = 0x155Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x155Eu; break;
        case 0x155Eu:
            vm->cpu.ip = 0x155Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x1562u; break;
        case 0x1562u:
            vm->cpu.ip = 0x1562u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1566u; break;
        case 0x1566u:
            vm->cpu.ip = 0x1566u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x156Au; break;
        case 0x156Au:
            vm->cpu.ip = 0x156Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x156Cu; break;
        case 0x156Cu:
            vm->cpu.ip = 0x156Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x156Du; break;
        case 0x156Du:
            vm->cpu.ip = 0x156Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x1570u; break;
        case 0x1570u:
            vm->cpu.ip = 0x1570u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1571u; break;
        case 0x1571u:
            vm->cpu.ip = 0x1571u;
            st = pr_vm_call_far(vm, 0x1576u, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1576u:
            vm->cpu.ip = 0x1576u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1578u; break;
        case 0x1578u:
            vm->cpu.ip = 0x1578u;
            pc = pr_cc_ne(&vm->cpu) ? 0x15D8u : 0x157Au; break;
        case 0x157Au:
            vm->cpu.ip = 0x157Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x157Eu; break;
        case 0x157Eu:
            vm->cpu.ip = 0x157Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1582u; break;
        case 0x1582u:
            vm->cpu.ip = 0x1582u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x1585u; break;
        case 0x1585u:
            vm->cpu.ip = 0x1585u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1586u; break;
        case 0x1586u:
            vm->cpu.ip = 0x1586u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1587u; break;
        case 0x1587u:
            vm->cpu.ip = 0x1587u;
            vm->cpu.di = (uint16_t)(0x152Fu);
            pc = 0x158Au; break;
        case 0x158Au:
            vm->cpu.ip = 0x158Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x158Bu; break;
        case 0x158Bu:
            vm->cpu.ip = 0x158Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x158Cu; break;
        case 0x158Cu:
            vm->cpu.ip = 0x158Cu;
            st = pr_vm_call_far(vm, 0x1591u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1591u:
            vm->cpu.ip = 0x1591u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1593u; break;
        case 0x1593u:
            vm->cpu.ip = 0x1593u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1594u; break;
        case 0x1594u:
            vm->cpu.ip = 0x1594u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1596u; break;
        case 0x1596u:
            vm->cpu.ip = 0x1596u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1597u; break;
        case 0x1597u:
            vm->cpu.ip = 0x1597u;
            st = pr_vm_call_far(vm, 0x159Cu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x159Cu:
            vm->cpu.ip = 0x159Cu;
            st = pr_vm_call_far(vm, 0x15A1u, 0x0709u, 0x0DBEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15A1u:
            vm->cpu.ip = 0x15A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x15A5u; break;
        case 0x15A5u:
            vm->cpu.ip = 0x15A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x15A9u; break;
        case 0x15A9u:
            vm->cpu.ip = 0x15A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x37u));
            pc = 0x15ABu; break;
        case 0x15ABu:
            vm->cpu.ip = 0x15ABu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15ACu; break;
        case 0x15ACu:
            vm->cpu.ip = 0x15ACu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x15AEu; break;
        case 0x15AEu:
            vm->cpu.ip = 0x15AEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15AFu; break;
        case 0x15AFu:
            vm->cpu.ip = 0x15AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x15B1u; break;
        case 0x15B1u:
            vm->cpu.ip = 0x15B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15B2u; break;
        case 0x15B2u:
            vm->cpu.ip = 0x15B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x15B4u; break;
        case 0x15B4u:
            vm->cpu.ip = 0x15B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15B5u; break;
        case 0x15B5u:
            vm->cpu.ip = 0x15B5u;
            st = pr_vm_call_far(vm, 0x15BAu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15BAu:
            vm->cpu.ip = 0x15BAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x15BEu; break;
        case 0x15BEu:
            vm->cpu.ip = 0x15BEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x15C2u; break;
        case 0x15C2u:
            vm->cpu.ip = 0x15C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x15C4u; break;
        case 0x15C4u:
            vm->cpu.ip = 0x15C4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15C5u; break;
        case 0x15C5u:
            vm->cpu.ip = 0x15C5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x15C8u; break;
        case 0x15C8u:
            vm->cpu.ip = 0x15C8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x15C9u; break;
        case 0x15C9u:
            vm->cpu.ip = 0x15C9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15CAu; break;
        case 0x15CAu:
            vm->cpu.ip = 0x15CAu;
            vm->cpu.di = (uint16_t)(0x153Bu);
            pc = 0x15CDu; break;
        case 0x15CDu:
            vm->cpu.ip = 0x15CDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x15CEu; break;
        case 0x15CEu:
            vm->cpu.ip = 0x15CEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15CFu; break;
        case 0x15CFu:
            vm->cpu.ip = 0x15CFu;
            st = pr_vm_call_far(vm, 0x15D4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15D4u:
            vm->cpu.ip = 0x15D4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x15D5u; break;
        case 0x15D5u:
            vm->cpu.ip = 0x15D5u;
            st = pr_vm_call_near(vm, 0x15D8u, 0x0058u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15D8u:
            vm->cpu.ip = 0x15D8u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x15DAu; break;
        case 0x15DAu:
            vm->cpu.ip = 0x15DAu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x15DBu; break;
        case 0x15DBu:
            vm->cpu.ip = 0x15DBu;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1545(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_1545(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
