#include "poolrad/batch16c_vm.h"

/* OVL_0086_1190: canonical_seg=0x0086 entry=0x1190 reachable_end=0x11C4 (52 code B, 77 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1190(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1190u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1190u:
            vm->cpu.ip = 0x1190u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1191u; break;
        case 0x1191u:
            vm->cpu.ip = 0x1191u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1193u; break;
        case 0x1193u:
            vm->cpu.ip = 0x1193u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x1196u; break;
        case 0x1196u:
            vm->cpu.ip = 0x1196u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1199u; break;
        case 0x1199u:
            vm->cpu.ip = 0x1199u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x119Au; break;
        case 0x119Au:
            vm->cpu.ip = 0x119Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x119Cu; break;
        case 0x119Cu:
            vm->cpu.ip = 0x119Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x119Du; break;
        case 0x119Du:
            vm->cpu.ip = 0x119Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x119Fu; break;
        case 0x119Fu:
            vm->cpu.ip = 0x119Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11A0u; break;
        case 0x11A0u:
            vm->cpu.ip = 0x11A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x11A3u; break;
        case 0x11A3u:
            vm->cpu.ip = 0x11A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11A4u; break;
        case 0x11A4u:
            vm->cpu.ip = 0x11A4u;
            st = pr_vm_call_far(vm, 0x11A9u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11A9u:
            vm->cpu.ip = 0x11A9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11AAu; break;
        case 0x11AAu:
            vm->cpu.ip = 0x11AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x11ACu; break;
        case 0x11ACu:
            vm->cpu.ip = 0x11ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11ADu; break;
        case 0x11ADu:
            vm->cpu.ip = 0x11ADu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x11B0u; break;
        case 0x11B0u:
            vm->cpu.ip = 0x11B0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11B1u; break;
        case 0x11B1u:
            vm->cpu.ip = 0x11B1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11B2u; break;
        case 0x11B2u:
            vm->cpu.ip = 0x11B2u;
            vm->cpu.di = (uint16_t)(0x118Fu);
            pc = 0x11B5u; break;
        case 0x11B5u:
            vm->cpu.ip = 0x11B5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11B6u; break;
        case 0x11B6u:
            vm->cpu.ip = 0x11B6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11B7u; break;
        case 0x11B7u:
            vm->cpu.ip = 0x11B7u;
            st = pr_vm_call_far(vm, 0x11BCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11BCu:
            vm->cpu.ip = 0x11BCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x11BDu; break;
        case 0x11BDu:
            vm->cpu.ip = 0x11BDu;
            st = pr_vm_call_near(vm, 0x11C0u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11C0u:
            vm->cpu.ip = 0x11C0u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x11C2u; break;
        case 0x11C2u:
            vm->cpu.ip = 0x11C2u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x11C3u; break;
        case 0x11C3u:
            vm->cpu.ip = 0x11C3u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1190(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1190(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
