#include "poolrad/batch16a_vm.h"

/* OVL_0038_017F: canonical_seg=0x0038 entry=0x017F reachable_end=0x01C3 (68 code B, 68 bound B) */
pr_vm_status pr_vm_body_ovl_0038_017f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x017Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x017Fu:
            vm->cpu.ip = 0x017Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0180u; break;
        case 0x0180u:
            vm->cpu.ip = 0x0180u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0182u; break;
        case 0x0182u:
            vm->cpu.ip = 0x0182u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0010u));
            pc = 0x0185u; break;
        case 0x0185u:
            vm->cpu.ip = 0x0185u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0188u; break;
        case 0x0188u:
            vm->cpu.ip = 0x0188u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x018Eu; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x018Fu; break;
        case 0x018Fu:
            vm->cpu.ip = 0x018Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            vm->cpu.di = (uint16_t)(0x016Fu);
            pc = 0x0193u; break;
        case 0x0193u:
            vm->cpu.ip = 0x0193u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0195u; break;
        case 0x0195u:
            vm->cpu.ip = 0x0195u;
            st = pr_vm_call_far(vm, 0x019Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x019Au:
            vm->cpu.ip = 0x019Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x019Cu; break;
        case 0x019Cu:
            vm->cpu.ip = 0x019Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x019Du; break;
        case 0x019Du:
            vm->cpu.ip = 0x019Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x019Fu; break;
        case 0x019Fu:
            vm->cpu.ip = 0x019Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A0u; break;
        case 0x01A0u:
            vm->cpu.ip = 0x01A0u;
            st = pr_vm_call_far(vm, 0x01A5u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x01A8u; break;
        case 0x01A8u:
            vm->cpu.ip = 0x01A8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x01ABu; break;
        case 0x01ABu:
            vm->cpu.ip = 0x01ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x01ADu; break;
        case 0x01ADu:
            vm->cpu.ip = 0x01ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01AEu; break;
        case 0x01AEu:
            vm->cpu.ip = 0x01AEu;
            vm->cpu.ax = (uint16_t)(0xA8C0u);
            pc = 0x01B1u; break;
        case 0x01B1u:
            vm->cpu.ip = 0x01B1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B2u; break;
        case 0x01B2u:
            vm->cpu.ip = 0x01B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x01B4u; break;
        case 0x01B4u:
            vm->cpu.ip = 0x01B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B5u; break;
        case 0x01B5u:
            vm->cpu.ip = 0x01B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x01B7u; break;
        case 0x01B7u:
            vm->cpu.ip = 0x01B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B8u; break;
        case 0x01B8u:
            vm->cpu.ip = 0x01B8u;
            st = pr_vm_call_far(vm, 0x01BDu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01BDu:
            vm->cpu.ip = 0x01BDu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x01BFu; break;
        case 0x01BFu:
            vm->cpu.ip = 0x01BFu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x01C0u; break;
        case 0x01C0u:
            vm->cpu.ip = 0x01C0u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_017f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_017f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
