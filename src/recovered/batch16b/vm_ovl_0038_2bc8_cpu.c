#include "poolrad/batch16b_vm.h"

/* OVL_0038_2BC8: canonical_seg=0x0038 entry=0x2BC8 reachable_end=0x2C11 (73 code B, 84 bound B) */
pr_vm_status pr_vm_body_ovl_0038_2bc8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2BC8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2BC8u:
            vm->cpu.ip = 0x2BC8u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2BC9u; break;
        case 0x2BC9u:
            vm->cpu.ip = 0x2BC9u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2BCBu; break;
        case 0x2BCBu:
            vm->cpu.ip = 0x2BCBu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0004u));
            pc = 0x2BCEu; break;
        case 0x2BCEu:
            vm->cpu.ip = 0x2BCEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x2BD2u; break;
        case 0x2BD2u:
            vm->cpu.ip = 0x2BD2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x2BD7u; break;
        case 0x2BD7u:
            vm->cpu.ip = 0x2BD7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu)));
            pc = 0x2BDCu; break;
        case 0x2BDCu:
            vm->cpu.ip = 0x2BDCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x2BDFu; break;
        case 0x2BDFu:
            vm->cpu.ip = 0x2BDFu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x2BE2u; break;
        case 0x2BE2u:
            vm->cpu.ip = 0x2BE2u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2BE5u; break;
        case 0x2BE5u:
            vm->cpu.ip = 0x2BE5u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x2BE8u; break;
        case 0x2BE8u:
            vm->cpu.ip = 0x2BE8u;
            pc = pr_cc_e(&vm->cpu) ? 0x2C0Bu : 0x2BEAu; break;
        case 0x2BEAu:
            vm->cpu.ip = 0x2BEAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2BEDu; break;
        case 0x2BEDu:
            vm->cpu.ip = 0x2BEDu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x57u); }
            pc = 0x2BF2u; break;
        case 0x2BF2u:
            vm->cpu.ip = 0x2BF2u;
            pc = pr_cc_e(&vm->cpu) ? 0x2BFEu : 0x2BF4u; break;
        case 0x2BF4u:
            vm->cpu.ip = 0x2BF4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x2BF7u; break;
        case 0x2BF7u:
            vm->cpu.ip = 0x2BF7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x002Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x58u); }
            pc = 0x2BFCu; break;
        case 0x2BFCu:
            vm->cpu.ip = 0x2BFCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2C0Bu : 0x2BFEu; break;
        case 0x2BFEu:
            vm->cpu.ip = 0x2BFEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2C01u; break;
        case 0x2C01u:
            vm->cpu.ip = 0x2C01u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2C04u; break;
        case 0x2C04u:
            vm->cpu.ip = 0x2C04u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x32u));
            pc = 0x2C06u; break;
        case 0x2C06u:
            vm->cpu.ip = 0x2C06u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2C07u; break;
        case 0x2C07u:
            vm->cpu.ip = 0x2C07u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x2C08u; break;
        case 0x2C08u:
            vm->cpu.ip = 0x2C08u;
            st = pr_vm_call_near(vm, 0x2C0Bu, 0x0FACu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2C0Bu:
            vm->cpu.ip = 0x2C0Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2C0Du; break;
        case 0x2C0Du:
            vm->cpu.ip = 0x2C0Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2C0Eu; break;
        case 0x2C0Eu:
            vm->cpu.ip = 0x2C0Eu;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_2bc8(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_2bc8(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
