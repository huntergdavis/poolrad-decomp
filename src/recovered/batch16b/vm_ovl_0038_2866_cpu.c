#include "poolrad/batch16b_vm.h"

/* OVL_0038_2866: canonical_seg=0x0038 entry=0x2866 reachable_end=0x28A5 (63 code B, 89 bound B) */
pr_vm_status pr_vm_body_ovl_0038_2866(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2866u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2866u:
            vm->cpu.ip = 0x2866u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2867u; break;
        case 0x2867u:
            vm->cpu.ip = 0x2867u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2869u; break;
        case 0x2869u:
            vm->cpu.ip = 0x2869u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x286Cu; break;
        case 0x286Cu:
            vm->cpu.ip = 0x286Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x286Fu; break;
        case 0x286Fu:
            vm->cpu.ip = 0x286Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2872u; break;
        case 0x2872u:
            vm->cpu.ip = 0x2872u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2875u; break;
        case 0x2875u:
            vm->cpu.ip = 0x2875u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x2879u; break;
        case 0x2879u:
            vm->cpu.ip = 0x2879u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x287Au; break;
        case 0x287Au:
            vm->cpu.ip = 0x287Au;
            st = pr_vm_call_far(vm, 0x287Fu, 0x00B0u, 0x008Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x287Fu:
            vm->cpu.ip = 0x287Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2881u; break;
        case 0x2881u:
            vm->cpu.ip = 0x2881u;
            pc = pr_cc_ne(&vm->cpu) ? 0x289Fu : 0x2883u; break;
        case 0x2883u:
            vm->cpu.ip = 0x2883u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2886u; break;
        case 0x2886u:
            vm->cpu.ip = 0x2886u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2889u; break;
        case 0x2889u:
            vm->cpu.ip = 0x2889u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x66u));
            pc = 0x288Bu; break;
        case 0x288Bu:
            vm->cpu.ip = 0x288Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x288Cu; break;
        case 0x288Cu:
            vm->cpu.ip = 0x288Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x288Fu; break;
        case 0x288Fu:
            vm->cpu.ip = 0x288Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x2893u; break;
        case 0x2893u:
            vm->cpu.ip = 0x2893u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2894u; break;
        case 0x2894u:
            vm->cpu.ip = 0x2894u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x2897u; break;
        case 0x2897u:
            vm->cpu.ip = 0x2897u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2898u; break;
        case 0x2898u:
            vm->cpu.ip = 0x2898u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2899u; break;
        case 0x2899u:
            vm->cpu.ip = 0x2899u;
            st = pr_vm_call_near(vm, 0x289Cu, 0x001Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x289Cu:
            vm->cpu.ip = 0x289Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x289Fu; break;
        case 0x289Fu:
            vm->cpu.ip = 0x289Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x28A1u; break;
        case 0x28A1u:
            vm->cpu.ip = 0x28A1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x28A2u; break;
        case 0x28A2u:
            vm->cpu.ip = 0x28A2u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_2866(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_2866(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
