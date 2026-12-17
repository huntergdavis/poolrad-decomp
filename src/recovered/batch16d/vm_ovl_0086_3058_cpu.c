#include "poolrad/batch16d_vm.h"

/* OVL_0086_3058: canonical_seg=0x0086 entry=0x3058 reachable_end=0x3092 (58 code B, 58 bound B) */
pr_vm_status pr_vm_body_ovl_0086_3058(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x3058u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x3058u:
            vm->cpu.ip = 0x3058u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x3059u; break;
        case 0x3059u:
            vm->cpu.ip = 0x3059u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x305Bu; break;
        case 0x305Bu:
            vm->cpu.ip = 0x305Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x305Eu; break;
        case 0x305Eu:
            vm->cpu.ip = 0x305Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x3061u; break;
        case 0x3061u:
            vm->cpu.ip = 0x3061u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3062u; break;
        case 0x3062u:
            vm->cpu.ip = 0x3062u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3064u; break;
        case 0x3064u:
            vm->cpu.ip = 0x3064u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3065u; break;
        case 0x3065u:
            vm->cpu.ip = 0x3065u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3067u; break;
        case 0x3067u:
            vm->cpu.ip = 0x3067u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3068u; break;
        case 0x3068u:
            vm->cpu.ip = 0x3068u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x306Au; break;
        case 0x306Au:
            vm->cpu.ip = 0x306Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x306Bu; break;
        case 0x306Bu:
            vm->cpu.ip = 0x306Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x306Du; break;
        case 0x306Du:
            vm->cpu.ip = 0x306Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x306Eu; break;
        case 0x306Eu:
            vm->cpu.ip = 0x306Eu;
            st = pr_vm_call_far(vm, 0x3073u, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3073u:
            vm->cpu.ip = 0x3073u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x3075u; break;
        case 0x3075u:
            vm->cpu.ip = 0x3075u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x3076u; break;
        case 0x3076u:
            vm->cpu.ip = 0x3076u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x3077u; break;
        case 0x3077u:
            vm->cpu.ip = 0x3077u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3078u; break;
        case 0x3078u:
            vm->cpu.ip = 0x3078u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x307Au; break;
        case 0x307Au:
            vm->cpu.ip = 0x307Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x307Bu; break;
        case 0x307Bu:
            vm->cpu.ip = 0x307Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x307Eu; break;
        case 0x307Eu:
            vm->cpu.ip = 0x307Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x307Fu; break;
        case 0x307Fu:
            vm->cpu.ip = 0x307Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3080u; break;
        case 0x3080u:
            vm->cpu.ip = 0x3080u;
            vm->cpu.di = (uint16_t)(0x3057u);
            pc = 0x3083u; break;
        case 0x3083u:
            vm->cpu.ip = 0x3083u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3084u; break;
        case 0x3084u:
            vm->cpu.ip = 0x3084u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3085u; break;
        case 0x3085u:
            vm->cpu.ip = 0x3085u;
            st = pr_vm_call_far(vm, 0x308Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x308Au:
            vm->cpu.ip = 0x308Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x308Bu; break;
        case 0x308Bu:
            vm->cpu.ip = 0x308Bu;
            st = pr_vm_call_near(vm, 0x308Eu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x308Eu:
            vm->cpu.ip = 0x308Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3090u; break;
        case 0x3090u:
            vm->cpu.ip = 0x3090u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3091u; break;
        case 0x3091u:
            vm->cpu.ip = 0x3091u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_3058(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_3058(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
