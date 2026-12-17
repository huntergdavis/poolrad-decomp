#include "poolrad/batch15b_vm.h"

/* RES_00BA_10E6: canonical_seg=0x00BA entry=0x10E6 reachable_end=0x1168 (130 code B, 130 bound B) */
pr_vm_status pr_vm_body_res_00ba_10e6(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10E6u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10E6u:
            vm->cpu.ip = 0x10E6u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x10E7u; break;
        case 0x10E7u:
            vm->cpu.ip = 0x10E7u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x10E9u; break;
        case 0x10E9u:
            vm->cpu.ip = 0x10E9u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x10ECu; break;
        case 0x10ECu:
            vm->cpu.ip = 0x10ECu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x10EFu; break;
        case 0x10EFu:
            vm->cpu.ip = 0x10EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0013u))));
            pc = 0x10F3u; break;
        case 0x10F3u:
            vm->cpu.ip = 0x10F3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x10F6u; break;
        case 0x10F6u:
            vm->cpu.ip = 0x10F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x10F9u; break;
        case 0x10F9u:
            vm->cpu.ip = 0x10F9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x10FBu; break;
        case 0x10FBu:
            vm->cpu.ip = 0x10FBu;
            pc = pr_cc_b(&vm->cpu) ? 0x1107u : 0x10FDu; break;
        case 0x10FDu:
            vm->cpu.ip = 0x10FDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x10FFu; break;
        case 0x10FFu:
            vm->cpu.ip = 0x10FFu;
            pc = pr_cc_a(&vm->cpu) ? 0x1107u : 0x1101u; break;
        case 0x1101u:
            vm->cpu.ip = 0x1101u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0xFCu));
            pc = 0x1105u; break;
        case 0x1105u:
            vm->cpu.ip = 0x1105u;
            pc = 0x115Fu; break;
        case 0x1107u:
            vm->cpu.ip = 0x1107u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x1109u; break;
        case 0x1109u:
            vm->cpu.ip = 0x1109u;
            pc = pr_cc_b(&vm->cpu) ? 0x111Cu : 0x110Bu; break;
        case 0x110Bu:
            vm->cpu.ip = 0x110Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x110Du; break;
        case 0x110Du:
            vm->cpu.ip = 0x110Du;
            pc = pr_cc_a(&vm->cpu) ? 0x111Cu : 0x110Fu; break;
        case 0x110Fu:
            vm->cpu.ip = 0x110Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1112u; break;
        case 0x1112u:
            vm->cpu.ip = 0x1112u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1114u; break;
        case 0x1114u:
            vm->cpu.ip = 0x1114u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0007u));
            pc = 0x1117u; break;
        case 0x1117u:
            vm->cpu.ip = 0x1117u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x111Au; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            pc = 0x115Fu; break;
        case 0x111Cu:
            vm->cpu.ip = 0x111Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Fu);
            pc = 0x111Eu; break;
        case 0x111Eu:
            vm->cpu.ip = 0x111Eu;
            pc = pr_cc_b(&vm->cpu) ? 0x1131u : 0x1120u; break;
        case 0x1120u:
            vm->cpu.ip = 0x1120u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x12u);
            pc = 0x1122u; break;
        case 0x1122u:
            vm->cpu.ip = 0x1122u;
            pc = pr_cc_a(&vm->cpu) ? 0x1131u : 0x1124u; break;
        case 0x1124u:
            vm->cpu.ip = 0x1124u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1127u; break;
        case 0x1127u:
            vm->cpu.ip = 0x1127u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1129u; break;
        case 0x1129u:
            vm->cpu.ip = 0x1129u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x000Eu));
            pc = 0x112Cu; break;
        case 0x112Cu:
            vm->cpu.ip = 0x112Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x112Fu; break;
        case 0x112Fu:
            vm->cpu.ip = 0x112Fu;
            pc = 0x115Fu; break;
        case 0x1131u:
            vm->cpu.ip = 0x1131u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x13u);
            pc = 0x1133u; break;
        case 0x1133u:
            vm->cpu.ip = 0x1133u;
            pc = pr_cc_b(&vm->cpu) ? 0x113Fu : 0x1135u; break;
        case 0x1135u:
            vm->cpu.ip = 0x1135u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x14u);
            pc = 0x1137u; break;
        case 0x1137u:
            vm->cpu.ip = 0x1137u;
            pc = pr_cc_a(&vm->cpu) ? 0x113Fu : 0x1139u; break;
        case 0x1139u:
            vm->cpu.ip = 0x1139u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x04u));
            pc = 0x113Du; break;
        case 0x113Du:
            vm->cpu.ip = 0x113Du;
            pc = 0x115Fu; break;
        case 0x113Fu:
            vm->cpu.ip = 0x113Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x15u);
            pc = 0x1141u; break;
        case 0x1141u:
            vm->cpu.ip = 0x1141u;
            pc = pr_cc_b(&vm->cpu) ? 0x114Du : 0x1143u; break;
        case 0x1143u:
            vm->cpu.ip = 0x1143u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x17u);
            pc = 0x1145u; break;
        case 0x1145u:
            vm->cpu.ip = 0x1145u;
            pc = pr_cc_a(&vm->cpu) ? 0x114Du : 0x1147u; break;
        case 0x1147u:
            vm->cpu.ip = 0x1147u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x05u));
            pc = 0x114Bu; break;
        case 0x114Bu:
            vm->cpu.ip = 0x114Bu;
            pc = 0x115Fu; break;
        case 0x114Du:
            vm->cpu.ip = 0x114Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x18u);
            pc = 0x114Fu; break;
        case 0x114Fu:
            vm->cpu.ip = 0x114Fu;
            pc = pr_cc_b(&vm->cpu) ? 0x115Bu : 0x1151u; break;
        case 0x1151u:
            vm->cpu.ip = 0x1151u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x1153u; break;
        case 0x1153u:
            vm->cpu.ip = 0x1153u;
            pc = pr_cc_a(&vm->cpu) ? 0x115Bu : 0x1155u; break;
        case 0x1155u:
            vm->cpu.ip = 0x1155u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x06u));
            pc = 0x1159u; break;
        case 0x1159u:
            vm->cpu.ip = 0x1159u;
            pc = 0x115Fu; break;
        case 0x115Bu:
            vm->cpu.ip = 0x115Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x115Fu; break;
        case 0x115Fu:
            vm->cpu.ip = 0x115Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1162u; break;
        case 0x1162u:
            vm->cpu.ip = 0x1162u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1164u; break;
        case 0x1164u:
            vm->cpu.ip = 0x1164u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1165u; break;
        case 0x1165u:
            vm->cpu.ip = 0x1165u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_10e6(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_10e6(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
