#include "poolrad/batch16a_vm.h"

/* OVL_001C_2B33: canonical_seg=0x001C entry=0x2B33 reachable_end=0x2B7E (75 code B, 75 bound B) */
pr_vm_status pr_vm_body_ovl_001c_2b33(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2B33u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2B33u:
            vm->cpu.ip = 0x2B33u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2B34u; break;
        case 0x2B34u:
            vm->cpu.ip = 0x2B34u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2B36u; break;
        case 0x2B36u:
            vm->cpu.ip = 0x2B36u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0100u));
            pc = 0x2B3Au; break;
        case 0x2B3Au:
            vm->cpu.ip = 0x2B3Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2B3Cu; break;
        case 0x2B3Cu:
            vm->cpu.ip = 0x2B3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B3Du; break;
        case 0x2B3Du:
            vm->cpu.ip = 0x2B3Du;
            st = pr_vm_call_far(vm, 0x2B42u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B42u:
            vm->cpu.ip = 0x2B42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2B44u; break;
        case 0x2B44u:
            vm->cpu.ip = 0x2B44u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B45u; break;
        case 0x2B45u:
            vm->cpu.ip = 0x2B45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x2B47u; break;
        case 0x2B47u:
            vm->cpu.ip = 0x2B47u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B48u; break;
        case 0x2B48u:
            vm->cpu.ip = 0x2B48u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2B4Au; break;
        case 0x2B4Au:
            vm->cpu.ip = 0x2B4Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B4Bu; break;
        case 0x2B4Bu:
            vm->cpu.ip = 0x2B4Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x2B4Du; break;
        case 0x2B4Du:
            vm->cpu.ip = 0x2B4Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B4Eu; break;
        case 0x2B4Eu:
            vm->cpu.ip = 0x2B4Eu;
            st = pr_vm_call_far(vm, 0x2B53u, 0x0709u, 0x0DD3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B53u:
            vm->cpu.ip = 0x2B53u;
            vm->cpu.di = (uint16_t)(0x70C8u);
            pc = 0x2B56u; break;
        case 0x2B56u:
            vm->cpu.ip = 0x2B56u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2B57u; break;
        case 0x2B57u:
            vm->cpu.ip = 0x2B57u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B58u; break;
        case 0x2B58u:
            vm->cpu.ip = 0x2B58u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x2B5Cu; break;
        case 0x2B5Cu:
            vm->cpu.ip = 0x2B5Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2B5Du; break;
        case 0x2B5Du:
            vm->cpu.ip = 0x2B5Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B5Eu; break;
        case 0x2B5Eu:
            vm->cpu.ip = 0x2B5Eu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x2B61u; break;
        case 0x2B61u:
            vm->cpu.ip = 0x2B61u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B62u; break;
        case 0x2B62u:
            vm->cpu.ip = 0x2B62u;
            st = pr_vm_call_far(vm, 0x2B67u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B67u:
            vm->cpu.ip = 0x2B67u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x2B6Bu; break;
        case 0x2B6Bu:
            vm->cpu.ip = 0x2B6Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2B6Cu; break;
        case 0x2B6Cu:
            vm->cpu.ip = 0x2B6Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B6Du; break;
        case 0x2B6Du:
            vm->cpu.ip = 0x2B6Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2B6Fu; break;
        case 0x2B6Fu:
            vm->cpu.ip = 0x2B6Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2B70u; break;
        case 0x2B70u:
            vm->cpu.ip = 0x2B70u;
            vm->cpu.di = (uint16_t)(0x5D92u);
            pc = 0x2B73u; break;
        case 0x2B73u:
            vm->cpu.ip = 0x2B73u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x2B74u; break;
        case 0x2B74u:
            vm->cpu.ip = 0x2B74u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2B75u; break;
        case 0x2B75u:
            vm->cpu.ip = 0x2B75u;
            st = pr_vm_call_far(vm, 0x2B7Au, 0x00BAu, 0x2C48u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2B7Au:
            vm->cpu.ip = 0x2B7Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2B7Cu; break;
        case 0x2B7Cu:
            vm->cpu.ip = 0x2B7Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2B7Du; break;
        case 0x2B7Du:
            vm->cpu.ip = 0x2B7Du;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_2b33(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_2b33(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
