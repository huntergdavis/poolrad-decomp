#include "poolrad/batch16a_vm.h"

/* OVL_0025_1788: canonical_seg=0x0025 entry=0x1788 reachable_end=0x1815 (141 code B, 141 bound B) */
pr_vm_status pr_vm_body_ovl_0025_1788(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1788u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1788u:
            vm->cpu.ip = 0x1788u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1789u; break;
        case 0x1789u:
            vm->cpu.ip = 0x1789u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x178Bu; break;
        case 0x178Bu:
            vm->cpu.ip = 0x178Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0154u));
            pc = 0x178Fu; break;
        case 0x178Fu:
            vm->cpu.ip = 0x178Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x002Au)));
            pc = 0x1792u; break;
        case 0x1792u:
            vm->cpu.ip = 0x1792u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1793u; break;
        case 0x1793u:
            vm->cpu.ip = 0x1793u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1794u; break;
        case 0x1794u:
            vm->cpu.ip = 0x1794u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x1797u; break;
        case 0x1797u:
            vm->cpu.ip = 0x1797u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1798u; break;
        case 0x1798u:
            vm->cpu.ip = 0x1798u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1799u; break;
        case 0x1799u:
            vm->cpu.ip = 0x1799u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x179Cu; break;
        case 0x179Cu:
            vm->cpu.ip = 0x179Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x179Du; break;
        case 0x179Du:
            vm->cpu.ip = 0x179Du;
            st = pr_vm_call_far(vm, 0x17A2u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17A2u:
            vm->cpu.ip = 0x17A2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0026u)));
            pc = 0x17A5u; break;
        case 0x17A5u:
            vm->cpu.ip = 0x17A5u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x17A6u; break;
        case 0x17A6u:
            vm->cpu.ip = 0x17A6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17A7u; break;
        case 0x17A7u:
            vm->cpu.ip = 0x17A7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED7u));
            pc = 0x17ABu; break;
        case 0x17ABu:
            vm->cpu.ip = 0x17ABu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17ACu; break;
        case 0x17ACu:
            vm->cpu.ip = 0x17ACu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17ADu; break;
        case 0x17ADu:
            vm->cpu.ip = 0x17ADu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x17B0u; break;
        case 0x17B0u:
            vm->cpu.ip = 0x17B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17B1u; break;
        case 0x17B1u:
            vm->cpu.ip = 0x17B1u;
            st = pr_vm_call_far(vm, 0x17B6u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17B6u:
            vm->cpu.ip = 0x17B6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED7u));
            pc = 0x17BAu; break;
        case 0x17BAu:
            vm->cpu.ip = 0x17BAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17BBu; break;
        case 0x17BBu:
            vm->cpu.ip = 0x17BBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17BCu; break;
        case 0x17BCu:
            vm->cpu.ip = 0x17BCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEADu));
            pc = 0x17C0u; break;
        case 0x17C0u:
            vm->cpu.ip = 0x17C0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17C1u; break;
        case 0x17C1u:
            vm->cpu.ip = 0x17C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17C2u; break;
        case 0x17C2u:
            vm->cpu.ip = 0x17C2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x17C3u; break;
        case 0x17C3u:
            vm->cpu.ip = 0x17C3u;
            st = pr_vm_call_near(vm, 0x17C6u, 0x156Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x17C6u:
            vm->cpu.ip = 0x17C6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD7u));
            pc = 0x17C9u; break;
        case 0x17C9u:
            vm->cpu.ip = 0x17C9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17CAu; break;
        case 0x17CAu:
            vm->cpu.ip = 0x17CAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17CBu; break;
        case 0x17CBu:
            vm->cpu.ip = 0x17CBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED7u));
            pc = 0x17CFu; break;
        case 0x17CFu:
            vm->cpu.ip = 0x17CFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x17D0u; break;
        case 0x17D0u:
            vm->cpu.ip = 0x17D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17D1u; break;
        case 0x17D1u:
            vm->cpu.ip = 0x17D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0024u))));
            pc = 0x17D4u; break;
        case 0x17D4u:
            vm->cpu.ip = 0x17D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17D5u; break;
        case 0x17D5u:
            vm->cpu.ip = 0x17D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0022u))));
            pc = 0x17D8u; break;
        case 0x17D8u:
            vm->cpu.ip = 0x17D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17D9u; break;
        case 0x17D9u:
            vm->cpu.ip = 0x17D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0020u))));
            pc = 0x17DCu; break;
        case 0x17DCu:
            vm->cpu.ip = 0x17DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17DDu; break;
        case 0x17DDu:
            vm->cpu.ip = 0x17DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Eu))));
            pc = 0x17E0u; break;
        case 0x17E0u:
            vm->cpu.ip = 0x17E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17E1u; break;
        case 0x17E1u:
            vm->cpu.ip = 0x17E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Cu))));
            pc = 0x17E4u; break;
        case 0x17E4u:
            vm->cpu.ip = 0x17E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17E5u; break;
        case 0x17E5u:
            vm->cpu.ip = 0x17E5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x001Au))));
            pc = 0x17E8u; break;
        case 0x17E8u:
            vm->cpu.ip = 0x17E8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17E9u; break;
        case 0x17E9u:
            vm->cpu.ip = 0x17E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u))));
            pc = 0x17ECu; break;
        case 0x17ECu:
            vm->cpu.ip = 0x17ECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17EDu; break;
        case 0x17EDu:
            vm->cpu.ip = 0x17EDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x17F0u; break;
        case 0x17F0u:
            vm->cpu.ip = 0x17F0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x17F3u; break;
        case 0x17F3u:
            vm->cpu.ip = 0x17F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x17F6u; break;
        case 0x17F6u:
            vm->cpu.ip = 0x17F6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x17F7u; break;
        case 0x17F7u:
            vm->cpu.ip = 0x17F7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x17FAu; break;
        case 0x17FAu:
            vm->cpu.ip = 0x17FAu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x17FBu; break;
        case 0x17FBu:
            vm->cpu.ip = 0x17FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x17FCu; break;
        case 0x17FCu:
            vm->cpu.ip = 0x17FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x17FFu; break;
        case 0x17FFu:
            vm->cpu.ip = 0x17FFu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1800u; break;
        case 0x1800u:
            vm->cpu.ip = 0x1800u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1801u; break;
        case 0x1801u:
            vm->cpu.ip = 0x1801u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1804u; break;
        case 0x1804u:
            vm->cpu.ip = 0x1804u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x1805u; break;
        case 0x1805u:
            vm->cpu.ip = 0x1805u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1806u; break;
        case 0x1806u:
            vm->cpu.ip = 0x1806u;
            st = pr_vm_call_far(vm, 0x180Bu, 0x03C5u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x180Bu:
            vm->cpu.ip = 0x180Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFED6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x180Fu; break;
        case 0x180Fu:
            vm->cpu.ip = 0x180Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1811u; break;
        case 0x1811u:
            vm->cpu.ip = 0x1811u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x1812u; break;
        case 0x1812u:
            vm->cpu.ip = 0x1812u;
            pr_vm_retf(vm, 0x0028u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0025_1788(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0025u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0025_1788(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
