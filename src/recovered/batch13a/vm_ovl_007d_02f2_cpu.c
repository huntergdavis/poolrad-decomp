#include "poolrad/batch13a_vm.h"

/* OVL_007D_02F2: canonical_seg=0x007D entry=0x02F2 reachable_end=0x03A3 (177 code B, 177 bound B) */
pr_vm_status pr_vm_body_ovl_007d_02f2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x02F2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x02F3u; break;
        case 0x02F3u:
            vm->cpu.ip = 0x02F3u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x02F5u; break;
        case 0x02F5u:
            vm->cpu.ip = 0x02F5u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x02F8u; break;
        case 0x02F8u:
            vm->cpu.ip = 0x02F8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x02FCu; break;
        case 0x02FCu:
            vm->cpu.ip = 0x02FCu;
            pc = 0x0301u; break;
        case 0x02FEu:
            vm->cpu.ip = 0x02FEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0301u; break;
        case 0x0301u:
            vm->cpu.ip = 0x0301u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0304u; break;
        case 0x0304u:
            vm->cpu.ip = 0x0304u;
            pr_vm_cbw(vm);
            pc = 0x0305u; break;
        case 0x0305u:
            vm->cpu.ip = 0x0305u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0307u; break;
        case 0x0307u:
            vm->cpu.ip = 0x0307u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0309u; break;
        case 0x0309u:
            vm->cpu.ip = 0x0309u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x363Au)));
            pc = 0x030Du; break;
        case 0x030Du:
            vm->cpu.ip = 0x030Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0310u; break;
        case 0x0310u:
            vm->cpu.ip = 0x0310u;
            pr_vm_cbw(vm);
            pc = 0x0311u; break;
        case 0x0311u:
            vm->cpu.ip = 0x0311u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0313u; break;
        case 0x0313u:
            vm->cpu.ip = 0x0313u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0316u; break;
        case 0x0316u:
            vm->cpu.ip = 0x0316u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0318u; break;
        case 0x0318u:
            vm->cpu.ip = 0x0318u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x031Bu; break;
        case 0x031Bu:
            vm->cpu.ip = 0x031Bu;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x031Du; break;
        case 0x031Du:
            vm->cpu.ip = 0x031Du;
            pc = pr_cc_b(&vm->cpu) ? 0x0394u : 0x031Fu; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0323u; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            pc = pr_cc_e(&vm->cpu) ? 0x0363u : 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x032Au; break;
        case 0x032Au:
            vm->cpu.ip = 0x032Au;
            pr_vm_cbw(vm);
            pc = 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x032Du; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0330u; break;
        case 0x0330u:
            vm->cpu.ip = 0x0330u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0332u; break;
        case 0x0332u:
            vm->cpu.ip = 0x0332u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0335u; break;
        case 0x0335u:
            vm->cpu.ip = 0x0335u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0338u; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            pr_vm_cbw(vm);
            pc = 0x0339u; break;
        case 0x0339u:
            vm->cpu.ip = 0x0339u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x033Bu; break;
        case 0x033Bu:
            vm->cpu.ip = 0x033Bu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x363Au)));
            pc = 0x0341u; break;
        case 0x0341u:
            vm->cpu.ip = 0x0341u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0344u; break;
        case 0x0344u:
            vm->cpu.ip = 0x0344u;
            pr_vm_cbw(vm);
            pc = 0x0345u; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0347u; break;
        case 0x0347u:
            vm->cpu.ip = 0x0347u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x034Cu; break;
        case 0x034Cu:
            vm->cpu.ip = 0x034Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x034Fu; break;
        case 0x034Fu:
            vm->cpu.ip = 0x034Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0351u; break;
        case 0x0351u:
            vm->cpu.ip = 0x0351u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0353u; break;
        case 0x0353u:
            vm->cpu.ip = 0x0353u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0356u; break;
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            pr_vm_cbw(vm);
            pc = 0x0357u; break;
        case 0x0357u:
            vm->cpu.ip = 0x0357u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0359u; break;
        case 0x0359u:
            vm->cpu.ip = 0x0359u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x035Cu; break;
        case 0x035Cu:
            vm->cpu.ip = 0x035Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x035Eu; break;
        case 0x035Eu:
            vm->cpu.ip = 0x035Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.dx));
            pc = 0x0361u; break;
        case 0x0361u:
            vm->cpu.ip = 0x0361u;
            pc = 0x0394u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x0366u; break;
        case 0x0366u:
            vm->cpu.ip = 0x0366u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x036Au; break;
        case 0x036Au:
            vm->cpu.ip = 0x036Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x0370u; break;
        case 0x0370u:
            vm->cpu.ip = 0x0370u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0373u; break;
        case 0x0373u:
            vm->cpu.ip = 0x0373u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0376u; break;
        case 0x0376u:
            vm->cpu.ip = 0x0376u;
            pc = pr_cc_e(&vm->cpu) ? 0x0394u : 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x037Bu; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0030u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0382u; break;
        case 0x0382u:
            vm->cpu.ip = 0x0382u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x0387u; break;
        case 0x0387u:
            vm->cpu.ip = 0x0387u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x038Cu; break;
        case 0x038Cu:
            vm->cpu.ip = 0x038Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x038Fu; break;
        case 0x038Fu:
            vm->cpu.ip = 0x038Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x0392u; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            pc = 0x0370u; break;
        case 0x0394u:
            vm->cpu.ip = 0x0394u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0398u; break;
        case 0x0398u:
            vm->cpu.ip = 0x0398u;
            pc = pr_cc_e(&vm->cpu) ? 0x039Du : 0x039Au; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            pc = 0x02FEu; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x039Fu; break;
        case 0x039Fu:
            vm->cpu.ip = 0x039Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x03A0u; break;
        case 0x03A0u:
            vm->cpu.ip = 0x03A0u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007d_02f2(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x007Du };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_007d_02f2(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
