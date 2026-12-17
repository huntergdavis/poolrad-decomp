#include "poolrad/batch16a_vm.h"

/* OVL_001E_0249: canonical_seg=0x001E entry=0x0249 reachable_end=0x02CF (134 code B, 164 bound B) */
pr_vm_status pr_vm_body_ovl_001e_0249(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0249u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x024Au; break;
        case 0x024Au:
            vm->cpu.ip = 0x024Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x024Cu; break;
        case 0x024Cu:
            vm->cpu.ip = 0x024Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0114u));
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint8_t)(0x00u));
            pc = 0x0255u; break;
        case 0x0255u:
            vm->cpu.ip = 0x0255u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(0x59u));
            pc = 0x025Au; break;
        case 0x025Au:
            vm->cpu.ip = 0x025Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0262u; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x21u));
            pc = 0x0264u; break;
        case 0x0264u:
            vm->cpu.ip = 0x0264u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFCu));
            pc = 0x0268u; break;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0269u; break;
        case 0x0269u:
            vm->cpu.ip = 0x0269u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x026Au; break;
        case 0x026Au:
            vm->cpu.ip = 0x026Au;
            st = pr_vm_call_far(vm, 0x026Fu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x026Fu:
            vm->cpu.ip = 0x026Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0271u; break;
        case 0x0271u:
            vm->cpu.ip = 0x0271u;
            pc = pr_cc_ne(&vm->cpu) ? 0x028Bu : 0x0273u; break;
        case 0x0273u:
            vm->cpu.ip = 0x0273u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEEDu));
            pc = 0x0277u; break;
        case 0x0277u:
            vm->cpu.ip = 0x0277u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0278u; break;
        case 0x0278u:
            vm->cpu.ip = 0x0278u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0279u; break;
        case 0x0279u:
            vm->cpu.ip = 0x0279u;
            vm->cpu.di = (uint16_t)(0x022Cu);
            pc = 0x027Cu; break;
        case 0x027Cu:
            vm->cpu.ip = 0x027Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x027Du; break;
        case 0x027Du:
            vm->cpu.ip = 0x027Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x027Eu; break;
        case 0x027Eu:
            vm->cpu.ip = 0x027Eu;
            st = pr_vm_call_far(vm, 0x0283u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0283u:
            vm->cpu.ip = 0x0283u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0284u; break;
        case 0x0284u:
            vm->cpu.ip = 0x0284u;
            st = pr_vm_call_near(vm, 0x0287u, 0x0013u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0287u:
            vm->cpu.ip = 0x0287u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x028Bu; break;
        case 0x028Bu:
            vm->cpu.ip = 0x028Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x0290u; break;
        case 0x0290u:
            vm->cpu.ip = 0x0290u;
            pc = pr_cc_ne(&vm->cpu) ? 0x02CBu : 0x0292u; break;
        case 0x0292u:
            vm->cpu.ip = 0x0292u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0296u; break;
        case 0x0296u:
            vm->cpu.ip = 0x0296u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0297u; break;
        case 0x0297u:
            vm->cpu.ip = 0x0297u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0298u; break;
        case 0x0298u:
            vm->cpu.ip = 0x0298u;
            vm->cpu.di = (uint16_t)(0x023Au);
            pc = 0x029Bu; break;
        case 0x029Bu:
            vm->cpu.ip = 0x029Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x029Cu; break;
        case 0x029Cu:
            vm->cpu.ip = 0x029Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x029Du; break;
        case 0x029Du:
            vm->cpu.ip = 0x029Du;
            st = pr_vm_call_far(vm, 0x02A2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02A2u:
            vm->cpu.ip = 0x02A2u;
            vm->cpu.ax = (uint16_t)(0x03E8u);
            pc = 0x02A5u; break;
        case 0x02A5u:
            vm->cpu.ip = 0x02A5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02A6u; break;
        case 0x02A6u:
            vm->cpu.ip = 0x02A6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02A7u; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            st = pr_vm_call_near(vm, 0x02AAu, 0x00BFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02AAu:
            vm->cpu.ip = 0x02AAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x02AEu; break;
        case 0x02AEu:
            vm->cpu.ip = 0x02AEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x02B3u; break;
        case 0x02B3u:
            vm->cpu.ip = 0x02B3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x02CBu : 0x02B5u; break;
        case 0x02B5u:
            vm->cpu.ip = 0x02B5u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x02B9u; break;
        case 0x02B9u:
            vm->cpu.ip = 0x02B9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x02BDu; break;
        case 0x02BDu:
            vm->cpu.ip = 0x02BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x21u));
            pc = 0x02BFu; break;
        case 0x02BFu:
            vm->cpu.ip = 0x02BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C0u; break;
        case 0x02C0u:
            vm->cpu.ip = 0x02C0u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x02C2u; break;
        case 0x02C2u:
            vm->cpu.ip = 0x02C2u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x02C4u; break;
        case 0x02C4u:
            vm->cpu.ip = 0x02C4u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x02C5u; break;
        case 0x02C5u:
            vm->cpu.ip = 0x02C5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C6u; break;
        case 0x02C6u:
            vm->cpu.ip = 0x02C6u;
            st = pr_vm_call_far(vm, 0x02CBu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02CBu:
            vm->cpu.ip = 0x02CBu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x02CDu; break;
        case 0x02CDu:
            vm->cpu.ip = 0x02CDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x02CEu; break;
        case 0x02CEu:
            vm->cpu.ip = 0x02CEu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_0249(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_0249(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
