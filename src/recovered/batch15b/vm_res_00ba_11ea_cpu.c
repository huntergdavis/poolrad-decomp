#include "poolrad/batch15b_vm.h"

/* RES_00BA_11EA: canonical_seg=0x00BA entry=0x11EA reachable_end=0x1282 (152 code B, 152 bound B) */
pr_vm_status pr_vm_body_res_00ba_11ea(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x11EAu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x11EAu:
            vm->cpu.ip = 0x11EAu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x11EBu; break;
        case 0x11EBu:
            vm->cpu.ip = 0x11EBu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x11EDu; break;
        case 0x11EDu:
            vm->cpu.ip = 0x11EDu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x11F0u; break;
        case 0x11F0u:
            vm->cpu.ip = 0x11F0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x11F3u; break;
        case 0x11F3u:
            vm->cpu.ip = 0x11F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x11F7u; break;
        case 0x11F7u:
            vm->cpu.ip = 0x11F7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x11F9u; break;
        case 0x11F9u:
            vm->cpu.ip = 0x11F9u;
            pc = pr_cc_b(&vm->cpu) ? 0x120Bu : 0x11FBu; break;
        case 0x11FBu:
            vm->cpu.ip = 0x11FBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x11u);
            pc = 0x11FDu; break;
        case 0x11FDu:
            vm->cpu.ip = 0x11FDu;
            pc = pr_cc_a(&vm->cpu) ? 0x120Bu : 0x11FFu; break;
        case 0x11FFu:
            vm->cpu.ip = 0x11FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1202u; break;
        case 0x1202u:
            vm->cpu.ip = 0x1202u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1206u; break;
        case 0x1206u:
            vm->cpu.ip = 0x1206u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1209u; break;
        case 0x1209u:
            vm->cpu.ip = 0x1209u;
            pc = 0x1279u; break;
        case 0x120Bu:
            vm->cpu.ip = 0x120Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x12u);
            pc = 0x120Du; break;
        case 0x120Du:
            vm->cpu.ip = 0x120Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1262u : 0x120Fu; break;
        case 0x120Fu:
            vm->cpu.ip = 0x120Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1212u; break;
        case 0x1212u:
            vm->cpu.ip = 0x1212u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0016u))));
            pc = 0x1216u; break;
        case 0x1216u:
            vm->cpu.ip = 0x1216u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x1218u; break;
        case 0x1218u:
            vm->cpu.ip = 0x1218u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1220u : 0x121Au; break;
        case 0x121Au:
            vm->cpu.ip = 0x121Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x12u));
            pc = 0x121Eu; break;
        case 0x121Eu:
            vm->cpu.ip = 0x121Eu;
            pc = 0x1260u; break;
        case 0x1220u:
            vm->cpu.ip = 0x1220u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1222u; break;
        case 0x1222u:
            vm->cpu.ip = 0x1222u;
            pc = pr_cc_b(&vm->cpu) ? 0x122Eu : 0x1224u; break;
        case 0x1224u:
            vm->cpu.ip = 0x1224u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x32u);
            pc = 0x1226u; break;
        case 0x1226u:
            vm->cpu.ip = 0x1226u;
            pc = pr_cc_a(&vm->cpu) ? 0x122Eu : 0x1228u; break;
        case 0x1228u:
            vm->cpu.ip = 0x1228u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x13u));
            pc = 0x122Cu; break;
        case 0x122Cu:
            vm->cpu.ip = 0x122Cu;
            pc = 0x1260u; break;
        case 0x122Eu:
            vm->cpu.ip = 0x122Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x33u);
            pc = 0x1230u; break;
        case 0x1230u:
            vm->cpu.ip = 0x1230u;
            pc = pr_cc_b(&vm->cpu) ? 0x123Cu : 0x1232u; break;
        case 0x1232u:
            vm->cpu.ip = 0x1232u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Bu);
            pc = 0x1234u; break;
        case 0x1234u:
            vm->cpu.ip = 0x1234u;
            pc = pr_cc_a(&vm->cpu) ? 0x123Cu : 0x1236u; break;
        case 0x1236u:
            vm->cpu.ip = 0x1236u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x14u));
            pc = 0x123Au; break;
        case 0x123Au:
            vm->cpu.ip = 0x123Au;
            pc = 0x1260u; break;
        case 0x123Cu:
            vm->cpu.ip = 0x123Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Cu);
            pc = 0x123Eu; break;
        case 0x123Eu:
            vm->cpu.ip = 0x123Eu;
            pc = pr_cc_b(&vm->cpu) ? 0x124Au : 0x1240u; break;
        case 0x1240u:
            vm->cpu.ip = 0x1240u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Au);
            pc = 0x1242u; break;
        case 0x1242u:
            vm->cpu.ip = 0x1242u;
            pc = pr_cc_a(&vm->cpu) ? 0x124Au : 0x1244u; break;
        case 0x1244u:
            vm->cpu.ip = 0x1244u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x15u));
            pc = 0x1248u; break;
        case 0x1248u:
            vm->cpu.ip = 0x1248u;
            pc = 0x1260u; break;
        case 0x124Au:
            vm->cpu.ip = 0x124Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x5Bu);
            pc = 0x124Cu; break;
        case 0x124Cu:
            vm->cpu.ip = 0x124Cu;
            pc = pr_cc_b(&vm->cpu) ? 0x1258u : 0x124Eu; break;
        case 0x124Eu:
            vm->cpu.ip = 0x124Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x63u);
            pc = 0x1250u; break;
        case 0x1250u:
            vm->cpu.ip = 0x1250u;
            pc = pr_cc_a(&vm->cpu) ? 0x1258u : 0x1252u; break;
        case 0x1252u:
            vm->cpu.ip = 0x1252u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x16u));
            pc = 0x1256u; break;
        case 0x1256u:
            vm->cpu.ip = 0x1256u;
            pc = 0x1260u; break;
        case 0x1258u:
            vm->cpu.ip = 0x1258u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x64u);
            pc = 0x125Au; break;
        case 0x125Au:
            vm->cpu.ip = 0x125Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x1260u : 0x125Cu; break;
        case 0x125Cu:
            vm->cpu.ip = 0x125Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x17u));
            pc = 0x1260u; break;
        case 0x1260u:
            vm->cpu.ip = 0x1260u;
            pc = 0x1279u; break;
        case 0x1262u:
            vm->cpu.ip = 0x1262u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x13u);
            pc = 0x1264u; break;
        case 0x1264u:
            vm->cpu.ip = 0x1264u;
            pc = pr_cc_b(&vm->cpu) ? 0x1279u : 0x1266u; break;
        case 0x1266u:
            vm->cpu.ip = 0x1266u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x1268u; break;
        case 0x1268u:
            vm->cpu.ip = 0x1268u;
            pc = pr_cc_a(&vm->cpu) ? 0x1279u : 0x126Au; break;
        case 0x126Au:
            vm->cpu.ip = 0x126Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x126Du; break;
        case 0x126Du:
            vm->cpu.ip = 0x126Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0010u))));
            pc = 0x1271u; break;
        case 0x1271u:
            vm->cpu.ip = 0x1271u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1273u; break;
        case 0x1273u:
            vm->cpu.ip = 0x1273u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0005u));
            pc = 0x1276u; break;
        case 0x1276u:
            vm->cpu.ip = 0x1276u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1279u; break;
        case 0x1279u:
            vm->cpu.ip = 0x1279u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x127Cu; break;
        case 0x127Cu:
            vm->cpu.ip = 0x127Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x127Eu; break;
        case 0x127Eu:
            vm->cpu.ip = 0x127Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x127Fu; break;
        case 0x127Fu:
            vm->cpu.ip = 0x127Fu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_11ea(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_11ea(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
