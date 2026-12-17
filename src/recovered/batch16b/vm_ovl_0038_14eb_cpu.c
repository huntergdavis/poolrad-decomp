#include "poolrad/batch16b_vm.h"

/* OVL_0038_14EB: canonical_seg=0x0038 entry=0x14EB reachable_end=0x152F (68 code B, 90 bound B) */
pr_vm_status pr_vm_body_ovl_0038_14eb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x14EBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x14EBu:
            vm->cpu.ip = 0x14EBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x14ECu; break;
        case 0x14ECu:
            vm->cpu.ip = 0x14ECu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x14EEu; break;
        case 0x14EEu:
            vm->cpu.ip = 0x14EEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x14F1u; break;
        case 0x14F1u:
            vm->cpu.ip = 0x14F1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x14F4u; break;
        case 0x14F4u:
            vm->cpu.ip = 0x14F4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x3Eu));
            pc = 0x14F6u; break;
        case 0x14F6u:
            vm->cpu.ip = 0x14F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14F7u; break;
        case 0x14F7u:
            vm->cpu.ip = 0x14F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x14FAu; break;
        case 0x14FAu:
            vm->cpu.ip = 0x14FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x14FEu; break;
        case 0x14FEu:
            vm->cpu.ip = 0x14FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14FFu; break;
        case 0x14FFu:
            vm->cpu.ip = 0x14FFu;
            vm->cpu.ax = (uint16_t)(0x003Cu);
            pc = 0x1502u; break;
        case 0x1502u:
            vm->cpu.ip = 0x1502u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1503u; break;
        case 0x1503u:
            vm->cpu.ip = 0x1503u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1504u; break;
        case 0x1504u:
            vm->cpu.ip = 0x1504u;
            st = pr_vm_call_near(vm, 0x1507u, 0x001Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1507u:
            vm->cpu.ip = 0x1507u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1509u; break;
        case 0x1509u:
            vm->cpu.ip = 0x1509u;
            pc = pr_cc_e(&vm->cpu) ? 0x152Bu : 0x150Bu; break;
        case 0x150Bu:
            vm->cpu.ip = 0x150Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x150Eu; break;
        case 0x150Eu:
            vm->cpu.ip = 0x150Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1511u; break;
        case 0x1511u:
            vm->cpu.ip = 0x1511u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1513u; break;
        case 0x1513u:
            vm->cpu.ip = 0x1513u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1514u; break;
        case 0x1514u:
            vm->cpu.ip = 0x1514u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1516u; break;
        case 0x1516u:
            vm->cpu.ip = 0x1516u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1517u; break;
        case 0x1517u:
            vm->cpu.ip = 0x1517u;
            st = pr_vm_call_far(vm, 0x151Cu, 0x00B0u, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x151Cu:
            vm->cpu.ip = 0x151Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x151Eu; break;
        case 0x151Eu:
            vm->cpu.ip = 0x151Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x152Bu : 0x1520u; break;
        case 0x1520u:
            vm->cpu.ip = 0x1520u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1523u; break;
        case 0x1523u:
            vm->cpu.ip = 0x1523u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1526u; break;
        case 0x1526u:
            vm->cpu.ip = 0x1526u;
            st = pr_vm_call_far(vm, 0x152Bu, 0x00BAu, 0x234Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x152Bu:
            vm->cpu.ip = 0x152Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x152Cu; break;
        case 0x152Cu:
            vm->cpu.ip = 0x152Cu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_14eb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_14eb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
