#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03CE_00F1: canonical_seg=0x03CE entry=0x00F1 reachable_end=0x014E (93 code B, 93 bound B) */
pr_vm_status pr_vm_body_ovl_03ce_00f1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x00F1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x00F1u:
            vm->cpu.ip = 0x00F1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x00F2u; break;
        case 0x00F2u:
            vm->cpu.ip = 0x00F2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x00F4u; break;
        case 0x00F4u:
            vm->cpu.ip = 0x00F4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0008u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x00F8u; break;
        case 0x00F8u:
            vm->cpu.ip = 0x00F8u;
            pc = pr_cc_be(&vm->cpu) ? 0x0124u : 0x00FAu; break;
        case 0x00FAu:
            vm->cpu.ip = 0x00FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x00FDu; break;
        case 0x00FDu:
            vm->cpu.ip = 0x00FDu;
            pr_vm_cbw(vm);
            pc = 0x00FEu; break;
        case 0x00FEu:
            vm->cpu.ip = 0x00FEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x00FFu; break;
        case 0x00FFu:
            vm->cpu.ip = 0x00FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0102u; break;
        case 0x0102u:
            vm->cpu.ip = 0x0102u;
            pr_vm_cbw(vm);
            pc = 0x0103u; break;
        case 0x0103u:
            vm->cpu.ip = 0x0103u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0104u; break;
        case 0x0104u:
            vm->cpu.ip = 0x0104u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0107u; break;
        case 0x0107u:
            vm->cpu.ip = 0x0107u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x0109u; break;
        case 0x0109u:
            vm->cpu.ip = 0x0109u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x010Au; break;
        case 0x010Au:
            vm->cpu.ip = 0x010Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x010Cu; break;
        case 0x010Cu:
            vm->cpu.ip = 0x010Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x010Du; break;
        case 0x010Du:
            vm->cpu.ip = 0x010Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E58u)));
            pc = 0x0111u; break;
        case 0x0111u:
            vm->cpu.ip = 0x0111u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E56u)));
            pc = 0x0115u; break;
        case 0x0115u:
            vm->cpu.ip = 0x0115u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x0119u; break;
        case 0x0119u:
            vm->cpu.ip = 0x0119u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x011Du; break;
        case 0x011Du:
            vm->cpu.ip = 0x011Du;
            st = pr_vm_call_far(vm, 0x0122u, 0x0464u, 0x08D4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0122u:
            vm->cpu.ip = 0x0122u;
            pc = 0x014Au; break;
        case 0x0124u:
            vm->cpu.ip = 0x0124u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0127u; break;
        case 0x0127u:
            vm->cpu.ip = 0x0127u;
            pr_vm_cbw(vm);
            pc = 0x0128u; break;
        case 0x0128u:
            vm->cpu.ip = 0x0128u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0129u; break;
        case 0x0129u:
            vm->cpu.ip = 0x0129u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x012Cu; break;
        case 0x012Cu:
            vm->cpu.ip = 0x012Cu;
            pr_vm_cbw(vm);
            pc = 0x012Du; break;
        case 0x012Du:
            vm->cpu.ip = 0x012Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x012Eu; break;
        case 0x012Eu:
            vm->cpu.ip = 0x012Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0131u; break;
        case 0x0131u:
            vm->cpu.ip = 0x0131u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0132u; break;
        case 0x0132u:
            vm->cpu.ip = 0x0132u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0134u; break;
        case 0x0134u:
            vm->cpu.ip = 0x0134u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0135u; break;
        case 0x0135u:
            vm->cpu.ip = 0x0135u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E54u)));
            pc = 0x0139u; break;
        case 0x0139u:
            vm->cpu.ip = 0x0139u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E52u)));
            pc = 0x013Du; break;
        case 0x013Du:
            vm->cpu.ip = 0x013Du;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A22u)));
            pc = 0x0141u; break;
        case 0x0141u:
            vm->cpu.ip = 0x0141u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A20u)));
            pc = 0x0145u; break;
        case 0x0145u:
            vm->cpu.ip = 0x0145u;
            st = pr_vm_call_far(vm, 0x014Au, 0x0464u, 0x08D4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x014Au:
            vm->cpu.ip = 0x014Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x014Bu; break;
        case 0x014Bu:
            vm->cpu.ip = 0x014Bu;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03ce_00f1(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03CEu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03ce_00f1(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
