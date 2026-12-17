#include "poolrad/batch16b_vm.h"

/* OVL_005E_0000: canonical_seg=0x005E entry=0x0000 reachable_end=0x0123 (291 code B, 291 bound B) */
pr_vm_status pr_vm_body_ovl_005e_0000(pr_vm *vm)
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
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x0006u; break;
        case 0x0006u:
            vm->cpu.ip = 0x0006u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0009u; break;
        case 0x0009u:
            vm->cpu.ip = 0x0009u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x000Eu; break;
        case 0x000Eu:
            vm->cpu.ip = 0x000Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.di));
            pc = 0x0011u; break;
        case 0x0011u:
            vm->cpu.ip = 0x0011u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.es));
            pc = 0x0014u; break;
        case 0x0014u:
            vm->cpu.ip = 0x0014u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0017u; break;
        case 0x0017u:
            vm->cpu.ip = 0x0017u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x001Bu; break;
        case 0x001Bu:
            vm->cpu.ip = 0x001Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x001Eu; break;
        case 0x001Eu:
            vm->cpu.ip = 0x001Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u), (uint8_t)(0x01u));
            pc = 0x0023u; break;
        case 0x0023u:
            vm->cpu.ip = 0x0023u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0026u; break;
        case 0x0026u:
            vm->cpu.ip = 0x0026u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint8_t)(0x01u));
            pc = 0x002Bu; break;
        case 0x002Bu:
            vm->cpu.ip = 0x002Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x002Eu; break;
        case 0x002Eu:
            vm->cpu.ip = 0x002Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u), (uint8_t)(0x00u));
            pc = 0x0033u; break;
        case 0x0033u:
            vm->cpu.ip = 0x0033u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0036u; break;
        case 0x0036u:
            vm->cpu.ip = 0x0036u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(0x02u));
            pc = 0x003Bu; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x003Eu; break;
        case 0x003Eu:
            vm->cpu.ip = 0x003Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0041u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0042u; break;
        case 0x0042u:
            vm->cpu.ip = 0x0042u;
            st = pr_vm_call_near(vm, 0x0045u, 0x0D23u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0045u:
            vm->cpu.ip = 0x0045u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0048u; break;
        case 0x0048u:
            vm->cpu.ip = 0x0048u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A2u))));
            pc = 0x004Du; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0050u; break;
        case 0x0050u:
            vm->cpu.ip = 0x0050u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Du), (uint8_t)(0x00u));
            pc = 0x0055u; break;
        case 0x0055u:
            vm->cpu.ip = 0x0055u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x0057u; break;
        case 0x0057u:
            vm->cpu.ip = 0x0057u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0058u; break;
        case 0x0058u:
            vm->cpu.ip = 0x0058u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x005Bu; break;
        case 0x005Bu:
            vm->cpu.ip = 0x005Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x005Eu; break;
        case 0x005Eu:
            vm->cpu.ip = 0x005Eu;
            st = pr_vm_call_far(vm, 0x0063u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0063u:
            vm->cpu.ip = 0x0063u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Au))));
            pc = 0x0066u; break;
        case 0x0066u:
            vm->cpu.ip = 0x0066u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0067u; break;
        case 0x0067u:
            vm->cpu.ip = 0x0067u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0068u; break;
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            st = pr_vm_call_near(vm, 0x006Bu, 0x0E52u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x006Bu:
            vm->cpu.ip = 0x006Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x006Eu; break;
        case 0x006Eu:
            vm->cpu.ip = 0x006Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0114u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0073u; break;
        case 0x0073u:
            vm->cpu.ip = 0x0073u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0076u; break;
        case 0x0076u:
            vm->cpu.ip = 0x0076u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x006Bu))));
            pc = 0x007Au; break;
        case 0x007Au:
            vm->cpu.ip = 0x007Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x007Du; break;
        case 0x007Du:
            vm->cpu.ip = 0x007Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0084u; break;
        case 0x0084u:
            vm->cpu.ip = 0x0084u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x008Au; break;
        case 0x008Au:
            vm->cpu.ip = 0x008Au;
            pc = pr_cc_e(&vm->cpu) ? 0x00FFu : 0x008Cu; break;
        case 0x008Cu:
            vm->cpu.ip = 0x008Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x008Fu; break;
        case 0x008Fu:
            vm->cpu.ip = 0x008Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0092u; break;
        case 0x0092u:
            vm->cpu.ip = 0x0092u;
            st = pr_vm_call_far(vm, 0x0097u, 0x00BAu, 0x1168u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            pr_vm_cbw(vm);
            pc = 0x0098u; break;
        case 0x0098u:
            vm->cpu.ip = 0x0098u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0099u; break;
        case 0x0099u:
            vm->cpu.ip = 0x0099u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x009Cu; break;
        case 0x009Cu:
            vm->cpu.ip = 0x009Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x009Eu; break;
        case 0x009Eu:
            vm->cpu.ip = 0x009Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x009Fu; break;
        case 0x009Fu:
            vm->cpu.ip = 0x009Fu;
            st = pr_vm_call_far(vm, 0x00A4u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x00A4u:
            vm->cpu.ip = 0x00A4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00A6u; break;
        case 0x00A6u:
            vm->cpu.ip = 0x00A6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.dx = (uint16_t)(_v); }
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00ACu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00B0u; break;
        case 0x00B0u:
            vm->cpu.ip = 0x00B0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x00B8u; break;
        case 0x00B8u:
            vm->cpu.ip = 0x00B8u;
            pc = pr_cc_ge(&vm->cpu) ? 0x00C2u : 0x00BAu; break;
        case 0x00BAu:
            vm->cpu.ip = 0x00BAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00BDu; break;
        case 0x00BDu:
            vm->cpu.ip = 0x00BDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(0x01u));
            pc = 0x00C2u; break;
        case 0x00C2u:
            vm->cpu.ip = 0x00C2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x00C5u; break;
        case 0x00C5u:
            vm->cpu.ip = 0x00C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu))));
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            pr_vm_cbw(vm);
            pc = 0x00CBu; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x00D0u; break;
        case 0x00D0u:
            vm->cpu.ip = 0x00D0u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0596u))));
            pc = 0x00D5u; break;
        case 0x00D5u:
            vm->cpu.ip = 0x00D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x00D7u; break;
        case 0x00D7u:
            vm->cpu.ip = 0x00D7u;
            pc = pr_cc_e(&vm->cpu) ? 0x00E1u : 0x00D9u; break;
        case 0x00D9u:
            vm->cpu.ip = 0x00D9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00DCu; break;
        case 0x00DCu:
            vm->cpu.ip = 0x00DCu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), 0x06u))); }
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00E4u; break;
        case 0x00E4u:
            vm->cpu.ip = 0x00E4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x00E9u; break;
        case 0x00E9u:
            vm->cpu.ip = 0x00E9u;
            pc = pr_cc_l(&vm->cpu) ? 0x00F5u : 0x00EBu; break;
        case 0x00EBu:
            vm->cpu.ip = 0x00EBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00EEu; break;
        case 0x00EEu:
            vm->cpu.ip = 0x00EEu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0003u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x00F3u; break;
        case 0x00F3u:
            vm->cpu.ip = 0x00F3u;
            pc = pr_cc_le(&vm->cpu) ? 0x00FDu : 0x00F5u; break;
        case 0x00F5u:
            vm->cpu.ip = 0x00F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x00F8u; break;
        case 0x00F8u:
            vm->cpu.ip = 0x00F8u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(0x00u));
            pc = 0x00FDu; break;
        case 0x00FDu:
            vm->cpu.ip = 0x00FDu;
            pc = 0x0107u; break;
        case 0x00FFu:
            vm->cpu.ip = 0x00FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0102u; break;
        case 0x0102u:
            vm->cpu.ip = 0x0102u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u), (uint8_t)(0x00u));
            pc = 0x0107u; break;
        case 0x0107u:
            vm->cpu.ip = 0x0107u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x010Au; break;
        case 0x010Au:
            vm->cpu.ip = 0x010Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x010Eu; break;
        case 0x010Eu:
            vm->cpu.ip = 0x010Eu;
            st = pr_vm_call_near(vm, 0x0111u, 0x0123u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0111u:
            vm->cpu.ip = 0x0111u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0114u; break;
        case 0x0114u:
            vm->cpu.ip = 0x0114u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0119u; break;
        case 0x0119u:
            vm->cpu.ip = 0x0119u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x011Du; break;
        case 0x011Du:
            vm->cpu.ip = 0x011Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x011Fu; break;
        case 0x011Fu:
            vm->cpu.ip = 0x011Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0120u; break;
        case 0x0120u:
            vm->cpu.ip = 0x0120u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_0000(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
