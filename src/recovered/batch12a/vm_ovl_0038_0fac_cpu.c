#include "poolrad/batch12a_vm.h"

/* OVL_0038_0FAC: canonical_seg=0x0038 entry=0x0FAC reachable_end=0x101D (113 code B, 113 bound B) */
pr_vm_status pr_vm_body_ovl_0038_0fac(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0FACu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0FACu:
            vm->cpu.ip = 0x0FACu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0FADu; break;
        case 0x0FADu:
            vm->cpu.ip = 0x0FADu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0FAFu; break;
        case 0x0FAFu:
            vm->cpu.ip = 0x0FAFu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Au));
            pc = 0x0FB2u; break;
        case 0x0FB2u:
            vm->cpu.ip = 0x0FB2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0FB6u; break;
        case 0x0FB6u:
            vm->cpu.ip = 0x0FB6u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x0FBBu; break;
        case 0x0FBBu:
            vm->cpu.ip = 0x0FBBu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x0FC0u; break;
        case 0x0FC0u:
            vm->cpu.ip = 0x0FC0u;
            pc = pr_cc_e(&vm->cpu) ? 0x1017u : 0x0FC2u; break;
        case 0x0FC2u:
            vm->cpu.ip = 0x0FC2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0FC6u; break;
        case 0x0FC6u:
            vm->cpu.ip = 0x0FC6u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0FCAu; break;
        case 0x0FCAu:
            vm->cpu.ip = 0x0FCAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0FCDu; break;
        case 0x0FCDu:
            vm->cpu.ip = 0x0FCDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0FD0u; break;
        case 0x0FD0u:
            vm->cpu.ip = 0x0FD0u;
            st = pr_vm_call_far(vm, 0x0FD5u, 0x00BAu, 0x255Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FD5u:
            vm->cpu.ip = 0x0FD5u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0FD7u; break;
        case 0x0FD7u:
            vm->cpu.ip = 0x0FD7u;
            pc = pr_cc_be(&vm->cpu) ? 0x1017u : 0x0FD9u; break;
        case 0x0FD9u:
            vm->cpu.ip = 0x0FD9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0FDBu; break;
        case 0x0FDBu:
            vm->cpu.ip = 0x0FDBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FDCu; break;
        case 0x0FDCu:
            vm->cpu.ip = 0x0FDCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x0FDEu; break;
        case 0x0FDEu:
            vm->cpu.ip = 0x0FDEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0FDFu; break;
        case 0x0FDFu:
            vm->cpu.ip = 0x0FDFu;
            st = pr_vm_call_far(vm, 0x0FE4u, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FE4u:
            vm->cpu.ip = 0x0FE4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0FE7u; break;
        case 0x0FE7u:
            vm->cpu.ip = 0x0FE7u;
            pc = pr_cc_a(&vm->cpu) ? 0x1017u : 0x0FE9u; break;
        case 0x0FE9u:
            vm->cpu.ip = 0x0FE9u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0FECu; break;
        case 0x0FECu:
            vm->cpu.ip = 0x0FECu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0FEFu; break;
        case 0x0FEFu:
            vm->cpu.ip = 0x0FEFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x0FF2u; break;
        case 0x0FF2u:
            vm->cpu.ip = 0x0FF2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0FF3u; break;
        case 0x0FF3u:
            vm->cpu.ip = 0x0FF3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FF4u; break;
        case 0x0FF4u:
            vm->cpu.ip = 0x0FF4u;
            vm->cpu.di = (uint16_t)(0x0FA2u);
            pc = 0x0FF7u; break;
        case 0x0FF7u:
            vm->cpu.ip = 0x0FF7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0FF8u; break;
        case 0x0FF8u:
            vm->cpu.ip = 0x0FF8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0FF9u; break;
        case 0x0FF9u:
            vm->cpu.ip = 0x0FF9u;
            st = pr_vm_call_far(vm, 0x0FFEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0FFEu:
            vm->cpu.ip = 0x0FFEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x1000u; break;
        case 0x1000u:
            vm->cpu.ip = 0x1000u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1001u; break;
        case 0x1001u:
            vm->cpu.ip = 0x1001u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x1003u; break;
        case 0x1003u:
            vm->cpu.ip = 0x1003u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1004u; break;
        case 0x1004u:
            vm->cpu.ip = 0x1004u;
            st = pr_vm_call_far(vm, 0x1009u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1009u:
            vm->cpu.ip = 0x1009u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6818u), (uint8_t)(0x00u));
            pc = 0x100Eu; break;
        case 0x100Eu:
            vm->cpu.ip = 0x100Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6822u), (uint8_t)(0xFFu));
            pc = 0x1013u; break;
        case 0x1013u:
            vm->cpu.ip = 0x1013u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6823u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x1017u; break;
        case 0x1017u:
            vm->cpu.ip = 0x1017u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x1019u; break;
        case 0x1019u:
            vm->cpu.ip = 0x1019u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x101Au; break;
        case 0x101Au:
            vm->cpu.ip = 0x101Au;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_0fac(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_0fac(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
