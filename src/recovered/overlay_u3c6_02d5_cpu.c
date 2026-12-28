/* SUPERSEDED for OVL_03C6_02D5 by src/game/display/redraw_cell_and_conditionally_draw_occupant.c; kept for its own tests and audits. */ #include "poolrad/recovered/overlay_u3c6_02d5_cpu.h"
#include "poolrad/borland_rtl.h"

/* OVL_03C6_02D5: canonical_seg=0x03C6 entry=0x02D5 reachable_end=0x03A0 (203 code B, 203 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_02d5(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x02D5u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x02D6u; break;
        case 0x02D6u:
            vm->cpu.ip = 0x02D6u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x02DBu; break;
        case 0x02DBu:
            vm->cpu.ip = 0x02DBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x02DFu; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x02E3u; break;
        case 0x02E3u:
            vm->cpu.ip = 0x02E3u;
            pr_vm_cbw(vm);
            pc = 0x02E4u; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x02E6u; break;
        case 0x02E6u:
            vm->cpu.ip = 0x02E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_vm_cbw(vm);
            pc = 0x02EAu; break;
        case 0x02EAu:
            vm->cpu.ip = 0x02EAu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x02EFu; break;
        case 0x02EFu:
            vm->cpu.ip = 0x02EFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x02F3u; break;
        case 0x02F3u:
            vm->cpu.ip = 0x02F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x02F7u; break;
        case 0x02F7u:
            vm->cpu.ip = 0x02F7u;
            pr_vm_cbw(vm);
            pc = 0x02F8u; break;
        case 0x02F8u:
            vm->cpu.ip = 0x02F8u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x02FAu; break;
        case 0x02FAu:
            vm->cpu.ip = 0x02FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x02FDu; break;
        case 0x02FDu:
            vm->cpu.ip = 0x02FDu;
            pr_vm_cbw(vm);
            pc = 0x02FEu; break;
        case 0x02FEu:
            vm->cpu.ip = 0x02FEu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0300u; break;
        case 0x0300u:
            vm->cpu.ip = 0x0300u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0303u; break;
        case 0x0303u:
            vm->cpu.ip = 0x0303u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0306u; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0307u; break;
        case 0x0307u:
            vm->cpu.ip = 0x0307u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x030Au; break;
        case 0x030Au:
            vm->cpu.ip = 0x030Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x030Bu; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x030Du; break;
        case 0x030Du:
            vm->cpu.ip = 0x030Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x030Eu; break;
        case 0x030Eu:
            vm->cpu.ip = 0x030Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            st = pr_vm_call_near(vm, 0x0312u, 0x052Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0315u; break;
        case 0x0315u:
            vm->cpu.ip = 0x0315u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0316u; break;
        case 0x0316u:
            vm->cpu.ip = 0x0316u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0319u; break;
        case 0x0319u:
            vm->cpu.ip = 0x0319u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x031Au; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x031Du; break;
        case 0x031Du:
            vm->cpu.ip = 0x031Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x031Eu; break;
        case 0x031Eu:
            vm->cpu.ip = 0x031Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x031Fu; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0322u; break;
        case 0x0322u:
            vm->cpu.ip = 0x0322u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0323u; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0324u; break;
        case 0x0324u:
            vm->cpu.ip = 0x0324u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            st = pr_vm_call_near(vm, 0x0328u, 0x04BEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x032Cu; break;
        case 0x032Cu:
            vm->cpu.ip = 0x032Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x039Au : 0x032Eu; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0331u; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0333u; break;
        case 0x0333u:
            vm->cpu.ip = 0x0333u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0335u; break;
        case 0x0335u:
            vm->cpu.ip = 0x0335u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0337u; break;
        case 0x0337u:
            vm->cpu.ip = 0x0337u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0339u; break;
        case 0x0339u:
            vm->cpu.ip = 0x0339u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x0341u; break;
        case 0x0341u:
            vm->cpu.ip = 0x0341u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0343u; break;
        case 0x0343u:
            vm->cpu.ip = 0x0343u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0344u; break;
        case 0x0344u:
            vm->cpu.ip = 0x0344u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0345u; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            st = pr_vm_call_near(vm, 0x0348u, 0x071Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            pc = pr_cc_e(&vm->cpu) ? 0x039Au : 0x034Cu; break;
        case 0x034Cu:
            vm->cpu.ip = 0x034Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x034Fu; break;
        case 0x034Fu:
            vm->cpu.ip = 0x034Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0351u; break;
        case 0x0351u:
            vm->cpu.ip = 0x0351u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0353u; break;
        case 0x0353u:
            vm->cpu.ip = 0x0353u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x604Au))));
            pc = 0x0357u; break;
        case 0x0357u:
            vm->cpu.ip = 0x0357u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x035Bu; break;
        case 0x035Bu:
            vm->cpu.ip = 0x035Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x035Du; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x035Fu; break;
        case 0x035Fu:
            vm->cpu.ip = 0x035Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6092u))));
            pc = 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0364u; break;
        case 0x0364u:
            vm->cpu.ip = 0x0364u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0367u; break;
        case 0x0367u:
            vm->cpu.ip = 0x0367u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x036Bu; break;
        case 0x036Bu:
            vm->cpu.ip = 0x036Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x036Fu; break;
        case 0x036Fu:
            vm->cpu.ip = 0x036Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x0373u; break;
        case 0x0373u:
            vm->cpu.ip = 0x0373u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u))));
            pc = 0x037Cu; break;
        case 0x037Cu:
            vm->cpu.ip = 0x037Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x037Du; break;
        case 0x037Du:
            vm->cpu.ip = 0x037Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0380u; break;
        case 0x0380u:
            vm->cpu.ip = 0x0380u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0383u; break;
        case 0x0383u:
            vm->cpu.ip = 0x0383u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0385u; break;
        case 0x0385u:
            vm->cpu.ip = 0x0385u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0387u; break;
        case 0x0387u:
            vm->cpu.ip = 0x0387u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0389u; break;
        case 0x0389u:
            vm->cpu.ip = 0x0389u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x038Fu; break;
        case 0x038Fu:
            vm->cpu.ip = 0x038Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00BFu))));
            pc = 0x0394u; break;
        case 0x0394u:
            vm->cpu.ip = 0x0394u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0395u; break;
        case 0x0395u:
            vm->cpu.ip = 0x0395u;
            st = pr_vm_call_far(vm, 0x039Au, 0x03E9u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x039Cu; break;
        case 0x039Cu:
            vm->cpu.ip = 0x039Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_02d5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_03c6_02d5(&vm);
    *cpu_inout = vm.cpu;
    return st;
}

void pr_vm_register_ovl03c6_02d5(void)
{
    static const pr_vm_entry entries[] = {
        { "OVL_03C6_02D5", 0x03C6u, 0x02D5u, 203u, 4u, pr_vm_body_ovl_03c6_02d5 },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
