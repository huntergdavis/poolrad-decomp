#include "poolrad/batch16d_vm.h"

/* OVL_03B0_10D1: canonical_seg=0x03B0 entry=0x10D1 reachable_end=0x1140 (111 code B, 111 bound B) */
pr_vm_status pr_vm_body_ovl_03b0_10d1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10D1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10D1u:
            vm->cpu.ip = 0x10D1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x10D2u; break;
        case 0x10D2u:
            vm->cpu.ip = 0x10D2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x10D4u; break;
        case 0x10D4u:
            vm->cpu.ip = 0x10D4u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0034u));
            pc = 0x10D7u; break;
        case 0x10D7u:
            vm->cpu.ip = 0x10D7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x10DAu; break;
        case 0x10DAu:
            vm->cpu.ip = 0x10DAu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x10DBu; break;
        case 0x10DBu:
            vm->cpu.ip = 0x10DBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10DCu; break;
        case 0x10DCu:
            vm->cpu.ip = 0x10DCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x10DFu; break;
        case 0x10DFu:
            vm->cpu.ip = 0x10DFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10E0u; break;
        case 0x10E0u:
            vm->cpu.ip = 0x10E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10E1u; break;
        case 0x10E1u:
            vm->cpu.ip = 0x10E1u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x10E4u; break;
        case 0x10E4u:
            vm->cpu.ip = 0x10E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10E5u; break;
        case 0x10E5u:
            vm->cpu.ip = 0x10E5u;
            st = pr_vm_call_far(vm, 0x10EAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10EAu:
            vm->cpu.ip = 0x10EAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu), (uint8_t)(0x02u));
            pc = 0x10EFu; break;
        case 0x10EFu:
            vm->cpu.ip = 0x10EFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x10F2u; break;
        case 0x10F2u:
            vm->cpu.ip = 0x10F2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10F3u; break;
        case 0x10F3u:
            vm->cpu.ip = 0x10F3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10F4u; break;
        case 0x10F4u:
            vm->cpu.ip = 0x10F4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFCDu));
            pc = 0x10F7u; break;
        case 0x10F7u:
            vm->cpu.ip = 0x10F7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10F9u; break;
        case 0x10F9u:
            vm->cpu.ip = 0x10F9u;
            vm->cpu.di = (uint16_t)(0x10AAu);
            pc = 0x10FCu; break;
        case 0x10FCu:
            vm->cpu.ip = 0x10FCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x10FDu; break;
        case 0x10FDu:
            vm->cpu.ip = 0x10FDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x10FEu; break;
        case 0x10FEu:
            vm->cpu.ip = 0x10FEu;
            st = pr_vm_call_far(vm, 0x1103u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1103u:
            vm->cpu.ip = 0x1103u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x1106u; break;
        case 0x1106u:
            vm->cpu.ip = 0x1106u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1107u; break;
        case 0x1107u:
            vm->cpu.ip = 0x1107u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x110Au; break;
        case 0x110Au:
            vm->cpu.ip = 0x110Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x110Bu; break;
        case 0x110Bu:
            vm->cpu.ip = 0x110Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x110Eu; break;
        case 0x110Eu:
            vm->cpu.ip = 0x110Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x110Fu; break;
        case 0x110Fu:
            vm->cpu.ip = 0x110Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1111u; break;
        case 0x1111u:
            vm->cpu.ip = 0x1111u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1112u; break;
        case 0x1112u:
            vm->cpu.ip = 0x1112u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1114u; break;
        case 0x1114u:
            vm->cpu.ip = 0x1114u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1115u; break;
        case 0x1115u:
            vm->cpu.ip = 0x1115u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD5u));
            pc = 0x1118u; break;
        case 0x1118u:
            vm->cpu.ip = 0x1118u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1119u; break;
        case 0x1119u:
            vm->cpu.ip = 0x1119u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x111Au; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x111Bu; break;
        case 0x111Bu:
            vm->cpu.ip = 0x111Bu;
            st = pr_vm_call_near(vm, 0x111Eu, 0x03BDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x111Eu:
            vm->cpu.ip = 0x111Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1121u; break;
        case 0x1121u:
            vm->cpu.ip = 0x1121u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u))));
            pc = 0x1124u; break;
        case 0x1124u:
            vm->cpu.ip = 0x1124u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1125u; break;
        case 0x1125u:
            vm->cpu.ip = 0x1125u;
            vm->cpu.di = (uint16_t)(0x10B1u);
            pc = 0x1128u; break;
        case 0x1128u:
            vm->cpu.ip = 0x1128u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1129u; break;
        case 0x1129u:
            vm->cpu.ip = 0x1129u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x112Au; break;
        case 0x112Au:
            vm->cpu.ip = 0x112Au;
            st = pr_vm_call_far(vm, 0x112Fu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x112Fu:
            vm->cpu.ip = 0x112Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x10EFu : 0x1131u; break;
        case 0x1131u:
            vm->cpu.ip = 0x1131u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD4u))));
            pc = 0x1134u; break;
        case 0x1134u:
            vm->cpu.ip = 0x1134u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1137u; break;
        case 0x1137u:
            vm->cpu.ip = 0x1137u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x113Au; break;
        case 0x113Au:
            vm->cpu.ip = 0x113Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x113Cu; break;
        case 0x113Cu:
            vm->cpu.ip = 0x113Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x113Du; break;
        case 0x113Du:
            vm->cpu.ip = 0x113Du;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b0_10d1(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B0u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b0_10d1(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
