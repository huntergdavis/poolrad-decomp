#include "poolrad/recovered/batch5a_vm.h"

/* RPRO_05AC4: canonical_seg=0x0464 entry=0x1484 reachable_end=0x1509 (133 code B, 133 bound B) */
pr_vm_status pr_vm_body_rpro_05ac4(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1484u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1484u:
            vm->cpu.ip = 0x1484u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1485u; break;
        case 0x1485u:
            vm->cpu.ip = 0x1485u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1487u; break;
        case 0x1487u:
            vm->cpu.ip = 0x1487u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x148Au; break;
        case 0x148Au:
            vm->cpu.ip = 0x148Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x148Du; break;
        case 0x148Du:
            vm->cpu.ip = 0x148Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x148Fu; break;
        case 0x148Fu:
            vm->cpu.ip = 0x148Fu;
            vm->cpu.cx = (uint16_t)(0x0007u);
            pc = 0x1492u; break;
        case 0x1492u:
            vm->cpu.ip = 0x1492u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x1494u; break;
        case 0x1494u:
            vm->cpu.ip = 0x1494u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1497u; break;
        case 0x1497u:
            vm->cpu.ip = 0x1497u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x149Au; break;
        case 0x149Au:
            vm->cpu.ip = 0x149Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x02u)));
            pc = 0x149Cu; break;
        case 0x149Cu:
            vm->cpu.ip = 0x149Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x149Eu; break;
        case 0x149Eu:
            vm->cpu.ip = 0x149Eu;
            vm->cpu.cx = (uint16_t)(0x0005u);
            pc = 0x14A1u; break;
        case 0x14A1u:
            vm->cpu.ip = 0x14A1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x14A3u; break;
        case 0x14A3u:
            vm->cpu.ip = 0x14A3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x14A6u; break;
        case 0x14A6u:
            vm->cpu.ip = 0x14A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x14A9u; break;
        case 0x14A9u:
            vm->cpu.ip = 0x14A9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x04u)));
            pc = 0x14ABu; break;
        case 0x14ABu:
            vm->cpu.ip = 0x14ABu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14ADu; break;
        case 0x14ADu:
            vm->cpu.ip = 0x14ADu;
            vm->cpu.cx = (uint16_t)(0x0003u);
            pc = 0x14B0u; break;
        case 0x14B0u:
            vm->cpu.ip = 0x14B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x14B2u; break;
        case 0x14B2u:
            vm->cpu.ip = 0x14B2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x14B5u; break;
        case 0x14B5u:
            vm->cpu.ip = 0x14B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x14B8u; break;
        case 0x14B8u:
            vm->cpu.ip = 0x14B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x08u)));
            pc = 0x14BAu; break;
        case 0x14BAu:
            vm->cpu.ip = 0x14BAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14BCu; break;
        case 0x14BCu:
            vm->cpu.ip = 0x14BCu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x14BEu; break;
        case 0x14BEu:
            vm->cpu.ip = 0x14BEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x14C1u; break;
        case 0x14C1u:
            vm->cpu.ip = 0x14C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x14C4u; break;
        case 0x14C4u:
            vm->cpu.ip = 0x14C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x10u)));
            pc = 0x14C6u; break;
        case 0x14C6u:
            vm->cpu.ip = 0x14C6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14C8u; break;
        case 0x14C8u:
            vm->cpu.ip = 0x14C8u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x14CAu; break;
        case 0x14CAu:
            vm->cpu.ip = 0x14CAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x14CDu; break;
        case 0x14CDu:
            vm->cpu.ip = 0x14CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x14D0u; break;
        case 0x14D0u:
            vm->cpu.ip = 0x14D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x20u)));
            pc = 0x14D2u; break;
        case 0x14D2u:
            vm->cpu.ip = 0x14D2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14D4u; break;
        case 0x14D4u:
            vm->cpu.ip = 0x14D4u;
            vm->cpu.cx = (uint16_t)(0x0003u);
            pc = 0x14D7u; break;
        case 0x14D7u:
            vm->cpu.ip = 0x14D7u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x14D9u; break;
        case 0x14D9u:
            vm->cpu.ip = 0x14D9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x14DCu; break;
        case 0x14DCu:
            vm->cpu.ip = 0x14DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x14DFu; break;
        case 0x14DFu:
            vm->cpu.ip = 0x14DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x40u)));
            pc = 0x14E1u; break;
        case 0x14E1u:
            vm->cpu.ip = 0x14E1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14E3u; break;
        case 0x14E3u:
            vm->cpu.ip = 0x14E3u;
            vm->cpu.cx = (uint16_t)(0x0005u);
            pc = 0x14E6u; break;
        case 0x14E6u:
            vm->cpu.ip = 0x14E6u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x14E8u; break;
        case 0x14E8u:
            vm->cpu.ip = 0x14E8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x14EBu; break;
        case 0x14EBu:
            vm->cpu.ip = 0x14EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x14EEu; break;
        case 0x14EEu:
            vm->cpu.ip = 0x14EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x80u)));
            pc = 0x14F0u; break;
        case 0x14F0u:
            vm->cpu.ip = 0x14F0u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14F2u; break;
        case 0x14F2u:
            vm->cpu.ip = 0x14F2u;
            vm->cpu.cx = (uint16_t)(0x0007u);
            pc = 0x14F5u; break;
        case 0x14F5u:
            vm->cpu.ip = 0x14F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x14F7u; break;
        case 0x14F7u:
            vm->cpu.ip = 0x14F7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x14FAu; break;
        case 0x14FAu:
            vm->cpu.ip = 0x14FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x14FDu; break;
        case 0x14FDu:
            vm->cpu.ip = 0x14FDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1500u; break;
        case 0x1500u:
            vm->cpu.ip = 0x1500u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x1503u; break;
        case 0x1503u:
            vm->cpu.ip = 0x1503u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1505u; break;
        case 0x1505u:
            vm->cpu.ip = 0x1505u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1506u; break;
        case 0x1506u:
            vm->cpu.ip = 0x1506u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_rpro_05ac4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0464u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_rpro_05ac4(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
