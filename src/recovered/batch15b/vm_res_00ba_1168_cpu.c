#include "poolrad/batch15b_vm.h"

/* RES_00BA_1168: canonical_seg=0x00BA entry=0x1168 reachable_end=0x11EA (130 code B, 130 bound B) */
pr_vm_status pr_vm_body_res_00ba_1168(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1168u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1168u:
            vm->cpu.ip = 0x1168u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1169u; break;
        case 0x1169u:
            vm->cpu.ip = 0x1169u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x116Bu; break;
        case 0x116Bu:
            vm->cpu.ip = 0x116Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x116Eu; break;
        case 0x116Eu:
            vm->cpu.ip = 0x116Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1171u; break;
        case 0x1171u:
            vm->cpu.ip = 0x1171u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u))));
            pc = 0x1175u; break;
        case 0x1175u:
            vm->cpu.ip = 0x1175u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1178u; break;
        case 0x1178u:
            vm->cpu.ip = 0x1178u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x117Bu; break;
        case 0x117Bu:
            vm->cpu.ip = 0x117Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x117Du; break;
        case 0x117Du:
            vm->cpu.ip = 0x117Du;
            pc = pr_cc_b(&vm->cpu) ? 0x1189u : 0x117Fu; break;
        case 0x117Fu:
            vm->cpu.ip = 0x117Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1181u; break;
        case 0x1181u:
            vm->cpu.ip = 0x1181u;
            pc = pr_cc_a(&vm->cpu) ? 0x1189u : 0x1183u; break;
        case 0x1183u:
            vm->cpu.ip = 0x1183u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0xFCu));
            pc = 0x1187u; break;
        case 0x1187u:
            vm->cpu.ip = 0x1187u;
            pc = 0x11E1u; break;
        case 0x1189u:
            vm->cpu.ip = 0x1189u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x118Bu; break;
        case 0x118Bu:
            vm->cpu.ip = 0x118Bu;
            pc = pr_cc_b(&vm->cpu) ? 0x119Eu : 0x118Du; break;
        case 0x118Du:
            vm->cpu.ip = 0x118Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x118Fu; break;
        case 0x118Fu:
            vm->cpu.ip = 0x118Fu;
            pc = pr_cc_a(&vm->cpu) ? 0x119Eu : 0x1191u; break;
        case 0x1191u:
            vm->cpu.ip = 0x1191u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1194u; break;
        case 0x1194u:
            vm->cpu.ip = 0x1194u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1196u; break;
        case 0x1196u:
            vm->cpu.ip = 0x1196u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0006u));
            pc = 0x1199u; break;
        case 0x1199u:
            vm->cpu.ip = 0x1199u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x119Cu; break;
        case 0x119Cu:
            vm->cpu.ip = 0x119Cu;
            pc = 0x11E1u; break;
        case 0x119Eu:
            vm->cpu.ip = 0x119Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x11A0u; break;
        case 0x11A0u:
            vm->cpu.ip = 0x11A0u;
            pc = pr_cc_b(&vm->cpu) ? 0x11B3u : 0x11A2u; break;
        case 0x11A2u:
            vm->cpu.ip = 0x11A2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x12u);
            pc = 0x11A4u; break;
        case 0x11A4u:
            vm->cpu.ip = 0x11A4u;
            pc = pr_cc_a(&vm->cpu) ? 0x11B3u : 0x11A6u; break;
        case 0x11A6u:
            vm->cpu.ip = 0x11A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x11A9u; break;
        case 0x11A9u:
            vm->cpu.ip = 0x11A9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x11ABu; break;
        case 0x11ABu:
            vm->cpu.ip = 0x11ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x000Fu));
            pc = 0x11AEu; break;
        case 0x11AEu:
            vm->cpu.ip = 0x11AEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x11B1u; break;
        case 0x11B1u:
            vm->cpu.ip = 0x11B1u;
            pc = 0x11E1u; break;
        case 0x11B3u:
            vm->cpu.ip = 0x11B3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x13u);
            pc = 0x11B5u; break;
        case 0x11B5u:
            vm->cpu.ip = 0x11B5u;
            pc = pr_cc_b(&vm->cpu) ? 0x11C1u : 0x11B7u; break;
        case 0x11B7u:
            vm->cpu.ip = 0x11B7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x14u);
            pc = 0x11B9u; break;
        case 0x11B9u:
            vm->cpu.ip = 0x11B9u;
            pc = pr_cc_a(&vm->cpu) ? 0x11C1u : 0x11BBu; break;
        case 0x11BBu:
            vm->cpu.ip = 0x11BBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x03u));
            pc = 0x11BFu; break;
        case 0x11BFu:
            vm->cpu.ip = 0x11BFu;
            pc = 0x11E1u; break;
        case 0x11C1u:
            vm->cpu.ip = 0x11C1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x15u);
            pc = 0x11C3u; break;
        case 0x11C3u:
            vm->cpu.ip = 0x11C3u;
            pc = pr_cc_b(&vm->cpu) ? 0x11CFu : 0x11C5u; break;
        case 0x11C5u:
            vm->cpu.ip = 0x11C5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x17u);
            pc = 0x11C7u; break;
        case 0x11C7u:
            vm->cpu.ip = 0x11C7u;
            pc = pr_cc_a(&vm->cpu) ? 0x11CFu : 0x11C9u; break;
        case 0x11C9u:
            vm->cpu.ip = 0x11C9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x04u));
            pc = 0x11CDu; break;
        case 0x11CDu:
            vm->cpu.ip = 0x11CDu;
            pc = 0x11E1u; break;
        case 0x11CFu:
            vm->cpu.ip = 0x11CFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x18u);
            pc = 0x11D1u; break;
        case 0x11D1u:
            vm->cpu.ip = 0x11D1u;
            pc = pr_cc_b(&vm->cpu) ? 0x11DDu : 0x11D3u; break;
        case 0x11D3u:
            vm->cpu.ip = 0x11D3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x11D5u; break;
        case 0x11D5u:
            vm->cpu.ip = 0x11D5u;
            pc = pr_cc_a(&vm->cpu) ? 0x11DDu : 0x11D7u; break;
        case 0x11D7u:
            vm->cpu.ip = 0x11D7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x05u));
            pc = 0x11DBu; break;
        case 0x11DBu:
            vm->cpu.ip = 0x11DBu;
            pc = 0x11E1u; break;
        case 0x11DDu:
            vm->cpu.ip = 0x11DDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x11E1u; break;
        case 0x11E1u:
            vm->cpu.ip = 0x11E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x11E4u; break;
        case 0x11E4u:
            vm->cpu.ip = 0x11E4u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x11E6u; break;
        case 0x11E6u:
            vm->cpu.ip = 0x11E6u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x11E7u; break;
        case 0x11E7u:
            vm->cpu.ip = 0x11E7u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_1168(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_1168(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
