#include "poolrad/batch16b_vm.h"

/* OVL_0038_15EB: canonical_seg=0x0038 entry=0x15EB reachable_end=0x165D (114 code B, 114 bound B) */
pr_vm_status pr_vm_body_ovl_0038_15eb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x15EBu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x15EBu:
            vm->cpu.ip = 0x15EBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x15ECu; break;
        case 0x15ECu:
            vm->cpu.ip = 0x15ECu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x15EEu; break;
        case 0x15EEu:
            vm->cpu.ip = 0x15EEu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x15F1u; break;
        case 0x15F1u:
            vm->cpu.ip = 0x15F1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x15F4u; break;
        case 0x15F4u:
            vm->cpu.ip = 0x15F4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x15F9u; break;
        case 0x15F9u:
            vm->cpu.ip = 0x15F9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x15FDu; break;
        case 0x15FDu:
            vm->cpu.ip = 0x15FDu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x1601u; break;
        case 0x1601u:
            vm->cpu.ip = 0x1601u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6826u), (uint16_t)(vm->cpu.ax));
            pc = 0x1604u; break;
        case 0x1604u:
            vm->cpu.ip = 0x1604u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6828u), (uint16_t)(vm->cpu.dx));
            pc = 0x1608u; break;
        case 0x1608u:
            vm->cpu.ip = 0x1608u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x160Cu; break;
        case 0x160Cu:
            vm->cpu.ip = 0x160Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1610u; break;
        case 0x1610u:
            vm->cpu.ip = 0x1610u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1612u; break;
        case 0x1612u:
            vm->cpu.ip = 0x1612u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1613u; break;
        case 0x1613u:
            vm->cpu.ip = 0x1613u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1615u; break;
        case 0x1615u:
            vm->cpu.ip = 0x1615u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1616u; break;
        case 0x1616u:
            vm->cpu.ip = 0x1616u;
            st = pr_vm_call_far(vm, 0x161Bu, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x161Bu:
            vm->cpu.ip = 0x161Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x161Du; break;
        case 0x161Du:
            vm->cpu.ip = 0x161Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1657u : 0x161Fu; break;
        case 0x161Fu:
            vm->cpu.ip = 0x161Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1623u; break;
        case 0x1623u:
            vm->cpu.ip = 0x1623u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1627u; break;
        case 0x1627u:
            vm->cpu.ip = 0x1627u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1629u; break;
        case 0x1629u:
            vm->cpu.ip = 0x1629u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x162Au; break;
        case 0x162Au:
            vm->cpu.ip = 0x162Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x162Du; break;
        case 0x162Du:
            vm->cpu.ip = 0x162Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x162Eu; break;
        case 0x162Eu:
            vm->cpu.ip = 0x162Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x162Fu; break;
        case 0x162Fu:
            vm->cpu.ip = 0x162Fu;
            vm->cpu.di = (uint16_t)(0x15DEu);
            pc = 0x1632u; break;
        case 0x1632u:
            vm->cpu.ip = 0x1632u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1633u; break;
        case 0x1633u:
            vm->cpu.ip = 0x1633u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1634u; break;
        case 0x1634u:
            vm->cpu.ip = 0x1634u;
            st = pr_vm_call_far(vm, 0x1639u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1639u:
            vm->cpu.ip = 0x1639u;
            st = pr_vm_call_far(vm, 0x163Eu, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x163Eu:
            vm->cpu.ip = 0x163Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6828u)));
            pc = 0x1642u; break;
        case 0x1642u:
            vm->cpu.ip = 0x1642u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6826u)));
            pc = 0x1646u; break;
        case 0x1646u:
            vm->cpu.ip = 0x1646u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x34u));
            pc = 0x1648u; break;
        case 0x1648u:
            vm->cpu.ip = 0x1648u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1649u; break;
        case 0x1649u:
            vm->cpu.ip = 0x1649u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x164Cu; break;
        case 0x164Cu:
            vm->cpu.ip = 0x164Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x164Eu; break;
        case 0x164Eu:
            vm->cpu.ip = 0x164Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x164Fu; break;
        case 0x164Fu:
            vm->cpu.ip = 0x164Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1651u; break;
        case 0x1651u:
            vm->cpu.ip = 0x1651u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1652u; break;
        case 0x1652u:
            vm->cpu.ip = 0x1652u;
            st = pr_vm_call_far(vm, 0x1657u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1657u:
            vm->cpu.ip = 0x1657u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1659u; break;
        case 0x1659u:
            vm->cpu.ip = 0x1659u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x165Au; break;
        case 0x165Au:
            vm->cpu.ip = 0x165Au;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_15eb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_15eb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
