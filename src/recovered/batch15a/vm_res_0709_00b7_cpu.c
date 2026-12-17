#include "poolrad/batch15a_vm.h"

/* RES_0709_00B7: canonical_seg=0x0709 entry=0x00B7 reachable_end=0x0171 (186 code B, 197 bound B) */
pr_vm_status pr_vm_body_res_0709_00b7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x00B7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x00B7u:
            vm->cpu.ip = 0x00B7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x00B8u; break;
        case 0x00B8u:
            vm->cpu.ip = 0x00B8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x00BAu; break;
        case 0x00BAu:
            vm->cpu.ip = 0x00BAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x00BDu; break;
        case 0x00BDu:
            vm->cpu.ip = 0x00BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Au))));
            pc = 0x00C0u; break;
        case 0x00C0u:
            vm->cpu.ip = 0x00C0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00C3u; break;
        case 0x00C3u:
            vm->cpu.ip = 0x00C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x00C6u; break;
        case 0x00C6u:
            vm->cpu.ip = 0x00C6u;
            pr_vm_cbw(vm);
            pc = 0x00C7u; break;
        case 0x00C7u:
            vm->cpu.ip = 0x00C7u;
            pr_vm_cwd(vm);
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x00C9u; break;
        case 0x00C9u:
            vm->cpu.ip = 0x00C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x00CDu; break;
        case 0x00CDu:
            vm->cpu.ip = 0x00CDu;
            pr_vm_cbw(vm);
            pc = 0x00CEu; break;
        case 0x00CEu:
            vm->cpu.ip = 0x00CEu;
            vm->cpu.dx = (uint16_t)(0x0028u);
            pc = 0x00D1u; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x00D3u; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x00D5u; break;
        case 0x00D5u:
            vm->cpu.ip = 0x00D5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x00D7u; break;
        case 0x00D7u:
            vm->cpu.ip = 0x00D7u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x00D9u; break;
        case 0x00D9u:
            vm->cpu.ip = 0x00D9u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.cx = (uint16_t)(_v); }
            pc = 0x00DAu; break;
        case 0x00DAu:
            vm->cpu.ip = 0x00DAu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x00DBu; break;
        case 0x00DBu:
            vm->cpu.ip = 0x00DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x00DDu; break;
        case 0x00DDu:
            vm->cpu.ip = 0x00DDu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.ax));
            pc = 0x00E2u; break;
        case 0x00E2u:
            vm->cpu.ip = 0x00E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x00E5u; break;
        case 0x00E5u:
            vm->cpu.ip = 0x00E5u;
            pr_vm_cbw(vm);
            pc = 0x00E6u; break;
        case 0x00E6u:
            vm->cpu.ip = 0x00E6u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x00E8u; break;
        case 0x00E8u:
            vm->cpu.ip = 0x00E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            pr_vm_cbw(vm);
            pc = 0x00ECu; break;
        case 0x00ECu:
            vm->cpu.ip = 0x00ECu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x00EEu; break;
        case 0x00EEu:
            vm->cpu.ip = 0x00EEu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x00EFu; break;
        case 0x00EFu:
            vm->cpu.ip = 0x00EFu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x00F1u; break;
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x00F3u; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x00F4u; break;
        case 0x00F4u:
            vm->cpu.ip = 0x00F4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x00F7u; break;
        case 0x00F7u:
            vm->cpu.ip = 0x00F7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x00FAu; break;
        case 0x00FAu:
            vm->cpu.ip = 0x00FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00FBu; break;
        case 0x00FBu:
            vm->cpu.ip = 0x00FBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x00FCu; break;
        case 0x00FCu:
            vm->cpu.ip = 0x00FCu;
            st = pr_vm_call_near(vm, 0x00FFu, 0x00A0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00FFu:
            vm->cpu.ip = 0x00FFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0100u; break;
        case 0x0100u:
            vm->cpu.ip = 0x0100u;
            st = pr_vm_call_near(vm, 0x0103u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0105u; break;
        case 0x0105u:
            vm->cpu.ip = 0x0105u;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x0108u; break;
        case 0x0108u:
            vm->cpu.ip = 0x0108u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x010Bu; break;
        case 0x010Bu:
            vm->cpu.ip = 0x010Bu;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x010Eu; break;
        case 0x010Eu:
            vm->cpu.ip = 0x010Eu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x010Fu; break;
        case 0x010Fu:
            vm->cpu.ip = 0x010Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0112u; break;
        case 0x0112u:
            vm->cpu.ip = 0x0112u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x0115u; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0117u; break;
        case 0x0117u:
            vm->cpu.ip = 0x0117u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x011Au; break;
        case 0x011Au:
            vm->cpu.ip = 0x011Au;
            pc = pr_cc_a(&vm->cpu) ? 0x0151u : 0x011Cu; break;
        case 0x011Cu:
            vm->cpu.ip = 0x011Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x011Fu; break;
        case 0x011Fu:
            vm->cpu.ip = 0x011Fu;
            pc = 0x0124u; break;
        case 0x0121u:
            vm->cpu.ip = 0x0121u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0124u; break;
        case 0x0124u:
            vm->cpu.ip = 0x0124u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A18u)));
            pc = 0x0127u; break;
        case 0x0127u:
            vm->cpu.ip = 0x0127u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0128u; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x012Bu; break;
        case 0x012Bu:
            vm->cpu.ip = 0x012Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x012Cu; break;
        case 0x012Cu:
            vm->cpu.ip = 0x012Cu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x012Du; break;
        case 0x012Du:
            vm->cpu.ip = 0x012Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x012Eu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x0131u; break;
        case 0x0131u:
            vm->cpu.ip = 0x0131u;
            pr_vm_cbw(vm);
            pc = 0x0132u; break;
        case 0x0132u:
            vm->cpu.ip = 0x0132u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0134u; break;
        case 0x0134u:
            vm->cpu.ip = 0x0134u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0137u; break;
        case 0x0137u:
            vm->cpu.ip = 0x0137u;
            pr_vm_cbw(vm);
            pc = 0x0138u; break;
        case 0x0138u:
            vm->cpu.ip = 0x0138u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x013Au; break;
        case 0x013Au:
            vm->cpu.ip = 0x013Au;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x013Bu; break;
        case 0x013Bu:
            vm->cpu.ip = 0x013Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x013Cu; break;
        case 0x013Cu:
            vm->cpu.ip = 0x013Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x013Fu; break;
        case 0x013Fu:
            vm->cpu.ip = 0x013Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0140u; break;
        case 0x0140u:
            vm->cpu.ip = 0x0140u;
            st = pr_vm_call_far(vm, 0x0145u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0145u:
            vm->cpu.ip = 0x0145u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0028u))); }
            pc = 0x0149u; break;
        case 0x0149u:
            vm->cpu.ip = 0x0149u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x014Cu; break;
        case 0x014Cu:
            vm->cpu.ip = 0x014Cu;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x014Fu; break;
        case 0x014Fu:
            vm->cpu.ip = 0x014Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0121u : 0x0151u; break;
        case 0x0151u:
            vm->cpu.ip = 0x0151u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0153u; break;
        case 0x0153u:
            vm->cpu.ip = 0x0153u;
            vm->cpu.dx = (uint16_t)(0x03CEu);
            pc = 0x0156u; break;
        case 0x0156u:
            vm->cpu.ip = 0x0156u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0157u; break;
        case 0x0157u:
            vm->cpu.ip = 0x0157u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0159u; break;
        case 0x0159u:
            vm->cpu.ip = 0x0159u;
            vm->cpu.dx = (uint16_t)(0x03CFu);
            pc = 0x015Cu; break;
        case 0x015Cu:
            vm->cpu.ip = 0x015Cu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x015Du; break;
        case 0x015Du:
            vm->cpu.ip = 0x015Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0160u; break;
        case 0x0160u:
            vm->cpu.ip = 0x0160u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4A1Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0163u; break;
        case 0x0163u:
            vm->cpu.ip = 0x0163u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Au))));
            pc = 0x0166u; break;
        case 0x0166u:
            vm->cpu.ip = 0x0166u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0167u; break;
        case 0x0167u:
            vm->cpu.ip = 0x0167u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0168u; break;
        case 0x0168u:
            vm->cpu.ip = 0x0168u;
            st = pr_vm_call_near(vm, 0x016Bu, 0x00A0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x016Bu:
            vm->cpu.ip = 0x016Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x016Du; break;
        case 0x016Du:
            vm->cpu.ip = 0x016Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x016Eu; break;
        case 0x016Eu:
            vm->cpu.ip = 0x016Eu;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0709_00b7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_0709_00b7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
