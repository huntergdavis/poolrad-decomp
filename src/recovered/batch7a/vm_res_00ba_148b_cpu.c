#include "poolrad/batch7a_vm.h"

/* RES_00BA_148B: canonical_seg=0x00BA entry=0x148B reachable_end=0x14CE (67 code B, 126 bound B) */
pr_vm_status pr_vm_body_res_00ba_148b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x148Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x148Bu:
            vm->cpu.ip = 0x148Bu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x148Cu; break;
        case 0x148Cu:
            vm->cpu.ip = 0x148Cu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x148Eu; break;
        case 0x148Eu:
            vm->cpu.ip = 0x148Eu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x1491u; break;
        case 0x1491u:
            vm->cpu.ip = 0x1491u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x1495u; break;
        case 0x1495u:
            vm->cpu.ip = 0x1495u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x1499u; break;
        case 0x1499u:
            vm->cpu.ip = 0x1499u;
            pc = pr_cc_a(&vm->cpu) ? 0x14C8u : 0x149Bu; break;
        case 0x149Bu:
            vm->cpu.ip = 0x149Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x149Eu; break;
        case 0x149Eu:
            vm->cpu.ip = 0x149Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14A0u; break;
        case 0x14A0u:
            vm->cpu.ip = 0x14A0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x14A4u; break;
        case 0x14A4u:
            vm->cpu.ip = 0x14A4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x14A6u; break;
        case 0x14A6u:
            vm->cpu.ip = 0x14A6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x14AAu; break;
        case 0x14AAu:
            vm->cpu.ip = 0x14AAu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x14ADu; break;
        case 0x14ADu:
            vm->cpu.ip = 0x14ADu;
            pc = pr_cc_ne(&vm->cpu) ? 0x14C3u : 0x14AFu; break;
        case 0x14AFu:
            vm->cpu.ip = 0x14AFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x14B2u; break;
        case 0x14B2u:
            vm->cpu.ip = 0x14B2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x14B4u; break;
        case 0x14B4u:
            vm->cpu.ip = 0x14B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x14B8u; break;
        case 0x14B8u:
            vm->cpu.ip = 0x14B8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x14BAu; break;
        case 0x14BAu:
            vm->cpu.ip = 0x14BAu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u), (uint8_t)(0x00u));
            pc = 0x14BFu; break;
        case 0x14BFu:
            vm->cpu.ip = 0x14BFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x15u));
            pc = 0x14C3u; break;
        case 0x14C3u:
            vm->cpu.ip = 0x14C3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x14C6u; break;
        case 0x14C6u:
            vm->cpu.ip = 0x14C6u;
            pc = 0x1495u; break;
        case 0x14C8u:
            vm->cpu.ip = 0x14C8u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x14CAu; break;
        case 0x14CAu:
            vm->cpu.ip = 0x14CAu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x14CBu; break;
        case 0x14CBu:
            vm->cpu.ip = 0x14CBu;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_148b(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_148b(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
