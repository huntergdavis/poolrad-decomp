#include "poolrad/batch16b_vm.h"

/* OVL_006A_13F1: canonical_seg=0x006A entry=0x13F1 reachable_end=0x14A9 (184 code B, 184 bound B) */
pr_vm_status pr_vm_body_ovl_006a_13f1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x13F1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x13F1u:
            vm->cpu.ip = 0x13F1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x13F2u; break;
        case 0x13F2u:
            vm->cpu.ip = 0x13F2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x13F4u; break;
        case 0x13F4u:
            vm->cpu.ip = 0x13F4u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x13F7u; break;
        case 0x13F7u:
            vm->cpu.ip = 0x13F7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x20u));
            pc = 0x13FBu; break;
        case 0x13FBu:
            vm->cpu.ip = 0x13FBu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x13FEu; break;
        case 0x13FEu:
            vm->cpu.ip = 0x13FEu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1402u; break;
        case 0x1402u:
            vm->cpu.ip = 0x1402u;
            pc = pr_cc_e(&vm->cpu) ? 0x1407u : 0x1404u; break;
        case 0x1404u:
            vm->cpu.ip = 0x1404u;
            pc = 0x14A3u; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x140Au; break;
        case 0x140Au:
            vm->cpu.ip = 0x140Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x140Bu; break;
        case 0x140Bu:
            vm->cpu.ip = 0x140Bu;
            vm->cpu.di = (uint16_t)(0x13D1u);
            pc = 0x140Eu; break;
        case 0x140Eu:
            vm->cpu.ip = 0x140Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x140Fu; break;
        case 0x140Fu:
            vm->cpu.ip = 0x140Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1410u; break;
        case 0x1410u:
            vm->cpu.ip = 0x1410u;
            st = pr_vm_call_far(vm, 0x1415u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1415u:
            vm->cpu.ip = 0x1415u;
            pc = pr_cc_e(&vm->cpu) ? 0x141Au : 0x1417u; break;
        case 0x1417u:
            vm->cpu.ip = 0x1417u;
            pc = 0x14A3u; break;
        case 0x141Au:
            vm->cpu.ip = 0x141Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x141Du; break;
        case 0x141Du:
            vm->cpu.ip = 0x141Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x141Eu; break;
        case 0x141Eu:
            vm->cpu.ip = 0x141Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x141Fu; break;
        case 0x141Fu:
            vm->cpu.ip = 0x141Fu;
            vm->cpu.di = (uint16_t)(0x13D2u);
            pc = 0x1422u; break;
        case 0x1422u:
            vm->cpu.ip = 0x1422u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1423u; break;
        case 0x1423u:
            vm->cpu.ip = 0x1423u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1424u; break;
        case 0x1424u:
            vm->cpu.ip = 0x1424u;
            st = pr_vm_call_far(vm, 0x1429u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1429u:
            vm->cpu.ip = 0x1429u;
            vm->cpu.di = (uint16_t)(0x0531u);
            pc = 0x142Cu; break;
        case 0x142Cu:
            vm->cpu.ip = 0x142Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x142Du; break;
        case 0x142Du:
            vm->cpu.ip = 0x142Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x142Eu; break;
        case 0x142Eu:
            vm->cpu.ip = 0x142Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x1430u; break;
        case 0x1430u:
            vm->cpu.ip = 0x1430u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1431u; break;
        case 0x1431u:
            vm->cpu.ip = 0x1431u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1433u; break;
        case 0x1433u:
            vm->cpu.ip = 0x1433u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1434u; break;
        case 0x1434u:
            vm->cpu.ip = 0x1434u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x1436u; break;
        case 0x1436u:
            vm->cpu.ip = 0x1436u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1437u; break;
        case 0x1437u:
            vm->cpu.ip = 0x1437u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1439u; break;
        case 0x1439u:
            vm->cpu.ip = 0x1439u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x143Au; break;
        case 0x143Au:
            vm->cpu.ip = 0x143Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x143Cu; break;
        case 0x143Cu:
            vm->cpu.ip = 0x143Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x143Du; break;
        case 0x143Du:
            vm->cpu.ip = 0x143Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x1440u; break;
        case 0x1440u:
            vm->cpu.ip = 0x1440u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1441u; break;
        case 0x1441u:
            vm->cpu.ip = 0x1441u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1442u; break;
        case 0x1442u:
            vm->cpu.ip = 0x1442u;
            st = pr_vm_call_far(vm, 0x1447u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1447u:
            vm->cpu.ip = 0x1447u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x144Au; break;
        case 0x144Au:
            vm->cpu.ip = 0x144Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x144Eu; break;
        case 0x144Eu:
            vm->cpu.ip = 0x144Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x1468u : 0x1450u; break;
        case 0x1450u:
            vm->cpu.ip = 0x1450u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1453u; break;
        case 0x1453u:
            vm->cpu.ip = 0x1453u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1454u; break;
        case 0x1454u:
            vm->cpu.ip = 0x1454u;
            st = pr_vm_call_far(vm, 0x1459u, 0x0085u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1459u:
            vm->cpu.ip = 0x1459u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x145Du; break;
        case 0x145Du:
            vm->cpu.ip = 0x145Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x1461u; break;
        case 0x1461u:
            vm->cpu.ip = 0x1461u;
            st = pr_vm_call_far(vm, 0x1466u, 0x00BAu, 0x0767u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1466u:
            vm->cpu.ip = 0x1466u;
            pc = 0x14A0u; break;
        case 0x1468u:
            vm->cpu.ip = 0x1468u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x146Bu; break;
        case 0x146Bu:
            vm->cpu.ip = 0x146Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x43u);
            pc = 0x146Du; break;
        case 0x146Du:
            vm->cpu.ip = 0x146Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1475u : 0x146Fu; break;
        case 0x146Fu:
            vm->cpu.ip = 0x146Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1470u; break;
        case 0x1470u:
            vm->cpu.ip = 0x1470u;
            st = pr_vm_call_near(vm, 0x1473u, 0x04A1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1473u:
            vm->cpu.ip = 0x1473u;
            pc = 0x14A0u; break;
        case 0x1475u:
            vm->cpu.ip = 0x1475u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x1477u; break;
        case 0x1477u:
            vm->cpu.ip = 0x1477u;
            pc = pr_cc_ne(&vm->cpu) ? 0x147Fu : 0x1479u; break;
        case 0x1479u:
            vm->cpu.ip = 0x1479u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x147Au; break;
        case 0x147Au:
            vm->cpu.ip = 0x147Au;
            st = pr_vm_call_near(vm, 0x147Du, 0x090Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x147Du:
            vm->cpu.ip = 0x147Du;
            pc = 0x14A0u; break;
        case 0x147Fu:
            vm->cpu.ip = 0x147Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x53u);
            pc = 0x1481u; break;
        case 0x1481u:
            vm->cpu.ip = 0x1481u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1489u : 0x1483u; break;
        case 0x1483u:
            vm->cpu.ip = 0x1483u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1484u; break;
        case 0x1484u:
            vm->cpu.ip = 0x1484u;
            st = pr_vm_call_near(vm, 0x1487u, 0x0B5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1487u:
            vm->cpu.ip = 0x1487u;
            pc = 0x14A0u; break;
        case 0x1489u:
            vm->cpu.ip = 0x1489u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x44u);
            pc = 0x148Bu; break;
        case 0x148Bu:
            vm->cpu.ip = 0x148Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1493u : 0x148Du; break;
        case 0x148Du:
            vm->cpu.ip = 0x148Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x148Eu; break;
        case 0x148Eu:
            vm->cpu.ip = 0x148Eu;
            st = pr_vm_call_near(vm, 0x1491u, 0x0FBCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1491u:
            vm->cpu.ip = 0x1491u;
            pc = 0x14A0u; break;
        case 0x1493u:
            vm->cpu.ip = 0x1493u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x52u);
            pc = 0x1495u; break;
        case 0x1495u:
            vm->cpu.ip = 0x1495u;
            pc = pr_cc_ne(&vm->cpu) ? 0x14A0u : 0x1497u; break;
        case 0x1497u:
            vm->cpu.ip = 0x1497u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x149Au; break;
        case 0x149Au:
            vm->cpu.ip = 0x149Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x149Bu; break;
        case 0x149Bu:
            vm->cpu.ip = 0x149Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x149Cu; break;
        case 0x149Cu:
            vm->cpu.ip = 0x149Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x149Du; break;
        case 0x149Du:
            vm->cpu.ip = 0x149Du;
            st = pr_vm_call_near(vm, 0x14A0u, 0x077Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x14A0u:
            vm->cpu.ip = 0x14A0u;
            pc = 0x13FBu; break;
        case 0x14A3u:
            vm->cpu.ip = 0x14A3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x14A5u; break;
        case 0x14A5u:
            vm->cpu.ip = 0x14A5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x14A6u; break;
        case 0x14A6u:
            vm->cpu.ip = 0x14A6u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_13f1(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_13f1(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
