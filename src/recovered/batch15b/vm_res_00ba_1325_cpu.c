#include "poolrad/batch15b_vm.h"

/* RES_00BA_1325: canonical_seg=0x00BA entry=0x1325 reachable_end=0x13AB (134 code B, 134 bound B) */
pr_vm_status pr_vm_body_res_00ba_1325(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1325u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1325u:
            vm->cpu.ip = 0x1325u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1326u; break;
        case 0x1326u:
            vm->cpu.ip = 0x1326u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1328u; break;
        case 0x1328u:
            vm->cpu.ip = 0x1328u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x132Bu; break;
        case 0x132Bu:
            vm->cpu.ip = 0x132Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x132Fu; break;
        case 0x132Fu:
            vm->cpu.ip = 0x132Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1332u; break;
        case 0x1332u:
            vm->cpu.ip = 0x1332u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1335u; break;
        case 0x1335u:
            vm->cpu.ip = 0x1335u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1336u; break;
        case 0x1336u:
            vm->cpu.ip = 0x1336u;
            st = pr_vm_call_near(vm, 0x1339u, 0x11EAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1339u:
            vm->cpu.ip = 0x1339u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x133Cu; break;
        case 0x133Cu:
            vm->cpu.ip = 0x133Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x133Fu; break;
        case 0x133Fu:
            vm->cpu.ip = 0x133Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00AAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1345u; break;
        case 0x1345u:
            vm->cpu.ip = 0x1345u;
            pc = pr_cc_e(&vm->cpu) ? 0x13A2u : 0x1347u; break;
        case 0x1347u:
            vm->cpu.ip = 0x1347u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x134Au; break;
        case 0x134Au:
            vm->cpu.ip = 0x134Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x134Cu; break;
        case 0x134Cu:
            vm->cpu.ip = 0x134Cu;
            pc = pr_cc_b(&vm->cpu) ? 0x1358u : 0x134Eu; break;
        case 0x134Eu:
            vm->cpu.ip = 0x134Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x1350u; break;
        case 0x1350u:
            vm->cpu.ip = 0x1350u;
            pc = pr_cc_a(&vm->cpu) ? 0x1358u : 0x1352u; break;
        case 0x1352u:
            vm->cpu.ip = 0x1352u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0xFEu));
            pc = 0x1356u; break;
        case 0x1356u:
            vm->cpu.ip = 0x1356u;
            pc = 0x13A2u; break;
        case 0x1358u:
            vm->cpu.ip = 0x1358u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x135Au; break;
        case 0x135Au:
            vm->cpu.ip = 0x135Au;
            pc = pr_cc_b(&vm->cpu) ? 0x1366u : 0x135Cu; break;
        case 0x135Cu:
            vm->cpu.ip = 0x135Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x05u);
            pc = 0x135Eu; break;
        case 0x135Eu:
            vm->cpu.ip = 0x135Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x1366u : 0x1360u; break;
        case 0x1360u:
            vm->cpu.ip = 0x1360u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0xFFu));
            pc = 0x1364u; break;
        case 0x1364u:
            vm->cpu.ip = 0x1364u;
            pc = 0x13A2u; break;
        case 0x1366u:
            vm->cpu.ip = 0x1366u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x10u);
            pc = 0x1368u; break;
        case 0x1368u:
            vm->cpu.ip = 0x1368u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1370u : 0x136Au; break;
        case 0x136Au:
            vm->cpu.ip = 0x136Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x136Eu; break;
        case 0x136Eu:
            vm->cpu.ip = 0x136Eu;
            pc = 0x13A2u; break;
        case 0x1370u:
            vm->cpu.ip = 0x1370u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x11u);
            pc = 0x1372u; break;
        case 0x1372u:
            vm->cpu.ip = 0x1372u;
            pc = pr_cc_b(&vm->cpu) ? 0x1385u : 0x1374u; break;
        case 0x1374u:
            vm->cpu.ip = 0x1374u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x13u);
            pc = 0x1376u; break;
        case 0x1376u:
            vm->cpu.ip = 0x1376u;
            pc = pr_cc_a(&vm->cpu) ? 0x1385u : 0x1378u; break;
        case 0x1378u:
            vm->cpu.ip = 0x1378u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x137Bu; break;
        case 0x137Bu:
            vm->cpu.ip = 0x137Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x137Du; break;
        case 0x137Du:
            vm->cpu.ip = 0x137Du;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0010u));
            pc = 0x1380u; break;
        case 0x1380u:
            vm->cpu.ip = 0x1380u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1383u; break;
        case 0x1383u:
            vm->cpu.ip = 0x1383u;
            pc = 0x13A2u; break;
        case 0x1385u:
            vm->cpu.ip = 0x1385u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x14u);
            pc = 0x1387u; break;
        case 0x1387u:
            vm->cpu.ip = 0x1387u;
            pc = pr_cc_b(&vm->cpu) ? 0x139Au : 0x1389u; break;
        case 0x1389u:
            vm->cpu.ip = 0x1389u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Du);
            pc = 0x138Bu; break;
        case 0x138Bu:
            vm->cpu.ip = 0x138Bu;
            pc = pr_cc_a(&vm->cpu) ? 0x139Au : 0x138Du; break;
        case 0x138Du:
            vm->cpu.ip = 0x138Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x1390u; break;
        case 0x1390u:
            vm->cpu.ip = 0x1390u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1392u; break;
        case 0x1392u:
            vm->cpu.ip = 0x1392u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0011u));
            pc = 0x1395u; break;
        case 0x1395u:
            vm->cpu.ip = 0x1395u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1398u; break;
        case 0x1398u:
            vm->cpu.ip = 0x1398u;
            pc = 0x13A2u; break;
        case 0x139Au:
            vm->cpu.ip = 0x139Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Eu);
            pc = 0x139Cu; break;
        case 0x139Cu:
            vm->cpu.ip = 0x139Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x13A2u : 0x139Eu; break;
        case 0x139Eu:
            vm->cpu.ip = 0x139Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x0Eu));
            pc = 0x13A2u; break;
        case 0x13A2u:
            vm->cpu.ip = 0x13A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x13A5u; break;
        case 0x13A5u:
            vm->cpu.ip = 0x13A5u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x13A7u; break;
        case 0x13A7u:
            vm->cpu.ip = 0x13A7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x13A8u; break;
        case 0x13A8u:
            vm->cpu.ip = 0x13A8u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_1325(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_1325(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
