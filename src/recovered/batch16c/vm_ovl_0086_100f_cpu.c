#include "poolrad/batch16c_vm.h"

/* OVL_0086_100F: canonical_seg=0x0086 entry=0x100F reachable_end=0x1036 (39 code B, 49 bound B) */
pr_vm_status pr_vm_body_ovl_0086_100f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x100Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x100Fu:
            vm->cpu.ip = 0x100Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1010u; break;
        case 0x1010u:
            vm->cpu.ip = 0x1010u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1012u; break;
        case 0x1012u:
            vm->cpu.ip = 0x1012u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x1015u; break;
        case 0x1015u:
            vm->cpu.ip = 0x1015u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1019u; break;
        case 0x1019u:
            vm->cpu.ip = 0x1019u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x101Eu; break;
        case 0x101Eu:
            vm->cpu.ip = 0x101Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x101Fu; break;
        case 0x101Fu:
            vm->cpu.ip = 0x101Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x1022u; break;
        case 0x1022u:
            vm->cpu.ip = 0x1022u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1023u; break;
        case 0x1023u:
            vm->cpu.ip = 0x1023u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1024u; break;
        case 0x1024u:
            vm->cpu.ip = 0x1024u;
            vm->cpu.di = (uint16_t)(0x1004u);
            pc = 0x1027u; break;
        case 0x1027u:
            vm->cpu.ip = 0x1027u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1028u; break;
        case 0x1028u:
            vm->cpu.ip = 0x1028u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1029u; break;
        case 0x1029u:
            vm->cpu.ip = 0x1029u;
            st = pr_vm_call_far(vm, 0x102Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x102Eu:
            vm->cpu.ip = 0x102Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x102Fu; break;
        case 0x102Fu:
            vm->cpu.ip = 0x102Fu;
            st = pr_vm_call_near(vm, 0x1032u, 0x0F4Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1032u:
            vm->cpu.ip = 0x1032u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1034u; break;
        case 0x1034u:
            vm->cpu.ip = 0x1034u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1035u; break;
        case 0x1035u:
            vm->cpu.ip = 0x1035u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_100f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_100f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
