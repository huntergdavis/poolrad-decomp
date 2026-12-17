#include "poolrad/batch16a_vm.h"

/* OVL_002F_007A: canonical_seg=0x002F entry=0x007A reachable_end=0x0131 (183 code B, 183 bound B) */
pr_vm_status pr_vm_body_ovl_002f_007a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x007Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x007Au:
            vm->cpu.ip = 0x007Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x007Bu; break;
        case 0x007Bu:
            vm->cpu.ip = 0x007Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x007Du; break;
        case 0x007Du:
            vm->cpu.ip = 0x007Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x0080u; break;
        case 0x0080u:
            vm->cpu.ip = 0x0080u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x05u));
            pc = 0x0085u; break;
        case 0x0085u:
            vm->cpu.ip = 0x0085u;
            vm->cpu.ax = (uint16_t)(0x0066u);
            pc = 0x0088u; break;
        case 0x0088u:
            vm->cpu.ip = 0x0088u;
            vm->cpu.dx = (uint16_t)((uint16_t)(0x0068u + vm->load_base));
            pc = 0x008Bu; break;
        case 0x008Bu:
            vm->cpu.ip = 0x008Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B84u), (uint16_t)(vm->cpu.ax));
            pc = 0x008Eu; break;
        case 0x008Eu:
            vm->cpu.ip = 0x008Eu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B86u), (uint16_t)(vm->cpu.dx));
            pc = 0x0092u; break;
        case 0x0092u:
            vm->cpu.ip = 0x0092u;
            st = pr_vm_call_far(vm, 0x0097u, 0x003Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6814u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            pc = pr_cc_e(&vm->cpu) ? 0x00A9u : 0x00A2u; break;
        case 0x00A2u:
            vm->cpu.ip = 0x00A2u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6815u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00ADu : 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x00ADu; break;
        case 0x00ADu:
            vm->cpu.ip = 0x00ADu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0129u : 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            st = pr_vm_call_far(vm, 0x00B8u, 0x00BAu, 0x23DBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00B8u:
            vm->cpu.ip = 0x00B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x00BBu; break;
        case 0x00BBu:
            vm->cpu.ip = 0x00BBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x00BFu; break;
        case 0x00BFu:
            vm->cpu.ip = 0x00BFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x00C2u; break;
        case 0x00C2u:
            vm->cpu.ip = 0x00C2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x00C5u; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x00CBu; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            pc = pr_cc_e(&vm->cpu) ? 0x00EDu : 0x00CDu; break;
        case 0x00CDu:
            vm->cpu.ip = 0x00CDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00D3u; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            st = pr_vm_call_far(vm, 0x00D8u, 0x0068u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00D8u:
            vm->cpu.ip = 0x00D8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x00E0u; break;
        case 0x00E0u:
            vm->cpu.ip = 0x00E0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x00E8u; break;
        case 0x00E8u:
            vm->cpu.ip = 0x00E8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            pc = 0x00C5u; break;
        case 0x00EDu:
            vm->cpu.ip = 0x00EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x00F1u; break;
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x00F3u; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0596u), (uint16_t)(vm->cpu.ax));
            pc = 0x00F8u; break;
        case 0x00F8u:
            vm->cpu.ip = 0x00F8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x00FCu; break;
        case 0x00FCu:
            vm->cpu.ip = 0x00FCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x00FDu; break;
        case 0x00FDu:
            vm->cpu.ip = 0x00FDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            st = pr_vm_call_near(vm, 0x0101u, 0x0131u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0101u:
            vm->cpu.ip = 0x0101u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0104u; break;
        case 0x0104u:
            vm->cpu.ip = 0x0104u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0107u; break;
        case 0x0107u:
            vm->cpu.ip = 0x0107u;
            pc = pr_cc_e(&vm->cpu) ? 0x011Eu : 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x010Cu; break;
        case 0x010Cu:
            vm->cpu.ip = 0x010Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x010Fu; break;
        case 0x010Fu:
            vm->cpu.ip = 0x010Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            st = pr_vm_call_near(vm, 0x0113u, 0x01F6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0113u:
            vm->cpu.ip = 0x0113u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x0116u; break;
        case 0x0116u:
            vm->cpu.ip = 0x0116u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0117u; break;
        case 0x0117u:
            vm->cpu.ip = 0x0117u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0118u; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0119u; break;
        case 0x0119u:
            vm->cpu.ip = 0x0119u;
            st = pr_vm_call_near(vm, 0x011Cu, 0x0131u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x011Cu:
            vm->cpu.ip = 0x011Cu;
            pc = 0x0101u; break;
        case 0x011Eu:
            vm->cpu.ip = 0x011Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x0121u; break;
        case 0x0121u:
            vm->cpu.ip = 0x0121u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0122u; break;
        case 0x0122u:
            vm->cpu.ip = 0x0122u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0123u; break;
        case 0x0123u:
            vm->cpu.ip = 0x0123u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0124u; break;
        case 0x0124u:
            vm->cpu.ip = 0x0124u;
            st = pr_vm_call_near(vm, 0x0127u, 0x0880u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0127u:
            vm->cpu.ip = 0x0127u;
            pc = 0x00ADu; break;
        case 0x0129u:
            vm->cpu.ip = 0x0129u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x012Au; break;
        case 0x012Au:
            vm->cpu.ip = 0x012Au;
            st = pr_vm_call_near(vm, 0x012Du, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x012Du:
            vm->cpu.ip = 0x012Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x012Fu; break;
        case 0x012Fu:
            vm->cpu.ip = 0x012Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0130u; break;
        case 0x0130u:
            vm->cpu.ip = 0x0130u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_007a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x002Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_002f_007a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
