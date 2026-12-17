#include "poolrad/batch16d_vm.h"

/* OVL_009E_1656: canonical_seg=0x009E entry=0x1656 reachable_end=0x173D (231 code B, 263 bound B) */
pr_vm_status pr_vm_body_ovl_009e_1656(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1656u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1656u:
            vm->cpu.ip = 0x1656u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1657u; break;
        case 0x1657u:
            vm->cpu.ip = 0x1657u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1659u; break;
        case 0x1659u:
            vm->cpu.ip = 0x1659u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x003Cu));
            pc = 0x165Cu; break;
        case 0x165Cu:
            vm->cpu.ip = 0x165Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x165Fu; break;
        case 0x165Fu:
            vm->cpu.ip = 0x165Fu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1660u; break;
        case 0x1660u:
            vm->cpu.ip = 0x1660u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1661u; break;
        case 0x1661u:
            vm->cpu.ip = 0x1661u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1664u; break;
        case 0x1664u:
            vm->cpu.ip = 0x1664u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1665u; break;
        case 0x1665u:
            vm->cpu.ip = 0x1665u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1666u; break;
        case 0x1666u:
            vm->cpu.ip = 0x1666u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1669u; break;
        case 0x1669u:
            vm->cpu.ip = 0x1669u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x166Au; break;
        case 0x166Au:
            vm->cpu.ip = 0x166Au;
            st = pr_vm_call_far(vm, 0x166Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x166Fu:
            vm->cpu.ip = 0x166Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u))));
            pc = 0x1672u; break;
        case 0x1672u:
            vm->cpu.ip = 0x1672u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6817u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1675u; break;
        case 0x1675u:
            vm->cpu.ip = 0x1675u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x1677u; break;
        case 0x1677u:
            vm->cpu.ip = 0x1677u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1678u; break;
        case 0x1678u:
            vm->cpu.ip = 0x1678u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x167Bu; break;
        case 0x167Bu:
            vm->cpu.ip = 0x167Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x167Eu; break;
        case 0x167Eu:
            vm->cpu.ip = 0x167Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x167Fu; break;
        case 0x167Fu:
            vm->cpu.ip = 0x167Fu;
            st = pr_vm_call_near(vm, 0x1682u, 0x02FAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1682u:
            vm->cpu.ip = 0x1682u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6817u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1687u; break;
        case 0x1687u:
            vm->cpu.ip = 0x1687u;
            pc = pr_cc_e(&vm->cpu) ? 0x1695u : 0x1689u; break;
        case 0x1689u:
            vm->cpu.ip = 0x1689u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x168Du; break;
        case 0x168Du:
            vm->cpu.ip = 0x168Du;
            pc = pr_cc_e(&vm->cpu) ? 0x16B8u : 0x168Fu; break;
        case 0x168Fu:
            vm->cpu.ip = 0x168Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1693u; break;
        case 0x1693u:
            vm->cpu.ip = 0x1693u;
            pc = pr_cc_ne(&vm->cpu) ? 0x16B8u : 0x1695u; break;
        case 0x1695u:
            vm->cpu.ip = 0x1695u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x1698u; break;
        case 0x1698u:
            vm->cpu.ip = 0x1698u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x169Bu; break;
        case 0x169Bu:
            vm->cpu.ip = 0x169Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFC4u));
            pc = 0x169Eu; break;
        case 0x169Eu:
            vm->cpu.ip = 0x169Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x169Fu; break;
        case 0x169Fu:
            vm->cpu.ip = 0x169Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16A0u; break;
        case 0x16A0u:
            vm->cpu.ip = 0x16A0u;
            vm->cpu.di = (uint16_t)(0x1648u);
            pc = 0x16A3u; break;
        case 0x16A3u:
            vm->cpu.ip = 0x16A3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x16A4u; break;
        case 0x16A4u:
            vm->cpu.ip = 0x16A4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16A5u; break;
        case 0x16A5u:
            vm->cpu.ip = 0x16A5u;
            st = pr_vm_call_far(vm, 0x16AAu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16AAu:
            vm->cpu.ip = 0x16AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x16ACu; break;
        case 0x16ACu:
            vm->cpu.ip = 0x16ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16ADu; break;
        case 0x16ADu:
            vm->cpu.ip = 0x16ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x16AFu; break;
        case 0x16AFu:
            vm->cpu.ip = 0x16AFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16B0u; break;
        case 0x16B0u:
            vm->cpu.ip = 0x16B0u;
            st = pr_vm_call_far(vm, 0x16B5u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16B5u:
            vm->cpu.ip = 0x16B5u;
            pc = 0x1737u; break;
        case 0x16B8u:
            vm->cpu.ip = 0x16B8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x16BBu; break;
        case 0x16BBu:
            vm->cpu.ip = 0x16BBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x16BEu; break;
        case 0x16BEu:
            vm->cpu.ip = 0x16BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u))));
            pc = 0x16C1u; break;
        case 0x16C1u:
            vm->cpu.ip = 0x16C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16C2u; break;
        case 0x16C2u:
            vm->cpu.ip = 0x16C2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD3u));
            pc = 0x16C5u; break;
        case 0x16C5u:
            vm->cpu.ip = 0x16C5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16C6u; break;
        case 0x16C6u:
            vm->cpu.ip = 0x16C6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16C7u; break;
        case 0x16C7u:
            vm->cpu.ip = 0x16C7u;
            st = pr_vm_call_far(vm, 0x16CCu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16CCu:
            vm->cpu.ip = 0x16CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x16CEu; break;
        case 0x16CEu:
            vm->cpu.ip = 0x16CEu;
            pc = pr_cc_e(&vm->cpu) ? 0x1700u : 0x16D0u; break;
        case 0x16D0u:
            vm->cpu.ip = 0x16D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u)));
            pc = 0x16D3u; break;
        case 0x16D3u:
            vm->cpu.ip = 0x16D3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0001u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x16D8u; break;
        case 0x16D8u:
            vm->cpu.ip = 0x16D8u;
            pc = pr_cc_be(&vm->cpu) ? 0x16E6u : 0x16DAu; break;
        case 0x16DAu:
            vm->cpu.ip = 0x16DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x16DDu; break;
        case 0x16DDu:
            vm->cpu.ip = 0x16DDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u)));
            pc = 0x16E0u; break;
        case 0x16E0u:
            vm->cpu.ip = 0x16E0u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u)));
            pc = 0x16E4u; break;
        case 0x16E4u:
            vm->cpu.ip = 0x16E4u;
            pc = pr_cc_a(&vm->cpu) ? 0x16ECu : 0x16E6u; break;
        case 0x16E6u:
            vm->cpu.ip = 0x16E6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0012u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x16EAu; break;
        case 0x16EAu:
            vm->cpu.ip = 0x16EAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1700u : 0x16ECu; break;
        case 0x16ECu:
            vm->cpu.ip = 0x16ECu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x16EFu; break;
        case 0x16EFu:
            vm->cpu.ip = 0x16EFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x16F2u; break;
        case 0x16F2u:
            vm->cpu.ip = 0x16F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u))));
            pc = 0x16F5u; break;
        case 0x16F5u:
            vm->cpu.ip = 0x16F5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16F6u; break;
        case 0x16F6u:
            vm->cpu.ip = 0x16F6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD5u)));
            pc = 0x16F9u; break;
        case 0x16F9u:
            vm->cpu.ip = 0x16F9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD3u)));
            pc = 0x16FCu; break;
        case 0x16FCu:
            vm->cpu.ip = 0x16FCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x16FDu; break;
        case 0x16FDu:
            vm->cpu.ip = 0x16FDu;
            st = pr_vm_call_near(vm, 0x1700u, 0x0026u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1700u:
            vm->cpu.ip = 0x1700u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x1703u; break;
        case 0x1703u:
            vm->cpu.ip = 0x1703u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1706u; break;
        case 0x1706u:
            vm->cpu.ip = 0x1706u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u))));
            pc = 0x1709u; break;
        case 0x1709u:
            vm->cpu.ip = 0x1709u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x170Au; break;
        case 0x170Au:
            vm->cpu.ip = 0x170Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x170Du; break;
        case 0x170Du:
            vm->cpu.ip = 0x170Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x1710u; break;
        case 0x1710u:
            vm->cpu.ip = 0x1710u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1711u; break;
        case 0x1711u:
            vm->cpu.ip = 0x1711u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x1714u; break;
        case 0x1714u:
            vm->cpu.ip = 0x1714u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1715u; break;
        case 0x1715u:
            vm->cpu.ip = 0x1715u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1716u; break;
        case 0x1716u:
            vm->cpu.ip = 0x1716u;
            st = pr_vm_call_near(vm, 0x1719u, 0x0E52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1719u:
            vm->cpu.ip = 0x1719u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x171Du; break;
        case 0x171Du:
            vm->cpu.ip = 0x171Du;
            pc = pr_cc_e(&vm->cpu) ? 0x1737u : 0x171Fu; break;
        case 0x171Fu:
            vm->cpu.ip = 0x171Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x1722u; break;
        case 0x1722u:
            vm->cpu.ip = 0x1722u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x1725u; break;
        case 0x1725u:
            vm->cpu.ip = 0x1725u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1727u; break;
        case 0x1727u:
            vm->cpu.ip = 0x1727u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1728u; break;
        case 0x1728u:
            vm->cpu.ip = 0x1728u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x172Bu; break;
        case 0x172Bu:
            vm->cpu.ip = 0x172Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x172Cu; break;
        case 0x172Cu:
            vm->cpu.ip = 0x172Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x172Du; break;
        case 0x172Du:
            vm->cpu.ip = 0x172Du;
            st = pr_vm_call_far(vm, 0x1732u, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1732u:
            vm->cpu.ip = 0x1732u;
            st = pr_vm_call_far(vm, 0x1737u, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1737u:
            vm->cpu.ip = 0x1737u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1739u; break;
        case 0x1739u:
            vm->cpu.ip = 0x1739u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x173Au; break;
        case 0x173Au:
            vm->cpu.ip = 0x173Au;
            pr_vm_retf(vm, 0x0014u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_1656(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_009e_1656(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
