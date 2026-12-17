#include "poolrad/batch16c_vm.h"

/* OVL_0086_136E: canonical_seg=0x0086 entry=0x136E reachable_end=0x13CC (94 code B, 106 bound B) */
pr_vm_status pr_vm_body_ovl_0086_136e(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x136Eu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x136Eu:
            vm->cpu.ip = 0x136Eu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x136Fu; break;
        case 0x136Fu:
            vm->cpu.ip = 0x136Fu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1371u; break;
        case 0x1371u:
            vm->cpu.ip = 0x1371u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x1374u; break;
        case 0x1374u:
            vm->cpu.ip = 0x1374u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6C94u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x1379u; break;
        case 0x1379u:
            vm->cpu.ip = 0x1379u;
            pc = pr_cc_be(&vm->cpu) ? 0x13C8u : 0x137Bu; break;
        case 0x137Bu:
            vm->cpu.ip = 0x137Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x137Fu; break;
        case 0x137Fu:
            vm->cpu.ip = 0x137Fu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x1383u; break;
        case 0x1383u:
            vm->cpu.ip = 0x1383u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1385u; break;
        case 0x1385u:
            vm->cpu.ip = 0x1385u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1386u; break;
        case 0x1386u:
            vm->cpu.ip = 0x1386u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1388u; break;
        case 0x1388u:
            vm->cpu.ip = 0x1388u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1389u; break;
        case 0x1389u:
            vm->cpu.ip = 0x1389u;
            st = pr_vm_call_far(vm, 0x138Eu, 0x00B0u, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x138Eu:
            vm->cpu.ip = 0x138Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1390u; break;
        case 0x1390u:
            vm->cpu.ip = 0x1390u;
            pc = pr_cc_ne(&vm->cpu) ? 0x13C8u : 0x1392u; break;
        case 0x1392u:
            vm->cpu.ip = 0x1392u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x1396u; break;
        case 0x1396u:
            vm->cpu.ip = 0x1396u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x139Au; break;
        case 0x139Au:
            vm->cpu.ip = 0x139Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Cu));
            pc = 0x139Cu; break;
        case 0x139Cu:
            vm->cpu.ip = 0x139Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x139Du; break;
        case 0x139Du:
            vm->cpu.ip = 0x139Du;
            st = pr_vm_call_far(vm, 0x13A2u, 0x00B0u, 0x006Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13A2u:
            vm->cpu.ip = 0x13A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x13A4u; break;
        case 0x13A4u:
            vm->cpu.ip = 0x13A4u;
            pc = pr_cc_e(&vm->cpu) ? 0x13C8u : 0x13A6u; break;
        case 0x13A6u:
            vm->cpu.ip = 0x13A6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C97u)));
            pc = 0x13AAu; break;
        case 0x13AAu:
            vm->cpu.ip = 0x13AAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6C95u)));
            pc = 0x13AEu; break;
        case 0x13AEu:
            vm->cpu.ip = 0x13AEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x13B1u; break;
        case 0x13B1u:
            vm->cpu.ip = 0x13B1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x13B2u; break;
        case 0x13B2u:
            vm->cpu.ip = 0x13B2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13B3u; break;
        case 0x13B3u:
            vm->cpu.ip = 0x13B3u;
            vm->cpu.di = (uint16_t)(0x135Du);
            pc = 0x13B6u; break;
        case 0x13B6u:
            vm->cpu.ip = 0x13B6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x13B7u; break;
        case 0x13B7u:
            vm->cpu.ip = 0x13B7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x13B8u; break;
        case 0x13B8u:
            vm->cpu.ip = 0x13B8u;
            st = pr_vm_call_far(vm, 0x13BDu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13BDu:
            vm->cpu.ip = 0x13BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x13BFu; break;
        case 0x13BFu:
            vm->cpu.ip = 0x13BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13C0u; break;
        case 0x13C0u:
            vm->cpu.ip = 0x13C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x13C2u; break;
        case 0x13C2u:
            vm->cpu.ip = 0x13C2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x13C3u; break;
        case 0x13C3u:
            vm->cpu.ip = 0x13C3u;
            st = pr_vm_call_far(vm, 0x13C8u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13C8u:
            vm->cpu.ip = 0x13C8u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x13CAu; break;
        case 0x13CAu:
            vm->cpu.ip = 0x13CAu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x13CBu; break;
        case 0x13CBu:
            vm->cpu.ip = 0x13CBu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_136e(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_136e(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
