#include "poolrad/recovered/batch8a_vm.h"

/* OVL_0025_156D: canonical_seg=0x0025 entry=0x156D reachable_end=0x1664 (247 code B, 279 bound B) */
pr_vm_status pr_vm_body_ovl_0025_156d(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x156Du;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x156Du:
            vm->cpu.ip = 0x156Du;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x156Eu; break;
        case 0x156Eu:
            vm->cpu.ip = 0x156Eu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1570u; break;
        case 0x1570u:
            vm->cpu.ip = 0x1570u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0202u));
            pc = 0x1574u; break;
        case 0x1574u:
            vm->cpu.ip = 0x1574u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1577u; break;
        case 0x1577u:
            vm->cpu.ip = 0x1577u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x157Bu; break;
        case 0x157Bu:
            vm->cpu.ip = 0x157Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x157Eu; break;
        case 0x157Eu:
            vm->cpu.ip = 0x157Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1581u; break;
        case 0x1581u:
            vm->cpu.ip = 0x1581u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1584u; break;
        case 0x1584u:
            vm->cpu.ip = 0x1584u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1586u; break;
        case 0x1586u:
            vm->cpu.ip = 0x1586u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1589u; break;
        case 0x1589u:
            vm->cpu.ip = 0x1589u;
            pc = pr_cc_be(&vm->cpu) ? 0x158Eu : 0x158Bu; break;
        case 0x158Bu:
            vm->cpu.ip = 0x158Bu;
            pc = 0x165Eu; break;
        case 0x158Eu:
            vm->cpu.ip = 0x158Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1591u; break;
        case 0x1591u:
            vm->cpu.ip = 0x1591u;
            pc = 0x1596u; break;
        case 0x1593u:
            vm->cpu.ip = 0x1593u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1596u; break;
        case 0x1596u:
            vm->cpu.ip = 0x1596u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1599u; break;
        case 0x1599u:
            vm->cpu.ip = 0x1599u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x159Bu; break;
        case 0x159Bu:
            vm->cpu.ip = 0x159Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x159Eu; break;
        case 0x159Eu:
            vm->cpu.ip = 0x159Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x15A0u; break;
        case 0x15A0u:
            vm->cpu.ip = 0x15A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x15A3u; break;
        case 0x15A3u:
            vm->cpu.ip = 0x15A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15A4u; break;
        case 0x15A4u:
            vm->cpu.ip = 0x15A4u;
            vm->cpu.di = (uint16_t)(0x154Du);
            pc = 0x15A7u; break;
        case 0x15A7u:
            vm->cpu.ip = 0x15A7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x15A8u; break;
        case 0x15A8u:
            vm->cpu.ip = 0x15A8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15A9u; break;
        case 0x15A9u:
            vm->cpu.ip = 0x15A9u;
            st = pr_vm_call_far(vm, 0x15AEu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15AEu:
            vm->cpu.ip = 0x15AEu;
            pc = pr_cc_e(&vm->cpu) ? 0x15D1u : 0x15B0u; break;
        case 0x15B0u:
            vm->cpu.ip = 0x15B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x15B3u; break;
        case 0x15B3u:
            vm->cpu.ip = 0x15B3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15B5u; break;
        case 0x15B5u:
            vm->cpu.ip = 0x15B5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x15B8u; break;
        case 0x15B8u:
            vm->cpu.ip = 0x15B8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x15BAu; break;
        case 0x15BAu:
            vm->cpu.ip = 0x15BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x15BDu; break;
        case 0x15BDu:
            vm->cpu.ip = 0x15BDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15BFu; break;
        case 0x15BFu:
            vm->cpu.ip = 0x15BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0020u));
            pc = 0x15C2u; break;
        case 0x15C2u:
            vm->cpu.ip = 0x15C2u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x15C4u; break;
        case 0x15C4u:
            vm->cpu.ip = 0x15C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x15C7u; break;
        case 0x15C7u:
            vm->cpu.ip = 0x15C7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15C9u; break;
        case 0x15C9u:
            vm->cpu.ip = 0x15C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x15CCu; break;
        case 0x15CCu:
            vm->cpu.ip = 0x15CCu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x15CEu; break;
        case 0x15CEu:
            vm->cpu.ip = 0x15CEu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x15D1u; break;
        case 0x15D1u:
            vm->cpu.ip = 0x15D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x15D4u; break;
        case 0x15D4u:
            vm->cpu.ip = 0x15D4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15D6u; break;
        case 0x15D6u:
            vm->cpu.ip = 0x15D6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x15D9u; break;
        case 0x15D9u:
            vm->cpu.ip = 0x15D9u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x15DBu; break;
        case 0x15DBu:
            vm->cpu.ip = 0x15DBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Eu); }
            pc = 0x15DFu; break;
        case 0x15DFu:
            vm->cpu.ip = 0x15DFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1653u : 0x15E1u; break;
        case 0x15E1u:
            vm->cpu.ip = 0x15E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x15E4u; break;
        case 0x15E4u:
            vm->cpu.ip = 0x15E4u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x15E5u; break;
        case 0x15E5u:
            vm->cpu.ip = 0x15E5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x15E6u; break;
        case 0x15E6u:
            vm->cpu.ip = 0x15E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x15E9u; break;
        case 0x15E9u:
            vm->cpu.ip = 0x15E9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15EBu; break;
        case 0x15EBu:
            vm->cpu.ip = 0x15EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15ECu; break;
        case 0x15ECu:
            vm->cpu.ip = 0x15ECu;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x15EFu; break;
        case 0x15EFu:
            vm->cpu.ip = 0x15EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x15F0u; break;
        case 0x15F0u:
            vm->cpu.ip = 0x15F0u;
            st = pr_vm_call_far(vm, 0x15F5u, 0x0AF8u, 0x0CBCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15F5u:
            vm->cpu.ip = 0x15F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x15F8u; break;
        case 0x15F8u:
            vm->cpu.ip = 0x15F8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15FAu; break;
        case 0x15FAu:
            vm->cpu.ip = 0x15FAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x15FDu; break;
        case 0x15FDu:
            vm->cpu.ip = 0x15FDu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x15FFu; break;
        case 0x15FFu:
            vm->cpu.ip = 0x15FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1602u; break;
        case 0x1602u:
            vm->cpu.ip = 0x1602u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1603u; break;
        case 0x1603u:
            vm->cpu.ip = 0x1603u;
            st = pr_vm_call_far(vm, 0x1608u, 0x0AF8u, 0x182Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1608u:
            vm->cpu.ip = 0x1608u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x160Au; break;
        case 0x160Au:
            vm->cpu.ip = 0x160Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x160Du; break;
        case 0x160Du:
            vm->cpu.ip = 0x160Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x160Fu; break;
        case 0x160Fu:
            vm->cpu.ip = 0x160Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1612u; break;
        case 0x1612u:
            vm->cpu.ip = 0x1612u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1614u; break;
        case 0x1614u:
            vm->cpu.ip = 0x1614u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1617u; break;
        case 0x1617u:
            vm->cpu.ip = 0x1617u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFEu));
            pc = 0x161Bu; break;
        case 0x161Bu:
            vm->cpu.ip = 0x161Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x161Cu; break;
        case 0x161Cu:
            vm->cpu.ip = 0x161Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x161Du; break;
        case 0x161Du:
            vm->cpu.ip = 0x161Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1620u; break;
        case 0x1620u:
            vm->cpu.ip = 0x1620u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1621u; break;
        case 0x1621u:
            vm->cpu.ip = 0x1621u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1622u; break;
        case 0x1622u:
            vm->cpu.ip = 0x1622u;
            st = pr_vm_call_far(vm, 0x1627u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1627u:
            vm->cpu.ip = 0x1627u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x162Bu; break;
        case 0x162Bu:
            vm->cpu.ip = 0x162Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x162Cu; break;
        case 0x162Cu:
            vm->cpu.ip = 0x162Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x162Du; break;
        case 0x162Du:
            vm->cpu.ip = 0x162Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1630u; break;
        case 0x1630u:
            vm->cpu.ip = 0x1630u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1632u; break;
        case 0x1632u:
            vm->cpu.ip = 0x1632u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x1635u; break;
        case 0x1635u:
            vm->cpu.ip = 0x1635u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1637u; break;
        case 0x1637u:
            vm->cpu.ip = 0x1637u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x163Au; break;
        case 0x163Au:
            vm->cpu.ip = 0x163Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x163Bu; break;
        case 0x163Bu:
            vm->cpu.ip = 0x163Bu;
            st = pr_vm_call_far(vm, 0x1640u, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1640u:
            vm->cpu.ip = 0x1640u;
            st = pr_vm_call_far(vm, 0x1645u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1645u:
            vm->cpu.ip = 0x1645u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1648u; break;
        case 0x1648u:
            vm->cpu.ip = 0x1648u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1649u; break;
        case 0x1649u:
            vm->cpu.ip = 0x1649u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x164Au; break;
        case 0x164Au:
            vm->cpu.ip = 0x164Au;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x164Du; break;
        case 0x164Du:
            vm->cpu.ip = 0x164Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x164Eu; break;
        case 0x164Eu:
            vm->cpu.ip = 0x164Eu;
            st = pr_vm_call_far(vm, 0x1653u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1653u:
            vm->cpu.ip = 0x1653u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1656u; break;
        case 0x1656u:
            vm->cpu.ip = 0x1656u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1659u; break;
        case 0x1659u:
            vm->cpu.ip = 0x1659u;
            pc = pr_cc_e(&vm->cpu) ? 0x165Eu : 0x165Bu; break;
        case 0x165Bu:
            vm->cpu.ip = 0x165Bu;
            pc = 0x1593u; break;
        case 0x165Eu:
            vm->cpu.ip = 0x165Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1660u; break;
        case 0x1660u:
            vm->cpu.ip = 0x1660u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1661u; break;
        case 0x1661u:
            vm->cpu.ip = 0x1661u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0025_156d(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0025u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0025_156d(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
