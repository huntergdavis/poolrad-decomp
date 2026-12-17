#include "poolrad/batch16d_vm.h"

/* OVL_0086_2EE5: canonical_seg=0x0086 entry=0x2EE5 reachable_end=0x2F4D (104 code B, 104 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2ee5(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2EE5u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2EE5u:
            vm->cpu.ip = 0x2EE5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2EE6u; break;
        case 0x2EE6u:
            vm->cpu.ip = 0x2EE6u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2EE8u; break;
        case 0x2EE8u:
            vm->cpu.ip = 0x2EE8u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Eu));
            pc = 0x2EEBu; break;
        case 0x2EEBu:
            vm->cpu.ip = 0x2EEBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2EEFu; break;
        case 0x2EEFu:
            vm->cpu.ip = 0x2EEFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2EF3u; break;
        case 0x2EF3u:
            vm->cpu.ip = 0x2EF3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x15u));
            pc = 0x2EF5u; break;
        case 0x2EF5u:
            vm->cpu.ip = 0x2EF5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2EF6u; break;
        case 0x2EF6u:
            vm->cpu.ip = 0x2EF6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x2EF8u; break;
        case 0x2EF8u:
            vm->cpu.ip = 0x2EF8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2EF9u; break;
        case 0x2EF9u:
            vm->cpu.ip = 0x2EF9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x2EFCu; break;
        case 0x2EFCu:
            vm->cpu.ip = 0x2EFCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2EFDu; break;
        case 0x2EFDu:
            vm->cpu.ip = 0x2EFDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2EFEu; break;
        case 0x2EFEu:
            vm->cpu.ip = 0x2EFEu;
            st = pr_vm_call_far(vm, 0x2F03u, 0x00B0u, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F03u:
            vm->cpu.ip = 0x2F03u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x2F05u; break;
        case 0x2F05u:
            vm->cpu.ip = 0x2F05u;
            pc = pr_cc_e(&vm->cpu) ? 0x2F29u : 0x2F07u; break;
        case 0x2F07u:
            vm->cpu.ip = 0x2F07u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2F0Bu; break;
        case 0x2F0Bu:
            vm->cpu.ip = 0x2F0Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2F0Fu; break;
        case 0x2F0Fu:
            vm->cpu.ip = 0x2F0Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF3u));
            pc = 0x2F12u; break;
        case 0x2F12u:
            vm->cpu.ip = 0x2F12u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2F13u; break;
        case 0x2F13u:
            vm->cpu.ip = 0x2F13u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F14u; break;
        case 0x2F14u:
            vm->cpu.ip = 0x2F14u;
            vm->cpu.di = (uint16_t)(0x2ED9u);
            pc = 0x2F17u; break;
        case 0x2F17u:
            vm->cpu.ip = 0x2F17u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F18u; break;
        case 0x2F18u:
            vm->cpu.ip = 0x2F18u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2F19u; break;
        case 0x2F19u:
            vm->cpu.ip = 0x2F19u;
            st = pr_vm_call_far(vm, 0x2F1Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F1Eu:
            vm->cpu.ip = 0x2F1Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x2F20u; break;
        case 0x2F20u:
            vm->cpu.ip = 0x2F20u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F21u; break;
        case 0x2F21u:
            vm->cpu.ip = 0x2F21u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2F23u; break;
        case 0x2F23u:
            vm->cpu.ip = 0x2F23u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F24u; break;
        case 0x2F24u:
            vm->cpu.ip = 0x2F24u;
            st = pr_vm_call_far(vm, 0x2F29u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F29u:
            vm->cpu.ip = 0x2F29u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2F2Du; break;
        case 0x2F2Du:
            vm->cpu.ip = 0x2F2Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2F31u; break;
        case 0x2F31u:
            vm->cpu.ip = 0x2F31u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2F33u; break;
        case 0x2F33u:
            vm->cpu.ip = 0x2F33u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F34u; break;
        case 0x2F34u:
            vm->cpu.ip = 0x2F34u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2F37u; break;
        case 0x2F37u:
            vm->cpu.ip = 0x2F37u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F38u; break;
        case 0x2F38u:
            vm->cpu.ip = 0x2F38u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2F39u; break;
        case 0x2F39u:
            vm->cpu.ip = 0x2F39u;
            st = pr_vm_call_near(vm, 0x2F3Cu, 0x07D6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F3Cu:
            vm->cpu.ip = 0x2F3Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F3Du; break;
        case 0x2F3Du:
            vm->cpu.ip = 0x2F3Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2F40u; break;
        case 0x2F40u:
            vm->cpu.ip = 0x2F40u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F41u; break;
        case 0x2F41u:
            vm->cpu.ip = 0x2F41u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2F43u; break;
        case 0x2F43u:
            vm->cpu.ip = 0x2F43u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2F44u; break;
        case 0x2F44u:
            vm->cpu.ip = 0x2F44u;
            st = pr_vm_call_far(vm, 0x2F49u, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2F49u:
            vm->cpu.ip = 0x2F49u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2F4Bu; break;
        case 0x2F4Bu:
            vm->cpu.ip = 0x2F4Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2F4Cu; break;
        case 0x2F4Cu:
            vm->cpu.ip = 0x2F4Cu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2ee5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2ee5(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
