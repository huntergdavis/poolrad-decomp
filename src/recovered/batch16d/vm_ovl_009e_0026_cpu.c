#include "poolrad/batch16d_vm.h"

/* OVL_009E_0026: canonical_seg=0x009E entry=0x0026 reachable_end=0x0140 (282 code B, 314 bound B) */
pr_vm_status pr_vm_body_ovl_009e_0026(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0026u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0026u:
            vm->cpu.ip = 0x0026u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0027u; break;
        case 0x0027u:
            vm->cpu.ip = 0x0027u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0029u; break;
        case 0x0029u:
            vm->cpu.ip = 0x0029u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x002Cu; break;
        case 0x002Cu:
            vm->cpu.ip = 0x002Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x002Fu; break;
        case 0x002Fu:
            vm->cpu.ip = 0x002Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0032u; break;
        case 0x0032u:
            vm->cpu.ip = 0x0032u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0035u; break;
        case 0x0035u:
            vm->cpu.ip = 0x0035u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0038u; break;
        case 0x0038u:
            vm->cpu.ip = 0x0038u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x003Bu; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x003Eu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0078u : 0x0040u; break;
        case 0x0040u:
            vm->cpu.ip = 0x0040u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0043u; break;
        case 0x0043u:
            vm->cpu.ip = 0x0043u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x0047u; break;
        case 0x0047u:
            vm->cpu.ip = 0x0047u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x004Cu; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x004Fu; break;
        case 0x004Fu:
            vm->cpu.ip = 0x004Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0052u; break;
        case 0x0052u:
            vm->cpu.ip = 0x0052u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0055u; break;
        case 0x0055u:
            vm->cpu.ip = 0x0055u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0058u; break;
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            pc = pr_cc_e(&vm->cpu) ? 0x0078u : 0x005Au; break;
        case 0x005Au:
            vm->cpu.ip = 0x005Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x005Du; break;
        case 0x005Du:
            vm->cpu.ip = 0x005Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0060u; break;
        case 0x0060u:
            vm->cpu.ip = 0x0060u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0063u; break;
        case 0x0063u:
            vm->cpu.ip = 0x0063u;
            pc = pr_cc_e(&vm->cpu) ? 0x0078u : 0x0065u; break;
        case 0x0065u:
            vm->cpu.ip = 0x0065u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x006Cu; break;
        case 0x006Cu:
            vm->cpu.ip = 0x006Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x0070u; break;
        case 0x0070u:
            vm->cpu.ip = 0x0070u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0073u; break;
        case 0x0073u:
            vm->cpu.ip = 0x0073u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x0076u; break;
        case 0x0076u:
            vm->cpu.ip = 0x0076u;
            pc = 0x0052u; break;
        case 0x0078u:
            vm->cpu.ip = 0x0078u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x007Bu; break;
        case 0x007Bu:
            vm->cpu.ip = 0x007Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x007Eu; break;
        case 0x007Eu:
            vm->cpu.ip = 0x007Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0083u : 0x0080u; break;
        case 0x0080u:
            vm->cpu.ip = 0x0080u;
            pc = 0x013Au; break;
        case 0x0083u:
            vm->cpu.ip = 0x0083u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0086u; break;
        case 0x0086u:
            vm->cpu.ip = 0x0086u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0004u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x008Bu; break;
        case 0x008Bu:
            vm->cpu.ip = 0x008Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x00A4u : 0x008Du; break;
        case 0x008Du:
            vm->cpu.ip = 0x008Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0090u; break;
        case 0x0090u:
            vm->cpu.ip = 0x0090u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0091u; break;
        case 0x0091u:
            vm->cpu.ip = 0x0091u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0094u; break;
        case 0x0094u:
            vm->cpu.ip = 0x0094u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0097u; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x009Au; break;
        case 0x009Au:
            vm->cpu.ip = 0x009Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x009Du; break;
        case 0x009Du:
            vm->cpu.ip = 0x009Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x009Fu; break;
        case 0x009Fu:
            vm->cpu.ip = 0x009Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00A1u; break;
        case 0x00A1u:
            vm->cpu.ip = 0x00A1u;
            st = pr_vm_call_near(vm, 0x00A4u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00A4u:
            vm->cpu.ip = 0x00A4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x00ABu; break;
        case 0x00ABu:
            vm->cpu.ip = 0x00ABu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x00B0u; break;
        case 0x00B0u:
            vm->cpu.ip = 0x00B0u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00D3u : 0x00B5u; break;
        case 0x00B5u:
            vm->cpu.ip = 0x00B5u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x00B8u; break;
        case 0x00B8u:
            vm->cpu.ip = 0x00B8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x00D3u : 0x00BAu; break;
        case 0x00BAu:
            vm->cpu.ip = 0x00BAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x00BDu; break;
        case 0x00BDu:
            vm->cpu.ip = 0x00BDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x00C1u; break;
        case 0x00C1u:
            vm->cpu.ip = 0x00C1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x00C5u; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu), (uint16_t)(vm->cpu.ax));
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u), (uint16_t)(vm->cpu.dx));
            pc = 0x00D1u; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            pc = 0x012Bu; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x00D6u; break;
        case 0x00D6u:
            vm->cpu.ip = 0x00D6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x00DAu; break;
        case 0x00DAu:
            vm->cpu.ip = 0x00DAu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x00E2u; break;
        case 0x00E2u:
            vm->cpu.ip = 0x00E2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x00E8u; break;
        case 0x00E8u:
            vm->cpu.ip = 0x00E8u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            pc = pr_cc_e(&vm->cpu) ? 0x0115u : 0x00EDu; break;
        case 0x00EDu:
            vm->cpu.ip = 0x00EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x00F0u; break;
        case 0x00F0u:
            vm->cpu.ip = 0x00F0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x00F4u; break;
        case 0x00F4u:
            vm->cpu.ip = 0x00F4u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x00F8u; break;
        case 0x00F8u:
            vm->cpu.ip = 0x00F8u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0102u : 0x00FDu; break;
        case 0x00FDu:
            vm->cpu.ip = 0x00FDu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0100u; break;
        case 0x0100u:
            vm->cpu.ip = 0x0100u;
            pc = pr_cc_e(&vm->cpu) ? 0x0115u : 0x0102u; break;
        case 0x0102u:
            vm->cpu.ip = 0x0102u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0105u; break;
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0110u; break;
        case 0x0110u:
            vm->cpu.ip = 0x0110u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0113u; break;
        case 0x0113u:
            vm->cpu.ip = 0x0113u;
            pc = 0x00E5u; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0118u; break;
        case 0x0118u:
            vm->cpu.ip = 0x0118u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x011Cu; break;
        case 0x011Cu:
            vm->cpu.ip = 0x011Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x0120u; break;
        case 0x0120u:
            vm->cpu.ip = 0x0120u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0123u; break;
        case 0x0123u:
            vm->cpu.ip = 0x0123u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint16_t)(vm->cpu.ax));
            pc = 0x0127u; break;
        case 0x0127u:
            vm->cpu.ip = 0x0127u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u), (uint16_t)(vm->cpu.dx));
            pc = 0x012Bu; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x012Eu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x0131u; break;
        case 0x0131u:
            vm->cpu.ip = 0x0131u;
            vm->cpu.ax = (uint16_t)(0x0009u);
            pc = 0x0134u; break;
        case 0x0134u:
            vm->cpu.ip = 0x0134u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0135u; break;
        case 0x0135u:
            vm->cpu.ip = 0x0135u;
            st = pr_vm_call_far(vm, 0x013Au, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x013Au:
            vm->cpu.ip = 0x013Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x013Cu; break;
        case 0x013Cu:
            vm->cpu.ip = 0x013Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x013Du; break;
        case 0x013Du:
            vm->cpu.ip = 0x013Du;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_009e_0026(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x009Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_009e_0026(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
