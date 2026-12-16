#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C6_0BE7: canonical_seg=0x03C6 entry=0x0BE7 reachable_end=0x0C0F (40 code B, 40 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_0be7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0BE7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0BE7u:
            vm->cpu.ip = 0x0BE7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0BE8u; break;
        case 0x0BE8u:
            vm->cpu.ip = 0x0BE8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0BEAu; break;
        case 0x0BEAu:
            vm->cpu.ip = 0x0BEAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x0BEDu; break;
        case 0x0BEDu:
            vm->cpu.ip = 0x0BEDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0BF0u; break;
        case 0x0BF0u:
            vm->cpu.ip = 0x0BF0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0BF3u; break;
        case 0x0BF3u:
            vm->cpu.ip = 0x0BF3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BF4u; break;
        case 0x0BF4u:
            vm->cpu.ip = 0x0BF4u;
            st = pr_vm_call_near(vm, 0x0BF7u, 0x0C5Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BF7u:
            vm->cpu.ip = 0x0BF7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BF9u; break;
        case 0x0BF9u:
            vm->cpu.ip = 0x0BF9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0BFBu; break;
        case 0x0BFBu:
            vm->cpu.ip = 0x0BFBu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0BFDu; break;
        case 0x0BFDu:
            vm->cpu.ip = 0x0BFDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0BFFu; break;
        case 0x0BFFu:
            vm->cpu.ip = 0x0BFFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F27u))));
            pc = 0x0C03u; break;
        case 0x0C03u:
            vm->cpu.ip = 0x0C03u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C06u; break;
        case 0x0C06u:
            vm->cpu.ip = 0x0C06u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0C09u; break;
        case 0x0C09u:
            vm->cpu.ip = 0x0C09u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0C0Bu; break;
        case 0x0C0Bu:
            vm->cpu.ip = 0x0C0Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0C0Cu; break;
        case 0x0C0Cu:
            vm->cpu.ip = 0x0C0Cu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_0be7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C6u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c6_0be7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
