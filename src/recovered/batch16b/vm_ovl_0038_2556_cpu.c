#include "poolrad/batch16b_vm.h"

/* OVL_0038_2556: canonical_seg=0x0038 entry=0x2556 reachable_end=0x25A2 (76 code B, 76 bound B) */
pr_vm_status pr_vm_body_ovl_0038_2556(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2556u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2556u:
            vm->cpu.ip = 0x2556u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2557u; break;
        case 0x2557u:
            vm->cpu.ip = 0x2557u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2559u; break;
        case 0x2559u:
            vm->cpu.ip = 0x2559u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x255Cu; break;
        case 0x255Cu:
            vm->cpu.ip = 0x255Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x681Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Fu); }
            pc = 0x2561u; break;
        case 0x2561u:
            vm->cpu.ip = 0x2561u;
            pc = pr_cc_ne(&vm->cpu) ? 0x258Cu : 0x2563u; break;
        case 0x2563u:
            vm->cpu.ip = 0x2563u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2565u; break;
        case 0x2565u:
            vm->cpu.ip = 0x2565u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2566u; break;
        case 0x2566u:
            vm->cpu.ip = 0x2566u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2567u; break;
        case 0x2567u:
            vm->cpu.ip = 0x2567u;
            st = pr_vm_call_near(vm, 0x256Au, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x256Au:
            vm->cpu.ip = 0x256Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x256Du; break;
        case 0x256Du:
            vm->cpu.ip = 0x256Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2570u; break;
        case 0x2570u:
            vm->cpu.ip = 0x2570u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x2573u; break;
        case 0x2573u:
            vm->cpu.ip = 0x2573u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2574u; break;
        case 0x2574u:
            vm->cpu.ip = 0x2574u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2575u; break;
        case 0x2575u:
            vm->cpu.ip = 0x2575u;
            vm->cpu.di = (uint16_t)(0x2548u);
            pc = 0x2578u; break;
        case 0x2578u:
            vm->cpu.ip = 0x2578u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2579u; break;
        case 0x2579u:
            vm->cpu.ip = 0x2579u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x257Au; break;
        case 0x257Au:
            vm->cpu.ip = 0x257Au;
            st = pr_vm_call_far(vm, 0x257Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x257Fu:
            vm->cpu.ip = 0x257Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2581u; break;
        case 0x2581u:
            vm->cpu.ip = 0x2581u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2582u; break;
        case 0x2582u:
            vm->cpu.ip = 0x2582u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2584u; break;
        case 0x2584u:
            vm->cpu.ip = 0x2584u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2585u; break;
        case 0x2585u:
            vm->cpu.ip = 0x2585u;
            st = pr_vm_call_far(vm, 0x258Au, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x258Au:
            vm->cpu.ip = 0x258Au;
            pc = 0x259Cu; break;
        case 0x258Cu:
            vm->cpu.ip = 0x258Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6819u))));
            pc = 0x258Fu; break;
        case 0x258Fu:
            vm->cpu.ip = 0x258Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x04u)));
            pc = 0x2591u; break;
        case 0x2591u:
            vm->cpu.ip = 0x2591u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2593u; break;
        case 0x2593u:
            vm->cpu.ip = 0x2593u;
            pc = pr_cc_e(&vm->cpu) ? 0x259Cu : 0x2595u; break;
        case 0x2595u:
            vm->cpu.ip = 0x2595u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2597u; break;
        case 0x2597u:
            vm->cpu.ip = 0x2597u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2598u; break;
        case 0x2598u:
            vm->cpu.ip = 0x2598u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2599u; break;
        case 0x2599u:
            vm->cpu.ip = 0x2599u;
            st = pr_vm_call_near(vm, 0x259Cu, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x259Cu:
            vm->cpu.ip = 0x259Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x259Eu; break;
        case 0x259Eu:
            vm->cpu.ip = 0x259Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x259Fu; break;
        case 0x259Fu:
            vm->cpu.ip = 0x259Fu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_2556(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_2556(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
