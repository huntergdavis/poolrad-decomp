#include "poolrad/batch15b_vm.h"

/* OVL_03BD_0174: canonical_seg=0x03BD entry=0x0174 reachable_end=0x0211 (157 code B, 157 bound B) */
pr_vm_status pr_vm_body_ovl_03bd_0174(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0174u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0174u:
            vm->cpu.ip = 0x0174u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0175u; break;
        case 0x0175u:
            vm->cpu.ip = 0x0175u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0177u; break;
        case 0x0177u:
            vm->cpu.ip = 0x0177u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x017Au; break;
        case 0x017Au:
            vm->cpu.ip = 0x017Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x017Bu; break;
        case 0x017Bu:
            vm->cpu.ip = 0x017Bu;
            vm->cpu.ax = (uint16_t)(0x0010u);
            pc = 0x017Eu; break;
        case 0x017Eu:
            vm->cpu.ip = 0x017Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x017Fu; break;
        case 0x017Fu:
            vm->cpu.ip = 0x017Fu;
            vm->cpu.ax = (uint16_t)(0x000Bu);
            pc = 0x0182u; break;
        case 0x0182u:
            vm->cpu.ip = 0x0182u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0183u; break;
        case 0x0183u:
            vm->cpu.ip = 0x0183u;
            vm->cpu.ax = (uint16_t)(0x002Bu);
            pc = 0x0186u; break;
        case 0x0186u:
            vm->cpu.ip = 0x0186u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0187u; break;
        case 0x0187u:
            vm->cpu.ip = 0x0187u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6A60u))));
            pc = 0x018Au; break;
        case 0x018Au:
            vm->cpu.ip = 0x018Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x018Bu; break;
        case 0x018Bu:
            vm->cpu.ip = 0x018Bu;
            vm->cpu.di = (uint16_t)(0x260Au);
            pc = 0x018Eu; break;
        case 0x018Eu:
            vm->cpu.ip = 0x018Eu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x018Fu; break;
        case 0x018Fu:
            vm->cpu.ip = 0x018Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0190u; break;
        case 0x0190u:
            vm->cpu.ip = 0x0190u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x0194u; break;
        case 0x0194u:
            vm->cpu.ip = 0x0194u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x0198u; break;
        case 0x0198u:
            vm->cpu.ip = 0x0198u;
            st = pr_vm_call_far(vm, 0x019Du, 0x0464u, 0x2632u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x019Du:
            vm->cpu.ip = 0x019Du;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x01A0u; break;
        case 0x01A0u:
            vm->cpu.ip = 0x01A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A1u; break;
        case 0x01A1u:
            vm->cpu.ip = 0x01A1u;
            vm->cpu.ax = (uint16_t)(0x003Bu);
            pc = 0x01A4u; break;
        case 0x01A4u:
            vm->cpu.ip = 0x01A4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A5u; break;
        case 0x01A5u:
            vm->cpu.ip = 0x01A5u;
            vm->cpu.ax = (uint16_t)(0x000Bu);
            pc = 0x01A8u; break;
        case 0x01A8u:
            vm->cpu.ip = 0x01A8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01A9u; break;
        case 0x01A9u:
            vm->cpu.ip = 0x01A9u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x01ACu; break;
        case 0x01ACu:
            vm->cpu.ip = 0x01ACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01ADu; break;
        case 0x01ADu:
            vm->cpu.ip = 0x01ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6A61u))));
            pc = 0x01B0u; break;
        case 0x01B0u:
            vm->cpu.ip = 0x01B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01B1u; break;
        case 0x01B1u:
            vm->cpu.ip = 0x01B1u;
            vm->cpu.di = (uint16_t)(0x260Au);
            pc = 0x01B4u; break;
        case 0x01B4u:
            vm->cpu.ip = 0x01B4u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x01B5u; break;
        case 0x01B5u:
            vm->cpu.ip = 0x01B5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01B6u; break;
        case 0x01B6u:
            vm->cpu.ip = 0x01B6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x01BAu; break;
        case 0x01BAu:
            vm->cpu.ip = 0x01BAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x01BEu; break;
        case 0x01BEu:
            vm->cpu.ip = 0x01BEu;
            st = pr_vm_call_far(vm, 0x01C3u, 0x0464u, 0x2632u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01C3u:
            vm->cpu.ip = 0x01C3u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x01C6u; break;
        case 0x01C6u:
            vm->cpu.ip = 0x01C6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01C7u; break;
        case 0x01C7u:
            vm->cpu.ip = 0x01C7u;
            vm->cpu.ax = (uint16_t)(0x003Cu);
            pc = 0x01CAu; break;
        case 0x01CAu:
            vm->cpu.ip = 0x01CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01CBu; break;
        case 0x01CBu:
            vm->cpu.ip = 0x01CBu;
            vm->cpu.ax = (uint16_t)(0x000Bu);
            pc = 0x01CEu; break;
        case 0x01CEu:
            vm->cpu.ip = 0x01CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01CFu; break;
        case 0x01CFu:
            vm->cpu.ip = 0x01CFu;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x01D2u; break;
        case 0x01D2u:
            vm->cpu.ip = 0x01D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01D3u; break;
        case 0x01D3u:
            vm->cpu.ip = 0x01D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6A62u))));
            pc = 0x01D6u; break;
        case 0x01D6u:
            vm->cpu.ip = 0x01D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01D7u; break;
        case 0x01D7u:
            vm->cpu.ip = 0x01D7u;
            vm->cpu.di = (uint16_t)(0x260Au);
            pc = 0x01DAu; break;
        case 0x01DAu:
            vm->cpu.ip = 0x01DAu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x01DBu; break;
        case 0x01DBu:
            vm->cpu.ip = 0x01DBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x01DCu; break;
        case 0x01DCu:
            vm->cpu.ip = 0x01DCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x01E0u; break;
        case 0x01E0u:
            vm->cpu.ip = 0x01E0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x01E4u; break;
        case 0x01E4u:
            vm->cpu.ip = 0x01E4u;
            st = pr_vm_call_far(vm, 0x01E9u, 0x0464u, 0x2632u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x01E9u:
            vm->cpu.ip = 0x01E9u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x01ECu; break;
        case 0x01ECu:
            vm->cpu.ip = 0x01ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01EDu; break;
        case 0x01EDu:
            vm->cpu.ip = 0x01EDu;
            vm->cpu.ax = (uint16_t)(0x003Eu);
            pc = 0x01F0u; break;
        case 0x01F0u:
            vm->cpu.ip = 0x01F0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F1u; break;
        case 0x01F1u:
            vm->cpu.ip = 0x01F1u;
            vm->cpu.ax = (uint16_t)(0x000Bu);
            pc = 0x01F4u; break;
        case 0x01F4u:
            vm->cpu.ip = 0x01F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F5u; break;
        case 0x01F5u:
            vm->cpu.ip = 0x01F5u;
            vm->cpu.ax = (uint16_t)(0x002Au);
            pc = 0x01F8u; break;
        case 0x01F8u:
            vm->cpu.ip = 0x01F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01F9u; break;
        case 0x01F9u:
            vm->cpu.ip = 0x01F9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6A63u))));
            pc = 0x01FCu; break;
        case 0x01FCu:
            vm->cpu.ip = 0x01FCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x01FDu; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            vm->cpu.di = (uint16_t)(0x260Au);
            pc = 0x0200u; break;
        case 0x0200u:
            vm->cpu.ip = 0x0200u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0202u; break;
        case 0x0202u:
            vm->cpu.ip = 0x0202u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x020Au; break;
        case 0x020Au:
            vm->cpu.ip = 0x020Au;
            st = pr_vm_call_far(vm, 0x020Fu, 0x0464u, 0x2632u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03bd_0174(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03BDu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03bd_0174(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
