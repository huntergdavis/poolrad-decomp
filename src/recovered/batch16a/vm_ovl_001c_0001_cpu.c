#include "poolrad/batch16a_vm.h"

/* OVL_001C_0001: canonical_seg=0x001C entry=0x0001 reachable_end=0x00F4 (243 code B, 243 bound B) */
pr_vm_status pr_vm_body_ovl_001c_0001(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0001u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0001u:
            vm->cpu.ip = 0x0001u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0002u; break;
        case 0x0002u:
            vm->cpu.ip = 0x0002u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0004u; break;
        case 0x0004u:
            vm->cpu.ip = 0x0004u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x0007u; break;
        case 0x0007u:
            vm->cpu.ip = 0x0007u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x000Cu; break;
        case 0x000Cu:
            vm->cpu.ip = 0x000Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0066u : 0x000Eu; break;
        case 0x000Eu:
            vm->cpu.ip = 0x000Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0010u; break;
        case 0x0010u:
            vm->cpu.ip = 0x0010u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0011u; break;
        case 0x0011u:
            vm->cpu.ip = 0x0011u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0013u; break;
        case 0x0013u:
            vm->cpu.ip = 0x0013u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0014u; break;
        case 0x0014u:
            vm->cpu.ip = 0x0014u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0016u; break;
        case 0x0016u:
            vm->cpu.ip = 0x0016u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0017u; break;
        case 0x0017u:
            vm->cpu.ip = 0x0017u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0019u; break;
        case 0x0019u:
            vm->cpu.ip = 0x0019u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x001Au; break;
        case 0x001Au:
            vm->cpu.ip = 0x001Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x001Cu; break;
        case 0x001Cu:
            vm->cpu.ip = 0x001Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x001Du; break;
        case 0x001Du:
            vm->cpu.ip = 0x001Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x001Fu; break;
        case 0x001Fu:
            vm->cpu.ip = 0x001Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0020u; break;
        case 0x0020u:
            vm->cpu.ip = 0x0020u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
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
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x0028u; break;
        case 0x0028u:
            vm->cpu.ip = 0x0028u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0029u; break;
        case 0x0029u:
            vm->cpu.ip = 0x0029u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x002Au; break;
        case 0x002Au:
            vm->cpu.ip = 0x002Au;
            st = pr_vm_call_far(vm, 0x002Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            st = pr_vm_call_far(vm, 0x0034u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0034u:
            vm->cpu.ip = 0x0034u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0038u; break;
        case 0x0038u:
            vm->cpu.ip = 0x0038u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x003Eu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0066u : 0x0040u; break;
        case 0x0040u:
            vm->cpu.ip = 0x0040u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0042u; break;
        case 0x0042u:
            vm->cpu.ip = 0x0042u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0043u; break;
        case 0x0043u:
            vm->cpu.ip = 0x0043u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0045u; break;
        case 0x0045u:
            vm->cpu.ip = 0x0045u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0046u; break;
        case 0x0046u:
            vm->cpu.ip = 0x0046u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0048u; break;
        case 0x0048u:
            vm->cpu.ip = 0x0048u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0049u; break;
        case 0x0049u:
            vm->cpu.ip = 0x0049u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x004Bu; break;
        case 0x004Bu:
            vm->cpu.ip = 0x004Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x004Cu; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x004Eu; break;
        case 0x004Eu:
            vm->cpu.ip = 0x004Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x004Fu; break;
        case 0x004Fu:
            vm->cpu.ip = 0x004Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0051u; break;
        case 0x0051u:
            vm->cpu.ip = 0x0051u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0052u; break;
        case 0x0052u:
            vm->cpu.ip = 0x0052u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x0055u; break;
        case 0x0055u:
            vm->cpu.ip = 0x0055u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0056u; break;
        case 0x0056u:
            vm->cpu.ip = 0x0056u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0057u; break;
        case 0x0057u:
            vm->cpu.ip = 0x0057u;
            vm->cpu.di = (uint16_t)(0x0000u);
            pc = 0x005Au; break;
        case 0x005Au:
            vm->cpu.ip = 0x005Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x005Bu; break;
        case 0x005Bu:
            vm->cpu.ip = 0x005Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x005Cu; break;
        case 0x005Cu:
            vm->cpu.ip = 0x005Cu;
            st = pr_vm_call_far(vm, 0x0061u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0061u:
            vm->cpu.ip = 0x0061u;
            st = pr_vm_call_far(vm, 0x0066u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4430u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x006Bu; break;
        case 0x006Bu:
            vm->cpu.ip = 0x006Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0080u : 0x006Du; break;
        case 0x006Du:
            vm->cpu.ip = 0x006Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4436u)));
            pc = 0x0070u; break;
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4438u)));
            pc = 0x0074u; break;
        case 0x0074u:
            vm->cpu.ip = 0x0074u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D92u), (uint16_t)(vm->cpu.ax));
            pc = 0x0077u; break;
        case 0x0077u:
            vm->cpu.ip = 0x0077u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x5D94u), (uint16_t)(vm->cpu.dx));
            pc = 0x007Bu; break;
        case 0x007Bu:
            vm->cpu.ip = 0x007Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4430u), (uint8_t)(0x00u));
            pc = 0x0080u; break;
        case 0x0080u:
            vm->cpu.ip = 0x0080u;
            vm->cpu.di = (uint16_t)(0x84C8u);
            pc = 0x0083u; break;
        case 0x0083u:
            vm->cpu.ip = 0x0083u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0084u; break;
        case 0x0084u:
            vm->cpu.ip = 0x0084u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0085u; break;
        case 0x0085u:
            vm->cpu.ip = 0x0085u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x0088u; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0089u; break;
        case 0x0089u:
            vm->cpu.ip = 0x0089u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x008Bu; break;
        case 0x008Bu:
            vm->cpu.ip = 0x008Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x008Cu; break;
        case 0x008Cu:
            vm->cpu.ip = 0x008Cu;
            st = pr_vm_call_far(vm, 0x0091u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0091u:
            vm->cpu.ip = 0x0091u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E0u), (uint8_t)(0x00u));
            pc = 0x0096u; break;
        case 0x0096u:
            vm->cpu.ip = 0x0096u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E2u), (uint8_t)(0x00u));
            pc = 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x442Eu), (uint8_t)(0x01u));
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49EDu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x00A4u; break;
        case 0x00A4u:
            vm->cpu.ip = 0x00A4u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6F70u)));
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6F72u))));
            pc = 0x00ABu; break;
        case 0x00ABu:
            vm->cpu.ip = 0x00ABu;
            pc = pr_cc_e(&vm->cpu) ? 0x00E1u : 0x00ADu; break;
        case 0x00ADu:
            vm->cpu.ip = 0x00ADu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6F70u)));
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x00B5u; break;
        case 0x00B5u:
            vm->cpu.ip = 0x00B5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x00B9u; break;
        case 0x00B9u:
            vm->cpu.ip = 0x00B9u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6F74u), (uint16_t)(vm->cpu.ax));
            pc = 0x00BCu; break;
        case 0x00BCu:
            vm->cpu.ip = 0x00BCu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6F76u), (uint16_t)(vm->cpu.dx));
            pc = 0x00C0u; break;
        case 0x00C0u:
            vm->cpu.ip = 0x00C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6F72u)));
            pc = 0x00C4u; break;
        case 0x00C4u:
            vm->cpu.ip = 0x00C4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6F70u)));
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            vm->cpu.ax = (uint16_t)(0x0006u);
            pc = 0x00CBu; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            st = pr_vm_call_far(vm, 0x00D1u, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6F74u)));
            pc = 0x00D4u; break;
        case 0x00D4u:
            vm->cpu.ip = 0x00D4u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6F76u)));
            pc = 0x00D8u; break;
        case 0x00D8u:
            vm->cpu.ip = 0x00D8u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6F70u), (uint16_t)(vm->cpu.ax));
            pc = 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6F72u), (uint16_t)(vm->cpu.dx));
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            pc = 0x00A4u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E25u), (uint8_t)(0x11u));
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x5E24u), (uint8_t)(0x01u));
            pc = 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DEu), (uint8_t)(0x00u));
            pc = 0x00F0u; break;
        case 0x00F0u:
            vm->cpu.ip = 0x00F0u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x00F2u; break;
        case 0x00F2u:
            vm->cpu.ip = 0x00F2u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x00F3u; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_0001(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_0001(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
