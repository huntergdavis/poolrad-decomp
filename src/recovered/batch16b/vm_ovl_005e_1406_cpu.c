#include "poolrad/batch16b_vm.h"

/* OVL_005E_1406: canonical_seg=0x005E entry=0x1406 reachable_end=0x17F6 (1008 code B, 1008 bound B) */
pr_vm_status pr_vm_body_ovl_005e_1406(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1406u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1406u:
            vm->cpu.ip = 0x1406u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1407u; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1409u; break;
        case 0x1409u:
            vm->cpu.ip = 0x1409u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0018u));
            pc = 0x140Cu; break;
        case 0x140Cu:
            vm->cpu.ip = 0x140Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x140Fu; break;
        case 0x140Fu:
            vm->cpu.ip = 0x140Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1412u; break;
        case 0x1412u:
            vm->cpu.ip = 0x1412u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1415u; break;
        case 0x1415u:
            vm->cpu.ip = 0x1415u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x1419u; break;
        case 0x1419u:
            vm->cpu.ip = 0x1419u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6823u), (uint8_t)(0x00u));
            pc = 0x141Eu; break;
        case 0x141Eu:
            vm->cpu.ip = 0x141Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6824u), (uint8_t)(0x00u));
            pc = 0x1423u; break;
        case 0x1423u:
            vm->cpu.ip = 0x1423u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6E2Du), (uint8_t)(0x00u));
            pc = 0x1428u; break;
        case 0x1428u:
            vm->cpu.ip = 0x1428u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6E2Eu), (uint8_t)(0x00u));
            pc = 0x142Du; break;
        case 0x142Du:
            vm->cpu.ip = 0x142Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x00u));
            pc = 0x1431u; break;
        case 0x1431u:
            vm->cpu.ip = 0x1431u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(0x00u));
            pc = 0x1435u; break;
        case 0x1435u:
            vm->cpu.ip = 0x1435u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6818u), (uint8_t)(0x00u));
            pc = 0x143Au; break;
        case 0x143Au:
            vm->cpu.ip = 0x143Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x143Du; break;
        case 0x143Du:
            vm->cpu.ip = 0x143Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1442u; break;
        case 0x1442u:
            vm->cpu.ip = 0x1442u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u), (uint8_t)(0x01u));
            pc = 0x1447u; break;
        case 0x1447u:
            vm->cpu.ip = 0x1447u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x144Au; break;
        case 0x144Au:
            vm->cpu.ip = 0x144Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x144Du; break;
        case 0x144Du:
            vm->cpu.ip = 0x144Du;
            st = pr_vm_call_far(vm, 0x1452u, 0x00BAu, 0x0B73u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1452u:
            vm->cpu.ip = 0x1452u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1454u; break;
        case 0x1454u:
            vm->cpu.ip = 0x1454u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1459u : 0x1456u; break;
        case 0x1456u:
            vm->cpu.ip = 0x1456u;
            pc = 0x14FEu; break;
        case 0x1459u:
            vm->cpu.ip = 0x1459u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2622u)));
            pc = 0x145Du; break;
        case 0x145Du:
            vm->cpu.ip = 0x145Du;
            st = pr_vm_call_far(vm, 0x1462u, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1462u:
            vm->cpu.ip = 0x1462u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1465u; break;
        case 0x1465u:
            vm->cpu.ip = 0x1465u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x146Au; break;
        case 0x146Au:
            vm->cpu.ip = 0x146Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u))));
            pc = 0x146Eu; break;
        case 0x146Eu:
            vm->cpu.ip = 0x146Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1470u; break;
        case 0x1470u:
            vm->cpu.ip = 0x1470u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1473u; break;
        case 0x1473u:
            vm->cpu.ip = 0x1473u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1475u; break;
        case 0x1475u:
            vm->cpu.ip = 0x1475u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0112u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x147Bu; break;
        case 0x147Bu:
            vm->cpu.ip = 0x147Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x148Bu : 0x147Du; break;
        case 0x147Du:
            vm->cpu.ip = 0x147Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1480u; break;
        case 0x1480u:
            vm->cpu.ip = 0x1480u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1485u; break;
        case 0x1485u:
            vm->cpu.ip = 0x1485u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0004u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1489u; break;
        case 0x1489u:
            vm->cpu.ip = 0x1489u;
            pc = 0x1462u; break;
        case 0x148Bu:
            vm->cpu.ip = 0x148Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x148Eu; break;
        case 0x148Eu:
            vm->cpu.ip = 0x148Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1493u; break;
        case 0x1493u:
            vm->cpu.ip = 0x1493u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u))));
            pc = 0x1497u; break;
        case 0x1497u:
            vm->cpu.ip = 0x1497u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1499u; break;
        case 0x1499u:
            vm->cpu.ip = 0x1499u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x149Bu; break;
        case 0x149Bu:
            vm->cpu.ip = 0x149Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6E2Cu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x149Fu; break;
        case 0x149Fu:
            vm->cpu.ip = 0x149Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x14A2u; break;
        case 0x14A2u:
            vm->cpu.ip = 0x14A2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x14A5u; break;
        case 0x14A5u:
            vm->cpu.ip = 0x14A5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x14A8u; break;
        case 0x14A8u:
            vm->cpu.ip = 0x14A8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x14ABu; break;
        case 0x14ABu:
            vm->cpu.ip = 0x14ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x14ADu; break;
        case 0x14ADu:
            vm->cpu.ip = 0x14ADu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14AEu; break;
        case 0x14AEu:
            vm->cpu.ip = 0x14AEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x14B1u; break;
        case 0x14B1u:
            vm->cpu.ip = 0x14B1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x14B6u; break;
        case 0x14B6u:
            vm->cpu.ip = 0x14B6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14B8u; break;
        case 0x14B8u:
            vm->cpu.ip = 0x14B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0005u));
            pc = 0x14BBu; break;
        case 0x14BBu:
            vm->cpu.ip = 0x14BBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14BCu; break;
        case 0x14BCu:
            vm->cpu.ip = 0x14BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x14BEu; break;
        case 0x14BEu:
            vm->cpu.ip = 0x14BEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14BFu; break;
        case 0x14BFu:
            vm->cpu.ip = 0x14BFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x14C1u; break;
        case 0x14C1u:
            vm->cpu.ip = 0x14C1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x14C2u; break;
        case 0x14C2u:
            vm->cpu.ip = 0x14C2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x14C3u; break;
        case 0x14C3u:
            vm->cpu.ip = 0x14C3u;
            st = pr_vm_call_near(vm, 0x14C6u, 0x02F9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14C6u:
            vm->cpu.ip = 0x14C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x14C9u; break;
        case 0x14C9u:
            vm->cpu.ip = 0x14C9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x14CCu; break;
        case 0x14CCu:
            vm->cpu.ip = 0x14CCu;
            st = pr_vm_call_far(vm, 0x14D1u, 0x00B0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14D1u:
            vm->cpu.ip = 0x14D1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(0x01u));
            pc = 0x14D5u; break;
        case 0x14D5u:
            vm->cpu.ip = 0x14D5u;
            pc = 0x14DAu; break;
        case 0x14D7u:
            vm->cpu.ip = 0x14D7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x14DAu; break;
        case 0x14DAu:
            vm->cpu.ip = 0x14DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x14DDu; break;
        case 0x14DDu:
            vm->cpu.ip = 0x14DDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14DFu; break;
        case 0x14DFu:
            vm->cpu.ip = 0x14DFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x14E2u; break;
        case 0x14E2u:
            vm->cpu.ip = 0x14E2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x14E4u; break;
        case 0x14E4u:
            vm->cpu.ip = 0x14E4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0112u), (uint8_t)(0x00u));
            pc = 0x14EAu; break;
        case 0x14EAu:
            vm->cpu.ip = 0x14EAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x14EEu; break;
        case 0x14EEu:
            vm->cpu.ip = 0x14EEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x14D7u : 0x14F0u; break;
        case 0x14F0u:
            vm->cpu.ip = 0x14F0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x01u));
            pc = 0x14F4u; break;
        case 0x14F4u:
            vm->cpu.ip = 0x14F4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x14F7u; break;
        case 0x14F7u:
            vm->cpu.ip = 0x14F7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x14FBu; break;
        case 0x14FBu:
            vm->cpu.ip = 0x14FBu;
            pc = 0x17D6u; break;
        case 0x14FEu:
            vm->cpu.ip = 0x14FEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1501u; break;
        case 0x1501u:
            vm->cpu.ip = 0x1501u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x1506u; break;
        case 0x1506u:
            vm->cpu.ip = 0x1506u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x150Bu; break;
        case 0x150Bu:
            vm->cpu.ip = 0x150Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x1583u : 0x150Du; break;
        case 0x150Du:
            vm->cpu.ip = 0x150Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1510u; break;
        case 0x1510u:
            vm->cpu.ip = 0x1510u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x006Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x1515u; break;
        case 0x1515u:
            vm->cpu.ip = 0x1515u;
            pc = pr_cc_a(&vm->cpu) ? 0x1524u : 0x1517u; break;
        case 0x1517u:
            vm->cpu.ip = 0x1517u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x151Au; break;
        case 0x151Au:
            vm->cpu.ip = 0x151Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x006Cu))));
            pc = 0x151Eu; break;
        case 0x151Eu:
            vm->cpu.ip = 0x151Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x07u)));
            pc = 0x1520u; break;
        case 0x1520u:
            vm->cpu.ip = 0x1520u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x1522u; break;
        case 0x1522u:
            vm->cpu.ip = 0x1522u;
            pc = pr_cc_be(&vm->cpu) ? 0x1583u : 0x1524u; break;
        case 0x1524u:
            vm->cpu.ip = 0x1524u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1527u; break;
        case 0x1527u:
            vm->cpu.ip = 0x1527u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x152Cu; break;
        case 0x152Cu:
            vm->cpu.ip = 0x152Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x1530u; break;
        case 0x1530u:
            vm->cpu.ip = 0x1530u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1532u; break;
        case 0x1532u:
            vm->cpu.ip = 0x1532u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x1534u; break;
        case 0x1534u:
            vm->cpu.ip = 0x1534u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1536u; break;
        case 0x1536u:
            vm->cpu.ip = 0x1536u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x1538u; break;
        case 0x1538u:
            vm->cpu.ip = 0x1538u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, 0x5582u));
            pc = 0x153Cu; break;
        case 0x153Cu:
            vm->cpu.ip = 0x153Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x153Du; break;
        case 0x153Du:
            vm->cpu.ip = 0x153Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x153Eu; break;
        case 0x153Eu:
            vm->cpu.ip = 0x153Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF0u));
            pc = 0x1541u; break;
        case 0x1541u:
            vm->cpu.ip = 0x1541u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1542u; break;
        case 0x1542u:
            vm->cpu.ip = 0x1542u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1543u; break;
        case 0x1543u:
            vm->cpu.ip = 0x1543u;
            vm->cpu.ax = (uint16_t)(0x0010u);
            pc = 0x1546u; break;
        case 0x1546u:
            vm->cpu.ip = 0x1546u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1547u; break;
        case 0x1547u:
            vm->cpu.ip = 0x1547u;
            st = pr_vm_call_far(vm, 0x154Cu, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x154Cu:
            vm->cpu.ip = 0x154Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x154Fu; break;
        case 0x154Fu:
            vm->cpu.ip = 0x154Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1552u; break;
        case 0x1552u:
            vm->cpu.ip = 0x1552u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0115u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1557u; break;
        case 0x1557u:
            vm->cpu.ip = 0x1557u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x155Au; break;
        case 0x155Au:
            vm->cpu.ip = 0x155Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x155Du; break;
        case 0x155Du:
            vm->cpu.ip = 0x155Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0117u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1562u; break;
        case 0x1562u:
            vm->cpu.ip = 0x1562u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x1565u; break;
        case 0x1565u:
            vm->cpu.ip = 0x1565u;
            pr_vm_cbw(vm);
            pc = 0x1566u; break;
        case 0x1566u:
            vm->cpu.ip = 0x1566u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1568u; break;
        case 0x1568u:
            vm->cpu.ip = 0x1568u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x156Bu; break;
        case 0x156Bu:
            vm->cpu.ip = 0x156Bu;
            pr_vm_cbw(vm);
            pc = 0x156Cu; break;
        case 0x156Cu:
            vm->cpu.ip = 0x156Cu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x156Eu; break;
        case 0x156Eu:
            vm->cpu.ip = 0x156Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1571u; break;
        case 0x1571u:
            vm->cpu.ip = 0x1571u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0119u))));
            pc = 0x1576u; break;
        case 0x1576u:
            vm->cpu.ip = 0x1576u;
            pr_vm_cbw(vm);
            pc = 0x1577u; break;
        case 0x1577u:
            vm->cpu.ip = 0x1577u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1579u; break;
        case 0x1579u:
            vm->cpu.ip = 0x1579u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x157Bu; break;
        case 0x157Bu:
            vm->cpu.ip = 0x157Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x157Eu; break;
        case 0x157Eu:
            vm->cpu.ip = 0x157Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0119u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1583u; break;
        case 0x1583u:
            vm->cpu.ip = 0x1583u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1586u; break;
        case 0x1586u:
            vm->cpu.ip = 0x1586u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1589u; break;
        case 0x1589u:
            vm->cpu.ip = 0x1589u;
            st = pr_vm_call_far(vm, 0x158Eu, 0x00BAu, 0x0BB8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x158Eu:
            vm->cpu.ip = 0x158Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Bu));
            pc = 0x1590u; break;
        case 0x1590u:
            vm->cpu.ip = 0x1590u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1591u; break;
        case 0x1591u:
            vm->cpu.ip = 0x1591u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1594u; break;
        case 0x1594u:
            vm->cpu.ip = 0x1594u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1597u; break;
        case 0x1597u:
            vm->cpu.ip = 0x1597u;
            st = pr_vm_call_far(vm, 0x159Cu, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x159Cu:
            vm->cpu.ip = 0x159Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(0x00u));
            pc = 0x15A0u; break;
        case 0x15A0u:
            vm->cpu.ip = 0x15A0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x15A3u; break;
        case 0x15A3u:
            vm->cpu.ip = 0x15A3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x15A6u; break;
        case 0x15A6u:
            vm->cpu.ip = 0x15A6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x15A9u; break;
        case 0x15A9u:
            vm->cpu.ip = 0x15A9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x15ACu; break;
        case 0x15ACu:
            vm->cpu.ip = 0x15ACu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x15ADu; break;
        case 0x15ADu:
            vm->cpu.ip = 0x15ADu;
            st = pr_vm_call_near(vm, 0x15B0u, 0x2574u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15B0u:
            vm->cpu.ip = 0x15B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x15B2u; break;
        case 0x15B2u:
            vm->cpu.ip = 0x15B2u;
            pc = pr_cc_e(&vm->cpu) ? 0x15C5u : 0x15B4u; break;
        case 0x15B4u:
            vm->cpu.ip = 0x15B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x15B7u; break;
        case 0x15B7u:
            vm->cpu.ip = 0x15B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0112u))));
            pc = 0x15BCu; break;
        case 0x15BCu:
            vm->cpu.ip = 0x15BCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x15BEu; break;
        case 0x15BEu:
            vm->cpu.ip = 0x15BEu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x15BFu; break;
        case 0x15BFu:
            vm->cpu.ip = 0x15BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x15C0u; break;
        case 0x15C0u:
            vm->cpu.ip = 0x15C0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x15C3u; break;
        case 0x15C3u:
            vm->cpu.ip = 0x15C3u;
            pc = 0x1620u; break;
        case 0x15C5u:
            vm->cpu.ip = 0x15C5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x15C8u; break;
        case 0x15C8u:
            vm->cpu.ip = 0x15C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x15CDu; break;
        case 0x15CDu:
            vm->cpu.ip = 0x15CDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x000Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x15D2u; break;
        case 0x15D2u:
            vm->cpu.ip = 0x15D2u;
            pc = pr_cc_be(&vm->cpu) ? 0x1605u : 0x15D4u; break;
        case 0x15D4u:
            vm->cpu.ip = 0x15D4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x15D7u; break;
        case 0x15D7u:
            vm->cpu.ip = 0x15D7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x15DAu; break;
        case 0x15DAu:
            vm->cpu.ip = 0x15DAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x15DDu; break;
        case 0x15DDu:
            vm->cpu.ip = 0x15DDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x15E0u; break;
        case 0x15E0u:
            vm->cpu.ip = 0x15E0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x15E1u; break;
        case 0x15E1u:
            vm->cpu.ip = 0x15E1u;
            st = pr_vm_call_near(vm, 0x15E4u, 0x263Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x15E4u:
            vm->cpu.ip = 0x15E4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x15E7u; break;
        case 0x15E7u:
            vm->cpu.ip = 0x15E7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x15ECu; break;
        case 0x15ECu:
            vm->cpu.ip = 0x15ECu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0009u)));
            pc = 0x15F0u; break;
        case 0x15F0u:
            vm->cpu.ip = 0x15F0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1605u : 0x15F2u; break;
        case 0x15F2u:
            vm->cpu.ip = 0x15F2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x15F5u; break;
        case 0x15F5u:
            vm->cpu.ip = 0x15F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x15FAu; break;
        case 0x15FAu:
            vm->cpu.ip = 0x15FAu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0012u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x15FFu; break;
        case 0x15FFu:
            vm->cpu.ip = 0x15FFu;
            pc = pr_cc_be(&vm->cpu) ? 0x1605u : 0x1601u; break;
        case 0x1601u:
            vm->cpu.ip = 0x1601u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEDu), (uint8_t)(0x01u));
            pc = 0x1605u; break;
        case 0x1605u:
            vm->cpu.ip = 0x1605u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1609u; break;
        case 0x1609u:
            vm->cpu.ip = 0x1609u;
            pc = pr_cc_e(&vm->cpu) ? 0x160Fu : 0x160Bu; break;
        case 0x160Bu:
            vm->cpu.ip = 0x160Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u), (uint8_t)(0x01u));
            pc = 0x160Fu; break;
        case 0x160Fu:
            vm->cpu.ip = 0x160Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE8u))));
            pc = 0x1612u; break;
        case 0x1612u:
            vm->cpu.ip = 0x1612u;
            pr_vm_cbw(vm);
            pc = 0x1613u; break;
        case 0x1613u:
            vm->cpu.ip = 0x1613u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1616u; break;
        case 0x1616u:
            vm->cpu.ip = 0x1616u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1618u; break;
        case 0x1618u:
            vm->cpu.ip = 0x1618u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u))));
            pc = 0x161Du; break;
        case 0x161Du:
            vm->cpu.ip = 0x161Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1620u; break;
        case 0x1620u:
            vm->cpu.ip = 0x1620u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x1623u; break;
        case 0x1623u:
            vm->cpu.ip = 0x1623u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1626u; break;
        case 0x1626u:
            vm->cpu.ip = 0x1626u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1629u; break;
        case 0x1629u:
            vm->cpu.ip = 0x1629u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x162Cu; break;
        case 0x162Cu:
            vm->cpu.ip = 0x162Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFECu));
            pc = 0x162Fu; break;
        case 0x162Fu:
            vm->cpu.ip = 0x162Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1630u; break;
        case 0x1630u:
            vm->cpu.ip = 0x1630u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1631u; break;
        case 0x1631u:
            vm->cpu.ip = 0x1631u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1632u; break;
        case 0x1632u:
            vm->cpu.ip = 0x1632u;
            st = pr_vm_call_near(vm, 0x1635u, 0x1B1Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1635u:
            vm->cpu.ip = 0x1635u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x00u));
            pc = 0x1639u; break;
        case 0x1639u:
            vm->cpu.ip = 0x1639u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x163Du; break;
        case 0x163Du:
            vm->cpu.ip = 0x163Du;
            pc = pr_cc_e(&vm->cpu) ? 0x1643u : 0x163Fu; break;
        case 0x163Fu:
            vm->cpu.ip = 0x163Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x01u));
            pc = 0x1643u; break;
        case 0x1643u:
            vm->cpu.ip = 0x1643u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x1646u; break;
        case 0x1646u:
            vm->cpu.ip = 0x1646u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1649u; break;
        case 0x1649u:
            vm->cpu.ip = 0x1649u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x164Cu; break;
        case 0x164Cu:
            vm->cpu.ip = 0x164Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x164Fu; break;
        case 0x164Fu:
            vm->cpu.ip = 0x164Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1650u; break;
        case 0x1650u:
            vm->cpu.ip = 0x1650u;
            st = pr_vm_call_near(vm, 0x1653u, 0x2574u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1653u:
            vm->cpu.ip = 0x1653u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1655u; break;
        case 0x1655u:
            vm->cpu.ip = 0x1655u;
            pc = pr_cc_e(&vm->cpu) ? 0x165Bu : 0x1657u; break;
        case 0x1657u:
            vm->cpu.ip = 0x1657u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u), (uint8_t)(0x02u));
            pc = 0x165Bu; break;
        case 0x165Bu:
            vm->cpu.ip = 0x165Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x165Eu; break;
        case 0x165Eu:
            vm->cpu.ip = 0x165Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1663u; break;
        case 0x1663u:
            vm->cpu.ip = 0x1663u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u))));
            pc = 0x1667u; break;
        case 0x1667u:
            vm->cpu.ip = 0x1667u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x166Au; break;
        case 0x166Au:
            vm->cpu.ip = 0x166Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEAu))));
            pc = 0x166Du; break;
        case 0x166Du:
            vm->cpu.ip = 0x166Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x166Fu; break;
        case 0x166Fu:
            vm->cpu.ip = 0x166Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x1674u : 0x1671u; break;
        case 0x1671u:
            vm->cpu.ip = 0x1671u;
            pc = 0x176Eu; break;
        case 0x1674u:
            vm->cpu.ip = 0x1674u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1677u; break;
        case 0x1677u:
            vm->cpu.ip = 0x1677u;
            pc = 0x167Cu; break;
        case 0x1679u:
            vm->cpu.ip = 0x1679u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x167Cu; break;
        case 0x167Cu:
            vm->cpu.ip = 0x167Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x167Fu; break;
        case 0x167Fu:
            vm->cpu.ip = 0x167Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1681u; break;
        case 0x1681u:
            vm->cpu.ip = 0x1681u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1684u; break;
        case 0x1684u:
            vm->cpu.ip = 0x1684u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x1686u; break;
        case 0x1686u:
            vm->cpu.ip = 0x1686u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0112u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x168Cu; break;
        case 0x168Cu:
            vm->cpu.ip = 0x168Cu;
            pc = pr_cc_a(&vm->cpu) ? 0x1691u : 0x168Eu; break;
        case 0x168Eu:
            vm->cpu.ip = 0x168Eu;
            pc = 0x1765u; break;
        case 0x1691u:
            vm->cpu.ip = 0x1691u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1695u; break;
        case 0x1695u:
            vm->cpu.ip = 0x1695u;
            pc = pr_cc_e(&vm->cpu) ? 0x169Au : 0x1697u; break;
        case 0x1697u:
            vm->cpu.ip = 0x1697u;
            pc = 0x1765u; break;
        case 0x169Au:
            vm->cpu.ip = 0x169Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x169Du; break;
        case 0x169Du:
            vm->cpu.ip = 0x169Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x169Fu; break;
        case 0x169Fu:
            vm->cpu.ip = 0x169Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x16A2u; break;
        case 0x16A2u:
            vm->cpu.ip = 0x16A2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x16A4u; break;
        case 0x16A4u:
            vm->cpu.ip = 0x16A4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0112u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x16A9u; break;
        case 0x16A9u:
            vm->cpu.ip = 0x16A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x16ACu; break;
        case 0x16ACu:
            vm->cpu.ip = 0x16ACu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x16AFu; break;
        case 0x16AFu:
            vm->cpu.ip = 0x16AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x16B4u; break;
        case 0x16B4u:
            vm->cpu.ip = 0x16B4u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x16B8u; break;
        case 0x16B8u:
            vm->cpu.ip = 0x16B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x16BBu; break;
        case 0x16BBu:
            vm->cpu.ip = 0x16BBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x16BDu; break;
        case 0x16BDu:
            vm->cpu.ip = 0x16BDu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x16BFu; break;
        case 0x16BFu:
            vm->cpu.ip = 0x16BFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6E2Cu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x16C3u; break;
        case 0x16C3u:
            vm->cpu.ip = 0x16C3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x16C6u; break;
        case 0x16C6u:
            vm->cpu.ip = 0x16C6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x16C9u; break;
        case 0x16C9u:
            vm->cpu.ip = 0x16C9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x16CCu; break;
        case 0x16CCu:
            vm->cpu.ip = 0x16CCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x16CFu; break;
        case 0x16CFu:
            vm->cpu.ip = 0x16CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFECu))));
            pc = 0x16D2u; break;
        case 0x16D2u:
            vm->cpu.ip = 0x16D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x16D3u; break;
        case 0x16D3u:
            vm->cpu.ip = 0x16D3u;
            st = pr_vm_call_far(vm, 0x16D8u, 0x00B0u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16D8u:
            vm->cpu.ip = 0x16D8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x16DAu; break;
        case 0x16DAu:
            vm->cpu.ip = 0x16DAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x16EBu : 0x16DCu; break;
        case 0x16DCu:
            vm->cpu.ip = 0x16DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x16DFu; break;
        case 0x16DFu:
            vm->cpu.ip = 0x16DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x16E2u; break;
        case 0x16E2u:
            vm->cpu.ip = 0x16E2u;
            st = pr_vm_call_far(vm, 0x16E7u, 0x00BAu, 0x0B73u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16E7u:
            vm->cpu.ip = 0x16E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x16E9u; break;
        case 0x16E9u:
            vm->cpu.ip = 0x16E9u;
            pc = pr_cc_e(&vm->cpu) ? 0x1762u : 0x16EBu; break;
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
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x16F2u; break;
        case 0x16F2u:
            vm->cpu.ip = 0x16F2u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x6822u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x16F6u; break;
        case 0x16F6u:
            vm->cpu.ip = 0x16F6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2622u)));
            pc = 0x16FAu; break;
        case 0x16FAu:
            vm->cpu.ip = 0x16FAu;
            st = pr_vm_call_far(vm, 0x16FFu, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x16FFu:
            vm->cpu.ip = 0x16FFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(0x01u));
            pc = 0x1703u; break;
        case 0x1703u:
            vm->cpu.ip = 0x1703u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x1706u; break;
        case 0x1706u:
            vm->cpu.ip = 0x1706u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1709u; break;
        case 0x1709u:
            vm->cpu.ip = 0x1709u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x170Cu; break;
        case 0x170Cu:
            vm->cpu.ip = 0x170Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x170Fu; break;
        case 0x170Fu:
            vm->cpu.ip = 0x170Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x1712u; break;
        case 0x1712u:
            vm->cpu.ip = 0x1712u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1713u; break;
        case 0x1713u:
            vm->cpu.ip = 0x1713u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1714u; break;
        case 0x1714u:
            vm->cpu.ip = 0x1714u;
            st = pr_vm_call_near(vm, 0x1717u, 0x0191u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1717u:
            vm->cpu.ip = 0x1717u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x171Au; break;
        case 0x171Au:
            vm->cpu.ip = 0x171Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x171Du; break;
        case 0x171Du:
            vm->cpu.ip = 0x171Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1720u; break;
        case 0x1720u:
            vm->cpu.ip = 0x1720u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1723u; break;
        case 0x1723u:
            vm->cpu.ip = 0x1723u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x1726u; break;
        case 0x1726u:
            vm->cpu.ip = 0x1726u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1727u; break;
        case 0x1727u:
            vm->cpu.ip = 0x1727u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6818u))));
            pc = 0x172Au; break;
        case 0x172Au:
            vm->cpu.ip = 0x172Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x172Bu; break;
        case 0x172Bu:
            vm->cpu.ip = 0x172Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6818u))));
            pc = 0x172Eu; break;
        case 0x172Eu:
            vm->cpu.ip = 0x172Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x172Fu; break;
        case 0x172Fu:
            vm->cpu.ip = 0x172Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1731u; break;
        case 0x1731u:
            vm->cpu.ip = 0x1731u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1732u; break;
        case 0x1732u:
            vm->cpu.ip = 0x1732u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1733u; break;
        case 0x1733u:
            vm->cpu.ip = 0x1733u;
            st = pr_vm_call_near(vm, 0x1736u, 0x02F9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1736u:
            vm->cpu.ip = 0x1736u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1739u; break;
        case 0x1739u:
            vm->cpu.ip = 0x1739u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x173Fu; break;
        case 0x173Fu:
            vm->cpu.ip = 0x173Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x1753u : 0x1741u; break;
        case 0x1741u:
            vm->cpu.ip = 0x1741u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x1744u; break;
        case 0x1744u:
            vm->cpu.ip = 0x1744u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1746u; break;
        case 0x1746u:
            vm->cpu.ip = 0x1746u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1747u; break;
        case 0x1747u:
            vm->cpu.ip = 0x1747u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1748u; break;
        case 0x1748u:
            vm->cpu.ip = 0x1748u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x174Bu; break;
        case 0x174Bu:
            vm->cpu.ip = 0x174Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x174Eu; break;
        case 0x174Eu:
            vm->cpu.ip = 0x174Eu;
            st = pr_vm_call_far(vm, 0x1753u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1753u:
            vm->cpu.ip = 0x1753u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1756u; break;
        case 0x1756u:
            vm->cpu.ip = 0x1756u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x175Cu; break;
        case 0x175Cu:
            vm->cpu.ip = 0x175Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1762u : 0x175Eu; break;
        case 0x175Eu:
            vm->cpu.ip = 0x175Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEEu), (uint8_t)(0x01u));
            pc = 0x1762u; break;
        case 0x1762u:
            vm->cpu.ip = 0x1762u;
            pc = 0x167Cu; break;
        case 0x1765u:
            vm->cpu.ip = 0x1765u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x1769u; break;
        case 0x1769u:
            vm->cpu.ip = 0x1769u;
            pc = pr_cc_e(&vm->cpu) ? 0x176Eu : 0x176Bu; break;
        case 0x176Bu:
            vm->cpu.ip = 0x176Bu;
            pc = 0x1679u; break;
        case 0x176Eu:
            vm->cpu.ip = 0x176Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1772u; break;
        case 0x1772u:
            vm->cpu.ip = 0x1772u;
            pc = pr_cc_ne(&vm->cpu) ? 0x179Au : 0x1774u; break;
        case 0x1774u:
            vm->cpu.ip = 0x1774u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x2626u)));
            pc = 0x1778u; break;
        case 0x1778u:
            vm->cpu.ip = 0x1778u;
            st = pr_vm_call_far(vm, 0x177Du, 0x08AEu, 0x00DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x177Du:
            vm->cpu.ip = 0x177Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x1780u; break;
        case 0x1780u:
            vm->cpu.ip = 0x1780u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1783u; break;
        case 0x1783u:
            vm->cpu.ip = 0x1783u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x1786u; break;
        case 0x1786u:
            vm->cpu.ip = 0x1786u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1789u; break;
        case 0x1789u:
            vm->cpu.ip = 0x1789u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE9u))));
            pc = 0x178Cu; break;
        case 0x178Cu:
            vm->cpu.ip = 0x178Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x178Du; break;
        case 0x178Du:
            vm->cpu.ip = 0x178Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x178Fu; break;
        case 0x178Fu:
            vm->cpu.ip = 0x178Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1790u; break;
        case 0x1790u:
            vm->cpu.ip = 0x1790u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1792u; break;
        case 0x1792u:
            vm->cpu.ip = 0x1792u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1793u; break;
        case 0x1793u:
            vm->cpu.ip = 0x1793u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1795u; break;
        case 0x1795u:
            vm->cpu.ip = 0x1795u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1796u; break;
        case 0x1796u:
            vm->cpu.ip = 0x1796u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1797u; break;
        case 0x1797u:
            vm->cpu.ip = 0x1797u;
            st = pr_vm_call_near(vm, 0x179Au, 0x02F9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x179Au:
            vm->cpu.ip = 0x179Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x179Du; break;
        case 0x179Du:
            vm->cpu.ip = 0x179Du;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x17A1u; break;
        case 0x17A1u:
            vm->cpu.ip = 0x17A1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu), (uint8_t)(0x01u));
            pc = 0x17A5u; break;
        case 0x17A5u:
            vm->cpu.ip = 0x17A5u;
            pc = 0x17AAu; break;
        case 0x17A7u:
            vm->cpu.ip = 0x17A7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x17AAu; break;
        case 0x17AAu:
            vm->cpu.ip = 0x17AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEBu))));
            pc = 0x17ADu; break;
        case 0x17ADu:
            vm->cpu.ip = 0x17ADu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x17AFu; break;
        case 0x17AFu:
            vm->cpu.ip = 0x17AFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x17B2u; break;
        case 0x17B2u:
            vm->cpu.ip = 0x17B2u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x17B4u; break;
        case 0x17B4u:
            vm->cpu.ip = 0x17B4u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0112u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17BAu; break;
        case 0x17BAu:
            vm->cpu.ip = 0x17BAu;
            pc = pr_cc_be(&vm->cpu) ? 0x17C3u : 0x17BCu; break;
        case 0x17BCu:
            vm->cpu.ip = 0x17BCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17BFu; break;
        case 0x17BFu:
            vm->cpu.ip = 0x17BFu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x17C3u; break;
        case 0x17C3u:
            vm->cpu.ip = 0x17C3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFEBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x02u); }
            pc = 0x17C7u; break;
        case 0x17C7u:
            vm->cpu.ip = 0x17C7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x17A7u : 0x17C9u; break;
        case 0x17C9u:
            vm->cpu.ip = 0x17C9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x17CCu; break;
        case 0x17CCu:
            vm->cpu.ip = 0x17CCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x17D1u; break;
        case 0x17D1u:
            vm->cpu.ip = 0x17D1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u), (uint8_t)(0x00u));
            pc = 0x17D6u; break;
        case 0x17D6u:
            vm->cpu.ip = 0x17D6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17D9u; break;
        case 0x17D9u:
            vm->cpu.ip = 0x17D9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x17DDu; break;
        case 0x17DDu:
            vm->cpu.ip = 0x17DDu;
            pc = pr_cc_e(&vm->cpu) ? 0x17F0u : 0x17DFu; break;
        case 0x17DFu:
            vm->cpu.ip = 0x17DFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u)));
            pc = 0x17E2u; break;
        case 0x17E2u:
            vm->cpu.ip = 0x17E2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x17E5u; break;
        case 0x17E5u:
            vm->cpu.ip = 0x17E5u;
            st = pr_vm_call_far(vm, 0x17EAu, 0x00BAu, 0x2637u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17EAu:
            vm->cpu.ip = 0x17EAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x17EDu; break;
        case 0x17EDu:
            vm->cpu.ip = 0x17EDu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x17F0u; break;
        case 0x17F0u:
            vm->cpu.ip = 0x17F0u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x17F2u; break;
        case 0x17F2u:
            vm->cpu.ip = 0x17F2u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x17F3u; break;
        case 0x17F3u:
            vm->cpu.ip = 0x17F3u;
            pr_vm_retf(vm, 0x000Eu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_1406(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_1406(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
