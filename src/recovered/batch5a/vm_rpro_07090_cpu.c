#include "poolrad/recovered/batch5a_vm.h"

/* RPRO_07090: canonical_seg=0x0709 entry=0x0000 reachable_end=0x0071 (113 code B, 113 bound B) */
pr_vm_status pr_vm_body_rpro_07090(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0000u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0000u:
            vm->cpu.ip = 0x0000u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0001u; break;
        case 0x0001u:
            vm->cpu.ip = 0x0001u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0003u; break;
        case 0x0003u:
            vm->cpu.ip = 0x0003u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0005u; break;
        case 0x0005u:
            vm->cpu.ip = 0x0005u;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x0008u; break;
        case 0x0008u:
            vm->cpu.ip = 0x0008u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0009u; break;
        case 0x0009u:
            vm->cpu.ip = 0x0009u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x000Bu; break;
        case 0x000Bu:
            vm->cpu.ip = 0x000Bu;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x000Eu; break;
        case 0x000Eu:
            vm->cpu.ip = 0x000Eu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x000Fu; break;
        case 0x000Fu:
            vm->cpu.ip = 0x000Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0011u; break;
        case 0x0011u:
            vm->cpu.ip = 0x0011u;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x0014u; break;
        case 0x0014u:
            vm->cpu.ip = 0x0014u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0015u; break;
        case 0x0015u:
            vm->cpu.ip = 0x0015u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0017u; break;
        case 0x0017u:
            vm->cpu.ip = 0x0017u;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x001Au; break;
        case 0x001Au:
            vm->cpu.ip = 0x001Au;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x001Bu; break;
        case 0x001Bu:
            vm->cpu.ip = 0x001Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x001Du; break;
        case 0x001Du:
            vm->cpu.ip = 0x001Du;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x0020u; break;
        case 0x0020u:
            vm->cpu.ip = 0x0020u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0021u; break;
        case 0x0021u:
            vm->cpu.ip = 0x0021u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0023u; break;
        case 0x0023u:
            vm->cpu.ip = 0x0023u;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x0026u; break;
        case 0x0026u:
            vm->cpu.ip = 0x0026u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0027u; break;
        case 0x0027u:
            vm->cpu.ip = 0x0027u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0029u; break;
        case 0x0029u:
            vm->cpu.ip = 0x0029u;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x002Cu; break;
        case 0x002Cu:
            vm->cpu.ip = 0x002Cu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x002Du; break;
        case 0x002Du:
            vm->cpu.ip = 0x002Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x0032u; break;
        case 0x0032u:
            vm->cpu.ip = 0x0032u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0033u; break;
        case 0x0033u:
            vm->cpu.ip = 0x0033u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0035u; break;
        case 0x0035u:
            vm->cpu.ip = 0x0035u;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x0038u; break;
        case 0x0038u:
            vm->cpu.ip = 0x0038u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0039u; break;
        case 0x0039u:
            vm->cpu.ip = 0x0039u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x003Bu; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x003Eu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x003Fu; break;
        case 0x003Fu:
            vm->cpu.ip = 0x003Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0041u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x0044u; break;
        case 0x0044u:
            vm->cpu.ip = 0x0044u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0045u; break;
        case 0x0045u:
            vm->cpu.ip = 0x0045u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0047u; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x004Au; break;
        case 0x004Au:
            vm->cpu.ip = 0x004Au;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x004Bu; break;
        case 0x004Bu:
            vm->cpu.ip = 0x004Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x004Du; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x0050u; break;
        case 0x0050u:
            vm->cpu.ip = 0x0050u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0053u; break;
        case 0x0053u:
            vm->cpu.ip = 0x0053u;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x0056u; break;
        case 0x0056u:
            vm->cpu.ip = 0x0056u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0057u; break;
        case 0x0057u:
            vm->cpu.ip = 0x0057u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x005Cu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x005Du; break;
        case 0x005Du:
            vm->cpu.ip = 0x005Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x0062u; break;
        case 0x0062u:
            vm->cpu.ip = 0x0062u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0063u; break;
        case 0x0063u:
            vm->cpu.ip = 0x0063u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0065u; break;
        case 0x0065u:
            vm->cpu.ip = 0x0065u;
            vm->cpu.dx = (uint16_t)(0x03C4u);
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0069u; break;
        case 0x0069u:
            vm->cpu.ip = 0x0069u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x006Bu; break;
        case 0x006Bu:
            vm->cpu.ip = 0x006Bu;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x006Eu; break;
        case 0x006Eu:
            vm->cpu.ip = 0x006Eu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x006Fu; break;
        case 0x006Fu:
            vm->cpu.ip = 0x006Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0070u; break;
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_rpro_07090(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0709u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_rpro_07090(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
