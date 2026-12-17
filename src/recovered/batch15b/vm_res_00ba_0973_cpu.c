#include "poolrad/batch15b_vm.h"

/* RES_00BA_0973: canonical_seg=0x00BA entry=0x0973 reachable_end=0x09C9 (86 code B, 112 bound B) */
pr_vm_status pr_vm_body_res_00ba_0973(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0973u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0973u:
            vm->cpu.ip = 0x0973u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0974u; break;
        case 0x0974u:
            vm->cpu.ip = 0x0974u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0976u; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0102u));
            pc = 0x097Au; break;
        case 0x097Au:
            vm->cpu.ip = 0x097Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x097Du; break;
        case 0x097Du:
            vm->cpu.ip = 0x097Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x0982u; break;
        case 0x0982u:
            vm->cpu.ip = 0x0982u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0032u)));
            pc = 0x0989u; break;
        case 0x0989u:
            vm->cpu.ip = 0x0989u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0991u : 0x098Bu; break;
        case 0x098Bu:
            vm->cpu.ip = 0x098Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x0Eu));
            pc = 0x098Fu; break;
        case 0x098Fu:
            vm->cpu.ip = 0x098Fu;
            pc = 0x0995u; break;
        case 0x0991u:
            vm->cpu.ip = 0x0991u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x0Au));
            pc = 0x0995u; break;
        case 0x0995u:
            vm->cpu.ip = 0x0995u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0999u; break;
        case 0x0999u:
            vm->cpu.ip = 0x0999u;
            pc = pr_cc_e(&vm->cpu) ? 0x099Fu : 0x099Bu; break;
        case 0x099Bu:
            vm->cpu.ip = 0x099Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x0Du));
            pc = 0x099Fu; break;
        case 0x099Fu:
            vm->cpu.ip = 0x099Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x09A2u; break;
        case 0x09A2u:
            vm->cpu.ip = 0x09A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09A3u; break;
        case 0x09A3u:
            vm->cpu.ip = 0x09A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x09A6u; break;
        case 0x09A6u:
            vm->cpu.ip = 0x09A6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09A7u; break;
        case 0x09A7u:
            vm->cpu.ip = 0x09A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x09AAu; break;
        case 0x09AAu:
            vm->cpu.ip = 0x09AAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09ABu; break;
        case 0x09ABu:
            vm->cpu.ip = 0x09ABu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEFEu));
            pc = 0x09AFu; break;
        case 0x09AFu:
            vm->cpu.ip = 0x09AFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09B0u; break;
        case 0x09B0u:
            vm->cpu.ip = 0x09B0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09B1u; break;
        case 0x09B1u:
            vm->cpu.ip = 0x09B1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x09B4u; break;
        case 0x09B4u:
            vm->cpu.ip = 0x09B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x011Bu))));
            pc = 0x09B9u; break;
        case 0x09B9u:
            vm->cpu.ip = 0x09B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09BAu; break;
        case 0x09BAu:
            vm->cpu.ip = 0x09BAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09BBu; break;
        case 0x09BBu:
            vm->cpu.ip = 0x09BBu;
            st = pr_vm_call_near(vm, 0x09BEu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09BEu:
            vm->cpu.ip = 0x09BEu;
            st = pr_vm_call_far(vm, 0x09C3u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09C3u:
            vm->cpu.ip = 0x09C3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x09C5u; break;
        case 0x09C5u:
            vm->cpu.ip = 0x09C5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x09C6u; break;
        case 0x09C6u:
            vm->cpu.ip = 0x09C6u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_0973(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x00BAu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_00ba_0973(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
