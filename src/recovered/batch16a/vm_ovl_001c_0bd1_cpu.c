#include "poolrad/batch16a_vm.h"

/* OVL_001C_0BD1: canonical_seg=0x001C entry=0x0BD1 reachable_end=0x0C6D (156 code B, 163 bound B) */
pr_vm_status pr_vm_body_ovl_001c_0bd1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0BD1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0BD1u:
            vm->cpu.ip = 0x0BD1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0BD2u; break;
        case 0x0BD2u:
            vm->cpu.ip = 0x0BD2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0BD4u; break;
        case 0x0BD4u:
            vm->cpu.ip = 0x0BD4u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0104u));
            pc = 0x0BD8u; break;
        case 0x0BD8u:
            vm->cpu.ip = 0x0BD8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0BDAu; break;
        case 0x0BDAu:
            vm->cpu.ip = 0x0BDAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BDBu; break;
        case 0x0BDBu:
            vm->cpu.ip = 0x0BDBu;
            st = pr_vm_call_far(vm, 0x0BE0u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BE0u:
            vm->cpu.ip = 0x0BE0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x84DCu))));
            pc = 0x0BE3u; break;
        case 0x0BE3u:
            vm->cpu.ip = 0x0BE3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BE5u; break;
        case 0x0BE5u:
            vm->cpu.ip = 0x0BE5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0BE9u; break;
        case 0x0BE9u:
            vm->cpu.ip = 0x0BE9u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x01E4u), (uint16_t)(vm->cpu.ax));
            pc = 0x0BEEu; break;
        case 0x0BEEu:
            vm->cpu.ip = 0x0BEEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0BF0u; break;
        case 0x0BF0u:
            vm->cpu.ip = 0x0BF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BF1u; break;
        case 0x0BF1u:
            vm->cpu.ip = 0x0BF1u;
            st = pr_vm_call_far(vm, 0x0BF6u, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BF6u:
            vm->cpu.ip = 0x0BF6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0BF9u; break;
        case 0x0BF9u:
            vm->cpu.ip = 0x0BF9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0BFCu; break;
        case 0x0BFCu:
            vm->cpu.ip = 0x0BFCu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84DCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0BFFu; break;
        case 0x0BFFu:
            vm->cpu.ip = 0x0BFFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5376u))));
            pc = 0x0C02u; break;
        case 0x0C02u:
            vm->cpu.ip = 0x0C02u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0C04u; break;
        case 0x0C04u:
            vm->cpu.ip = 0x0C04u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0C06u; break;
        case 0x0C06u:
            vm->cpu.ip = 0x0C06u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0C07u; break;
        case 0x0C07u:
            vm->cpu.ip = 0x0C07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C08u; break;
        case 0x0C08u:
            vm->cpu.ip = 0x0C08u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0C0Au; break;
        case 0x0C0Au:
            vm->cpu.ip = 0x0C0Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C0Bu; break;
        case 0x0C0Bu:
            vm->cpu.ip = 0x0C0Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x0C0Eu; break;
        case 0x0C0Eu:
            vm->cpu.ip = 0x0C0Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C0Fu; break;
        case 0x0C0Fu:
            vm->cpu.ip = 0x0C0Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C10u; break;
        case 0x0C10u:
            vm->cpu.ip = 0x0C10u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x0C13u; break;
        case 0x0C13u:
            vm->cpu.ip = 0x0C13u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C14u; break;
        case 0x0C14u:
            vm->cpu.ip = 0x0C14u;
            st = pr_vm_call_far(vm, 0x0C19u, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C19u:
            vm->cpu.ip = 0x0C19u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFDu));
            pc = 0x0C1Du; break;
        case 0x0C1Du:
            vm->cpu.ip = 0x0C1Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C1Eu; break;
        case 0x0C1Eu:
            vm->cpu.ip = 0x0C1Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C1Fu; break;
        case 0x0C1Fu:
            vm->cpu.ip = 0x0C1Fu;
            vm->cpu.di = (uint16_t)(0x547Cu);
            pc = 0x0C22u; break;
        case 0x0C22u:
            vm->cpu.ip = 0x0C22u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0C23u; break;
        case 0x0C23u:
            vm->cpu.ip = 0x0C23u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C24u; break;
        case 0x0C24u:
            vm->cpu.ip = 0x0C24u;
            st = pr_vm_call_far(vm, 0x0C29u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C29u:
            vm->cpu.ip = 0x0C29u;
            vm->cpu.di = (uint16_t)(0x0BC8u);
            pc = 0x0C2Cu; break;
        case 0x0C2Cu:
            vm->cpu.ip = 0x0C2Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C2Du; break;
        case 0x0C2Du:
            vm->cpu.ip = 0x0C2Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C2Eu; break;
        case 0x0C2Eu:
            vm->cpu.ip = 0x0C2Eu;
            st = pr_vm_call_far(vm, 0x0C33u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C33u:
            vm->cpu.ip = 0x0C33u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x0C36u; break;
        case 0x0C36u:
            vm->cpu.ip = 0x0C36u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C37u; break;
        case 0x0C37u:
            vm->cpu.ip = 0x0C37u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C38u; break;
        case 0x0C38u:
            vm->cpu.ip = 0x0C38u;
            st = pr_vm_call_far(vm, 0x0C3Du, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C3Du:
            vm->cpu.ip = 0x0C3Du;
            vm->cpu.di = (uint16_t)(0x0BCCu);
            pc = 0x0C40u; break;
        case 0x0C40u:
            vm->cpu.ip = 0x0C40u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C41u; break;
        case 0x0C41u:
            vm->cpu.ip = 0x0C41u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C42u; break;
        case 0x0C42u:
            vm->cpu.ip = 0x0C42u;
            st = pr_vm_call_far(vm, 0x0C47u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C47u:
            vm->cpu.ip = 0x0C47u;
            st = pr_vm_call_far(vm, 0x0C4Cu, 0x007Cu, 0x0057u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C4Cu:
            vm->cpu.ip = 0x0C4Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0C4Fu; break;
        case 0x0C4Fu:
            vm->cpu.ip = 0x0C4Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C50u; break;
        case 0x0C50u:
            vm->cpu.ip = 0x0C50u;
            st = pr_vm_call_far(vm, 0x0C55u, 0x002Bu, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C55u:
            vm->cpu.ip = 0x0C55u;
            st = pr_vm_call_far(vm, 0x0C5Au, 0x002Bu, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C5Au:
            vm->cpu.ip = 0x0C5Au;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x442Eu), (uint8_t)(0x01u));
            pc = 0x0C5Fu; break;
        case 0x0C5Fu:
            vm->cpu.ip = 0x0C5Fu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x442Fu), (uint8_t)(0x01u));
            pc = 0x0C64u; break;
        case 0x0C64u:
            vm->cpu.ip = 0x0C64u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x4431u), (uint8_t)(0x00u));
            pc = 0x0C69u; break;
        case 0x0C69u:
            vm->cpu.ip = 0x0C69u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0C6Bu; break;
        case 0x0C6Bu:
            vm->cpu.ip = 0x0C6Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0C6Cu; break;
        case 0x0C6Cu:
            vm->cpu.ip = 0x0C6Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_0bd1(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_0bd1(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
