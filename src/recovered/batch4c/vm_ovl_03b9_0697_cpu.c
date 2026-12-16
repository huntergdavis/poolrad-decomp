#include "poolrad/recovered/batch4c_vm.h"

/* OVL_03B9_0697: canonical_seg=0x03B9 entry=0x0697 reachable_end=0x06E9 (82 code B, 113 bound B) */
pr_vm_status pr_vm_body_ovl_03b9_0697(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0697u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0697u:
            vm->cpu.ip = 0x0697u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0698u; break;
        case 0x0698u:
            vm->cpu.ip = 0x0698u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x069Au; break;
        case 0x069Au:
            vm->cpu.ip = 0x069Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x069Eu; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x06CAu : 0x06A0u; break;
        case 0x06A0u:
            vm->cpu.ip = 0x06A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06A4u; break;
        case 0x06A4u:
            vm->cpu.ip = 0x06A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x06A7u; break;
        case 0x06A7u:
            vm->cpu.ip = 0x06A7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06A8u; break;
        case 0x06A8u:
            vm->cpu.ip = 0x06A8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B03u)));
            pc = 0x06ACu; break;
        case 0x06ACu:
            vm->cpu.ip = 0x06ACu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B01u)));
            pc = 0x06B0u; break;
        case 0x06B0u:
            vm->cpu.ip = 0x06B0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06B1u; break;
        case 0x06B1u:
            vm->cpu.ip = 0x06B1u;
            st = pr_vm_call_near(vm, 0x06B4u, 0x0050u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06B4u:
            vm->cpu.ip = 0x06B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x06B7u; break;
        case 0x06B7u:
            vm->cpu.ip = 0x06B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06B8u; break;
        case 0x06B8u:
            vm->cpu.ip = 0x06B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x06BBu; break;
        case 0x06BBu:
            vm->cpu.ip = 0x06BBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06BCu; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B08u)));
            pc = 0x06C0u; break;
        case 0x06C0u:
            vm->cpu.ip = 0x06C0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B06u)));
            pc = 0x06C4u; break;
        case 0x06C4u:
            vm->cpu.ip = 0x06C4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06C5u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            st = pr_vm_call_near(vm, 0x06C8u, 0x0070u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06C8u:
            vm->cpu.ip = 0x06C8u;
            pc = 0x06E5u; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x06CDu; break;
        case 0x06CDu:
            vm->cpu.ip = 0x06CDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06D0u; break;
        case 0x06D0u:
            vm->cpu.ip = 0x06D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x06D3u; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x06D5u; break;
        case 0x06D5u:
            vm->cpu.ip = 0x06D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06D6u; break;
        case 0x06D6u:
            vm->cpu.ip = 0x06D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x06D8u; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06D9u; break;
        case 0x06D9u:
            vm->cpu.ip = 0x06D9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B03u)));
            pc = 0x06DDu; break;
        case 0x06DDu:
            vm->cpu.ip = 0x06DDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B01u)));
            pc = 0x06E1u; break;
        case 0x06E1u:
            vm->cpu.ip = 0x06E1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06E2u; break;
        case 0x06E2u:
            vm->cpu.ip = 0x06E2u;
            st = pr_vm_call_near(vm, 0x06E5u, 0x0000u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06E5u:
            vm->cpu.ip = 0x06E5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b9_0697(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B9u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b9_0697(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
