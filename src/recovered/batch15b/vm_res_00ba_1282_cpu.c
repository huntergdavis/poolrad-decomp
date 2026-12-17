#include "poolrad/batch15b_vm.h"

/* RES_00BA_1282: canonical_seg=0x00BA entry=0x1282 reachable_end=0x1325 (163 code B, 163 bound B) */
pr_vm_status pr_vm_body_res_00ba_1282(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1282u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1282u:
            vm->cpu.ip = 0x1282u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1283u; break;
        case 0x1283u:
            vm->cpu.ip = 0x1283u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1285u; break;
        case 0x1285u:
            vm->cpu.ip = 0x1285u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x1288u; break;
        case 0x1288u:
            vm->cpu.ip = 0x1288u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x128Cu; break;
        case 0x128Cu:
            vm->cpu.ip = 0x128Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x128Fu; break;
        case 0x128Fu:
            vm->cpu.ip = 0x128Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1292u; break;
        case 0x1292u:
            vm->cpu.ip = 0x1292u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1293u; break;
        case 0x1293u:
            vm->cpu.ip = 0x1293u;
            st = pr_vm_call_near(vm, 0x1296u, 0x11EAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1296u:
            vm->cpu.ip = 0x1296u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1299u; break;
        case 0x1299u:
            vm->cpu.ip = 0x1299u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x129Cu; break;
        case 0x129Cu:
            vm->cpu.ip = 0x129Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00AAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x12A2u; break;
        case 0x12A2u:
            vm->cpu.ip = 0x12A2u;
            pc = pr_cc_e(&vm->cpu) ? 0x131Cu : 0x12A4u; break;
        case 0x12A4u:
            vm->cpu.ip = 0x12A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x12A7u; break;
        case 0x12A7u:
            vm->cpu.ip = 0x12A7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x12A9u; break;
        case 0x12A9u:
            vm->cpu.ip = 0x12A9u;
            pc = pr_cc_b(&vm->cpu) ? 0x12B5u : 0x12ABu; break;
        case 0x12ABu:
            vm->cpu.ip = 0x12ABu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x12ADu; break;
        case 0x12ADu:
            vm->cpu.ip = 0x12ADu;
            pc = pr_cc_a(&vm->cpu) ? 0x12B5u : 0x12AFu; break;
        case 0x12AFu:
            vm->cpu.ip = 0x12AFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0xFDu));
            pc = 0x12B3u; break;
        case 0x12B3u:
            vm->cpu.ip = 0x12B3u;
            pc = 0x131Cu; break;
        case 0x12B5u:
            vm->cpu.ip = 0x12B5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x12B7u; break;
        case 0x12B7u:
            vm->cpu.ip = 0x12B7u;
            pc = pr_cc_b(&vm->cpu) ? 0x12C3u : 0x12B9u; break;
        case 0x12B9u:
            vm->cpu.ip = 0x12B9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x12BBu; break;
        case 0x12BBu:
            vm->cpu.ip = 0x12BBu;
            pc = pr_cc_a(&vm->cpu) ? 0x12C3u : 0x12BDu; break;
        case 0x12BDu:
            vm->cpu.ip = 0x12BDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0xFEu));
            pc = 0x12C1u; break;
        case 0x12C1u:
            vm->cpu.ip = 0x12C1u;
            pc = 0x131Cu; break;
        case 0x12C3u:
            vm->cpu.ip = 0x12C3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x12C5u; break;
        case 0x12C5u:
            vm->cpu.ip = 0x12C5u;
            pc = pr_cc_b(&vm->cpu) ? 0x12D1u : 0x12C7u; break;
        case 0x12C7u:
            vm->cpu.ip = 0x12C7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x12C9u; break;
        case 0x12C9u:
            vm->cpu.ip = 0x12C9u;
            pc = pr_cc_a(&vm->cpu) ? 0x12D1u : 0x12CBu; break;
        case 0x12CBu:
            vm->cpu.ip = 0x12CBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0xFFu));
            pc = 0x12CFu; break;
        case 0x12CFu:
            vm->cpu.ip = 0x12CFu;
            pc = 0x131Cu; break;
        case 0x12D1u:
            vm->cpu.ip = 0x12D1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x11u);
            pc = 0x12D3u; break;
        case 0x12D3u:
            vm->cpu.ip = 0x12D3u;
            pc = pr_cc_b(&vm->cpu) ? 0x12DFu : 0x12D5u; break;
        case 0x12D5u:
            vm->cpu.ip = 0x12D5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x13u);
            pc = 0x12D7u; break;
        case 0x12D7u:
            vm->cpu.ip = 0x12D7u;
            pc = pr_cc_a(&vm->cpu) ? 0x12DFu : 0x12D9u; break;
        case 0x12D9u:
            vm->cpu.ip = 0x12D9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x12DDu; break;
        case 0x12DDu:
            vm->cpu.ip = 0x12DDu;
            pc = 0x131Cu; break;
        case 0x12DFu:
            vm->cpu.ip = 0x12DFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x14u);
            pc = 0x12E1u; break;
        case 0x12E1u:
            vm->cpu.ip = 0x12E1u;
            pc = pr_cc_b(&vm->cpu) ? 0x12EDu : 0x12E3u; break;
        case 0x12E3u:
            vm->cpu.ip = 0x12E3u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x16u);
            pc = 0x12E5u; break;
        case 0x12E5u:
            vm->cpu.ip = 0x12E5u;
            pc = pr_cc_a(&vm->cpu) ? 0x12EDu : 0x12E7u; break;
        case 0x12E7u:
            vm->cpu.ip = 0x12E7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x02u));
            pc = 0x12EBu; break;
        case 0x12EBu:
            vm->cpu.ip = 0x12EBu;
            pc = 0x131Cu; break;
        case 0x12EDu:
            vm->cpu.ip = 0x12EDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x17u);
            pc = 0x12EFu; break;
        case 0x12EFu:
            vm->cpu.ip = 0x12EFu;
            pc = pr_cc_b(&vm->cpu) ? 0x12FBu : 0x12F1u; break;
        case 0x12F1u:
            vm->cpu.ip = 0x12F1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x19u);
            pc = 0x12F3u; break;
        case 0x12F3u:
            vm->cpu.ip = 0x12F3u;
            pc = pr_cc_a(&vm->cpu) ? 0x12FBu : 0x12F5u; break;
        case 0x12F5u:
            vm->cpu.ip = 0x12F5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x03u));
            pc = 0x12F9u; break;
        case 0x12F9u:
            vm->cpu.ip = 0x12F9u;
            pc = 0x131Cu; break;
        case 0x12FBu:
            vm->cpu.ip = 0x12FBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Au);
            pc = 0x12FDu; break;
        case 0x12FDu:
            vm->cpu.ip = 0x12FDu;
            pc = pr_cc_b(&vm->cpu) ? 0x1309u : 0x12FFu; break;
        case 0x12FFu:
            vm->cpu.ip = 0x12FFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Bu);
            pc = 0x1301u; break;
        case 0x1301u:
            vm->cpu.ip = 0x1301u;
            pc = pr_cc_a(&vm->cpu) ? 0x1309u : 0x1303u; break;
        case 0x1303u:
            vm->cpu.ip = 0x1303u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x04u));
            pc = 0x1307u; break;
        case 0x1307u:
            vm->cpu.ip = 0x1307u;
            pc = 0x131Cu; break;
        case 0x1309u:
            vm->cpu.ip = 0x1309u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Cu);
            pc = 0x130Bu; break;
        case 0x130Bu:
            vm->cpu.ip = 0x130Bu;
            pc = pr_cc_b(&vm->cpu) ? 0x131Cu : 0x130Du; break;
        case 0x130Du:
            vm->cpu.ip = 0x130Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Eu);
            pc = 0x130Fu; break;
        case 0x130Fu:
            vm->cpu.ip = 0x130Fu;
            pc = pr_cc_a(&vm->cpu) ? 0x131Cu : 0x1311u; break;
        case 0x1311u:
            vm->cpu.ip = 0x1311u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1314u; break;
        case 0x1314u:
            vm->cpu.ip = 0x1314u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1316u; break;
        case 0x1316u:
            vm->cpu.ip = 0x1316u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0017u));
            pc = 0x1319u; break;
        case 0x1319u:
            vm->cpu.ip = 0x1319u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x131Cu; break;
        case 0x131Cu:
            vm->cpu.ip = 0x131Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x131Fu; break;
        case 0x131Fu:
            vm->cpu.ip = 0x131Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1321u; break;
        case 0x1321u:
            vm->cpu.ip = 0x1321u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1322u; break;
        case 0x1322u:
            vm->cpu.ip = 0x1322u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_1282(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_1282(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
