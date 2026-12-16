#include "poolrad/batch7a_vm.h"

/* RES_00BA_0B73: canonical_seg=0x00BA entry=0x0B73 reachable_end=0x0BB8 (69 code B, 69 bound B) */
pr_vm_status pr_vm_body_res_00ba_0b73(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0B73u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0B74u; break;
        case 0x0B74u:
            vm->cpu.ip = 0x0B74u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0B76u; break;
        case 0x0B76u:
            vm->cpu.ip = 0x0B76u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x0B79u; break;
        case 0x0B79u:
            vm->cpu.ip = 0x0B79u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0B7Du; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x01u));
            pc = 0x0B81u; break;
        case 0x0B81u:
            vm->cpu.ip = 0x0B81u;
            pc = 0x0B86u; break;
        case 0x0B83u:
            vm->cpu.ip = 0x0B83u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0B86u; break;
        case 0x0B86u:
            vm->cpu.ip = 0x0B86u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0B89u; break;
        case 0x0B89u:
            vm->cpu.ip = 0x0B89u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0B8Fu; break;
        case 0x0B8Fu:
            vm->cpu.ip = 0x0B8Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B91u; break;
        case 0x0B91u:
            vm->cpu.ip = 0x0B91u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B93u; break;
        case 0x0B93u:
            vm->cpu.ip = 0x0B93u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x286Bu))));
            pc = 0x0B97u; break;
        case 0x0B97u:
            vm->cpu.ip = 0x0B97u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B98u; break;
        case 0x0B98u:
            vm->cpu.ip = 0x0B98u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFAu));
            pc = 0x0B9Bu; break;
        case 0x0B9Bu:
            vm->cpu.ip = 0x0B9Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0B9Cu; break;
        case 0x0B9Cu:
            vm->cpu.ip = 0x0B9Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0B9Du; break;
        case 0x0B9Du:
            vm->cpu.ip = 0x0B9Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0B9Eu; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            st = pr_vm_call_near(vm, 0x0BA1u, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BA1u:
            vm->cpu.ip = 0x0BA1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0BA3u; break;
        case 0x0BA3u:
            vm->cpu.ip = 0x0BA3u;
            pc = pr_cc_e(&vm->cpu) ? 0x0BA9u : 0x0BA5u; break;
        case 0x0BA5u:
            vm->cpu.ip = 0x0BA5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x0BA9u; break;
        case 0x0BA9u:
            vm->cpu.ip = 0x0BA9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x04u); }
            pc = 0x0BADu; break;
        case 0x0BADu:
            vm->cpu.ip = 0x0BADu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B83u : 0x0BAFu; break;
        case 0x0BAFu:
            vm->cpu.ip = 0x0BAFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0BB2u; break;
        case 0x0BB2u:
            vm->cpu.ip = 0x0BB2u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0BB4u; break;
        case 0x0BB4u:
            vm->cpu.ip = 0x0BB4u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0BB5u; break;
        case 0x0BB5u:
            vm->cpu.ip = 0x0BB5u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_0b73(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_0b73(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
