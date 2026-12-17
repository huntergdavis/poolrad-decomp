#include "poolrad/batch16b_vm.h"

/* OVL_0038_30A5: canonical_seg=0x0038 entry=0x30A5 reachable_end=0x311B (118 code B, 143 bound B) */
pr_vm_status pr_vm_body_ovl_0038_30a5(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x30A5u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x30A5u:
            vm->cpu.ip = 0x30A5u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x30A6u; break;
        case 0x30A6u:
            vm->cpu.ip = 0x30A6u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x30A8u; break;
        case 0x30A8u:
            vm->cpu.ip = 0x30A8u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x30ABu; break;
        case 0x30ABu:
            vm->cpu.ip = 0x30ABu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x30AEu; break;
        case 0x30AEu:
            vm->cpu.ip = 0x30AEu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x30B1u; break;
        case 0x30B1u:
            vm->cpu.ip = 0x30B1u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x30B4u; break;
        case 0x30B4u:
            vm->cpu.ip = 0x30B4u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x30B7u; break;
        case 0x30B7u:
            vm->cpu.ip = 0x30B7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x30BBu; break;
        case 0x30BBu:
            vm->cpu.ip = 0x30BBu;
            pc = pr_cc_e(&vm->cpu) ? 0x30BFu : 0x30BDu; break;
        case 0x30BDu:
            vm->cpu.ip = 0x30BDu;
            pc = 0x3115u; break;
        case 0x30BFu:
            vm->cpu.ip = 0x30BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x30C2u; break;
        case 0x30C2u:
            vm->cpu.ip = 0x30C2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Du))));
            pc = 0x30C6u; break;
        case 0x30C6u:
            vm->cpu.ip = 0x30C6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x30C8u; break;
        case 0x30C8u:
            vm->cpu.ip = 0x30C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x30CBu; break;
        case 0x30CBu:
            vm->cpu.ip = 0x30CBu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00A0u)));
            pc = 0x30D0u; break;
        case 0x30D0u:
            vm->cpu.ip = 0x30D0u;
            pc = pr_cc_e(&vm->cpu) ? 0x3115u : 0x30D2u; break;
        case 0x30D2u:
            vm->cpu.ip = 0x30D2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x30D5u; break;
        case 0x30D5u:
            vm->cpu.ip = 0x30D5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0034u), (uint8_t)(0x00u));
            pc = 0x30DAu; break;
        case 0x30DAu:
            vm->cpu.ip = 0x30DAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x30DDu; break;
        case 0x30DDu:
            vm->cpu.ip = 0x30DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x003Du))));
            pc = 0x30E1u; break;
        case 0x30E1u:
            vm->cpu.ip = 0x30E1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x30E3u; break;
        case 0x30E3u:
            vm->cpu.ip = 0x30E3u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x30E5u; break;
        case 0x30E5u:
            vm->cpu.ip = 0x30E5u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x30E7u; break;
        case 0x30E7u:
            vm->cpu.ip = 0x30E7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x30EAu; break;
        case 0x30EAu:
            vm->cpu.ip = 0x30EAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x08u));
            pc = 0x30EFu; break;
        case 0x30EFu:
            vm->cpu.ip = 0x30EFu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x30F4u; break;
        case 0x30F4u:
            vm->cpu.ip = 0x30F4u;
            pc = pr_cc_ne(&vm->cpu) ? 0x30FBu : 0x30F6u; break;
        case 0x30F6u:
            vm->cpu.ip = 0x30F6u;
            st = pr_vm_call_far(vm, 0x30FBu, 0x00BAu, 0x2B88u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x30FBu:
            vm->cpu.ip = 0x30FBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x30FEu; break;
        case 0x30FEu:
            vm->cpu.ip = 0x30FEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3101u; break;
        case 0x3101u:
            vm->cpu.ip = 0x3101u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x3104u; break;
        case 0x3104u:
            vm->cpu.ip = 0x3104u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3105u; break;
        case 0x3105u:
            vm->cpu.ip = 0x3105u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3107u; break;
        case 0x3107u:
            vm->cpu.ip = 0x3107u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3108u; break;
        case 0x3108u:
            vm->cpu.ip = 0x3108u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x310Au; break;
        case 0x310Au:
            vm->cpu.ip = 0x310Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x310Bu; break;
        case 0x310Bu:
            vm->cpu.ip = 0x310Bu;
            st = pr_vm_call_far(vm, 0x3110u, 0x00B0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3110u:
            vm->cpu.ip = 0x3110u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6821u), (uint8_t)(0x01u));
            pc = 0x3115u; break;
        case 0x3115u:
            vm->cpu.ip = 0x3115u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x3117u; break;
        case 0x3117u:
            vm->cpu.ip = 0x3117u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x3118u; break;
        case 0x3118u:
            vm->cpu.ip = 0x3118u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_30a5(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_30a5(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
