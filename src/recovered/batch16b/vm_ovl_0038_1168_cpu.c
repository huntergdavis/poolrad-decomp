#include "poolrad/batch16b_vm.h"

/* OVL_0038_1168: canonical_seg=0x0038 entry=0x1168 reachable_end=0x11F9 (145 code B, 145 bound B) */
pr_vm_status pr_vm_body_ovl_0038_1168(pr_vm *vm)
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
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x116Eu; break;
        case 0x116Eu:
            vm->cpu.ip = 0x116Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1171u; break;
        case 0x1171u:
            vm->cpu.ip = 0x1171u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1174u; break;
        case 0x1174u:
            vm->cpu.ip = 0x1174u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Cu));
            pc = 0x1176u; break;
        case 0x1176u:
            vm->cpu.ip = 0x1176u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1177u; break;
        case 0x1177u:
            vm->cpu.ip = 0x1177u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x117Au; break;
        case 0x117Au:
            vm->cpu.ip = 0x117Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0003u))));
            pc = 0x117Eu; break;
        case 0x117Eu:
            vm->cpu.ip = 0x117Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x117Fu; break;
        case 0x117Fu:
            vm->cpu.ip = 0x117Fu;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x1182u; break;
        case 0x1182u:
            vm->cpu.ip = 0x1182u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1183u; break;
        case 0x1183u:
            vm->cpu.ip = 0x1183u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1184u; break;
        case 0x1184u:
            vm->cpu.ip = 0x1184u;
            st = pr_vm_call_near(vm, 0x1187u, 0x001Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1187u:
            vm->cpu.ip = 0x1187u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1189u; break;
        case 0x1189u:
            vm->cpu.ip = 0x1189u;
            pc = pr_cc_e(&vm->cpu) ? 0x11F3u : 0x118Bu; break;
        case 0x118Bu:
            vm->cpu.ip = 0x118Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x118Eu; break;
        case 0x118Eu:
            vm->cpu.ip = 0x118Eu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x011Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1194u; break;
        case 0x1194u:
            vm->cpu.ip = 0x1194u;
            pc = pr_cc_be(&vm->cpu) ? 0x11C5u : 0x1196u; break;
        case 0x1196u:
            vm->cpu.ip = 0x1196u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x00u));
            pc = 0x119Bu; break;
        case 0x119Bu:
            vm->cpu.ip = 0x119Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x119Eu; break;
        case 0x119Eu:
            vm->cpu.ip = 0x119Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x11A1u; break;
        case 0x11A1u:
            vm->cpu.ip = 0x11A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x11A3u; break;
        case 0x11A3u:
            vm->cpu.ip = 0x11A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11A4u; break;
        case 0x11A4u:
            vm->cpu.ip = 0x11A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x11A6u; break;
        case 0x11A6u:
            vm->cpu.ip = 0x11A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11A7u; break;
        case 0x11A7u:
            vm->cpu.ip = 0x11A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x11A9u; break;
        case 0x11A9u:
            vm->cpu.ip = 0x11A9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11AAu; break;
        case 0x11AAu:
            vm->cpu.ip = 0x11AAu;
            st = pr_vm_call_far(vm, 0x11AFu, 0x00B0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11AFu:
            vm->cpu.ip = 0x11AFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x11B4u; break;
        case 0x11B4u:
            vm->cpu.ip = 0x11B4u;
            pc = pr_cc_e(&vm->cpu) ? 0x11C3u : 0x11B6u; break;
        case 0x11B6u:
            vm->cpu.ip = 0x11B6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x11BAu; break;
        case 0x11BAu:
            vm->cpu.ip = 0x11BAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x11BEu; break;
        case 0x11BEu:
            vm->cpu.ip = 0x11BEu;
            st = pr_vm_call_far(vm, 0x11C3u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11C3u:
            vm->cpu.ip = 0x11C3u;
            pc = 0x11F3u; break;
        case 0x11C5u:
            vm->cpu.ip = 0x11C5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x11C8u; break;
        case 0x11C8u:
            vm->cpu.ip = 0x11C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x11CBu; break;
        case 0x11CBu:
            vm->cpu.ip = 0x11CBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Fu));
            pc = 0x11CDu; break;
        case 0x11CDu:
            vm->cpu.ip = 0x11CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11CEu; break;
        case 0x11CEu:
            vm->cpu.ip = 0x11CEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x11D1u; break;
        case 0x11D1u:
            vm->cpu.ip = 0x11D1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x11D2u; break;
        case 0x11D2u:
            vm->cpu.ip = 0x11D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x11D3u; break;
        case 0x11D3u:
            vm->cpu.ip = 0x11D3u;
            st = pr_vm_call_far(vm, 0x11D8u, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11D8u:
            vm->cpu.ip = 0x11D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x11DAu; break;
        case 0x11DAu:
            vm->cpu.ip = 0x11DAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x11F3u : 0x11DCu; break;
        case 0x11DCu:
            vm->cpu.ip = 0x11DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x11DFu; break;
        case 0x11DFu:
            vm->cpu.ip = 0x11DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x11E2u; break;
        case 0x11E2u:
            vm->cpu.ip = 0x11E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Fu));
            pc = 0x11E4u; break;
        case 0x11E4u:
            vm->cpu.ip = 0x11E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11E5u; break;
        case 0x11E5u:
            vm->cpu.ip = 0x11E5u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x11E7u; break;
        case 0x11E7u:
            vm->cpu.ip = 0x11E7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11E8u; break;
        case 0x11E8u:
            vm->cpu.ip = 0x11E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0xFFu));
            pc = 0x11EAu; break;
        case 0x11EAu:
            vm->cpu.ip = 0x11EAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11EBu; break;
        case 0x11EBu:
            vm->cpu.ip = 0x11EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x11EDu; break;
        case 0x11EDu:
            vm->cpu.ip = 0x11EDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x11EEu; break;
        case 0x11EEu:
            vm->cpu.ip = 0x11EEu;
            st = pr_vm_call_far(vm, 0x11F3u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11F3u:
            vm->cpu.ip = 0x11F3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x11F5u; break;
        case 0x11F5u:
            vm->cpu.ip = 0x11F5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x11F6u; break;
        case 0x11F6u:
            vm->cpu.ip = 0x11F6u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_1168(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_1168(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
