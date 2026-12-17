#include "poolrad/batch16d_vm.h"

/* OVL_0086_2BB7: canonical_seg=0x0086 entry=0x2BB7 reachable_end=0x2BFF (72 code B, 82 bound B) */
pr_vm_status pr_vm_body_ovl_0086_2bb7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2BB7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2BB7u:
            vm->cpu.ip = 0x2BB7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2BB8u; break;
        case 0x2BB8u:
            vm->cpu.ip = 0x2BB8u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2BBAu; break;
        case 0x2BBAu:
            vm->cpu.ip = 0x2BBAu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x2BBDu; break;
        case 0x2BBDu:
            vm->cpu.ip = 0x2BBDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x2BC0u; break;
        case 0x2BC0u:
            vm->cpu.ip = 0x2BC0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BC1u; break;
        case 0x2BC1u:
            vm->cpu.ip = 0x2BC1u;
            st = pr_vm_call_far(vm, 0x2BC6u, 0x00BAu, 0x26C2u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BC6u:
            vm->cpu.ip = 0x2BC6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BC7u; break;
        case 0x2BC7u:
            vm->cpu.ip = 0x2BC7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x06u));
            pc = 0x2BC9u; break;
        case 0x2BC9u:
            vm->cpu.ip = 0x2BC9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BCAu; break;
        case 0x2BCAu:
            vm->cpu.ip = 0x2BCAu;
            st = pr_vm_call_far(vm, 0x2BCFu, 0x00B0u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BCFu:
            vm->cpu.ip = 0x2BCFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x2BD2u; break;
        case 0x2BD2u:
            vm->cpu.ip = 0x2BD2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DB9u))));
            pc = 0x2BD5u; break;
        case 0x2BD5u:
            vm->cpu.ip = 0x2BD5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BD6u; break;
        case 0x2BD6u:
            vm->cpu.ip = 0x2BD6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6DBAu))));
            pc = 0x2BD9u; break;
        case 0x2BD9u:
            vm->cpu.ip = 0x2BD9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BDAu; break;
        case 0x2BDAu:
            vm->cpu.ip = 0x2BDAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2BDDu; break;
        case 0x2BDDu:
            vm->cpu.ip = 0x2BDDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BDEu; break;
        case 0x2BDEu:
            vm->cpu.ip = 0x2BDEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2BE0u; break;
        case 0x2BE0u:
            vm->cpu.ip = 0x2BE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BE1u; break;
        case 0x2BE1u:
            vm->cpu.ip = 0x2BE1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x2BE4u; break;
        case 0x2BE4u:
            vm->cpu.ip = 0x2BE4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2BE5u; break;
        case 0x2BE5u:
            vm->cpu.ip = 0x2BE5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2BE6u; break;
        case 0x2BE6u:
            vm->cpu.ip = 0x2BE6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2BE7u; break;
        case 0x2BE7u:
            vm->cpu.ip = 0x2BE7u;
            st = pr_vm_call_near(vm, 0x2BEAu, 0x28BCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BEAu:
            vm->cpu.ip = 0x2BEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x2BECu; break;
        case 0x2BECu:
            vm->cpu.ip = 0x2BECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BEDu; break;
        case 0x2BEDu:
            vm->cpu.ip = 0x2BEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2BF0u; break;
        case 0x2BF0u:
            vm->cpu.ip = 0x2BF0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BF1u; break;
        case 0x2BF1u:
            vm->cpu.ip = 0x2BF1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x2BF3u; break;
        case 0x2BF3u:
            vm->cpu.ip = 0x2BF3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BF4u; break;
        case 0x2BF4u:
            vm->cpu.ip = 0x2BF4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x2BF6u; break;
        case 0x2BF6u:
            vm->cpu.ip = 0x2BF6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2BF7u; break;
        case 0x2BF7u:
            vm->cpu.ip = 0x2BF7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2BF8u; break;
        case 0x2BF8u:
            vm->cpu.ip = 0x2BF8u;
            st = pr_vm_call_near(vm, 0x2BFBu, 0x295Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2BFBu:
            vm->cpu.ip = 0x2BFBu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2BFDu; break;
        case 0x2BFDu:
            vm->cpu.ip = 0x2BFDu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2BFEu; break;
        case 0x2BFEu:
            vm->cpu.ip = 0x2BFEu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_2bb7(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_2bb7(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
