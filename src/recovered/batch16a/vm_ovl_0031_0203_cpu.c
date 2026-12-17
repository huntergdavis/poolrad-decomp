#include "poolrad/batch16a_vm.h"

/* OVL_0031_0203: canonical_seg=0x0031 entry=0x0203 reachable_end=0x0255 (82 code B, 82 bound B) */
pr_vm_status pr_vm_body_ovl_0031_0203(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0203u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0203u:
            vm->cpu.ip = 0x0203u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0204u; break;
        case 0x0204u:
            vm->cpu.ip = 0x0204u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x0209u; break;
        case 0x0209u:
            vm->cpu.ip = 0x0209u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x020Cu; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0211u; break;
        case 0x0211u:
            vm->cpu.ip = 0x0211u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0011u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0216u; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0248u : 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0096u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0221u; break;
        case 0x0221u:
            vm->cpu.ip = 0x0221u;
            pc = pr_cc_le(&vm->cpu) ? 0x0248u : 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0229u; break;
        case 0x0229u:
            vm->cpu.ip = 0x0229u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x022Cu; break;
        case 0x022Cu:
            vm->cpu.ip = 0x022Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x022Du; break;
        case 0x022Du:
            vm->cpu.ip = 0x022Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x022Eu; break;
        case 0x022Eu:
            vm->cpu.ip = 0x022Eu;
            st = pr_vm_call_far(vm, 0x0233u, 0x0068u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0233u:
            vm->cpu.ip = 0x0233u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0235u; break;
        case 0x0235u:
            vm->cpu.ip = 0x0235u;
            pc = pr_cc_e(&vm->cpu) ? 0x0248u : 0x0237u; break;
        case 0x0237u:
            vm->cpu.ip = 0x0237u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x023Eu; break;
        case 0x023Eu:
            vm->cpu.ip = 0x023Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0241u; break;
        case 0x0241u:
            vm->cpu.ip = 0x0241u;
            st = pr_vm_call_far(vm, 0x0246u, 0x0068u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0246u:
            vm->cpu.ip = 0x0246u;
            pc = 0x024Cu; break;
        case 0x0248u:
            vm->cpu.ip = 0x0248u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x024Cu; break;
        case 0x024Cu:
            vm->cpu.ip = 0x024Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x024Fu; break;
        case 0x024Fu:
            vm->cpu.ip = 0x024Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0251u; break;
        case 0x0251u:
            vm->cpu.ip = 0x0251u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0252u; break;
        case 0x0252u:
            vm->cpu.ip = 0x0252u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0031_0203(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0031u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0031_0203(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
