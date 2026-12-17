#include "poolrad/batch16a_vm.h"

/* OVL_001E_0928: canonical_seg=0x001E entry=0x0928 reachable_end=0x09B5 (141 code B, 175 bound B) */
pr_vm_status pr_vm_body_ovl_001e_0928(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0928u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0929u; break;
        case 0x0929u:
            vm->cpu.ip = 0x0929u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x092Bu; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0114u));
            pc = 0x092Fu; break;
        case 0x092Fu:
            vm->cpu.ip = 0x092Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFCu), (uint8_t)(0x00u));
            pc = 0x0934u; break;
        case 0x0934u:
            vm->cpu.ip = 0x0934u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(0x59u));
            pc = 0x0939u; break;
        case 0x0939u:
            vm->cpu.ip = 0x0939u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x093Du; break;
        case 0x093Du:
            vm->cpu.ip = 0x093Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x0943u; break;
        case 0x0943u:
            vm->cpu.ip = 0x0943u;
            pc = pr_cc_e(&vm->cpu) ? 0x095Du : 0x0945u; break;
        case 0x0945u:
            vm->cpu.ip = 0x0945u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0949u; break;
        case 0x0949u:
            vm->cpu.ip = 0x0949u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x094Au; break;
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x094Bu; break;
        case 0x094Bu:
            vm->cpu.ip = 0x094Bu;
            vm->cpu.di = (uint16_t)(0x090Au);
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x094Fu; break;
        case 0x094Fu:
            vm->cpu.ip = 0x094Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0950u; break;
        case 0x0950u:
            vm->cpu.ip = 0x0950u;
            st = pr_vm_call_far(vm, 0x0955u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0955u:
            vm->cpu.ip = 0x0955u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0956u; break;
        case 0x0956u:
            vm->cpu.ip = 0x0956u;
            st = pr_vm_call_near(vm, 0x0959u, 0x0013u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x095Du; break;
        case 0x095Du:
            vm->cpu.ip = 0x095Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x0962u; break;
        case 0x0962u:
            vm->cpu.ip = 0x0962u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09B1u : 0x0964u; break;
        case 0x0964u:
            vm->cpu.ip = 0x0964u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEECu));
            pc = 0x0968u; break;
        case 0x0968u:
            vm->cpu.ip = 0x0968u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0969u; break;
        case 0x0969u:
            vm->cpu.ip = 0x0969u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x096Au; break;
        case 0x096Au:
            vm->cpu.ip = 0x096Au;
            vm->cpu.di = (uint16_t)(0x0919u);
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x096Eu; break;
        case 0x096Eu:
            vm->cpu.ip = 0x096Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x096Fu; break;
        case 0x096Fu:
            vm->cpu.ip = 0x096Fu;
            st = pr_vm_call_far(vm, 0x0974u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0974u:
            vm->cpu.ip = 0x0974u;
            vm->cpu.ax = (uint16_t)(0x07D0u);
            pc = 0x0977u; break;
        case 0x0977u:
            vm->cpu.ip = 0x0977u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0978u; break;
        case 0x0978u:
            vm->cpu.ip = 0x0978u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0979u; break;
        case 0x0979u:
            vm->cpu.ip = 0x0979u;
            st = pr_vm_call_near(vm, 0x097Cu, 0x00BFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x097Cu:
            vm->cpu.ip = 0x097Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0980u; break;
        case 0x0980u:
            vm->cpu.ip = 0x0980u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09B1u : 0x0987u; break;
        case 0x0987u:
            vm->cpu.ip = 0x0987u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x098Bu; break;
        case 0x098Bu:
            vm->cpu.ip = 0x098Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x0991u; break;
        case 0x0991u:
            vm->cpu.ip = 0x0991u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09B1u : 0x0993u; break;
        case 0x0993u:
            vm->cpu.ip = 0x0993u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0997u; break;
        case 0x0997u:
            vm->cpu.ip = 0x0997u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Cu), (uint8_t)(0x00u));
            pc = 0x099Du; break;
        case 0x099Du:
            vm->cpu.ip = 0x099Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x09A1u; break;
        case 0x09A1u:
            vm->cpu.ip = 0x09A1u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Du), (uint8_t)(0x01u));
            pc = 0x09A7u; break;
        case 0x09A7u:
            vm->cpu.ip = 0x09A7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x09ABu; break;
        case 0x09ABu:
            vm->cpu.ip = 0x09ABu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu), (uint8_t)(0x01u));
            pc = 0x09B1u; break;
        case 0x09B1u:
            vm->cpu.ip = 0x09B1u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x09B3u; break;
        case 0x09B3u:
            vm->cpu.ip = 0x09B3u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x09B4u; break;
        case 0x09B4u:
            vm->cpu.ip = 0x09B4u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_0928(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_001e_0928(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
