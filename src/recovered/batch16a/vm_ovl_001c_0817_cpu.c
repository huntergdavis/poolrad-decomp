#include "poolrad/batch16a_vm.h"

/* OVL_001C_0817: canonical_seg=0x001C entry=0x0817 reachable_end=0x0851 (58 code B, 63 bound B) */
pr_vm_status pr_vm_body_ovl_001c_0817(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0817u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0817u:
            vm->cpu.ip = 0x0817u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0818u; break;
        case 0x0818u:
            vm->cpu.ip = 0x0818u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x081Au; break;
        case 0x081Au:
            vm->cpu.ip = 0x081Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x081Eu; break;
        case 0x081Eu:
            vm->cpu.ip = 0x081Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0824u; break;
        case 0x0824u:
            vm->cpu.ip = 0x0824u;
            pc = pr_cc_be(&vm->cpu) ? 0x084Bu : 0x0826u; break;
        case 0x0826u:
            vm->cpu.ip = 0x0826u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x082Au; break;
        case 0x082Au:
            vm->cpu.ip = 0x082Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0582u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_dec16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x082Fu; break;
        case 0x082Fu:
            vm->cpu.ip = 0x082Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F81u))));
            pc = 0x0832u; break;
        case 0x0832u:
            vm->cpu.ip = 0x0832u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6F82u))));
            pc = 0x0836u; break;
        case 0x0836u:
            vm->cpu.ip = 0x0836u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0837u; break;
        case 0x0837u:
            vm->cpu.ip = 0x0837u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x083Bu; break;
        case 0x083Bu:
            vm->cpu.ip = 0x083Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0582u))));
            pc = 0x0840u; break;
        case 0x0840u:
            vm->cpu.ip = 0x0840u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0841u; break;
        case 0x0841u:
            vm->cpu.ip = 0x0841u;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x0844u; break;
        case 0x0844u:
            vm->cpu.ip = 0x0844u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0845u; break;
        case 0x0845u:
            vm->cpu.ip = 0x0845u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            st = pr_vm_call_far(vm, 0x084Bu, 0x002Bu, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x084Bu:
            vm->cpu.ip = 0x084Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49EDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x084Fu; break;
        case 0x084Fu:
            vm->cpu.ip = 0x084Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_0817(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_0817(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
