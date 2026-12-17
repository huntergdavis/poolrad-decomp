#include "poolrad/batch16b_vm.h"

/* OVL_0038_18B5: canonical_seg=0x0038 entry=0x18B5 reachable_end=0x1928 (115 code B, 128 bound B) */
pr_vm_status pr_vm_body_ovl_0038_18b5(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x18B5u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x18B5u:
            vm->cpu.ip = 0x18B5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x18B6u; break;
        case 0x18B6u:
            vm->cpu.ip = 0x18B6u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x18B8u; break;
        case 0x18B8u:
            vm->cpu.ip = 0x18B8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x18BBu; break;
        case 0x18BBu:
            vm->cpu.ip = 0x18BBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x18C0u; break;
        case 0x18C0u:
            vm->cpu.ip = 0x18C0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x18C4u; break;
        case 0x18C4u:
            vm->cpu.ip = 0x18C4u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x18C8u; break;
        case 0x18C8u:
            vm->cpu.ip = 0x18C8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x18CBu; break;
        case 0x18CBu:
            vm->cpu.ip = 0x18CBu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x18CFu; break;
        case 0x18CFu:
            vm->cpu.ip = 0x18CFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x18D2u; break;
        case 0x18D2u:
            vm->cpu.ip = 0x18D2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x18D5u; break;
        case 0x18D5u:
            vm->cpu.ip = 0x18D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Bu));
            pc = 0x18D7u; break;
        case 0x18D7u:
            vm->cpu.ip = 0x18D7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18D8u; break;
        case 0x18D8u:
            vm->cpu.ip = 0x18D8u;
            vm->cpu.ax = (uint16_t)(0x00CFu);
            pc = 0x18DBu; break;
        case 0x18DBu:
            vm->cpu.ip = 0x18DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18DCu; break;
        case 0x18DCu:
            vm->cpu.ip = 0x18DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x18E0u; break;
        case 0x18E0u:
            vm->cpu.ip = 0x18E0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x18E4u; break;
        case 0x18E4u:
            vm->cpu.ip = 0x18E4u;
            st = pr_vm_call_far(vm, 0x18E9u, 0x03E0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18E9u:
            vm->cpu.ip = 0x18E9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18EAu; break;
        case 0x18EAu:
            vm->cpu.ip = 0x18EAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x18ECu; break;
        case 0x18ECu:
            vm->cpu.ip = 0x18ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18EDu; break;
        case 0x18EDu:
            vm->cpu.ip = 0x18EDu;
            st = pr_vm_call_far(vm, 0x18F2u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18F2u:
            vm->cpu.ip = 0x18F2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x18F6u; break;
        case 0x18F6u:
            vm->cpu.ip = 0x18F6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x18FAu; break;
        case 0x18FAu:
            vm->cpu.ip = 0x18FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Au));
            pc = 0x18FCu; break;
        case 0x18FCu:
            vm->cpu.ip = 0x18FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x18FDu; break;
        case 0x18FDu:
            vm->cpu.ip = 0x18FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x18FFu; break;
        case 0x18FFu:
            vm->cpu.ip = 0x18FFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1900u; break;
        case 0x1900u:
            vm->cpu.ip = 0x1900u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x1902u; break;
        case 0x1902u:
            vm->cpu.ip = 0x1902u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1903u; break;
        case 0x1903u:
            vm->cpu.ip = 0x1903u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1905u; break;
        case 0x1905u:
            vm->cpu.ip = 0x1905u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1906u; break;
        case 0x1906u:
            vm->cpu.ip = 0x1906u;
            st = pr_vm_call_far(vm, 0x190Bu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x190Bu:
            vm->cpu.ip = 0x190Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Au));
            pc = 0x190Du; break;
        case 0x190Du:
            vm->cpu.ip = 0x190Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x190Eu; break;
        case 0x190Eu:
            vm->cpu.ip = 0x190Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1912u; break;
        case 0x1912u:
            vm->cpu.ip = 0x1912u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1916u; break;
        case 0x1916u:
            vm->cpu.ip = 0x1916u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1918u; break;
        case 0x1918u:
            vm->cpu.ip = 0x1918u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x191Au; break;
        case 0x191Au:
            vm->cpu.ip = 0x191Au;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x191Bu; break;
        case 0x191Bu:
            vm->cpu.ip = 0x191Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x191Cu; break;
        case 0x191Cu:
            vm->cpu.ip = 0x191Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x191Eu; break;
        case 0x191Eu:
            vm->cpu.ip = 0x191Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x191Fu; break;
        case 0x191Fu:
            vm->cpu.ip = 0x191Fu;
            st = pr_vm_call_far(vm, 0x1924u, 0x00B0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1924u:
            vm->cpu.ip = 0x1924u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1925u; break;
        case 0x1925u:
            vm->cpu.ip = 0x1925u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_18b5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_18b5(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
