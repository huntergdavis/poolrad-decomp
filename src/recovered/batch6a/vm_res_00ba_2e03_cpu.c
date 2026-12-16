#include "poolrad/recovered/batch6a_vm.h"

/* RES_00BA_2E03: canonical_seg=0x00BA entry=0x2E03 reachable_end=0x2E46 (67 code B, 67 bound B) */
pr_vm_status pr_vm_body_res_00ba_2e03(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2E03u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2E03u:
            vm->cpu.ip = 0x2E03u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2E04u; break;
        case 0x2E04u:
            vm->cpu.ip = 0x2E04u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2E06u; break;
        case 0x2E06u:
            vm->cpu.ip = 0x2E06u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x2E09u; break;
        case 0x2E09u:
            vm->cpu.ip = 0x2E09u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2E0Cu; break;
        case 0x2E0Cu:
            vm->cpu.ip = 0x2E0Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x2E11u; break;
        case 0x2E11u:
            vm->cpu.ip = 0x2E11u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x2E16u; break;
        case 0x2E16u:
            vm->cpu.ip = 0x2E16u;
            pc = pr_cc_e(&vm->cpu) ? 0x2E39u : 0x2E18u; break;
        case 0x2E18u:
            vm->cpu.ip = 0x2E18u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x2E1Bu; break;
        case 0x2E1Bu:
            vm->cpu.ip = 0x2E1Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x2E20u; break;
        case 0x2E20u:
            vm->cpu.ip = 0x2E20u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x2E24u; break;
        case 0x2E24u:
            vm->cpu.ip = 0x2E24u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x2E26u; break;
        case 0x2E26u:
            vm->cpu.ip = 0x2E26u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x2E28u; break;
        case 0x2E28u:
            vm->cpu.ip = 0x2E28u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2E2Au; break;
        case 0x2E2Au:
            vm->cpu.ip = 0x2E2Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x2E2Cu; break;
        case 0x2E2Cu:
            vm->cpu.ip = 0x2E2Cu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x558Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x2E31u; break;
        case 0x2E31u:
            vm->cpu.ip = 0x2E31u;
            pc = pr_cc_be(&vm->cpu) ? 0x2E39u : 0x2E33u; break;
        case 0x2E33u:
            vm->cpu.ip = 0x2E33u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x2E37u; break;
        case 0x2E37u:
            vm->cpu.ip = 0x2E37u;
            pc = 0x2E3Du; break;
        case 0x2E39u:
            vm->cpu.ip = 0x2E39u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x2E3Du; break;
        case 0x2E3Du:
            vm->cpu.ip = 0x2E3Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2E40u; break;
        case 0x2E40u:
            vm->cpu.ip = 0x2E40u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2E42u; break;
        case 0x2E42u:
            vm->cpu.ip = 0x2E42u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2E43u; break;
        case 0x2E43u:
            vm->cpu.ip = 0x2E43u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_2e03(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_2e03(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
