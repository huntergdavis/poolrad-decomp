#include "poolrad/batch16d_vm.h"

/* OVL_0086_2217: canonical_seg=0x0086 entry=0x2217 reachable_end=0x2254 (61 code B, 70 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2217(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2217u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2217u:
            vm->cpu.ip = 0x2217u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2218u; break;
        case 0x2218u:
            vm->cpu.ip = 0x2218u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x221Au; break;
        case 0x221Au:
            vm->cpu.ip = 0x221Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x221Du; break;
        case 0x221Du:
            vm->cpu.ip = 0x221Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2221u; break;
        case 0x2221u:
            vm->cpu.ip = 0x2221u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2225u; break;
        case 0x2225u:
            vm->cpu.ip = 0x2225u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x21u));
            pc = 0x2227u; break;
        case 0x2227u:
            vm->cpu.ip = 0x2227u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2228u; break;
        case 0x2228u:
            vm->cpu.ip = 0x2228u;
            st = pr_vm_call_far(vm, 0x222Du, 0x00B0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x222Du:
            vm->cpu.ip = 0x222Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x222Fu; break;
        case 0x222Fu:
            vm->cpu.ip = 0x222Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x2250u : 0x2231u; break;
        case 0x2231u:
            vm->cpu.ip = 0x2231u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x2235u; break;
        case 0x2235u:
            vm->cpu.ip = 0x2235u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x2239u; break;
        case 0x2239u:
            vm->cpu.ip = 0x2239u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x223Bu; break;
        case 0x223Bu:
            vm->cpu.ip = 0x223Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x223Cu; break;
        case 0x223Cu:
            vm->cpu.ip = 0x223Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x223Fu; break;
        case 0x223Fu:
            vm->cpu.ip = 0x223Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2240u; break;
        case 0x2240u:
            vm->cpu.ip = 0x2240u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2241u; break;
        case 0x2241u:
            vm->cpu.ip = 0x2241u;
            vm->cpu.di = (uint16_t)(0x220Fu);
            pc = 0x2244u; break;
        case 0x2244u:
            vm->cpu.ip = 0x2244u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2245u; break;
        case 0x2245u:
            vm->cpu.ip = 0x2245u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2246u; break;
        case 0x2246u:
            vm->cpu.ip = 0x2246u;
            st = pr_vm_call_far(vm, 0x224Bu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x224Bu:
            vm->cpu.ip = 0x224Bu;
            st = pr_vm_call_far(vm, 0x2250u, 0x00BAu, 0x1FEBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2250u:
            vm->cpu.ip = 0x2250u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2252u; break;
        case 0x2252u:
            vm->cpu.ip = 0x2252u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2253u; break;
        case 0x2253u:
            vm->cpu.ip = 0x2253u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2217(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2217(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
