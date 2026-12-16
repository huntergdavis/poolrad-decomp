#include "poolrad/recovered/batch5a_vm.h"

/* RPRO_05BD6: canonical_seg=0x0464 entry=0x1596 reachable_end=0x15C7 (49 code B, 49 bound B) */
pr_vm_status pr_vm_body_rpro_05bd6(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1596u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1596u:
            vm->cpu.ip = 0x1596u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1597u; break;
        case 0x1597u:
            vm->cpu.ip = 0x1597u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1599u; break;
        case 0x1599u:
            vm->cpu.ip = 0x1599u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x159Cu; break;
        case 0x159Cu:
            vm->cpu.ip = 0x159Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x159Fu; break;
        case 0x159Fu:
            vm->cpu.ip = 0x159Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15A1u; break;
        case 0x15A1u:
            vm->cpu.ip = 0x15A1u;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x15A4u; break;
        case 0x15A4u:
            vm->cpu.ip = 0x15A4u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x15A6u; break;
        case 0x15A6u:
            vm->cpu.ip = 0x15A6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x15A9u; break;
        case 0x15A9u:
            vm->cpu.ip = 0x15A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x15ACu; break;
        case 0x15ACu:
            vm->cpu.ip = 0x15ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0xF0u)));
            pc = 0x15AEu; break;
        case 0x15AEu:
            vm->cpu.ip = 0x15AEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15B0u; break;
        case 0x15B0u:
            vm->cpu.ip = 0x15B0u;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x15B3u; break;
        case 0x15B3u:
            vm->cpu.ip = 0x15B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x15B5u; break;
        case 0x15B5u:
            vm->cpu.ip = 0x15B5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x15B8u; break;
        case 0x15B8u:
            vm->cpu.ip = 0x15B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x15BBu; break;
        case 0x15BBu:
            vm->cpu.ip = 0x15BBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x15BEu; break;
        case 0x15BEu:
            vm->cpu.ip = 0x15BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x15C1u; break;
        case 0x15C1u:
            vm->cpu.ip = 0x15C1u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x15C3u; break;
        case 0x15C3u:
            vm->cpu.ip = 0x15C3u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x15C4u; break;
        case 0x15C4u:
            vm->cpu.ip = 0x15C4u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_rpro_05bd6(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0464u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_rpro_05bd6(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
