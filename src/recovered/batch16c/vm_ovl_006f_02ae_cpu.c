#include "poolrad/batch16c_vm.h"

/* OVL_006F_02AE: canonical_seg=0x006F entry=0x02AE reachable_end=0x032F (129 code B, 129 bound B) */
pr_vm_status pr_vm_body_ovl_006f_02ae(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x02AEu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x02AEu:
            vm->cpu.ip = 0x02AEu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x02AFu; break;
        case 0x02AFu:
            vm->cpu.ip = 0x02AFu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x02B1u; break;
        case 0x02B1u:
            vm->cpu.ip = 0x02B1u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0202u));
            pc = 0x02B5u; break;
        case 0x02B5u:
            vm->cpu.ip = 0x02B5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x02B9u; break;
        case 0x02B9u:
            vm->cpu.ip = 0x02B9u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02BAu; break;
        case 0x02BAu:
            vm->cpu.ip = 0x02BAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02BBu; break;
        case 0x02BBu:
            vm->cpu.ip = 0x02BBu;
            vm->cpu.di = (uint16_t)(0x537Au);
            pc = 0x02BEu; break;
        case 0x02BEu:
            vm->cpu.ip = 0x02BEu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x02BFu; break;
        case 0x02BFu:
            vm->cpu.ip = 0x02BFu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02C0u; break;
        case 0x02C0u:
            vm->cpu.ip = 0x02C0u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x02C3u; break;
        case 0x02C3u:
            vm->cpu.ip = 0x02C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02C4u; break;
        case 0x02C4u:
            vm->cpu.ip = 0x02C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x537Au))));
            pc = 0x02C7u; break;
        case 0x02C7u:
            vm->cpu.ip = 0x02C7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02C9u; break;
        case 0x02C9u:
            vm->cpu.ip = 0x02C9u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x02CAu; break;
        case 0x02CAu:
            vm->cpu.ip = 0x02CAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02CBu; break;
        case 0x02CBu:
            vm->cpu.ip = 0x02CBu;
            st = pr_vm_call_far(vm, 0x02D0u, 0x0AF8u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02D0u:
            vm->cpu.ip = 0x02D0u;
            st = pr_vm_call_far(vm, 0x02D5u, 0x0AF8u, 0x17D6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02D5u:
            vm->cpu.ip = 0x02D5u;
            st = pr_vm_call_far(vm, 0x02DAu, 0x0AF8u, 0x04A2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.ax));
            pc = 0x02DDu; break;
        case 0x02DDu:
            vm->cpu.ip = 0x02DDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x02E1u; break;
        case 0x02E1u:
            vm->cpu.ip = 0x02E1u;
            pc = pr_cc_e(&vm->cpu) ? 0x031Fu : 0x02E3u; break;
        case 0x02E3u:
            vm->cpu.ip = 0x02E3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0005u); }
            pc = 0x02E7u; break;
        case 0x02E7u:
            vm->cpu.ip = 0x02E7u;
            pc = pr_cc_e(&vm->cpu) ? 0x031Fu : 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x02EBu; break;
        case 0x02EBu:
            vm->cpu.ip = 0x02EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x02ECu; break;
        case 0x02ECu:
            vm->cpu.ip = 0x02ECu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFEu));
            pc = 0x02F0u; break;
        case 0x02F0u:
            vm->cpu.ip = 0x02F0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02F2u; break;
        case 0x02F2u:
            vm->cpu.ip = 0x02F2u;
            vm->cpu.di = (uint16_t)(0x029Au);
            pc = 0x02F5u; break;
        case 0x02F5u:
            vm->cpu.ip = 0x02F5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x02F6u; break;
        case 0x02F6u:
            vm->cpu.ip = 0x02F6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x02F7u; break;
        case 0x02F7u:
            vm->cpu.ip = 0x02F7u;
            st = pr_vm_call_far(vm, 0x02FCu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x02FCu:
            vm->cpu.ip = 0x02FCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x0300u; break;
        case 0x0300u:
            vm->cpu.ip = 0x0300u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0301u; break;
        case 0x0301u:
            vm->cpu.ip = 0x0301u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0302u; break;
        case 0x0302u:
            vm->cpu.ip = 0x0302u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x537Bu))));
            pc = 0x0305u; break;
        case 0x0305u:
            vm->cpu.ip = 0x0305u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0306u; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            st = pr_vm_call_far(vm, 0x030Bu, 0x0AF8u, 0x0C3Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            st = pr_vm_call_far(vm, 0x0310u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0310u:
            vm->cpu.ip = 0x0310u;
            vm->cpu.di = (uint16_t)(0x02ACu);
            pc = 0x0313u; break;
        case 0x0313u:
            vm->cpu.ip = 0x0313u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0314u; break;
        case 0x0314u:
            vm->cpu.ip = 0x0314u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0315u; break;
        case 0x0315u:
            vm->cpu.ip = 0x0315u;
            st = pr_vm_call_far(vm, 0x031Au, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            st = pr_vm_call_far(vm, 0x031Fu, 0x0709u, 0x0BF5u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0323u; break;
        case 0x0323u:
            vm->cpu.ip = 0x0323u;
            pc = pr_cc_e(&vm->cpu) ? 0x032Bu : 0x0325u; break;
        case 0x0325u:
            vm->cpu.ip = 0x0325u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0005u); }
            pc = 0x0329u; break;
        case 0x0329u:
            vm->cpu.ip = 0x0329u;
            pc = pr_cc_ne(&vm->cpu) ? 0x02B5u : 0x032Bu; break;
        case 0x032Bu:
            vm->cpu.ip = 0x032Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x032Du; break;
        case 0x032Du:
            vm->cpu.ip = 0x032Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x032Eu; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006f_02ae(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006f_02ae(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
