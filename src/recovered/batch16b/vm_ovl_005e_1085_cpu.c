#include "poolrad/batch16b_vm.h"

/* OVL_005E_1085: canonical_seg=0x005E entry=0x1085 reachable_end=0x1130 (171 code B, 229 bound B) */
pr_vm_status pr_vm_body_ovl_005e_1085(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1085u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1085u:
            vm->cpu.ip = 0x1085u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1086u; break;
        case 0x1086u:
            vm->cpu.ip = 0x1086u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1088u; break;
        case 0x1088u:
            vm->cpu.ip = 0x1088u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x108Bu; break;
        case 0x108Bu:
            vm->cpu.ip = 0x108Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x108Fu; break;
        case 0x108Fu:
            vm->cpu.ip = 0x108Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1092u; break;
        case 0x1092u:
            vm->cpu.ip = 0x1092u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x1095u; break;
        case 0x1095u:
            vm->cpu.ip = 0x1095u;
            pc = pr_cc_ne(&vm->cpu) ? 0x109Au : 0x1097u; break;
        case 0x1097u:
            vm->cpu.ip = 0x1097u;
            pc = 0x1127u; break;
        case 0x109Au:
            vm->cpu.ip = 0x109Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x109Du; break;
        case 0x109Du:
            vm->cpu.ip = 0x109Du;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x10A0u; break;
        case 0x10A0u:
            vm->cpu.ip = 0x10A0u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x10A3u; break;
        case 0x10A3u:
            vm->cpu.ip = 0x10A3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x10B0u : 0x10A5u; break;
        case 0x10A5u:
            vm->cpu.ip = 0x10A5u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x10A8u; break;
        case 0x10A8u:
            vm->cpu.ip = 0x10A8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x10B0u : 0x10AAu; break;
        case 0x10AAu:
            vm->cpu.ip = 0x10AAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x10AEu; break;
        case 0x10AEu:
            vm->cpu.ip = 0x10AEu;
            pc = 0x1127u; break;
        case 0x10B0u:
            vm->cpu.ip = 0x10B0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x681Eu), (uint8_t)(0x00u));
            pc = 0x10B5u; break;
        case 0x10B5u:
            vm->cpu.ip = 0x10B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x10B7u; break;
        case 0x10B7u:
            vm->cpu.ip = 0x10B7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10B8u; break;
        case 0x10B8u:
            vm->cpu.ip = 0x10B8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x10BBu; break;
        case 0x10BBu:
            vm->cpu.ip = 0x10BBu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x10BEu; break;
        case 0x10BEu:
            vm->cpu.ip = 0x10BEu;
            st = pr_vm_call_far(vm, 0x10C3u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x10C3u:
            vm->cpu.ip = 0x10C3u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x681Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x10C8u; break;
        case 0x10C8u:
            vm->cpu.ip = 0x10C8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x111Au : 0x10CAu; break;
        case 0x10CAu:
            vm->cpu.ip = 0x10CAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x10CDu; break;
        case 0x10CDu:
            vm->cpu.ip = 0x10CDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x10D2u; break;
        case 0x10D2u:
            vm->cpu.ip = 0x10D2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x10D6u; break;
        case 0x10D6u:
            vm->cpu.ip = 0x10D6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x10DAu; break;
        case 0x10DAu:
            vm->cpu.ip = 0x10DAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x10DDu; break;
        case 0x10DDu:
            vm->cpu.ip = 0x10DDu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x10E0u; break;
        case 0x10E0u:
            vm->cpu.ip = 0x10E0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x10E3u; break;
        case 0x10E3u:
            vm->cpu.ip = 0x10E3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x10E6u; break;
        case 0x10E6u:
            vm->cpu.ip = 0x10E6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x10E9u; break;
        case 0x10E9u:
            vm->cpu.ip = 0x10E9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x10EEu; break;
        case 0x10EEu:
            vm->cpu.ip = 0x10EEu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x10F2u; break;
        case 0x10F2u:
            vm->cpu.ip = 0x10F2u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x10F6u; break;
        case 0x10F6u:
            vm->cpu.ip = 0x10F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x10F9u; break;
        case 0x10F9u:
            vm->cpu.ip = 0x10F9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x10FCu; break;
        case 0x10FCu:
            vm->cpu.ip = 0x10FCu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x10FFu; break;
        case 0x10FFu:
            vm->cpu.ip = 0x10FFu;
            st = pr_vm_call_far(vm, 0x1104u, 0x00B0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1104u:
            vm->cpu.ip = 0x1104u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x1107u; break;
        case 0x1107u:
            vm->cpu.ip = 0x1107u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu)));
            pc = 0x110Au; break;
        case 0x110Au:
            vm->cpu.ip = 0x110Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x110Du; break;
        case 0x110Du:
            vm->cpu.ip = 0x110Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x1112u; break;
        case 0x1112u:
            vm->cpu.ip = 0x1112u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x1116u; break;
        case 0x1116u:
            vm->cpu.ip = 0x1116u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.dx));
            pc = 0x111Au; break;
        case 0x111Au:
            vm->cpu.ip = 0x111Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x681Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x111Fu; break;
        case 0x111Fu:
            vm->cpu.ip = 0x111Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1121u; break;
        case 0x1121u:
            vm->cpu.ip = 0x1121u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1124u : 0x1123u; break;
        case 0x1123u:
            vm->cpu.ip = 0x1123u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x1124u; break;
        case 0x1124u:
            vm->cpu.ip = 0x1124u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1127u; break;
        case 0x1127u:
            vm->cpu.ip = 0x1127u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x112Au; break;
        case 0x112Au:
            vm->cpu.ip = 0x112Au;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x112Cu; break;
        case 0x112Cu:
            vm->cpu.ip = 0x112Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x112Du; break;
        case 0x112Du:
            vm->cpu.ip = 0x112Du;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_1085(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_1085(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
