#include "poolrad/batch16a_vm.h"

/* OVL_001C_1DB1: canonical_seg=0x001C entry=0x1DB1 reachable_end=0x1E9B (234 code B, 327 bound B) */
pr_vm_status pr_vm_body_ovl_001c_1db1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1DB1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1DB1u:
            vm->cpu.ip = 0x1DB1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1DB2u; break;
        case 0x1DB2u:
            vm->cpu.ip = 0x1DB2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1DB4u; break;
        case 0x1DB4u:
            vm->cpu.ip = 0x1DB4u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x1DB7u; break;
        case 0x1DB7u:
            vm->cpu.ip = 0x1DB7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x1DB9u; break;
        case 0x1DB9u:
            vm->cpu.ip = 0x1DB9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DBAu; break;
        case 0x1DBAu:
            vm->cpu.ip = 0x1DBAu;
            st = pr_vm_call_far(vm, 0x1DBFu, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DBFu:
            vm->cpu.ip = 0x1DBFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1DC1u; break;
        case 0x1DC1u:
            vm->cpu.ip = 0x1DC1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DC2u; break;
        case 0x1DC2u:
            vm->cpu.ip = 0x1DC2u;
            st = pr_vm_call_far(vm, 0x1DC7u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DC7u:
            vm->cpu.ip = 0x1DC7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DCAu; break;
        case 0x1DCAu:
            vm->cpu.ip = 0x1DCAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x1DCCu; break;
        case 0x1DCCu:
            vm->cpu.ip = 0x1DCCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1DCDu; break;
        case 0x1DCDu:
            vm->cpu.ip = 0x1DCDu;
            st = pr_vm_call_far(vm, 0x1DD2u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DD2u:
            vm->cpu.ip = 0x1DD2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1DD5u; break;
        case 0x1DD5u:
            vm->cpu.ip = 0x1DD5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1DD8u; break;
        case 0x1DD8u:
            vm->cpu.ip = 0x1DD8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1DDAu; break;
        case 0x1DDAu:
            vm->cpu.ip = 0x1DDAu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1DDCu; break;
        case 0x1DDCu:
            vm->cpu.ip = 0x1DDCu;
            vm->cpu.ax = (uint16_t)(0x0064u);
            pc = 0x1DDFu; break;
        case 0x1DDFu:
            vm->cpu.ip = 0x1DDFu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1DE1u; break;
        case 0x1DE1u:
            vm->cpu.ip = 0x1DE1u;
            pr_vm_cwd(vm);
            pc = 0x1DE2u; break;
        case 0x1DE2u:
            vm->cpu.ip = 0x1DE2u;
            st = pr_vm_call_far(vm, 0x1DE7u, 0x0AF8u, 0x119Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DE7u:
            vm->cpu.ip = 0x1DE7u;
            vm->cpu.cx = (uint16_t)(0x0087u);
            pc = 0x1DEAu; break;
        case 0x1DEAu:
            vm->cpu.ip = 0x1DEAu;
            vm->cpu.si = (uint16_t)(pr_vm_xor16(vm, vm->cpu.si, vm->cpu.si));
            pc = 0x1DECu; break;
        case 0x1DECu:
            vm->cpu.ip = 0x1DECu;
            vm->cpu.di = (uint16_t)(0x4800u);
            pc = 0x1DEFu; break;
        case 0x1DEFu:
            vm->cpu.ip = 0x1DEFu;
            st = pr_vm_call_far(vm, 0x1DF4u, 0x0AF8u, 0x118Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1DF4u:
            vm->cpu.ip = 0x1DF4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint16_t)(vm->cpu.ax));
            pc = 0x1DF7u; break;
        case 0x1DF7u:
            vm->cpu.ip = 0x1DF7u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint16_t)(vm->cpu.bx));
            pc = 0x1DFAu; break;
        case 0x1DFAu:
            vm->cpu.ip = 0x1DFAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint16_t)(vm->cpu.dx));
            pc = 0x1DFDu; break;
        case 0x1DFDu:
            vm->cpu.ip = 0x1DFDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x1DFFu; break;
        case 0x1DFFu:
            vm->cpu.ip = 0x1DFFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E00u; break;
        case 0x1E00u:
            vm->cpu.ip = 0x1E00u;
            st = pr_vm_call_far(vm, 0x1E05u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E05u:
            vm->cpu.ip = 0x1E05u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1E08u; break;
        case 0x1E08u:
            vm->cpu.ip = 0x1E08u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1E0Cu; break;
        case 0x1E0Cu:
            vm->cpu.ip = 0x1E0Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1E37u : 0x1E0Eu; break;
        case 0x1E0Eu:
            vm->cpu.ip = 0x1E0Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x1E11u; break;
        case 0x1E11u:
            vm->cpu.ip = 0x1E11u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x1E14u; break;
        case 0x1E14u:
            vm->cpu.ip = 0x1E14u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x1E17u; break;
        case 0x1E17u:
            vm->cpu.ip = 0x1E17u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1E1Bu; break;
        case 0x1E1Bu:
            vm->cpu.ip = 0x1E1Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E1Fu; break;
        case 0x1E1Fu:
            vm->cpu.ip = 0x1E1Fu;
            st = pr_vm_call_far(vm, 0x1E24u, 0x002Bu, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E24u:
            vm->cpu.ip = 0x1E24u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1E27u; break;
        case 0x1E27u:
            vm->cpu.ip = 0x1E27u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E28u; break;
        case 0x1E28u:
            vm->cpu.ip = 0x1E28u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x1E2Cu; break;
        case 0x1E2Cu:
            vm->cpu.ip = 0x1E2Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1E30u; break;
        case 0x1E30u:
            vm->cpu.ip = 0x1E30u;
            st = pr_vm_call_far(vm, 0x1E35u, 0x002Bu, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E35u:
            vm->cpu.ip = 0x1E35u;
            pc = 0x1E97u; break;
        case 0x1E37u:
            vm->cpu.ip = 0x1E37u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x1E3Au; break;
        case 0x1E3Au:
            vm->cpu.ip = 0x1E3Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x1E3Eu; break;
        case 0x1E3Eu:
            vm->cpu.ip = 0x1E3Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E41u; break;
        case 0x1E41u:
            vm->cpu.ip = 0x1E41u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.dx));
            pc = 0x1E44u; break;
        case 0x1E44u:
            vm->cpu.ip = 0x1E44u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1E47u; break;
        case 0x1E47u:
            vm->cpu.ip = 0x1E47u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x1E4Au; break;
        case 0x1E4Au:
            vm->cpu.ip = 0x1E4Au;
            pc = pr_cc_e(&vm->cpu) ? 0x1E97u : 0x1E4Cu; break;
        case 0x1E4Cu:
            vm->cpu.ip = 0x1E4Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1E4Fu; break;
        case 0x1E4Fu:
            vm->cpu.ip = 0x1E4Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x1E54u; break;
        case 0x1E54u:
            vm->cpu.ip = 0x1E54u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x1E59u; break;
        case 0x1E59u:
            vm->cpu.ip = 0x1E59u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E5Cu; break;
        case 0x1E5Cu:
            vm->cpu.ip = 0x1E5Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.dx));
            pc = 0x1E5Fu; break;
        case 0x1E5Fu:
            vm->cpu.ip = 0x1E5Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)));
            pc = 0x1E62u; break;
        case 0x1E62u:
            vm->cpu.ip = 0x1E62u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u)));
            pc = 0x1E65u; break;
        case 0x1E65u:
            vm->cpu.ip = 0x1E65u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x1E68u; break;
        case 0x1E68u:
            vm->cpu.ip = 0x1E68u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1E6Bu; break;
        case 0x1E6Bu:
            vm->cpu.ip = 0x1E6Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1E6Eu; break;
        case 0x1E6Eu:
            vm->cpu.ip = 0x1E6Eu;
            st = pr_vm_call_far(vm, 0x1E73u, 0x002Bu, 0x0084u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E73u:
            vm->cpu.ip = 0x1E73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1E76u; break;
        case 0x1E76u:
            vm->cpu.ip = 0x1E76u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1E77u; break;
        case 0x1E77u:
            vm->cpu.ip = 0x1E77u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1E7Au; break;
        case 0x1E7Au:
            vm->cpu.ip = 0x1E7Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1E7Du; break;
        case 0x1E7Du:
            vm->cpu.ip = 0x1E7Du;
            st = pr_vm_call_far(vm, 0x1E82u, 0x002Bu, 0x0089u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1E82u:
            vm->cpu.ip = 0x1E82u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x1E85u; break;
        case 0x1E85u:
            vm->cpu.ip = 0x1E85u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x1E8Au; break;
        case 0x1E8Au:
            vm->cpu.ip = 0x1E8Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x1E8Fu; break;
        case 0x1E8Fu:
            vm->cpu.ip = 0x1E8Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.ax));
            pc = 0x1E92u; break;
        case 0x1E92u:
            vm->cpu.ip = 0x1E92u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.dx));
            pc = 0x1E95u; break;
        case 0x1E95u:
            vm->cpu.ip = 0x1E95u;
            pc = 0x1E44u; break;
        case 0x1E97u:
            vm->cpu.ip = 0x1E97u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1E99u; break;
        case 0x1E99u:
            vm->cpu.ip = 0x1E99u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1E9Au; break;
        case 0x1E9Au:
            vm->cpu.ip = 0x1E9Au;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_1db1(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001c_1db1(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
