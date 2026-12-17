#include "poolrad/batch16c_vm.h"

/* OVL_0086_13D8: canonical_seg=0x0086 entry=0x13D8 reachable_end=0x1438 (96 code B, 97 bound B) */
pr_vm_status pr_vm_body_ovl_0086_13d8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x13D8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x13D8u:
            vm->cpu.ip = 0x13D8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x13D9u; break;
        case 0x13D9u:
            vm->cpu.ip = 0x13D9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x13DBu; break;
        case 0x13DBu:
            vm->cpu.ip = 0x13DBu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x13DEu; break;
        case 0x13DEu:
            vm->cpu.ip = 0x13DEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x13E2u; break;
        case 0x13E2u:
            vm->cpu.ip = 0x13E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u))));
            pc = 0x13E6u; break;
        case 0x13E6u:
            vm->cpu.ip = 0x13E6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x13E9u; break;
        case 0x13E9u:
            vm->cpu.ip = 0x13E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x13EBu; break;
        case 0x13EBu:
            vm->cpu.ip = 0x13EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13ECu; break;
        case 0x13ECu:
            vm->cpu.ip = 0x13ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x13EEu; break;
        case 0x13EEu:
            vm->cpu.ip = 0x13EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13EFu; break;
        case 0x13EFu:
            vm->cpu.ip = 0x13EFu;
            st = pr_vm_call_far(vm, 0x13F4u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13F4u:
            vm->cpu.ip = 0x13F4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x13F8u; break;
        case 0x13F8u:
            vm->cpu.ip = 0x13F8u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0015u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x13FCu; break;
        case 0x13FCu:
            vm->cpu.ip = 0x13FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x1400u; break;
        case 0x1400u:
            vm->cpu.ip = 0x1400u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0015u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x19u); }
            pc = 0x1405u; break;
        case 0x1405u:
            vm->cpu.ip = 0x1405u;
            pc = pr_cc_be(&vm->cpu) ? 0x1410u : 0x1407u; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x140Bu; break;
        case 0x140Bu:
            vm->cpu.ip = 0x140Bu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0015u), (uint8_t)(0x19u));
            pc = 0x1410u; break;
        case 0x1410u:
            vm->cpu.ip = 0x1410u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1413u; break;
        case 0x1413u:
            vm->cpu.ip = 0x1413u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1414u; break;
        case 0x1414u:
            vm->cpu.ip = 0x1414u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1417u; break;
        case 0x1417u:
            vm->cpu.ip = 0x1417u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1418u; break;
        case 0x1418u:
            vm->cpu.ip = 0x1418u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x141Au; break;
        case 0x141Au:
            vm->cpu.ip = 0x141Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x141Bu; break;
        case 0x141Bu:
            vm->cpu.ip = 0x141Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x141Du; break;
        case 0x141Du:
            vm->cpu.ip = 0x141Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x141Eu; break;
        case 0x141Eu:
            vm->cpu.ip = 0x141Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1420u; break;
        case 0x1420u:
            vm->cpu.ip = 0x1420u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1421u; break;
        case 0x1421u:
            vm->cpu.ip = 0x1421u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x1424u; break;
        case 0x1424u:
            vm->cpu.ip = 0x1424u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1425u; break;
        case 0x1425u:
            vm->cpu.ip = 0x1425u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1426u; break;
        case 0x1426u:
            vm->cpu.ip = 0x1426u;
            vm->cpu.di = (uint16_t)(0x13CCu);
            pc = 0x1429u; break;
        case 0x1429u:
            vm->cpu.ip = 0x1429u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x142Au; break;
        case 0x142Au:
            vm->cpu.ip = 0x142Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x142Bu; break;
        case 0x142Bu:
            vm->cpu.ip = 0x142Bu;
            st = pr_vm_call_far(vm, 0x1430u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1430u:
            vm->cpu.ip = 0x1430u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1431u; break;
        case 0x1431u:
            vm->cpu.ip = 0x1431u;
            st = pr_vm_call_near(vm, 0x1434u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1434u:
            vm->cpu.ip = 0x1434u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1436u; break;
        case 0x1436u:
            vm->cpu.ip = 0x1436u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1437u; break;
        case 0x1437u:
            vm->cpu.ip = 0x1437u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_13d8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_13d8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
