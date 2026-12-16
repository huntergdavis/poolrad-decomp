#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C6_0000: canonical_seg=0x03C6 entry=0x0000 reachable_end=0x0068 (104 code B, 104 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_0000(pr_vm *vm)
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
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x0006u; break;
        case 0x0006u:
            vm->cpu.ip = 0x0006u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x000Au; break;
        case 0x000Au:
            vm->cpu.ip = 0x000Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x000Eu; break;
        case 0x000Eu:
            vm->cpu.ip = 0x000Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0012u : 0x0010u; break;
        case 0x0010u:
            vm->cpu.ip = 0x0010u;
            pc = 0x005Fu; break;
        case 0x0012u:
            vm->cpu.ip = 0x0012u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0015u; break;
        case 0x0015u:
            vm->cpu.ip = 0x0015u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0017u; break;
        case 0x0017u:
            vm->cpu.ip = 0x0017u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0019u; break;
        case 0x0019u:
            vm->cpu.ip = 0x0019u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x001Bu; break;
        case 0x001Bu:
            vm->cpu.ip = 0x001Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x001Eu; break;
        case 0x001Eu:
            vm->cpu.ip = 0x001Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0020u; break;
        case 0x0020u:
            vm->cpu.ip = 0x0020u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0022u; break;
        case 0x0022u:
            vm->cpu.ip = 0x0022u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0024u; break;
        case 0x0024u:
            vm->cpu.ip = 0x0024u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0026u; break;
        case 0x0026u:
            vm->cpu.ip = 0x0026u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x0028u; break;
        case 0x0028u:
            vm->cpu.ip = 0x0028u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2844u))));
            pc = 0x002Cu; break;
        case 0x002Cu:
            vm->cpu.ip = 0x002Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0032u; break;
        case 0x0032u:
            vm->cpu.ip = 0x0032u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0035u; break;
        case 0x0035u:
            vm->cpu.ip = 0x0035u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0037u; break;
        case 0x0037u:
            vm->cpu.ip = 0x0037u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0039u; break;
        case 0x0039u:
            vm->cpu.ip = 0x0039u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x003Bu; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x003Eu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0040u; break;
        case 0x0040u:
            vm->cpu.ip = 0x0040u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0042u; break;
        case 0x0042u:
            vm->cpu.ip = 0x0042u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0044u; break;
        case 0x0044u:
            vm->cpu.ip = 0x0044u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0046u; break;
        case 0x0046u:
            vm->cpu.ip = 0x0046u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x0048u; break;
        case 0x0048u:
            vm->cpu.ip = 0x0048u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x2845u))));
            pc = 0x004Cu; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x004Fu; break;
        case 0x004Fu:
            vm->cpu.ip = 0x004Fu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0052u; break;
        case 0x0052u:
            vm->cpu.ip = 0x0052u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0055u; break;
        case 0x0055u:
            vm->cpu.ip = 0x0055u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            pc = pr_cc_l(&vm->cpu) ? 0x005Fu : 0x005Bu; break;
        case 0x005Bu:
            vm->cpu.ip = 0x005Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0062u; break;
        case 0x0062u:
            vm->cpu.ip = 0x0062u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0064u; break;
        case 0x0064u:
            vm->cpu.ip = 0x0064u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0065u; break;
        case 0x0065u:
            vm->cpu.ip = 0x0065u;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_03c6_0000(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
