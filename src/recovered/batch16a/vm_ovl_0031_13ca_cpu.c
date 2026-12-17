#include "poolrad/batch16a_vm.h"

/* OVL_0031_13CA: canonical_seg=0x0031 entry=0x13CA reachable_end=0x1922 (1368 code B, 1368 bound B) */
pr_vm_status pr_vm_body_ovl_0031_13ca(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x13CAu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x13CAu:
            vm->cpu.ip = 0x13CAu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x13CBu; break;
        case 0x13CBu:
            vm->cpu.ip = 0x13CBu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x13CDu; break;
        case 0x13CDu:
            vm->cpu.ip = 0x13CDu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0020u));
            pc = 0x13D0u; break;
        case 0x13D0u:
            vm->cpu.ip = 0x13D0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x13D3u; break;
        case 0x13D3u:
            vm->cpu.ip = 0x13D3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x13D8u; break;
        case 0x13D8u:
            vm->cpu.ip = 0x13D8u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x13DDu; break;
        case 0x13DDu:
            vm->cpu.ip = 0x13DDu;
            pc = pr_cc_e(&vm->cpu) ? 0x140Fu : 0x13DFu; break;
        case 0x13DFu:
            vm->cpu.ip = 0x13DFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x13E2u; break;
        case 0x13E2u:
            vm->cpu.ip = 0x13E2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x13E7u; break;
        case 0x13E7u:
            vm->cpu.ip = 0x13E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x13EBu; break;
        case 0x13EBu:
            vm->cpu.ip = 0x13EBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x13EDu; break;
        case 0x13EDu:
            vm->cpu.ip = 0x13EDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x13EFu; break;
        case 0x13EFu:
            vm->cpu.ip = 0x13EFu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x13F1u; break;
        case 0x13F1u:
            vm->cpu.ip = 0x13F1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x13F3u; break;
        case 0x13F3u:
            vm->cpu.ip = 0x13F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5583u))));
            pc = 0x13F7u; break;
        case 0x13F7u:
            vm->cpu.ip = 0x13F7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x13F9u; break;
        case 0x13F9u:
            vm->cpu.ip = 0x13F9u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x13FBu; break;
        case 0x13FBu:
            vm->cpu.ip = 0x13FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x13FEu; break;
        case 0x13FEu:
            vm->cpu.ip = 0x13FEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u))));
            pc = 0x1403u; break;
        case 0x1403u:
            vm->cpu.ip = 0x1403u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1405u; break;
        case 0x1405u:
            vm->cpu.ip = 0x1405u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1407u; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x140Au; break;
        case 0x140Au:
            vm->cpu.ip = 0x140Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x140Fu; break;
        case 0x140Fu:
            vm->cpu.ip = 0x140Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1412u; break;
        case 0x1412u:
            vm->cpu.ip = 0x1412u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x1417u; break;
        case 0x1417u:
            vm->cpu.ip = 0x1417u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D2u))));
            pc = 0x141Cu; break;
        case 0x141Cu:
            vm->cpu.ip = 0x141Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x144Eu : 0x141Eu; break;
        case 0x141Eu:
            vm->cpu.ip = 0x141Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1421u; break;
        case 0x1421u:
            vm->cpu.ip = 0x1421u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x1426u; break;
        case 0x1426u:
            vm->cpu.ip = 0x1426u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x142Au; break;
        case 0x142Au:
            vm->cpu.ip = 0x142Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x142Cu; break;
        case 0x142Cu:
            vm->cpu.ip = 0x142Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x142Eu; break;
        case 0x142Eu:
            vm->cpu.ip = 0x142Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1430u; break;
        case 0x1430u:
            vm->cpu.ip = 0x1430u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1432u; break;
        case 0x1432u:
            vm->cpu.ip = 0x1432u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5583u))));
            pc = 0x1436u; break;
        case 0x1436u:
            vm->cpu.ip = 0x1436u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1438u; break;
        case 0x1438u:
            vm->cpu.ip = 0x1438u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x143Au; break;
        case 0x143Au:
            vm->cpu.ip = 0x143Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x143Du; break;
        case 0x143Du:
            vm->cpu.ip = 0x143Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u))));
            pc = 0x1442u; break;
        case 0x1442u:
            vm->cpu.ip = 0x1442u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1444u; break;
        case 0x1444u:
            vm->cpu.ip = 0x1444u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1446u; break;
        case 0x1446u:
            vm->cpu.ip = 0x1446u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1449u; break;
        case 0x1449u:
            vm->cpu.ip = 0x1449u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x144Eu; break;
        case 0x144Eu:
            vm->cpu.ip = 0x144Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1450u; break;
        case 0x1450u:
            vm->cpu.ip = 0x1450u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1453u; break;
        case 0x1453u:
            vm->cpu.ip = 0x1453u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1456u; break;
        case 0x1456u:
            vm->cpu.ip = 0x1456u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1458u; break;
        case 0x1458u:
            vm->cpu.ip = 0x1458u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x145Bu; break;
        case 0x145Bu:
            vm->cpu.ip = 0x145Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x145Eu; break;
        case 0x145Eu:
            vm->cpu.ip = 0x145Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1460u; break;
        case 0x1460u:
            vm->cpu.ip = 0x1460u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x1463u; break;
        case 0x1463u:
            vm->cpu.ip = 0x1463u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x1466u; break;
        case 0x1466u:
            vm->cpu.ip = 0x1466u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(0x01u));
            pc = 0x146Au; break;
        case 0x146Au:
            vm->cpu.ip = 0x146Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x146Du; break;
        case 0x146Du:
            vm->cpu.ip = 0x146Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A3u))));
            pc = 0x1472u; break;
        case 0x1472u:
            vm->cpu.ip = 0x1472u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1474u; break;
        case 0x1474u:
            vm->cpu.ip = 0x1474u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1476u; break;
        case 0x1476u:
            vm->cpu.ip = 0x1476u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1479u; break;
        case 0x1479u:
            vm->cpu.ip = 0x1479u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A5u))));
            pc = 0x147Eu; break;
        case 0x147Eu:
            vm->cpu.ip = 0x147Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1480u; break;
        case 0x1480u:
            vm->cpu.ip = 0x1480u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x1482u; break;
        case 0x1482u:
            vm->cpu.ip = 0x1482u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1485u; break;
        case 0x1485u:
            vm->cpu.ip = 0x1485u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1488u; break;
        case 0x1488u:
            vm->cpu.ip = 0x1488u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00A7u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x148Eu; break;
        case 0x148Eu:
            vm->cpu.ip = 0x148Eu;
            pc = pr_cc_le(&vm->cpu) ? 0x14A7u : 0x1490u; break;
        case 0x1490u:
            vm->cpu.ip = 0x1490u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1493u; break;
        case 0x1493u:
            vm->cpu.ip = 0x1493u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A7u))));
            pc = 0x1498u; break;
        case 0x1498u:
            vm->cpu.ip = 0x1498u;
            pr_vm_cbw(vm);
            pc = 0x1499u; break;
        case 0x1499u:
            vm->cpu.ip = 0x1499u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x149Bu; break;
        case 0x149Bu:
            vm->cpu.ip = 0x149Bu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x149Du; break;
        case 0x149Du:
            vm->cpu.ip = 0x149Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x14A0u; break;
        case 0x14A0u:
            vm->cpu.ip = 0x14A0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14A2u; break;
        case 0x14A2u:
            vm->cpu.ip = 0x14A2u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x14A4u; break;
        case 0x14A4u:
            vm->cpu.ip = 0x14A4u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x14A7u; break;
        case 0x14A7u:
            vm->cpu.ip = 0x14A7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x00u));
            pc = 0x14ABu; break;
        case 0x14ABu:
            vm->cpu.ip = 0x14ABu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x14AEu; break;
        case 0x14AEu:
            vm->cpu.ip = 0x14AEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x14B3u; break;
        case 0x14B3u:
            vm->cpu.ip = 0x14B3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x14B8u; break;
        case 0x14B8u:
            vm->cpu.ip = 0x14B8u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x14BBu; break;
        case 0x14BBu:
            vm->cpu.ip = 0x14BBu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x14BEu; break;
        case 0x14BEu:
            vm->cpu.ip = 0x14BEu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x14C1u; break;
        case 0x14C1u:
            vm->cpu.ip = 0x14C1u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x14C4u; break;
        case 0x14C4u:
            vm->cpu.ip = 0x14C4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x14C9u : 0x14C6u; break;
        case 0x14C6u:
            vm->cpu.ip = 0x14C6u;
            pc = 0x1603u; break;
        case 0x14C9u:
            vm->cpu.ip = 0x14C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x14CCu; break;
        case 0x14CCu:
            vm->cpu.ip = 0x14CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x14D0u; break;
        case 0x14D0u:
            vm->cpu.ip = 0x14D0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x14D3u; break;
        case 0x14D3u:
            vm->cpu.ip = 0x14D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x14D6u; break;
        case 0x14D6u:
            vm->cpu.ip = 0x14D6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14D8u; break;
        case 0x14D8u:
            vm->cpu.ip = 0x14D8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x14DAu; break;
        case 0x14DAu:
            vm->cpu.ip = 0x14DAu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x14DCu; break;
        case 0x14DCu:
            vm->cpu.ip = 0x14DCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x14DEu; break;
        case 0x14DEu:
            vm->cpu.ip = 0x14DEu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x5582u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x14E3u; break;
        case 0x14E3u:
            vm->cpu.ip = 0x14E3u;
            pc = pr_cc_e(&vm->cpu) ? 0x14E8u : 0x14E5u; break;
        case 0x14E5u:
            vm->cpu.ip = 0x14E5u;
            pc = 0x158Cu; break;
        case 0x14E8u:
            vm->cpu.ip = 0x14E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x14EBu; break;
        case 0x14EBu:
            vm->cpu.ip = 0x14EBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14EDu; break;
        case 0x14EDu:
            vm->cpu.ip = 0x14EDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x14EFu; break;
        case 0x14EFu:
            vm->cpu.ip = 0x14EFu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x14F1u; break;
        case 0x14F1u:
            vm->cpu.ip = 0x14F1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x14F3u; break;
        case 0x14F3u:
            vm->cpu.ip = 0x14F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x558Fu))));
            pc = 0x14F7u; break;
        case 0x14F7u:
            vm->cpu.ip = 0x14F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x14FAu; break;
        case 0x14FAu:
            vm->cpu.ip = 0x14FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B0u)))));
            pc = 0x14FFu; break;
        case 0x14FFu:
            vm->cpu.ip = 0x14FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1501u; break;
        case 0x1501u:
            vm->cpu.ip = 0x1501u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1506u : 0x1503u; break;
        case 0x1503u:
            vm->cpu.ip = 0x1503u;
            pc = 0x158Cu; break;
        case 0x1506u:
            vm->cpu.ip = 0x1506u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1509u; break;
        case 0x1509u:
            vm->cpu.ip = 0x1509u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x150Cu; break;
        case 0x150Cu:
            vm->cpu.ip = 0x150Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x150Fu; break;
        case 0x150Fu:
            vm->cpu.ip = 0x150Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1512u; break;
        case 0x1512u:
            vm->cpu.ip = 0x1512u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1513u; break;
        case 0x1513u:
            vm->cpu.ip = 0x1513u;
            st = pr_vm_call_near(vm, 0x1516u, 0x128Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1516u:
            vm->cpu.ip = 0x1516u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1519u; break;
        case 0x1519u:
            vm->cpu.ip = 0x1519u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x151Cu; break;
        case 0x151Cu:
            vm->cpu.ip = 0x151Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x151Eu; break;
        case 0x151Eu:
            vm->cpu.ip = 0x151Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1520u; break;
        case 0x1520u:
            vm->cpu.ip = 0x1520u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1522u; break;
        case 0x1522u:
            vm->cpu.ip = 0x1522u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1524u; break;
        case 0x1524u:
            vm->cpu.ip = 0x1524u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5590u))));
            pc = 0x1528u; break;
        case 0x1528u:
            vm->cpu.ip = 0x1528u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x08u)));
            pc = 0x152Au; break;
        case 0x152Au:
            vm->cpu.ip = 0x152Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x152Cu; break;
        case 0x152Cu:
            vm->cpu.ip = 0x152Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1543u : 0x152Eu; break;
        case 0x152Eu:
            vm->cpu.ip = 0x152Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x1531u; break;
        case 0x1531u:
            vm->cpu.ip = 0x1531u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1533u; break;
        case 0x1533u:
            vm->cpu.ip = 0x1533u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1535u; break;
        case 0x1535u:
            vm->cpu.ip = 0x1535u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1537u; break;
        case 0x1537u:
            vm->cpu.ip = 0x1537u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1539u; break;
        case 0x1539u:
            vm->cpu.ip = 0x1539u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5590u))));
            pc = 0x153Du; break;
        case 0x153Du:
            vm->cpu.ip = 0x153Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x10u)));
            pc = 0x153Fu; break;
        case 0x153Fu:
            vm->cpu.ip = 0x153Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1541u; break;
        case 0x1541u:
            vm->cpu.ip = 0x1541u;
            pc = pr_cc_e(&vm->cpu) ? 0x155Du : 0x1543u; break;
        case 0x1543u:
            vm->cpu.ip = 0x1543u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x1546u; break;
        case 0x1546u:
            vm->cpu.ip = 0x1546u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu)));
            pc = 0x1549u; break;
        case 0x1549u:
            vm->cpu.ip = 0x1549u;
            pc = pr_cc_be(&vm->cpu) ? 0x155Du : 0x154Bu; break;
        case 0x154Bu:
            vm->cpu.ip = 0x154Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x154Eu; break;
        case 0x154Eu:
            vm->cpu.ip = 0x154Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1551u; break;
        case 0x1551u:
            vm->cpu.ip = 0x1551u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x1554u; break;
        case 0x1554u:
            vm->cpu.ip = 0x1554u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1557u; break;
        case 0x1557u:
            vm->cpu.ip = 0x1557u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x155Au; break;
        case 0x155Au:
            vm->cpu.ip = 0x155Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x155Du; break;
        case 0x155Du:
            vm->cpu.ip = 0x155Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x1560u; break;
        case 0x1560u:
            vm->cpu.ip = 0x1560u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1562u; break;
        case 0x1562u:
            vm->cpu.ip = 0x1562u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1564u; break;
        case 0x1564u:
            vm->cpu.ip = 0x1564u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1566u; break;
        case 0x1566u:
            vm->cpu.ip = 0x1566u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1568u; break;
        case 0x1568u:
            vm->cpu.ip = 0x1568u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5590u))));
            pc = 0x156Cu; break;
        case 0x156Cu:
            vm->cpu.ip = 0x156Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x08u)));
            pc = 0x156Eu; break;
        case 0x156Eu:
            vm->cpu.ip = 0x156Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1570u; break;
        case 0x1570u:
            vm->cpu.ip = 0x1570u;
            pc = pr_cc_ne(&vm->cpu) ? 0x158Cu : 0x1572u; break;
        case 0x1572u:
            vm->cpu.ip = 0x1572u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x1575u; break;
        case 0x1575u:
            vm->cpu.ip = 0x1575u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu)));
            pc = 0x1578u; break;
        case 0x1578u:
            vm->cpu.ip = 0x1578u;
            pc = pr_cc_be(&vm->cpu) ? 0x158Cu : 0x157Au; break;
        case 0x157Au:
            vm->cpu.ip = 0x157Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x157Du; break;
        case 0x157Du:
            vm->cpu.ip = 0x157Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1580u; break;
        case 0x1580u:
            vm->cpu.ip = 0x1580u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x1583u; break;
        case 0x1583u:
            vm->cpu.ip = 0x1583u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.dx));
            pc = 0x1586u; break;
        case 0x1586u:
            vm->cpu.ip = 0x1586u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x1589u; break;
        case 0x1589u:
            vm->cpu.ip = 0x1589u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x158Cu; break;
        case 0x158Cu:
            vm->cpu.ip = 0x158Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x158Fu; break;
        case 0x158Fu:
            vm->cpu.ip = 0x158Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1591u; break;
        case 0x1591u:
            vm->cpu.ip = 0x1591u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1593u; break;
        case 0x1593u:
            vm->cpu.ip = 0x1593u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1595u; break;
        case 0x1595u:
            vm->cpu.ip = 0x1595u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1597u; break;
        case 0x1597u:
            vm->cpu.ip = 0x1597u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x5582u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x159Cu; break;
        case 0x159Cu:
            vm->cpu.ip = 0x159Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x15EFu : 0x159Eu; break;
        case 0x159Eu:
            vm->cpu.ip = 0x159Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE7u))));
            pc = 0x15A1u; break;
        case 0x15A1u:
            vm->cpu.ip = 0x15A1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15A3u; break;
        case 0x15A3u:
            vm->cpu.ip = 0x15A3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x15A5u; break;
        case 0x15A5u:
            vm->cpu.ip = 0x15A5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x15A7u; break;
        case 0x15A7u:
            vm->cpu.ip = 0x15A7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x15A9u; break;
        case 0x15A9u:
            vm->cpu.ip = 0x15A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x558Fu))));
            pc = 0x15ADu; break;
        case 0x15ADu:
            vm->cpu.ip = 0x15ADu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x15B0u; break;
        case 0x15B0u:
            vm->cpu.ip = 0x15B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00B0u)))));
            pc = 0x15B5u; break;
        case 0x15B5u:
            vm->cpu.ip = 0x15B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x15B7u; break;
        case 0x15B7u:
            vm->cpu.ip = 0x15B7u;
            pc = pr_cc_be(&vm->cpu) ? 0x15EFu : 0x15B9u; break;
        case 0x15B9u:
            vm->cpu.ip = 0x15B9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x15BCu; break;
        case 0x15BCu:
            vm->cpu.ip = 0x15BCu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0032u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x15C1u; break;
        case 0x15C1u:
            vm->cpu.ip = 0x15C1u;
            pc = pr_cc_l(&vm->cpu) ? 0x15D1u : 0x15C3u; break;
        case 0x15C3u:
            vm->cpu.ip = 0x15C3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x15C6u; break;
        case 0x15C6u:
            vm->cpu.ip = 0x15C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u))));
            pc = 0x15CAu; break;
        case 0x15CAu:
            vm->cpu.ip = 0x15CAu;
            pr_vm_cbw(vm);
            pc = 0x15CBu; break;
        case 0x15CBu:
            vm->cpu.ip = 0x15CBu;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x15CCu; break;
        case 0x15CCu:
            vm->cpu.ip = 0x15CCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x15CFu; break;
        case 0x15CFu:
            vm->cpu.ip = 0x15CFu;
            pc = 0x15D5u; break;
        case 0x15D1u:
            vm->cpu.ip = 0x15D1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(0x00u));
            pc = 0x15D5u; break;
        case 0x15D5u:
            vm->cpu.ip = 0x15D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x15D8u; break;
        case 0x15D8u:
            vm->cpu.ip = 0x15D8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u)));
            pc = 0x15DBu; break;
        case 0x15DBu:
            vm->cpu.ip = 0x15DBu;
            pc = pr_cc_be(&vm->cpu) ? 0x15EFu : 0x15DDu; break;
        case 0x15DDu:
            vm->cpu.ip = 0x15DDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x15E0u; break;
        case 0x15E0u:
            vm->cpu.ip = 0x15E0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x15E3u; break;
        case 0x15E3u:
            vm->cpu.ip = 0x15E3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint16_t)(vm->cpu.ax));
            pc = 0x15E6u; break;
        case 0x15E6u:
            vm->cpu.ip = 0x15E6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.dx));
            pc = 0x15E9u; break;
        case 0x15E9u:
            vm->cpu.ip = 0x15E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x15ECu; break;
        case 0x15ECu:
            vm->cpu.ip = 0x15ECu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x15EFu; break;
        case 0x15EFu:
            vm->cpu.ip = 0x15EFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x15F2u; break;
        case 0x15F2u:
            vm->cpu.ip = 0x15F2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x15F6u; break;
        case 0x15F6u:
            vm->cpu.ip = 0x15F6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x15FAu; break;
        case 0x15FAu:
            vm->cpu.ip = 0x15FAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x15FDu; break;
        case 0x15FDu:
            vm->cpu.ip = 0x15FDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x1600u; break;
        case 0x1600u:
            vm->cpu.ip = 0x1600u;
            pc = 0x14BEu; break;
        case 0x1603u:
            vm->cpu.ip = 0x1603u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1606u; break;
        case 0x1606u:
            vm->cpu.ip = 0x1606u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1609u; break;
        case 0x1609u:
            vm->cpu.ip = 0x1609u;
            pc = pr_cc_e(&vm->cpu) ? 0x1640u : 0x160Bu; break;
        case 0x160Bu:
            vm->cpu.ip = 0x160Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x160Eu; break;
        case 0x160Eu:
            vm->cpu.ip = 0x160Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1612u; break;
        case 0x1612u:
            vm->cpu.ip = 0x1612u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1614u; break;
        case 0x1614u:
            vm->cpu.ip = 0x1614u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1616u; break;
        case 0x1616u:
            vm->cpu.ip = 0x1616u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1618u; break;
        case 0x1618u:
            vm->cpu.ip = 0x1618u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x161Au; break;
        case 0x161Au:
            vm->cpu.ip = 0x161Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x558Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x161Fu; break;
        case 0x161Fu:
            vm->cpu.ip = 0x161Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x1640u : 0x1621u; break;
        case 0x1621u:
            vm->cpu.ip = 0x1621u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1624u; break;
        case 0x1624u:
            vm->cpu.ip = 0x1624u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1628u; break;
        case 0x1628u:
            vm->cpu.ip = 0x1628u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x162Au; break;
        case 0x162Au:
            vm->cpu.ip = 0x162Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x162Cu; break;
        case 0x162Cu:
            vm->cpu.ip = 0x162Cu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x162Eu; break;
        case 0x162Eu:
            vm->cpu.ip = 0x162Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1630u; break;
        case 0x1630u:
            vm->cpu.ip = 0x1630u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5590u))));
            pc = 0x1634u; break;
        case 0x1634u:
            vm->cpu.ip = 0x1634u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x14u)));
            pc = 0x1636u; break;
        case 0x1636u:
            vm->cpu.ip = 0x1636u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x14u);
            pc = 0x1638u; break;
        case 0x1638u:
            vm->cpu.ip = 0x1638u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1640u : 0x163Au; break;
        case 0x163Au:
            vm->cpu.ip = 0x163Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u), (uint8_t)(0x01u));
            pc = 0x163Eu; break;
        case 0x163Eu:
            vm->cpu.ip = 0x163Eu;
            pc = 0x1644u; break;
        case 0x1640u:
            vm->cpu.ip = 0x1640u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE2u), (uint8_t)(0x00u));
            pc = 0x1644u; break;
        case 0x1644u:
            vm->cpu.ip = 0x1644u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint8_t)(0x00u));
            pc = 0x1648u; break;
        case 0x1648u:
            vm->cpu.ip = 0x1648u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x164Au; break;
        case 0x164Au:
            vm->cpu.ip = 0x164Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x164Du; break;
        case 0x164Du:
            vm->cpu.ip = 0x164Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.ax));
            pc = 0x1650u; break;
        case 0x1650u:
            vm->cpu.ip = 0x1650u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(0x00u));
            pc = 0x1654u; break;
        case 0x1654u:
            vm->cpu.ip = 0x1654u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1657u; break;
        case 0x1657u:
            vm->cpu.ip = 0x1657u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x165Au; break;
        case 0x165Au:
            vm->cpu.ip = 0x165Au;
            pc = pr_cc_e(&vm->cpu) ? 0x16C8u : 0x165Cu; break;
        case 0x165Cu:
            vm->cpu.ip = 0x165Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x165Fu; break;
        case 0x165Fu:
            vm->cpu.ip = 0x165Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1663u; break;
        case 0x1663u:
            vm->cpu.ip = 0x1663u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1665u; break;
        case 0x1665u:
            vm->cpu.ip = 0x1665u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1667u; break;
        case 0x1667u:
            vm->cpu.ip = 0x1667u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1669u; break;
        case 0x1669u:
            vm->cpu.ip = 0x1669u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x166Bu; break;
        case 0x166Bu:
            vm->cpu.ip = 0x166Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5590u))));
            pc = 0x166Fu; break;
        case 0x166Fu:
            vm->cpu.ip = 0x166Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1672u; break;
        case 0x1672u:
            vm->cpu.ip = 0x1672u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x1675u; break;
        case 0x1675u:
            vm->cpu.ip = 0x1675u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x10u)));
            pc = 0x1677u; break;
        case 0x1677u:
            vm->cpu.ip = 0x1677u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1679u; break;
        case 0x1679u:
            vm->cpu.ip = 0x1679u;
            pc = pr_cc_e(&vm->cpu) ? 0x1687u : 0x167Bu; break;
        case 0x167Bu:
            vm->cpu.ip = 0x167Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x167Eu; break;
        case 0x167Eu:
            vm->cpu.ip = 0x167Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1681u; break;
        case 0x1681u:
            vm->cpu.ip = 0x1681u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x1684u; break;
        case 0x1684u:
            vm->cpu.ip = 0x1684u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x1687u; break;
        case 0x1687u:
            vm->cpu.ip = 0x1687u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x168Au; break;
        case 0x168Au:
            vm->cpu.ip = 0x168Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x08u)));
            pc = 0x168Cu; break;
        case 0x168Cu:
            vm->cpu.ip = 0x168Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x168Eu; break;
        case 0x168Eu:
            vm->cpu.ip = 0x168Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x16C8u : 0x1690u; break;
        case 0x1690u:
            vm->cpu.ip = 0x1690u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x1693u; break;
        case 0x1693u:
            vm->cpu.ip = 0x1693u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x01u)));
            pc = 0x1695u; break;
        case 0x1695u:
            vm->cpu.ip = 0x1695u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1697u; break;
        case 0x1697u:
            vm->cpu.ip = 0x1697u;
            pc = pr_cc_e(&vm->cpu) ? 0x16ACu : 0x1699u; break;
        case 0x1699u:
            vm->cpu.ip = 0x1699u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x169Cu; break;
        case 0x169Cu:
            vm->cpu.ip = 0x169Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00F8u)));
            pc = 0x16A1u; break;
        case 0x16A1u:
            vm->cpu.ip = 0x16A1u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00FAu)));
            pc = 0x16A6u; break;
        case 0x16A6u:
            vm->cpu.ip = 0x16A6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x16A9u; break;
        case 0x16A9u:
            vm->cpu.ip = 0x16A9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x16ACu; break;
        case 0x16ACu:
            vm->cpu.ip = 0x16ACu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE6u))));
            pc = 0x16AFu; break;
        case 0x16AFu:
            vm->cpu.ip = 0x16AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x80u)));
            pc = 0x16B1u; break;
        case 0x16B1u:
            vm->cpu.ip = 0x16B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x16B3u; break;
        case 0x16B3u:
            vm->cpu.ip = 0x16B3u;
            pc = pr_cc_e(&vm->cpu) ? 0x16C8u : 0x16B5u; break;
        case 0x16B5u:
            vm->cpu.ip = 0x16B5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x16B8u; break;
        case 0x16B8u:
            vm->cpu.ip = 0x16B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00FCu)));
            pc = 0x16BDu; break;
        case 0x16BDu:
            vm->cpu.ip = 0x16BDu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00FEu)));
            pc = 0x16C2u; break;
        case 0x16C2u:
            vm->cpu.ip = 0x16C2u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint16_t)(vm->cpu.ax));
            pc = 0x16C5u; break;
        case 0x16C5u:
            vm->cpu.ip = 0x16C5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint16_t)(vm->cpu.dx));
            pc = 0x16C8u; break;
        case 0x16C8u:
            vm->cpu.ip = 0x16C8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu)));
            pc = 0x16CBu; break;
        case 0x16CBu:
            vm->cpu.ip = 0x16CBu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu))));
            pc = 0x16CEu; break;
        case 0x16CEu:
            vm->cpu.ip = 0x16CEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x16D6u : 0x16D0u; break;
        case 0x16D0u:
            vm->cpu.ip = 0x16D0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x0Au); }
            pc = 0x16D4u; break;
        case 0x16D4u:
            vm->cpu.ip = 0x16D4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x16DAu : 0x16D6u; break;
        case 0x16D6u:
            vm->cpu.ip = 0x16D6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint8_t)(0x01u));
            pc = 0x16DAu; break;
        case 0x16DAu:
            vm->cpu.ip = 0x16DAu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x16DDu; break;
        case 0x16DDu:
            vm->cpu.ip = 0x16DDu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x16E0u; break;
        case 0x16E0u:
            vm->cpu.ip = 0x16E0u;
            pc = pr_cc_e(&vm->cpu) ? 0x1720u : 0x16E2u; break;
        case 0x16E2u:
            vm->cpu.ip = 0x16E2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x16E5u; break;
        case 0x16E5u:
            vm->cpu.ip = 0x16E5u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x16E7u; break;
        case 0x16E7u:
            vm->cpu.ip = 0x16E7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x16E9u; break;
        case 0x16E9u:
            vm->cpu.ip = 0x16E9u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x16EBu; break;
        case 0x16EBu:
            vm->cpu.ip = 0x16EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x16EEu; break;
        case 0x16EEu:
            vm->cpu.ip = 0x16EEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x16F0u; break;
        case 0x16F0u:
            vm->cpu.ip = 0x16F0u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x16F2u; break;
        case 0x16F2u:
            vm->cpu.ip = 0x16F2u;
            pc = pr_cc_le(&vm->cpu) ? 0x1720u : 0x16F4u; break;
        case 0x16F4u:
            vm->cpu.ip = 0x16F4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x16F8u; break;
        case 0x16F8u:
            vm->cpu.ip = 0x16F8u;
            pc = pr_cc_e(&vm->cpu) ? 0x1720u : 0x16FAu; break;
        case 0x16FAu:
            vm->cpu.ip = 0x16FAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x16FEu; break;
        case 0x16FEu:
            vm->cpu.ip = 0x16FEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1712u : 0x1700u; break;
        case 0x1700u:
            vm->cpu.ip = 0x1700u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1703u; break;
        case 0x1703u:
            vm->cpu.ip = 0x1703u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1706u; break;
        case 0x1706u:
            vm->cpu.ip = 0x1706u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1708u; break;
        case 0x1708u:
            vm->cpu.ip = 0x1708u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1709u; break;
        case 0x1709u:
            vm->cpu.ip = 0x1709u;
            st = pr_vm_call_far(vm, 0x170Eu, 0x00BAu, 0x2433u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x170Eu:
            vm->cpu.ip = 0x170Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1710u; break;
        case 0x1710u:
            vm->cpu.ip = 0x1710u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1720u : 0x1712u; break;
        case 0x1712u:
            vm->cpu.ip = 0x1712u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x1715u; break;
        case 0x1715u:
            vm->cpu.ip = 0x1715u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x1718u; break;
        case 0x1718u:
            vm->cpu.ip = 0x1718u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x171Bu; break;
        case 0x171Bu:
            vm->cpu.ip = 0x171Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x171Eu; break;
        case 0x171Eu:
            vm->cpu.ip = 0x171Eu;
            pc = 0x172Cu; break;
        case 0x1720u:
            vm->cpu.ip = 0x1720u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u)));
            pc = 0x1723u; break;
        case 0x1723u:
            vm->cpu.ip = 0x1723u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x1726u; break;
        case 0x1726u:
            vm->cpu.ip = 0x1726u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u), (uint16_t)(vm->cpu.ax));
            pc = 0x1729u; break;
        case 0x1729u:
            vm->cpu.ip = 0x1729u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint16_t)(vm->cpu.dx));
            pc = 0x172Cu; break;
        case 0x172Cu:
            vm->cpu.ip = 0x172Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint8_t)(0x00u));
            pc = 0x1730u; break;
        case 0x1730u:
            vm->cpu.ip = 0x1730u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint8_t)(0x01u));
            pc = 0x1734u; break;
        case 0x1734u:
            vm->cpu.ip = 0x1734u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1737u; break;
        case 0x1737u:
            vm->cpu.ip = 0x1737u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x173Cu; break;
        case 0x173Cu:
            vm->cpu.ip = 0x173Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x1741u; break;
        case 0x1741u:
            vm->cpu.ip = 0x1741u;
            pc = pr_cc_e(&vm->cpu) ? 0x176Du : 0x1743u; break;
        case 0x1743u:
            vm->cpu.ip = 0x1743u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1746u; break;
        case 0x1746u:
            vm->cpu.ip = 0x1746u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x174Bu; break;
        case 0x174Bu:
            vm->cpu.ip = 0x174Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu)));
            pc = 0x1750u; break;
        case 0x1750u:
            vm->cpu.ip = 0x1750u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1753u; break;
        case 0x1753u:
            vm->cpu.ip = 0x1753u;
            pc = pr_cc_ne(&vm->cpu) ? 0x175Au : 0x1755u; break;
        case 0x1755u:
            vm->cpu.ip = 0x1755u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1758u; break;
        case 0x1758u:
            vm->cpu.ip = 0x1758u;
            pc = pr_cc_e(&vm->cpu) ? 0x1769u : 0x175Au; break;
        case 0x175Au:
            vm->cpu.ip = 0x175Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x175Du; break;
        case 0x175Du:
            vm->cpu.ip = 0x175Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x1762u; break;
        case 0x1762u:
            vm->cpu.ip = 0x1762u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0036u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1767u; break;
        case 0x1767u:
            vm->cpu.ip = 0x1767u;
            pc = pr_cc_e(&vm->cpu) ? 0x176Du : 0x1769u; break;
        case 0x1769u:
            vm->cpu.ip = 0x1769u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint8_t)(0x00u));
            pc = 0x176Du; break;
        case 0x176Du:
            vm->cpu.ip = 0x176Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1771u; break;
        case 0x1771u:
            vm->cpu.ip = 0x1771u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1776u : 0x1773u; break;
        case 0x1773u:
            vm->cpu.ip = 0x1773u;
            pc = 0x1807u; break;
        case 0x1776u:
            vm->cpu.ip = 0x1776u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1779u; break;
        case 0x1779u:
            vm->cpu.ip = 0x1779u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x177Eu; break;
        case 0x177Eu:
            vm->cpu.ip = 0x177Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x1783u; break;
        case 0x1783u:
            vm->cpu.ip = 0x1783u;
            pc = pr_cc_e(&vm->cpu) ? 0x1797u : 0x1785u; break;
        case 0x1785u:
            vm->cpu.ip = 0x1785u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1788u; break;
        case 0x1788u:
            vm->cpu.ip = 0x1788u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu)));
            pc = 0x178Du; break;
        case 0x178Du:
            vm->cpu.ip = 0x178Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x1792u; break;
        case 0x1792u:
            vm->cpu.ip = 0x1792u;
            st = pr_vm_call_far(vm, 0x1797u, 0x0085u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1797u:
            vm->cpu.ip = 0x1797u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x179Au; break;
        case 0x179Au:
            vm->cpu.ip = 0x179Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x179Du; break;
        case 0x179Du:
            vm->cpu.ip = 0x179Du;
            st = pr_vm_call_far(vm, 0x17A2u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17A2u:
            vm->cpu.ip = 0x17A2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17A5u; break;
        case 0x17A5u:
            vm->cpu.ip = 0x17A5u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x17AAu; break;
        case 0x17AAu:
            vm->cpu.ip = 0x17AAu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D2u))));
            pc = 0x17AFu; break;
        case 0x17AFu:
            vm->cpu.ip = 0x17AFu;
            pc = pr_cc_e(&vm->cpu) ? 0x17F0u : 0x17B1u; break;
        case 0x17B1u:
            vm->cpu.ip = 0x17B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17B4u; break;
        case 0x17B4u:
            vm->cpu.ip = 0x17B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x17B9u; break;
        case 0x17B9u:
            vm->cpu.ip = 0x17B9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0036u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17BEu; break;
        case 0x17BEu:
            vm->cpu.ip = 0x17BEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x17F0u : 0x17C0u; break;
        case 0x17C0u:
            vm->cpu.ip = 0x17C0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17C3u; break;
        case 0x17C3u:
            vm->cpu.ip = 0x17C3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x17C8u; break;
        case 0x17C8u:
            vm->cpu.ip = 0x17C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x17CCu; break;
        case 0x17CCu:
            vm->cpu.ip = 0x17CCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x17CEu; break;
        case 0x17CEu:
            vm->cpu.ip = 0x17CEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x17D0u; break;
        case 0x17D0u:
            vm->cpu.ip = 0x17D0u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x17D2u; break;
        case 0x17D2u:
            vm->cpu.ip = 0x17D2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x17D4u; break;
        case 0x17D4u:
            vm->cpu.ip = 0x17D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5583u))));
            pc = 0x17D8u; break;
        case 0x17D8u:
            vm->cpu.ip = 0x17D8u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x17DAu; break;
        case 0x17DAu:
            vm->cpu.ip = 0x17DAu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x17DCu; break;
        case 0x17DCu:
            vm->cpu.ip = 0x17DCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17DFu; break;
        case 0x17DFu:
            vm->cpu.ip = 0x17DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u))));
            pc = 0x17E4u; break;
        case 0x17E4u:
            vm->cpu.ip = 0x17E4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x17E6u; break;
        case 0x17E6u:
            vm->cpu.ip = 0x17E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x17E8u; break;
        case 0x17E8u:
            vm->cpu.ip = 0x17E8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17EBu; break;
        case 0x17EBu:
            vm->cpu.ip = 0x17EBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0100u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x17F0u; break;
        case 0x17F0u:
            vm->cpu.ip = 0x17F0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x17F3u; break;
        case 0x17F3u:
            vm->cpu.ip = 0x17F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x17F6u; break;
        case 0x17F6u:
            vm->cpu.ip = 0x17F6u;
            pc = pr_cc_e(&vm->cpu) ? 0x1803u : 0x17F8u; break;
        case 0x17F8u:
            vm->cpu.ip = 0x17F8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x17FBu; break;
        case 0x17FBu:
            vm->cpu.ip = 0x17FBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x17FEu; break;
        case 0x17FEu:
            vm->cpu.ip = 0x17FEu;
            st = pr_vm_call_far(vm, 0x1803u, 0x0085u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1803u:
            vm->cpu.ip = 0x1803u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint8_t)(0x01u));
            pc = 0x1807u; break;
        case 0x1807u:
            vm->cpu.ip = 0x1807u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x180Au; break;
        case 0x180Au:
            vm->cpu.ip = 0x180Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x180Du; break;
        case 0x180Du:
            vm->cpu.ip = 0x180Du;
            st = pr_vm_call_far(vm, 0x1812u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1812u:
            vm->cpu.ip = 0x1812u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1815u; break;
        case 0x1815u:
            vm->cpu.ip = 0x1815u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1818u; break;
        case 0x1818u:
            vm->cpu.ip = 0x1818u;
            st = pr_vm_call_far(vm, 0x181Du, 0x0068u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x181Du:
            vm->cpu.ip = 0x181Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint8_t)(0x01u));
            pc = 0x1821u; break;
        case 0x1821u:
            vm->cpu.ip = 0x1821u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1824u; break;
        case 0x1824u:
            vm->cpu.ip = 0x1824u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x1829u; break;
        case 0x1829u:
            vm->cpu.ip = 0x1829u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D2u))));
            pc = 0x182Eu; break;
        case 0x182Eu:
            vm->cpu.ip = 0x182Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x185Au : 0x1830u; break;
        case 0x1830u:
            vm->cpu.ip = 0x1830u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1833u; break;
        case 0x1833u:
            vm->cpu.ip = 0x1833u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x1838u; break;
        case 0x1838u:
            vm->cpu.ip = 0x1838u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D2u)));
            pc = 0x183Du; break;
        case 0x183Du:
            vm->cpu.ip = 0x183Du;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x1840u; break;
        case 0x1840u:
            vm->cpu.ip = 0x1840u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1847u : 0x1842u; break;
        case 0x1842u:
            vm->cpu.ip = 0x1842u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x1845u; break;
        case 0x1845u:
            vm->cpu.ip = 0x1845u;
            pc = pr_cc_e(&vm->cpu) ? 0x1856u : 0x1847u; break;
        case 0x1847u:
            vm->cpu.ip = 0x1847u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x184Au; break;
        case 0x184Au:
            vm->cpu.ip = 0x184Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x184Fu; break;
        case 0x184Fu:
            vm->cpu.ip = 0x184Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0036u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1854u; break;
        case 0x1854u:
            vm->cpu.ip = 0x1854u;
            pc = pr_cc_e(&vm->cpu) ? 0x185Au : 0x1856u; break;
        case 0x1856u:
            vm->cpu.ip = 0x1856u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE4u), (uint8_t)(0x00u));
            pc = 0x185Au; break;
        case 0x185Au:
            vm->cpu.ip = 0x185Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x185Du; break;
        case 0x185Du:
            vm->cpu.ip = 0x185Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0100u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x1863u; break;
        case 0x1863u:
            vm->cpu.ip = 0x1863u;
            pc = pr_cc_be(&vm->cpu) ? 0x18ACu : 0x1865u; break;
        case 0x1865u:
            vm->cpu.ip = 0x1865u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1868u; break;
        case 0x1868u:
            vm->cpu.ip = 0x1868u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x186Du; break;
        case 0x186Du:
            vm->cpu.ip = 0x186Du;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D2u))));
            pc = 0x1872u; break;
        case 0x1872u:
            vm->cpu.ip = 0x1872u;
            pc = pr_cc_e(&vm->cpu) ? 0x1883u : 0x1874u; break;
        case 0x1874u:
            vm->cpu.ip = 0x1874u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1877u; break;
        case 0x1877u:
            vm->cpu.ip = 0x1877u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x187Cu; break;
        case 0x187Cu:
            vm->cpu.ip = 0x187Cu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0036u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1881u; break;
        case 0x1881u:
            vm->cpu.ip = 0x1881u;
            pc = pr_cc_e(&vm->cpu) ? 0x1894u : 0x1883u; break;
        case 0x1883u:
            vm->cpu.ip = 0x1883u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u)));
            pc = 0x1886u; break;
        case 0x1886u:
            vm->cpu.ip = 0x1886u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF0u)));
            pc = 0x1889u; break;
        case 0x1889u:
            vm->cpu.ip = 0x1889u;
            st = pr_vm_call_far(vm, 0x188Eu, 0x0085u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x188Eu:
            vm->cpu.ip = 0x188Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint8_t)(0x01u));
            pc = 0x1892u; break;
        case 0x1892u:
            vm->cpu.ip = 0x1892u;
            pc = 0x18AAu; break;
        case 0x1894u:
            vm->cpu.ip = 0x1894u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1897u; break;
        case 0x1897u:
            vm->cpu.ip = 0x1897u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D2u)));
            pc = 0x189Cu; break;
        case 0x189Cu:
            vm->cpu.ip = 0x189Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x18A1u; break;
        case 0x18A1u:
            vm->cpu.ip = 0x18A1u;
            st = pr_vm_call_far(vm, 0x18A6u, 0x0085u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18A6u:
            vm->cpu.ip = 0x18A6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint8_t)(0x01u));
            pc = 0x18AAu; break;
        case 0x18AAu:
            vm->cpu.ip = 0x18AAu;
            pc = 0x1900u; break;
        case 0x18ACu:
            vm->cpu.ip = 0x18ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x18AFu; break;
        case 0x18AFu:
            vm->cpu.ip = 0x18AFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0100u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x18B5u; break;
        case 0x18B5u:
            vm->cpu.ip = 0x18B5u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1900u : 0x18B7u; break;
        case 0x18B7u:
            vm->cpu.ip = 0x18B7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x18BBu; break;
        case 0x18BBu:
            vm->cpu.ip = 0x18BBu;
            pc = pr_cc_e(&vm->cpu) ? 0x1900u : 0x18BDu; break;
        case 0x18BDu:
            vm->cpu.ip = 0x18BDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x18C0u; break;
        case 0x18C0u:
            vm->cpu.ip = 0x18C0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x18C5u; break;
        case 0x18C5u:
            vm->cpu.ip = 0x18C5u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D2u))));
            pc = 0x18CAu; break;
        case 0x18CAu:
            vm->cpu.ip = 0x18CAu;
            pc = pr_cc_e(&vm->cpu) ? 0x18DEu : 0x18CCu; break;
        case 0x18CCu:
            vm->cpu.ip = 0x18CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x18CFu; break;
        case 0x18CFu:
            vm->cpu.ip = 0x18CFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D2u)));
            pc = 0x18D4u; break;
        case 0x18D4u:
            vm->cpu.ip = 0x18D4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00D0u)));
            pc = 0x18D9u; break;
        case 0x18D9u:
            vm->cpu.ip = 0x18D9u;
            st = pr_vm_call_far(vm, 0x18DEu, 0x0085u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18DEu:
            vm->cpu.ip = 0x18DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x18E1u; break;
        case 0x18E1u:
            vm->cpu.ip = 0x18E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x18E4u; break;
        case 0x18E4u:
            vm->cpu.ip = 0x18E4u;
            st = pr_vm_call_far(vm, 0x18E9u, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18E9u:
            vm->cpu.ip = 0x18E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x18ECu; break;
        case 0x18ECu:
            vm->cpu.ip = 0x18ECu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x18EFu; break;
        case 0x18EFu:
            vm->cpu.ip = 0x18EFu;
            pc = pr_cc_e(&vm->cpu) ? 0x18FCu : 0x18F1u; break;
        case 0x18F1u:
            vm->cpu.ip = 0x18F1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x18F4u; break;
        case 0x18F4u:
            vm->cpu.ip = 0x18F4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u)));
            pc = 0x18F7u; break;
        case 0x18F7u:
            vm->cpu.ip = 0x18F7u;
            st = pr_vm_call_far(vm, 0x18FCu, 0x0085u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x18FCu:
            vm->cpu.ip = 0x18FCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint8_t)(0x01u));
            pc = 0x1900u; break;
        case 0x1900u:
            vm->cpu.ip = 0x1900u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1903u; break;
        case 0x1903u:
            vm->cpu.ip = 0x1903u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1906u; break;
        case 0x1906u:
            vm->cpu.ip = 0x1906u;
            st = pr_vm_call_far(vm, 0x190Bu, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x190Bu:
            vm->cpu.ip = 0x190Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFE3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x190Fu; break;
        case 0x190Fu:
            vm->cpu.ip = 0x190Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x191Cu : 0x1911u; break;
        case 0x1911u:
            vm->cpu.ip = 0x1911u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1914u; break;
        case 0x1914u:
            vm->cpu.ip = 0x1914u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1917u; break;
        case 0x1917u:
            vm->cpu.ip = 0x1917u;
            st = pr_vm_call_far(vm, 0x191Cu, 0x00BAu, 0x09E3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x191Cu:
            vm->cpu.ip = 0x191Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x191Eu; break;
        case 0x191Eu:
            vm->cpu.ip = 0x191Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x191Fu; break;
        case 0x191Fu:
            vm->cpu.ip = 0x191Fu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0031_13ca(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0031u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0031_13ca(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
