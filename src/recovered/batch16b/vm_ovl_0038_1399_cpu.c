#include "poolrad/batch16b_vm.h"

/* OVL_0038_1399: canonical_seg=0x0038 entry=0x1399 reachable_end=0x1452 (185 code B, 185 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1399(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1399u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1399u:
            vm->cpu.ip = 0x1399u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x139Au; break;
        case 0x139Au:
            vm->cpu.ip = 0x139Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x139Cu; break;
        case 0x139Cu:
            vm->cpu.ip = 0x139Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0010u));
            pc = 0x139Fu; break;
        case 0x139Fu:
            vm->cpu.ip = 0x139Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x681Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x13A4u; break;
        case 0x13A4u:
            vm->cpu.ip = 0x13A4u;
            pc = pr_cc_e(&vm->cpu) ? 0x13A9u : 0x13A6u; break;
        case 0x13A6u:
            vm->cpu.ip = 0x13A6u;
            pc = 0x144Cu; break;
        case 0x13A9u:
            vm->cpu.ip = 0x13A9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x13ACu; break;
        case 0x13ACu:
            vm->cpu.ip = 0x13ACu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x13AFu; break;
        case 0x13AFu:
            vm->cpu.ip = 0x13AFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x13B2u; break;
        case 0x13B2u:
            vm->cpu.ip = 0x13B2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13B3u; break;
        case 0x13B3u:
            vm->cpu.ip = 0x13B3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13B4u; break;
        case 0x13B4u:
            vm->cpu.ip = 0x13B4u;
            vm->cpu.di = (uint16_t)(0x1382u);
            pc = 0x13B7u; break;
        case 0x13B7u:
            vm->cpu.ip = 0x13B7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x13B8u; break;
        case 0x13B8u:
            vm->cpu.ip = 0x13B8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13B9u; break;
        case 0x13B9u:
            vm->cpu.ip = 0x13B9u;
            st = pr_vm_call_far(vm, 0x13BEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13BEu:
            vm->cpu.ip = 0x13BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x13C0u; break;
        case 0x13C0u:
            vm->cpu.ip = 0x13C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13C1u; break;
        case 0x13C1u:
            vm->cpu.ip = 0x13C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x13C3u; break;
        case 0x13C3u:
            vm->cpu.ip = 0x13C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13C4u; break;
        case 0x13C4u:
            vm->cpu.ip = 0x13C4u;
            st = pr_vm_call_far(vm, 0x13C9u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13C9u:
            vm->cpu.ip = 0x13C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x13CCu; break;
        case 0x13CCu:
            vm->cpu.ip = 0x13CCu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0015u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x13D1u; break;
        case 0x13D1u:
            vm->cpu.ip = 0x13D1u;
            pc = pr_cc_be(&vm->cpu) ? 0x13DDu : 0x13D3u; break;
        case 0x13D3u:
            vm->cpu.ip = 0x13D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x13D6u; break;
        case 0x13D6u:
            vm->cpu.ip = 0x13D6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0015u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), 0x02u))); }
            pc = 0x13DBu; break;
        case 0x13DBu:
            vm->cpu.ip = 0x13DBu;
            pc = 0x13E5u; break;
        case 0x13DDu:
            vm->cpu.ip = 0x13DDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x13E0u; break;
        case 0x13E0u:
            vm->cpu.ip = 0x13E0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u), (uint8_t)(0x00u));
            pc = 0x13E5u; break;
        case 0x13E5u:
            vm->cpu.ip = 0x13E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x13E8u; break;
        case 0x13E8u:
            vm->cpu.ip = 0x13E8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0015u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x13EDu; break;
        case 0x13EDu:
            vm->cpu.ip = 0x13EDu;
            pc = pr_cc_ae(&vm->cpu) ? 0x13F7u : 0x13EFu; break;
        case 0x13EFu:
            vm->cpu.ip = 0x13EFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x13F2u; break;
        case 0x13F2u:
            vm->cpu.ip = 0x13F2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u), (uint8_t)(0x03u));
            pc = 0x13F7u; break;
        case 0x13F7u:
            vm->cpu.ip = 0x13F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x13FAu; break;
        case 0x13FAu:
            vm->cpu.ip = 0x13FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x13FEu; break;
        case 0x13FEu:
            vm->cpu.ip = 0x13FEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1400u; break;
        case 0x1400u:
            vm->cpu.ip = 0x1400u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1402u; break;
        case 0x1402u:
            vm->cpu.ip = 0x1402u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1404u; break;
        case 0x1404u:
            vm->cpu.ip = 0x1404u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0x0001u);
            pc = 0x1407u; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            pc = pr_cc_le(&vm->cpu) ? 0x1430u : 0x1409u; break;
        case 0x1409u:
            vm->cpu.ip = 0x1409u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x140Cu; break;
        case 0x140Cu:
            vm->cpu.ip = 0x140Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), 0x10u))); }
            pc = 0x1411u; break;
        case 0x1411u:
            vm->cpu.ip = 0x1411u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1414u; break;
        case 0x1414u:
            vm->cpu.ip = 0x1414u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1417u; break;
        case 0x1417u:
            vm->cpu.ip = 0x1417u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x39u));
            pc = 0x1419u; break;
        case 0x1419u:
            vm->cpu.ip = 0x1419u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x141Au; break;
        case 0x141Au:
            vm->cpu.ip = 0x141Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x141Du; break;
        case 0x141Du:
            vm->cpu.ip = 0x141Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x1421u; break;
        case 0x1421u:
            vm->cpu.ip = 0x1421u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1422u; break;
        case 0x1422u:
            vm->cpu.ip = 0x1422u;
            vm->cpu.ax = (uint16_t)(0xA8C0u);
            pc = 0x1425u; break;
        case 0x1425u:
            vm->cpu.ip = 0x1425u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1426u; break;
        case 0x1426u:
            vm->cpu.ip = 0x1426u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1427u; break;
        case 0x1427u:
            vm->cpu.ip = 0x1427u;
            st = pr_vm_call_near(vm, 0x142Au, 0x001Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x142Au:
            vm->cpu.ip = 0x142Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x142Cu; break;
        case 0x142Cu:
            vm->cpu.ip = 0x142Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x142Eu : 0x142Eu; break;
        case 0x142Eu:
            vm->cpu.ip = 0x142Eu;
            pc = 0x144Cu; break;
        case 0x1430u:
            vm->cpu.ip = 0x1430u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1433u; break;
        case 0x1433u:
            vm->cpu.ip = 0x1433u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1436u; break;
        case 0x1436u:
            vm->cpu.ip = 0x1436u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1438u; break;
        case 0x1438u:
            vm->cpu.ip = 0x1438u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1439u; break;
        case 0x1439u:
            vm->cpu.ip = 0x1439u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF1u));
            pc = 0x143Cu; break;
        case 0x143Cu:
            vm->cpu.ip = 0x143Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x143Du; break;
        case 0x143Du:
            vm->cpu.ip = 0x143Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x143Eu; break;
        case 0x143Eu:
            vm->cpu.ip = 0x143Eu;
            vm->cpu.di = (uint16_t)(0x138Au);
            pc = 0x1441u; break;
        case 0x1441u:
            vm->cpu.ip = 0x1441u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1442u; break;
        case 0x1442u:
            vm->cpu.ip = 0x1442u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1443u; break;
        case 0x1443u:
            vm->cpu.ip = 0x1443u;
            st = pr_vm_call_far(vm, 0x1448u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1448u:
            vm->cpu.ip = 0x1448u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1449u; break;
        case 0x1449u:
            vm->cpu.ip = 0x1449u;
            st = pr_vm_call_near(vm, 0x144Cu, 0x0058u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x144Cu:
            vm->cpu.ip = 0x144Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x144Eu; break;
        case 0x144Eu:
            vm->cpu.ip = 0x144Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x144Fu; break;
        case 0x144Fu:
            vm->cpu.ip = 0x144Fu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1399(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_1399(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
