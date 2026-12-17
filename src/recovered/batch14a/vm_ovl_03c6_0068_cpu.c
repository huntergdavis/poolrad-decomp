#include "poolrad/batch14a_vm.h"

/* OVL_03C6_0068: canonical_seg=0x03C6 entry=0x0068 reachable_end=0x00E3 (123 code B, 123 bound B) */
pr_vm_status pr_vm_body_ovl_03c6_0068(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0068u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0068u:
            vm->cpu.ip = 0x0068u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0069u; break;
        case 0x0069u:
            vm->cpu.ip = 0x0069u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x006Bu; break;
        case 0x006Bu:
            vm->cpu.ip = 0x006Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x006Eu; break;
        case 0x006Eu:
            vm->cpu.ip = 0x006Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5F2Au))));
            pc = 0x0071u; break;
        case 0x0071u:
            vm->cpu.ip = 0x0071u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0074u; break;
        case 0x0074u:
            vm->cpu.ip = 0x0074u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0076u; break;
        case 0x0076u:
            vm->cpu.ip = 0x0076u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0079u; break;
        case 0x0079u:
            vm->cpu.ip = 0x0079u;
            pc = pr_cc_a(&vm->cpu) ? 0x00DFu : 0x007Bu; break;
        case 0x007Bu:
            vm->cpu.ip = 0x007Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x007Eu; break;
        case 0x007Eu:
            vm->cpu.ip = 0x007Eu;
            pc = 0x0083u; break;
        case 0x0080u:
            vm->cpu.ip = 0x0080u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0083u; break;
        case 0x0083u:
            vm->cpu.ip = 0x0083u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0087u; break;
        case 0x0087u:
            vm->cpu.ip = 0x0087u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x008Bu; break;
        case 0x008Bu:
            vm->cpu.ip = 0x008Bu;
            pr_vm_cbw(vm);
            pc = 0x008Cu; break;
        case 0x008Cu:
            vm->cpu.ip = 0x008Cu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x008Eu; break;
        case 0x008Eu:
            vm->cpu.ip = 0x008Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0091u; break;
        case 0x0091u:
            vm->cpu.ip = 0x0091u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0093u; break;
        case 0x0093u:
            vm->cpu.ip = 0x0093u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0095u; break;
        case 0x0095u:
            vm->cpu.ip = 0x0095u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0097u; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0099u; break;
        case 0x0099u:
            vm->cpu.ip = 0x0099u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F27u))));
            pc = 0x009Du; break;
        case 0x009Du:
            vm->cpu.ip = 0x009Du;
            pr_vm_cbw(vm);
            pc = 0x009Eu; break;
        case 0x009Eu:
            vm->cpu.ip = 0x009Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00A2u; break;
        case 0x00A2u:
            vm->cpu.ip = 0x00A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x00A5u; break;
        case 0x00A5u:
            vm->cpu.ip = 0x00A5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x604Au), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x00ADu; break;
        case 0x00ADu:
            vm->cpu.ip = 0x00ADu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x00B5u; break;
        case 0x00B5u:
            vm->cpu.ip = 0x00B5u;
            pr_vm_cbw(vm);
            pc = 0x00B6u; break;
        case 0x00B6u:
            vm->cpu.ip = 0x00B6u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x00B8u; break;
        case 0x00B8u:
            vm->cpu.ip = 0x00B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x00BBu; break;
        case 0x00BBu:
            vm->cpu.ip = 0x00BBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00BDu; break;
        case 0x00BDu:
            vm->cpu.ip = 0x00BDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00BFu; break;
        case 0x00BFu:
            vm->cpu.ip = 0x00BFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x00C1u; break;
        case 0x00C1u:
            vm->cpu.ip = 0x00C1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x00C3u; break;
        case 0x00C3u:
            vm->cpu.ip = 0x00C3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F28u))));
            pc = 0x00C7u; break;
        case 0x00C7u:
            vm->cpu.ip = 0x00C7u;
            pr_vm_cbw(vm);
            pc = 0x00C8u; break;
        case 0x00C8u:
            vm->cpu.ip = 0x00C8u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x00CAu; break;
        case 0x00CAu:
            vm->cpu.ip = 0x00CAu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x00CFu; break;
        case 0x00CFu:
            vm->cpu.ip = 0x00CFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00D1u; break;
        case 0x00D1u:
            vm->cpu.ip = 0x00D1u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00D3u; break;
        case 0x00D3u:
            vm->cpu.ip = 0x00D3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6092u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x00D7u; break;
        case 0x00D7u:
            vm->cpu.ip = 0x00D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x00DAu; break;
        case 0x00DAu:
            vm->cpu.ip = 0x00DAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x00DDu; break;
        case 0x00DDu:
            vm->cpu.ip = 0x00DDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0080u : 0x00DFu; break;
        case 0x00DFu:
            vm->cpu.ip = 0x00DFu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x00E1u; break;
        case 0x00E1u:
            vm->cpu.ip = 0x00E1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x00E2u; break;
        case 0x00E2u:
            vm->cpu.ip = 0x00E2u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c6_0068(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_03c6_0068(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
