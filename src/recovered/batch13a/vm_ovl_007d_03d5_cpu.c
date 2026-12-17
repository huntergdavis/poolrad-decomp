#include "poolrad/batch13a_vm.h"

/* OVL_007D_03D5: canonical_seg=0x007D entry=0x03D5 reachable_end=0x047A (165 code B, 165 bound B) */
pr_vm_status pr_vm_body_ovl_007d_03d5(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x03D5u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x03D6u; break;
        case 0x03D6u:
            vm->cpu.ip = 0x03D6u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x03D8u; break;
        case 0x03D8u:
            vm->cpu.ip = 0x03D8u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x03DBu; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x00u));
            pc = 0x03DFu; break;
        case 0x03DFu:
            vm->cpu.ip = 0x03DFu;
            pc = 0x03E4u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x03E4u; break;
        case 0x03E4u:
            vm->cpu.ip = 0x03E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x03E7u; break;
        case 0x03E7u:
            vm->cpu.ip = 0x03E7u;
            pr_vm_cbw(vm);
            pc = 0x03E8u; break;
        case 0x03E8u:
            vm->cpu.ip = 0x03E8u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x49C6u));
            pc = 0x03EBu; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x03EDu; break;
        case 0x03EDu:
            vm->cpu.ip = 0x03EDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x03F1u; break;
        case 0x03F1u:
            vm->cpu.ip = 0x03F1u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x6E00u)));
            pc = 0x03F8u; break;
        case 0x03F8u:
            vm->cpu.ip = 0x03F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x03FBu; break;
        case 0x03FBu:
            vm->cpu.ip = 0x03FBu;
            pr_vm_cbw(vm);
            pc = 0x03FCu; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x03FEu; break;
        case 0x03FEu:
            vm->cpu.ip = 0x03FEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x0403u; break;
        case 0x0403u:
            vm->cpu.ip = 0x0403u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0407u; break;
        case 0x0407u:
            vm->cpu.ip = 0x0407u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03E1u : 0x0409u; break;
        case 0x0409u:
            vm->cpu.ip = 0x0409u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x040Cu; break;
        case 0x040Cu:
            vm->cpu.ip = 0x040Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x040Fu; break;
        case 0x040Fu:
            vm->cpu.ip = 0x040Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0411u; break;
        case 0x0411u:
            vm->cpu.ip = 0x0411u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0414u; break;
        case 0x0414u:
            vm->cpu.ip = 0x0414u;
            pc = pr_cc_a(&vm->cpu) ? 0x043Au : 0x0416u; break;
        case 0x0416u:
            vm->cpu.ip = 0x0416u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            pc = 0x041Eu; break;
        case 0x041Bu:
            vm->cpu.ip = 0x041Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0421u; break;
        case 0x0421u:
            vm->cpu.ip = 0x0421u;
            pr_vm_cbw(vm);
            pc = 0x0422u; break;
        case 0x0422u:
            vm->cpu.ip = 0x0422u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0424u; break;
        case 0x0424u:
            vm->cpu.ip = 0x0424u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0426u; break;
        case 0x0426u:
            vm->cpu.ip = 0x0426u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF2u); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0429u; break;
        case 0x0429u:
            vm->cpu.ip = 0x0429u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF2u));
            pc = 0x042Cu; break;
        case 0x042Cu:
            vm->cpu.ip = 0x042Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x042Du; break;
        case 0x042Du:
            vm->cpu.ip = 0x042Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x042Fu; break;
        case 0x042Fu:
            vm->cpu.ip = 0x042Fu;
            st = pr_vm_call_near(vm, 0x0432u, 0x02F2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0432u:
            vm->cpu.ip = 0x0432u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u))));
            pc = 0x0435u; break;
        case 0x0435u:
            vm->cpu.ip = 0x0435u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x0438u; break;
        case 0x0438u:
            vm->cpu.ip = 0x0438u;
            pc = pr_cc_ne(&vm->cpu) ? 0x041Bu : 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x00u));
            pc = 0x043Eu; break;
        case 0x043Eu:
            vm->cpu.ip = 0x043Eu;
            pc = 0x0443u; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0443u; break;
        case 0x0443u:
            vm->cpu.ip = 0x0443u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0446u; break;
        case 0x0446u:
            vm->cpu.ip = 0x0446u;
            pr_vm_cbw(vm);
            pc = 0x0447u; break;
        case 0x0447u:
            vm->cpu.ip = 0x0447u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x044Bu; break;
        case 0x044Bu:
            vm->cpu.ip = 0x044Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF2u)));
            pc = 0x044Eu; break;
        case 0x044Eu:
            vm->cpu.ip = 0x044Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pr_vm_cbw(vm);
            pc = 0x0452u; break;
        case 0x0452u:
            vm->cpu.ip = 0x0452u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x49C6u));
            pc = 0x0455u; break;
        case 0x0455u:
            vm->cpu.ip = 0x0455u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x045Bu; break;
        case 0x045Bu:
            vm->cpu.ip = 0x045Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x6E00u), (uint16_t)(vm->cpu.dx));
            pc = 0x0462u; break;
        case 0x0462u:
            vm->cpu.ip = 0x0462u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x06u); }
            pc = 0x0466u; break;
        case 0x0466u:
            vm->cpu.ip = 0x0466u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0440u : 0x0468u; break;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x046Bu; break;
        case 0x046Bu:
            vm->cpu.ip = 0x046Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x046Fu; break;
        case 0x046Fu:
            vm->cpu.ip = 0x046Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0471u; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            st = pr_vm_call_near(vm, 0x0474u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0476u; break;
        case 0x0476u:
            vm->cpu.ip = 0x0476u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0477u; break;
        case 0x0477u:
            vm->cpu.ip = 0x0477u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007d_03d5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_007d_03d5(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
