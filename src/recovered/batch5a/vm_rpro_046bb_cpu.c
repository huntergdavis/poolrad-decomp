#include "poolrad/recovered/batch5a_vm.h"

/* RPRO_046BB: canonical_seg=0x0464 entry=0x007B reachable_end=0x00CF (84 code B, 84 bound B) */
pr_vm_status pr_vm_body_rpro_046bb(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x007Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x007Bu:
            vm->cpu.ip = 0x007Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x007Cu; break;
        case 0x007Cu:
            vm->cpu.ip = 0x007Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x007Eu; break;
        case 0x007Eu:
            vm->cpu.ip = 0x007Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x0081u; break;
        case 0x0081u:
            vm->cpu.ip = 0x0081u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0084u; break;
        case 0x0084u:
            vm->cpu.ip = 0x0084u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0085u; break;
        case 0x0085u:
            vm->cpu.ip = 0x0085u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0086u; break;
        case 0x0086u:
            vm->cpu.ip = 0x0086u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x0089u; break;
        case 0x0089u:
            vm->cpu.ip = 0x0089u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x008Au; break;
        case 0x008Au:
            vm->cpu.ip = 0x008Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x008Bu; break;
        case 0x008Bu:
            vm->cpu.ip = 0x008Bu;
            vm->cpu.ax = (uint16_t)(0x0008u);
            pc = 0x008Eu; break;
        case 0x008Eu:
            vm->cpu.ip = 0x008Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x008Fu; break;
        case 0x008Fu:
            vm->cpu.ip = 0x008Fu;
            st = pr_vm_call_far(vm, 0x0094u, 0x0AF8u, 0x0A3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0094u:
            vm->cpu.ip = 0x0094u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0097u; break;
        case 0x0097u:
            vm->cpu.ip = 0x0097u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_shr8(vm, pr_cpu_al(&vm->cpu), 0x01u)));
            pc = 0x0099u; break;
        case 0x0099u:
            vm->cpu.ip = 0x0099u;
            pc = pr_cc_ae(&vm->cpu) ? 0x00AEu : 0x009Bu; break;
        case 0x009Bu:
            vm->cpu.ip = 0x009Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x009Eu; break;
        case 0x009Eu:
            vm->cpu.ip = 0x009Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00A0u; break;
        case 0x00A0u:
            vm->cpu.ip = 0x00A0u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x00A2u; break;
        case 0x00A2u:
            vm->cpu.ip = 0x00A2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00A4u; break;
        case 0x00A4u:
            vm->cpu.ip = 0x00A4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF7u))));
            pc = 0x00A7u; break;
        case 0x00A7u:
            vm->cpu.ip = 0x00A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x00A9u; break;
        case 0x00A9u:
            vm->cpu.ip = 0x00A9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00ACu; break;
        case 0x00ACu:
            vm->cpu.ip = 0x00ACu;
            pc = 0x00C6u; break;
        case 0x00AEu:
            vm->cpu.ip = 0x00AEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x00B1u; break;
        case 0x00B1u:
            vm->cpu.ip = 0x00B1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00B3u; break;
        case 0x00B3u:
            vm->cpu.ip = 0x00B3u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x00B5u; break;
        case 0x00B5u:
            vm->cpu.ip = 0x00B5u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x00B7u; break;
        case 0x00B7u:
            vm->cpu.ip = 0x00B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF7u))));
            pc = 0x00BAu; break;
        case 0x00BAu:
            vm->cpu.ip = 0x00BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0xF0u)));
            pc = 0x00BCu; break;
        case 0x00BCu:
            vm->cpu.ip = 0x00BCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x00BEu; break;
        case 0x00BEu:
            vm->cpu.ip = 0x00BEu;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x00C1u; break;
        case 0x00C1u:
            vm->cpu.ip = 0x00C1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x00C3u; break;
        case 0x00C3u:
            vm->cpu.ip = 0x00C3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x00C6u; break;
        case 0x00C6u:
            vm->cpu.ip = 0x00C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x00C9u; break;
        case 0x00C9u:
            vm->cpu.ip = 0x00C9u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x00CBu; break;
        case 0x00CBu:
            vm->cpu.ip = 0x00CBu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x00CCu; break;
        case 0x00CCu:
            vm->cpu.ip = 0x00CCu;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_rpro_046bb(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_rpro_046bb(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
