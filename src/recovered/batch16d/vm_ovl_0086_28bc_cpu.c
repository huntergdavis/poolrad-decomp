#include "poolrad/batch16d_vm.h"

/* OVL_0086_28BC: canonical_seg=0x0086 entry=0x28BC reachable_end=0x295B (159 code B, 159 bound B) */
pr_vm_status pr_vm_body_ovl_0086_28bc(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x28BCu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x28BCu:
            vm->cpu.ip = 0x28BCu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x28BDu; break;
        case 0x28BDu:
            vm->cpu.ip = 0x28BDu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x28BFu; break;
        case 0x28BFu:
            vm->cpu.ip = 0x28BFu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0008u));
            pc = 0x28C2u; break;
        case 0x28C2u:
            vm->cpu.ip = 0x28C2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x28C5u; break;
        case 0x28C5u:
            vm->cpu.ip = 0x28C5u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x28C9u; break;
        case 0x28C9u:
            vm->cpu.ip = 0x28C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x28CCu; break;
        case 0x28CCu:
            vm->cpu.ip = 0x28CCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x28CDu; break;
        case 0x28CDu:
            vm->cpu.ip = 0x28CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x28D0u; break;
        case 0x28D0u:
            vm->cpu.ip = 0x28D0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x28D1u; break;
        case 0x28D1u:
            vm->cpu.ip = 0x28D1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x28D4u; break;
        case 0x28D4u:
            vm->cpu.ip = 0x28D4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x28D5u; break;
        case 0x28D5u:
            vm->cpu.ip = 0x28D5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x28D6u; break;
        case 0x28D6u:
            vm->cpu.ip = 0x28D6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x28D9u; break;
        case 0x28D9u:
            vm->cpu.ip = 0x28D9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x28DAu; break;
        case 0x28DAu:
            vm->cpu.ip = 0x28DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x28DBu; break;
        case 0x28DBu:
            vm->cpu.ip = 0x28DBu;
            st = pr_vm_call_far(vm, 0x28E0u, 0x03E0u, 0x003Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x28E0u:
            vm->cpu.ip = 0x28E0u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x28E4u; break;
        case 0x28E4u:
            vm->cpu.ip = 0x28E4u;
            pc = pr_cc_be(&vm->cpu) ? 0x28FFu : 0x28E6u; break;
        case 0x28E6u:
            vm->cpu.ip = 0x28E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x28E9u; break;
        case 0x28E9u:
            vm->cpu.ip = 0x28E9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x28EBu; break;
        case 0x28EBu:
            vm->cpu.ip = 0x28EBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x28EDu; break;
        case 0x28EDu:
            vm->cpu.ip = 0x28EDu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x28EFu; break;
        case 0x28EFu:
            vm->cpu.ip = 0x28EFu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x28F1u; break;
        case 0x28F1u:
            vm->cpu.ip = 0x28F1u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x2744u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x28F6u; break;
        case 0x28F6u:
            vm->cpu.ip = 0x28F6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x28FFu : 0x28F8u; break;
        case 0x28F8u:
            vm->cpu.ip = 0x28F8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x28FBu; break;
        case 0x28FBu:
            vm->cpu.ip = 0x28FBu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x28FFu; break;
        case 0x28FFu:
            vm->cpu.ip = 0x28FFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2903u; break;
        case 0x2903u:
            vm->cpu.ip = 0x2903u;
            pc = pr_cc_be(&vm->cpu) ? 0x2955u : 0x2905u; break;
        case 0x2905u:
            vm->cpu.ip = 0x2905u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x2908u; break;
        case 0x2908u:
            vm->cpu.ip = 0x2908u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x290Au; break;
        case 0x290Au:
            vm->cpu.ip = 0x290Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x290Cu; break;
        case 0x290Cu:
            vm->cpu.ip = 0x290Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x290Eu; break;
        case 0x290Eu:
            vm->cpu.ip = 0x290Eu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x2910u; break;
        case 0x2910u:
            vm->cpu.ip = 0x2910u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65B9u)));
            pc = 0x2914u; break;
        case 0x2914u:
            vm->cpu.ip = 0x2914u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x65BBu)));
            pc = 0x2918u; break;
        case 0x2918u:
            vm->cpu.ip = 0x2918u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x291Bu; break;
        case 0x291Bu:
            vm->cpu.ip = 0x291Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x291Eu; break;
        case 0x291Eu:
            vm->cpu.ip = 0x291Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x0Cu));
            pc = 0x2923u; break;
        case 0x2923u:
            vm->cpu.ip = 0x2923u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x2926u; break;
        case 0x2926u:
            vm->cpu.ip = 0x2926u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2929u; break;
        case 0x2929u:
            vm->cpu.ip = 0x2929u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x292Cu; break;
        case 0x292Cu:
            vm->cpu.ip = 0x292Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x292Du; break;
        case 0x292Du:
            vm->cpu.ip = 0x292Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x292Fu; break;
        case 0x292Fu:
            vm->cpu.ip = 0x292Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2930u; break;
        case 0x2930u:
            vm->cpu.ip = 0x2930u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x2933u; break;
        case 0x2933u:
            vm->cpu.ip = 0x2933u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2936u; break;
        case 0x2936u:
            vm->cpu.ip = 0x2936u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x2939u; break;
        case 0x2939u:
            vm->cpu.ip = 0x2939u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x293Au; break;
        case 0x293Au:
            vm->cpu.ip = 0x293Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x293Cu; break;
        case 0x293Cu:
            vm->cpu.ip = 0x293Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x293Du; break;
        case 0x293Du:
            vm->cpu.ip = 0x293Du;
            st = pr_vm_call_far(vm, 0x2942u, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2942u:
            vm->cpu.ip = 0x2942u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2943u; break;
        case 0x2943u:
            vm->cpu.ip = 0x2943u;
            st = pr_vm_call_far(vm, 0x2948u, 0x00B0u, 0x007Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2948u:
            vm->cpu.ip = 0x2948u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x13u));
            pc = 0x294Au; break;
        case 0x294Au:
            vm->cpu.ip = 0x294Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x294Bu; break;
        case 0x294Bu:
            vm->cpu.ip = 0x294Bu;
            st = pr_vm_call_far(vm, 0x2950u, 0x00BAu, 0x19DEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2950u:
            vm->cpu.ip = 0x2950u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6819u), (uint8_t)(0x00u));
            pc = 0x2955u; break;
        case 0x2955u:
            vm->cpu.ip = 0x2955u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2957u; break;
        case 0x2957u:
            vm->cpu.ip = 0x2957u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2958u; break;
        case 0x2958u:
            vm->cpu.ip = 0x2958u;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_28bc(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_28bc(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
