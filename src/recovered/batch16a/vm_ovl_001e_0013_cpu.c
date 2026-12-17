#include "poolrad/batch16a_vm.h"

/* OVL_001E_0013: canonical_seg=0x001E entry=0x0013 reachable_end=0x0076 (99 code B, 172 bound B) */
pr_vm_status pr_vm_body_ovl_001e_0013(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0013u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0013u:
            vm->cpu.ip = 0x0013u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0014u; break;
        case 0x0014u:
            vm->cpu.ip = 0x0014u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0016u; break;
        case 0x0016u:
            vm->cpu.ip = 0x0016u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0114u));
            pc = 0x001Au; break;
        case 0x001Au:
            vm->cpu.ip = 0x001Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x001Du; break;
        case 0x001Du:
            vm->cpu.ip = 0x001Du;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x001Eu; break;
        case 0x001Eu:
            vm->cpu.ip = 0x001Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x001Fu; break;
        case 0x001Fu:
            vm->cpu.ip = 0x001Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFFu));
            pc = 0x0023u; break;
        case 0x0023u:
            vm->cpu.ip = 0x0023u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0024u; break;
        case 0x0024u:
            vm->cpu.ip = 0x0024u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0025u; break;
        case 0x0025u:
            vm->cpu.ip = 0x0025u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0028u; break;
        case 0x0028u:
            vm->cpu.ip = 0x0028u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0029u; break;
        case 0x0029u:
            vm->cpu.ip = 0x0029u;
            st = pr_vm_call_far(vm, 0x002Eu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x002Eu:
            vm->cpu.ip = 0x002Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0032u; break;
        case 0x0032u:
            vm->cpu.ip = 0x0032u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0036u; break;
        case 0x0036u:
            vm->cpu.ip = 0x0036u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFFu));
            pc = 0x003Au; break;
        case 0x003Au:
            vm->cpu.ip = 0x003Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x003Bu; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x003Cu; break;
        case 0x003Cu:
            vm->cpu.ip = 0x003Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x003Eu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x003Fu; break;
        case 0x003Fu:
            vm->cpu.ip = 0x003Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0041u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0042u; break;
        case 0x0042u:
            vm->cpu.ip = 0x0042u;
            st = pr_vm_call_far(vm, 0x0047u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x004Bu; break;
        case 0x004Bu:
            vm->cpu.ip = 0x004Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x004Cu; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x004Du; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x0050u; break;
        case 0x0050u:
            vm->cpu.ip = 0x0050u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0052u; break;
        case 0x0052u:
            vm->cpu.ip = 0x0052u;
            st = pr_vm_call_far(vm, 0x0057u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0057u:
            vm->cpu.ip = 0x0057u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0059u; break;
        case 0x0059u:
            vm->cpu.ip = 0x0059u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x005Au; break;
        case 0x005Au:
            vm->cpu.ip = 0x005Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x005Cu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x005Du; break;
        case 0x005Du:
            vm->cpu.ip = 0x005Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0060u; break;
        case 0x0060u:
            vm->cpu.ip = 0x0060u;
            st = pr_vm_call_far(vm, 0x0065u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0065u:
            vm->cpu.ip = 0x0065u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            st = pr_vm_call_far(vm, 0x006Du, 0x00BAu, 0x17E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x006Du:
            vm->cpu.ip = 0x006Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0070u; break;
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0072u; break;
        case 0x0072u:
            vm->cpu.ip = 0x0072u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0073u; break;
        case 0x0073u:
            vm->cpu.ip = 0x0073u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_0013(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_0013(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
