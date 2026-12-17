#include "poolrad/batch16a_vm.h"

/* OVL_0038_070F: canonical_seg=0x0038 entry=0x070F reachable_end=0x0764 (85 code B, 102 bound B) */
pr_vm_status pr_vm_body_ovl_0038_070f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x070Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x070Fu:
            vm->cpu.ip = 0x070Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0710u; break;
        case 0x0710u:
            vm->cpu.ip = 0x0710u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0712u; break;
        case 0x0712u:
            vm->cpu.ip = 0x0712u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x0715u; break;
        case 0x0715u:
            vm->cpu.ip = 0x0715u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0718u; break;
        case 0x0718u:
            vm->cpu.ip = 0x0718u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x071Du; break;
        case 0x071Du:
            vm->cpu.ip = 0x071Du;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0002u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0722u; break;
        case 0x0722u:
            vm->cpu.ip = 0x0722u;
            pc = pr_cc_e(&vm->cpu) ? 0x0744u : 0x0724u; break;
        case 0x0724u:
            vm->cpu.ip = 0x0724u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0727u; break;
        case 0x0727u:
            vm->cpu.ip = 0x0727u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x072Au; break;
        case 0x072Au:
            vm->cpu.ip = 0x072Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x072Du; break;
        case 0x072Du:
            vm->cpu.ip = 0x072Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x072Eu; break;
        case 0x072Eu:
            vm->cpu.ip = 0x072Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x072Fu; break;
        case 0x072Fu:
            vm->cpu.ip = 0x072Fu;
            vm->cpu.di = (uint16_t)(0x0703u);
            pc = 0x0732u; break;
        case 0x0732u:
            vm->cpu.ip = 0x0732u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0733u; break;
        case 0x0733u:
            vm->cpu.ip = 0x0733u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0734u; break;
        case 0x0734u:
            vm->cpu.ip = 0x0734u;
            st = pr_vm_call_far(vm, 0x0739u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0739u:
            vm->cpu.ip = 0x0739u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x073Cu; break;
        case 0x073Cu:
            vm->cpu.ip = 0x073Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x073Eu; break;
        case 0x073Eu:
            vm->cpu.ip = 0x073Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x073Fu; break;
        case 0x073Fu:
            vm->cpu.ip = 0x073Fu;
            st = pr_vm_call_far(vm, 0x0744u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0744u:
            vm->cpu.ip = 0x0744u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0747u; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x074Cu; break;
        case 0x074Cu:
            vm->cpu.ip = 0x074Cu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint8_t)(0x00u));
            pc = 0x0751u; break;
        case 0x0751u:
            vm->cpu.ip = 0x0751u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0754u; break;
        case 0x0754u:
            vm->cpu.ip = 0x0754u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x0759u; break;
        case 0x0759u:
            vm->cpu.ip = 0x0759u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0001u), (uint8_t)(0x00u));
            pc = 0x075Eu; break;
        case 0x075Eu:
            vm->cpu.ip = 0x075Eu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0760u; break;
        case 0x0760u:
            vm->cpu.ip = 0x0760u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0761u; break;
        case 0x0761u:
            vm->cpu.ip = 0x0761u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_070f(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0038_070f(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
