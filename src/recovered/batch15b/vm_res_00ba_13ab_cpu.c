#include "poolrad/batch15b_vm.h"

/* RES_00BA_13AB: canonical_seg=0x00BA entry=0x13AB reachable_end=0x148B (224 code B, 224 bound B) */
pr_vm_status pr_vm_body_res_00ba_13ab(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x13ABu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x13ABu:
            vm->cpu.ip = 0x13ABu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x13ACu; break;
        case 0x13ACu:
            vm->cpu.ip = 0x13ACu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x13AEu; break;
        case 0x13AEu:
            vm->cpu.ip = 0x13AEu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x13B1u; break;
        case 0x13B1u:
            vm->cpu.ip = 0x13B1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x13B4u; break;
        case 0x13B4u:
            vm->cpu.ip = 0x13B4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x13B7u; break;
        case 0x13B7u:
            vm->cpu.ip = 0x13B7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x13B8u; break;
        case 0x13B8u:
            vm->cpu.ip = 0x13B8u;
            st = pr_vm_call_near(vm, 0x13BBu, 0x11EAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13BBu:
            vm->cpu.ip = 0x13BBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x13BEu; break;
        case 0x13BEu:
            vm->cpu.ip = 0x13BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x13C1u; break;
        case 0x13C1u:
            vm->cpu.ip = 0x13C1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x13C3u; break;
        case 0x13C3u:
            vm->cpu.ip = 0x13C3u;
            pc = pr_cc_b(&vm->cpu) ? 0x13D1u : 0x13C5u; break;
        case 0x13C5u:
            vm->cpu.ip = 0x13C5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x13C7u; break;
        case 0x13C7u:
            vm->cpu.ip = 0x13C7u;
            pc = pr_cc_a(&vm->cpu) ? 0x13D1u : 0x13C9u; break;
        case 0x13C9u:
            vm->cpu.ip = 0x13C9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(0xFEA2u));
            pc = 0x13CEu; break;
        case 0x13CEu:
            vm->cpu.ip = 0x13CEu;
            pc = 0x1482u; break;
        case 0x13D1u:
            vm->cpu.ip = 0x13D1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x04u);
            pc = 0x13D3u; break;
        case 0x13D3u:
            vm->cpu.ip = 0x13D3u;
            pc = pr_cc_b(&vm->cpu) ? 0x13E1u : 0x13D5u; break;
        case 0x13D5u:
            vm->cpu.ip = 0x13D5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x13D7u; break;
        case 0x13D7u:
            vm->cpu.ip = 0x13D7u;
            pc = pr_cc_a(&vm->cpu) ? 0x13E1u : 0x13D9u; break;
        case 0x13D9u:
            vm->cpu.ip = 0x13D9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(0xFF06u));
            pc = 0x13DEu; break;
        case 0x13DEu:
            vm->cpu.ip = 0x13DEu;
            pc = 0x1482u; break;
        case 0x13E1u:
            vm->cpu.ip = 0x13E1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x06u);
            pc = 0x13E3u; break;
        case 0x13E3u:
            vm->cpu.ip = 0x13E3u;
            pc = pr_cc_b(&vm->cpu) ? 0x13F1u : 0x13E5u; break;
        case 0x13E5u:
            vm->cpu.ip = 0x13E5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x07u);
            pc = 0x13E7u; break;
        case 0x13E7u:
            vm->cpu.ip = 0x13E7u;
            pc = pr_cc_a(&vm->cpu) ? 0x13F1u : 0x13E9u; break;
        case 0x13E9u:
            vm->cpu.ip = 0x13E9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(0xFF6Au));
            pc = 0x13EEu; break;
        case 0x13EEu:
            vm->cpu.ip = 0x13EEu;
            pc = 0x1482u; break;
        case 0x13F1u:
            vm->cpu.ip = 0x13F1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Cu);
            pc = 0x13F3u; break;
        case 0x13F3u:
            vm->cpu.ip = 0x13F3u;
            pc = pr_cc_b(&vm->cpu) ? 0x1401u : 0x13F5u; break;
        case 0x13F5u:
            vm->cpu.ip = 0x13F5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x13F7u; break;
        case 0x13F7u:
            vm->cpu.ip = 0x13F7u;
            pc = pr_cc_a(&vm->cpu) ? 0x1401u : 0x13F9u; break;
        case 0x13F9u:
            vm->cpu.ip = 0x13F9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(0x0064u));
            pc = 0x13FEu; break;
        case 0x13FEu:
            vm->cpu.ip = 0x13FEu;
            pc = 0x1482u; break;
        case 0x1401u:
            vm->cpu.ip = 0x1401u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Eu);
            pc = 0x1403u; break;
        case 0x1403u:
            vm->cpu.ip = 0x1403u;
            pc = pr_cc_b(&vm->cpu) ? 0x1410u : 0x1405u; break;
        case 0x1405u:
            vm->cpu.ip = 0x1405u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Fu);
            pc = 0x1407u; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            pc = pr_cc_a(&vm->cpu) ? 0x1410u : 0x1409u; break;
        case 0x1409u:
            vm->cpu.ip = 0x1409u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(0x00C8u));
            pc = 0x140Eu; break;
        case 0x140Eu:
            vm->cpu.ip = 0x140Eu;
            pc = 0x1482u; break;
        case 0x1410u:
            vm->cpu.ip = 0x1410u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x1412u; break;
        case 0x1412u:
            vm->cpu.ip = 0x1412u;
            pc = pr_cc_ne(&vm->cpu) ? 0x141Bu : 0x1414u; break;
        case 0x1414u:
            vm->cpu.ip = 0x1414u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(0x015Eu));
            pc = 0x1419u; break;
        case 0x1419u:
            vm->cpu.ip = 0x1419u;
            pc = 0x1482u; break;
        case 0x141Bu:
            vm->cpu.ip = 0x141Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x11u);
            pc = 0x141Du; break;
        case 0x141Du:
            vm->cpu.ip = 0x141Du;
            pc = pr_cc_b(&vm->cpu) ? 0x1438u : 0x141Fu; break;
        case 0x141Fu:
            vm->cpu.ip = 0x141Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x15u);
            pc = 0x1421u; break;
        case 0x1421u:
            vm->cpu.ip = 0x1421u;
            pc = pr_cc_a(&vm->cpu) ? 0x1438u : 0x1423u; break;
        case 0x1423u:
            vm->cpu.ip = 0x1423u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1426u; break;
        case 0x1426u:
            vm->cpu.ip = 0x1426u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1428u; break;
        case 0x1428u:
            vm->cpu.ip = 0x1428u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0011u));
            pc = 0x142Bu; break;
        case 0x142Bu:
            vm->cpu.ip = 0x142Bu;
            vm->cpu.dx = (uint16_t)(0x00FAu);
            pc = 0x142Eu; break;
        case 0x142Eu:
            vm->cpu.ip = 0x142Eu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1430u; break;
        case 0x1430u:
            vm->cpu.ip = 0x1430u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x01F4u));
            pc = 0x1433u; break;
        case 0x1433u:
            vm->cpu.ip = 0x1433u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1436u; break;
        case 0x1436u:
            vm->cpu.ip = 0x1436u;
            pc = 0x1482u; break;
        case 0x1438u:
            vm->cpu.ip = 0x1438u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x16u);
            pc = 0x143Au; break;
        case 0x143Au:
            vm->cpu.ip = 0x143Au;
            pc = pr_cc_b(&vm->cpu) ? 0x1455u : 0x143Cu; break;
        case 0x143Cu:
            vm->cpu.ip = 0x143Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Au);
            pc = 0x143Eu; break;
        case 0x143Eu:
            vm->cpu.ip = 0x143Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x1455u : 0x1440u; break;
        case 0x1440u:
            vm->cpu.ip = 0x1440u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x1443u; break;
        case 0x1443u:
            vm->cpu.ip = 0x1443u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1445u; break;
        case 0x1445u:
            vm->cpu.ip = 0x1445u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0016u));
            pc = 0x1448u; break;
        case 0x1448u:
            vm->cpu.ip = 0x1448u;
            vm->cpu.dx = (uint16_t)(0x03E8u);
            pc = 0x144Bu; break;
        case 0x144Bu:
            vm->cpu.ip = 0x144Bu;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x144Du; break;
        case 0x144Du:
            vm->cpu.ip = 0x144Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x07D0u));
            pc = 0x1450u; break;
        case 0x1450u:
            vm->cpu.ip = 0x1450u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1453u; break;
        case 0x1453u:
            vm->cpu.ip = 0x1453u;
            pc = 0x1482u; break;
        case 0x1455u:
            vm->cpu.ip = 0x1455u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Bu);
            pc = 0x1457u; break;
        case 0x1457u:
            vm->cpu.ip = 0x1457u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1460u : 0x1459u; break;
        case 0x1459u:
            vm->cpu.ip = 0x1459u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(0x1D4Cu));
            pc = 0x145Eu; break;
        case 0x145Eu:
            vm->cpu.ip = 0x145Eu;
            pc = 0x1482u; break;
        case 0x1460u:
            vm->cpu.ip = 0x1460u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Cu);
            pc = 0x1462u; break;
        case 0x1462u:
            vm->cpu.ip = 0x1462u;
            pc = pr_cc_b(&vm->cpu) ? 0x147Du : 0x1464u; break;
        case 0x1464u:
            vm->cpu.ip = 0x1464u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Eu);
            pc = 0x1466u; break;
        case 0x1466u:
            vm->cpu.ip = 0x1466u;
            pc = pr_cc_a(&vm->cpu) ? 0x147Du : 0x1468u; break;
        case 0x1468u:
            vm->cpu.ip = 0x1468u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x146Bu; break;
        case 0x146Bu:
            vm->cpu.ip = 0x146Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x146Du; break;
        case 0x146Du:
            vm->cpu.ip = 0x146Du;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x001Cu));
            pc = 0x1470u; break;
        case 0x1470u:
            vm->cpu.ip = 0x1470u;
            vm->cpu.dx = (uint16_t)(0x0BB8u);
            pc = 0x1473u; break;
        case 0x1473u:
            vm->cpu.ip = 0x1473u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1475u; break;
        case 0x1475u:
            vm->cpu.ip = 0x1475u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x2328u));
            pc = 0x1478u; break;
        case 0x1478u:
            vm->cpu.ip = 0x1478u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x147Bu; break;
        case 0x147Bu:
            vm->cpu.ip = 0x147Bu;
            pc = 0x1482u; break;
        case 0x147Du:
            vm->cpu.ip = 0x147Du;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x147Fu; break;
        case 0x147Fu:
            vm->cpu.ip = 0x147Fu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1482u; break;
        case 0x1482u:
            vm->cpu.ip = 0x1482u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1485u; break;
        case 0x1485u:
            vm->cpu.ip = 0x1485u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1487u; break;
        case 0x1487u:
            vm->cpu.ip = 0x1487u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1488u; break;
        case 0x1488u:
            vm->cpu.ip = 0x1488u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_13ab(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_13ab(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
