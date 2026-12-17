#include "poolrad/batch16a_vm.h"

/* OVL_0025_1684: canonical_seg=0x0025 entry=0x1684 reachable_end=0x1788 (260 code B, 260 bound B) */
pr_vm_status pr_vm_body_ovl_0025_1684(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1684u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1684u:
            vm->cpu.ip = 0x1684u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1685u; break;
        case 0x1685u:
            vm->cpu.ip = 0x1685u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1687u; break;
        case 0x1687u:
            vm->cpu.ip = 0x1687u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0156u));
            pc = 0x168Bu; break;
        case 0x168Bu:
            vm->cpu.ip = 0x168Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x168Eu; break;
        case 0x168Eu:
            vm->cpu.ip = 0x168Eu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x168Fu; break;
        case 0x168Fu:
            vm->cpu.ip = 0x168Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1690u; break;
        case 0x1690u:
            vm->cpu.ip = 0x1690u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x1693u; break;
        case 0x1693u:
            vm->cpu.ip = 0x1693u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1694u; break;
        case 0x1694u:
            vm->cpu.ip = 0x1694u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1695u; break;
        case 0x1695u:
            vm->cpu.ip = 0x1695u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x1698u; break;
        case 0x1698u:
            vm->cpu.ip = 0x1698u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1699u; break;
        case 0x1699u:
            vm->cpu.ip = 0x1699u;
            st = pr_vm_call_far(vm, 0x169Eu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x169Eu:
            vm->cpu.ip = 0x169Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x16A1u; break;
        case 0x16A1u:
            vm->cpu.ip = 0x16A1u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x16A2u; break;
        case 0x16A2u:
            vm->cpu.ip = 0x16A2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16A3u; break;
        case 0x16A3u:
            vm->cpu.ip = 0x16A3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x16A7u; break;
        case 0x16A7u:
            vm->cpu.ip = 0x16A7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16A8u; break;
        case 0x16A8u:
            vm->cpu.ip = 0x16A8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16A9u; break;
        case 0x16A9u:
            vm->cpu.ip = 0x16A9u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x16ACu; break;
        case 0x16ACu:
            vm->cpu.ip = 0x16ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16ADu; break;
        case 0x16ADu:
            vm->cpu.ip = 0x16ADu;
            st = pr_vm_call_far(vm, 0x16B2u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16B2u:
            vm->cpu.ip = 0x16B2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x16B6u; break;
        case 0x16B6u:
            vm->cpu.ip = 0x16B6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16B7u; break;
        case 0x16B7u:
            vm->cpu.ip = 0x16B7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16B8u; break;
        case 0x16B8u:
            vm->cpu.ip = 0x16B8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEADu));
            pc = 0x16BCu; break;
        case 0x16BCu:
            vm->cpu.ip = 0x16BCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16BDu; break;
        case 0x16BDu:
            vm->cpu.ip = 0x16BDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16BEu; break;
        case 0x16BEu:
            vm->cpu.ip = 0x16BEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x16BFu; break;
        case 0x16BFu:
            vm->cpu.ip = 0x16BFu;
            st = pr_vm_call_near(vm, 0x16C2u, 0x156Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16C2u:
            vm->cpu.ip = 0x16C2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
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
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED6u));
            pc = 0x16CBu; break;
        case 0x16CBu:
            vm->cpu.ip = 0x16CBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16CCu; break;
        case 0x16CCu:
            vm->cpu.ip = 0x16CCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16CDu; break;
        case 0x16CDu:
            vm->cpu.ip = 0x16CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x16D0u; break;
        case 0x16D0u:
            vm->cpu.ip = 0x16D0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16D1u; break;
        case 0x16D1u:
            vm->cpu.ip = 0x16D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x16D4u; break;
        case 0x16D4u:
            vm->cpu.ip = 0x16D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16D5u; break;
        case 0x16D5u:
            vm->cpu.ip = 0x16D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x16D8u; break;
        case 0x16D8u:
            vm->cpu.ip = 0x16D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16D9u; break;
        case 0x16D9u:
            vm->cpu.ip = 0x16D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x16DBu; break;
        case 0x16DBu:
            vm->cpu.ip = 0x16DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16DCu; break;
        case 0x16DCu:
            vm->cpu.ip = 0x16DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x16DFu; break;
        case 0x16DFu:
            vm->cpu.ip = 0x16DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16E0u; break;
        case 0x16E0u:
            vm->cpu.ip = 0x16E0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEAAu));
            pc = 0x16E4u; break;
        case 0x16E4u:
            vm->cpu.ip = 0x16E4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x16E5u; break;
        case 0x16E5u:
            vm->cpu.ip = 0x16E5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x16E6u; break;
        case 0x16E6u:
            vm->cpu.ip = 0x16E6u;
            st = pr_vm_call_far(vm, 0x16EBu, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16EBu:
            vm->cpu.ip = 0x16EBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEABu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x16EFu; break;
        case 0x16EFu:
            vm->cpu.ip = 0x16EFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEAAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x16F4u; break;
        case 0x16F4u:
            vm->cpu.ip = 0x16F4u;
            pc = pr_cc_e(&vm->cpu) ? 0x1712u : 0x16F6u; break;
        case 0x16F6u:
            vm->cpu.ip = 0x16F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEABu))));
            pc = 0x16FAu; break;
        case 0x16FAu:
            vm->cpu.ip = 0x16FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16FBu; break;
        case 0x16FBu:
            vm->cpu.ip = 0x16FBu;
            st = pr_vm_call_far(vm, 0x1700u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1700u:
            vm->cpu.ip = 0x1700u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1704u; break;
        case 0x1704u:
            vm->cpu.ip = 0x1704u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1708u; break;
        case 0x1708u:
            vm->cpu.ip = 0x1708u;
            st = pr_vm_call_far(vm, 0x170Du, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x170Du:
            vm->cpu.ip = 0x170Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEABu), (uint8_t)(0x00u));
            pc = 0x1712u; break;
        case 0x1712u:
            vm->cpu.ip = 0x1712u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEABu))));
            pc = 0x1716u; break;
        case 0x1716u:
            vm->cpu.ip = 0x1716u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1717u; break;
        case 0x1717u:
            vm->cpu.ip = 0x1717u;
            vm->cpu.di = (uint16_t)(0x1664u);
            pc = 0x171Au; break;
        case 0x171Au:
            vm->cpu.ip = 0x171Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x171Bu; break;
        case 0x171Bu:
            vm->cpu.ip = 0x171Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x171Cu; break;
        case 0x171Cu:
            vm->cpu.ip = 0x171Cu;
            st = pr_vm_call_far(vm, 0x1721u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1721u:
            vm->cpu.ip = 0x1721u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1730u : 0x1723u; break;
        case 0x1723u:
            vm->cpu.ip = 0x1723u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEABu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Du); }
            pc = 0x1728u; break;
        case 0x1728u:
            vm->cpu.ip = 0x1728u;
            pc = pr_cc_ne(&vm->cpu) ? 0x16C2u : 0x172Au; break;
        case 0x172Au:
            vm->cpu.ip = 0x172Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x172Eu; break;
        case 0x172Eu:
            vm->cpu.ip = 0x172Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x16C2u : 0x1730u; break;
        case 0x1730u:
            vm->cpu.ip = 0x1730u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEABu))));
            pc = 0x1734u; break;
        case 0x1734u:
            vm->cpu.ip = 0x1734u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x1736u; break;
        case 0x1736u:
            vm->cpu.ip = 0x1736u;
            pc = pr_cc_ne(&vm->cpu) ? 0x173Eu : 0x1738u; break;
        case 0x1738u:
            vm->cpu.ip = 0x1738u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x173Cu; break;
        case 0x173Cu:
            vm->cpu.ip = 0x173Cu;
            pc = 0x177Fu; break;
        case 0x173Eu:
            vm->cpu.ip = 0x173Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEACu), (uint8_t)(0x01u));
            pc = 0x1743u; break;
        case 0x1743u:
            vm->cpu.ip = 0x1743u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEACu))));
            pc = 0x1747u; break;
        case 0x1747u:
            vm->cpu.ip = 0x1747u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEADu)));
            pc = 0x174Bu; break;
        case 0x174Bu:
            vm->cpu.ip = 0x174Bu;
            pc = pr_cc_a(&vm->cpu) ? 0x1765u : 0x174Du; break;
        case 0x174Du:
            vm->cpu.ip = 0x174Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEACu))));
            pc = 0x1751u; break;
        case 0x1751u:
            vm->cpu.ip = 0x1751u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1753u; break;
        case 0x1753u:
            vm->cpu.ip = 0x1753u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1755u; break;
        case 0x1755u:
            vm->cpu.ip = 0x1755u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFEADu))));
            pc = 0x1759u; break;
        case 0x1759u:
            vm->cpu.ip = 0x1759u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEABu)));
            pc = 0x175Du; break;
        case 0x175Du:
            vm->cpu.ip = 0x175Du;
            pc = pr_cc_e(&vm->cpu) ? 0x1765u : 0x175Fu; break;
        case 0x175Fu:
            vm->cpu.ip = 0x175Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEACu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1763u; break;
        case 0x1763u:
            vm->cpu.ip = 0x1763u;
            pc = 0x1743u; break;
        case 0x1765u:
            vm->cpu.ip = 0x1765u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEACu))));
            pc = 0x1769u; break;
        case 0x1769u:
            vm->cpu.ip = 0x1769u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEADu)));
            pc = 0x176Du; break;
        case 0x176Du:
            vm->cpu.ip = 0x176Du;
            pc = pr_cc_a(&vm->cpu) ? 0x177Bu : 0x176Fu; break;
        case 0x176Fu:
            vm->cpu.ip = 0x176Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEACu))));
            pc = 0x1773u; break;
        case 0x1773u:
            vm->cpu.ip = 0x1773u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1775u; break;
        case 0x1775u:
            vm->cpu.ip = 0x1775u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x1776u; break;
        case 0x1776u:
            vm->cpu.ip = 0x1776u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1779u; break;
        case 0x1779u:
            vm->cpu.ip = 0x1779u;
            pc = 0x177Fu; break;
        case 0x177Bu:
            vm->cpu.ip = 0x177Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0xFFu));
            pc = 0x177Fu; break;
        case 0x177Fu:
            vm->cpu.ip = 0x177Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1782u; break;
        case 0x1782u:
            vm->cpu.ip = 0x1782u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1784u; break;
        case 0x1784u:
            vm->cpu.ip = 0x1784u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1785u; break;
        case 0x1785u:
            vm->cpu.ip = 0x1785u;
            pr_vm_retf(vm, 0x0012u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0025_1684(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0025_1684(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
