#include "poolrad/batch16c_vm.h"

/* OVL_0086_1439: canonical_seg=0x0086 entry=0x1439 reachable_end=0x148D (84 code B, 96 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1439(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1439u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1439u:
            vm->cpu.ip = 0x1439u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x143Au; break;
        case 0x143Au:
            vm->cpu.ip = 0x143Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x143Cu; break;
        case 0x143Cu:
            vm->cpu.ip = 0x143Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x143Fu; break;
        case 0x143Fu:
            vm->cpu.ip = 0x143Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x1442u; break;
        case 0x1442u:
            vm->cpu.ip = 0x1442u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1443u; break;
        case 0x1443u:
            vm->cpu.ip = 0x1443u;
            st = pr_vm_call_far(vm, 0x1448u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1448u:
            vm->cpu.ip = 0x1448u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x144Bu; break;
        case 0x144Bu:
            vm->cpu.ip = 0x144Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x144Eu; break;
        case 0x144Eu:
            vm->cpu.ip = 0x144Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x144Fu; break;
        case 0x144Fu:
            vm->cpu.ip = 0x144Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1451u; break;
        case 0x1451u:
            vm->cpu.ip = 0x1451u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1452u; break;
        case 0x1452u:
            vm->cpu.ip = 0x1452u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1454u; break;
        case 0x1454u:
            vm->cpu.ip = 0x1454u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1455u; break;
        case 0x1455u:
            vm->cpu.ip = 0x1455u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1458u; break;
        case 0x1458u:
            vm->cpu.ip = 0x1458u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x145Au; break;
        case 0x145Au:
            vm->cpu.ip = 0x145Au;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x145Cu; break;
        case 0x145Cu:
            vm->cpu.ip = 0x145Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x145Du; break;
        case 0x145Du:
            vm->cpu.ip = 0x145Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x145Fu; break;
        case 0x145Fu:
            vm->cpu.ip = 0x145Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1460u; break;
        case 0x1460u:
            vm->cpu.ip = 0x1460u;
            st = pr_vm_call_far(vm, 0x1465u, 0x00B0u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1465u:
            vm->cpu.ip = 0x1465u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x1467u; break;
        case 0x1467u:
            vm->cpu.ip = 0x1467u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x1469u; break;
        case 0x1469u:
            vm->cpu.ip = 0x1469u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x146Cu; break;
        case 0x146Cu:
            vm->cpu.ip = 0x146Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x146Eu; break;
        case 0x146Eu:
            vm->cpu.ip = 0x146Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1470u; break;
        case 0x1470u:
            vm->cpu.ip = 0x1470u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x1472u; break;
        case 0x1472u:
            vm->cpu.ip = 0x1472u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1473u; break;
        case 0x1473u:
            vm->cpu.ip = 0x1473u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x1475u; break;
        case 0x1475u:
            vm->cpu.ip = 0x1475u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1476u; break;
        case 0x1476u:
            vm->cpu.ip = 0x1476u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x1479u; break;
        case 0x1479u:
            vm->cpu.ip = 0x1479u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x147Au; break;
        case 0x147Au:
            vm->cpu.ip = 0x147Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x147Bu; break;
        case 0x147Bu:
            vm->cpu.ip = 0x147Bu;
            vm->cpu.di = (uint16_t)(0x1438u);
            pc = 0x147Eu; break;
        case 0x147Eu:
            vm->cpu.ip = 0x147Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x147Fu; break;
        case 0x147Fu:
            vm->cpu.ip = 0x147Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1480u; break;
        case 0x1480u:
            vm->cpu.ip = 0x1480u;
            st = pr_vm_call_far(vm, 0x1485u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1485u:
            vm->cpu.ip = 0x1485u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1486u; break;
        case 0x1486u:
            vm->cpu.ip = 0x1486u;
            st = pr_vm_call_near(vm, 0x1489u, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1489u:
            vm->cpu.ip = 0x1489u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x148Bu; break;
        case 0x148Bu:
            vm->cpu.ip = 0x148Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x148Cu; break;
        case 0x148Cu:
            vm->cpu.ip = 0x148Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1439(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0086u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0086_1439(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
