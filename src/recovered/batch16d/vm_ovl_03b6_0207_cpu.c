#include "poolrad/batch16d_vm.h"

/* OVL_03B6_0207: canonical_seg=0x03B6 entry=0x0207 reachable_end=0x0283 (124 code B, 124 bound B) */
pr_vm_status pr_vm_body_ovl_03b6_0207(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0207u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0208u; break;
        case 0x0208u:
            vm->cpu.ip = 0x0208u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x020Au; break;
        case 0x020Au:
            vm->cpu.ip = 0x020Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0002u));
            pc = 0x020Du; break;
        case 0x020Du:
            vm->cpu.ip = 0x020Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x020Fu; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0210u; break;
        case 0x0210u:
            vm->cpu.ip = 0x0210u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0212u; break;
        case 0x0212u:
            vm->cpu.ip = 0x0212u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0213u; break;
        case 0x0213u:
            vm->cpu.ip = 0x0213u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0215u; break;
        case 0x0215u:
            vm->cpu.ip = 0x0215u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0216u; break;
        case 0x0216u:
            vm->cpu.ip = 0x0216u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0219u; break;
        case 0x0219u:
            vm->cpu.ip = 0x0219u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x021Bu; break;
        case 0x021Bu:
            vm->cpu.ip = 0x021Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x021Cu; break;
        case 0x021Cu:
            vm->cpu.ip = 0x021Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x021Eu; break;
        case 0x021Eu:
            vm->cpu.ip = 0x021Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x021Fu; break;
        case 0x021Fu:
            vm->cpu.ip = 0x021Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x0222u; break;
        case 0x0222u:
            vm->cpu.ip = 0x0222u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0224u; break;
        case 0x0224u:
            vm->cpu.ip = 0x0224u;
            vm->cpu.di = (uint16_t)(0x0206u);
            pc = 0x0227u; break;
        case 0x0227u:
            vm->cpu.ip = 0x0227u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0229u; break;
        case 0x0229u:
            vm->cpu.ip = 0x0229u;
            st = pr_vm_call_far(vm, 0x022Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x022Eu:
            vm->cpu.ip = 0x022Eu;
            st = pr_vm_call_far(vm, 0x0233u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0233u:
            vm->cpu.ip = 0x0233u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x0235u; break;
        case 0x0235u:
            vm->cpu.ip = 0x0235u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0236u; break;
        case 0x0236u:
            vm->cpu.ip = 0x0236u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0238u; break;
        case 0x0238u:
            vm->cpu.ip = 0x0238u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0239u; break;
        case 0x0239u:
            vm->cpu.ip = 0x0239u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x023Cu; break;
        case 0x023Cu:
            vm->cpu.ip = 0x023Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x023Eu; break;
        case 0x023Eu:
            vm->cpu.ip = 0x023Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x023Fu; break;
        case 0x023Fu:
            vm->cpu.ip = 0x023Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0241u; break;
        case 0x0241u:
            vm->cpu.ip = 0x0241u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0242u; break;
        case 0x0242u:
            vm->cpu.ip = 0x0242u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0244u; break;
        case 0x0244u:
            vm->cpu.ip = 0x0244u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0245u; break;
        case 0x0245u:
            vm->cpu.ip = 0x0245u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x0248u; break;
        case 0x0248u:
            vm->cpu.ip = 0x0248u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x024Au; break;
        case 0x024Au:
            vm->cpu.ip = 0x024Au;
            vm->cpu.di = (uint16_t)(0x0206u);
            pc = 0x024Du; break;
        case 0x024Du:
            vm->cpu.ip = 0x024Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x024Eu; break;
        case 0x024Eu:
            vm->cpu.ip = 0x024Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x024Fu; break;
        case 0x024Fu:
            vm->cpu.ip = 0x024Fu;
            st = pr_vm_call_far(vm, 0x0254u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            st = pr_vm_call_far(vm, 0x0259u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0259u:
            vm->cpu.ip = 0x0259u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x025Bu; break;
        case 0x025Bu:
            vm->cpu.ip = 0x025Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x025Cu; break;
        case 0x025Cu:
            vm->cpu.ip = 0x025Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x11u));
            pc = 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x025Fu; break;
        case 0x025Fu:
            vm->cpu.ip = 0x025Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0262u; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x0264u; break;
        case 0x0264u:
            vm->cpu.ip = 0x0264u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0267u; break;
        case 0x0267u:
            vm->cpu.ip = 0x0267u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0268u; break;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x026Au; break;
        case 0x026Au:
            vm->cpu.ip = 0x026Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x026Bu; break;
        case 0x026Bu:
            vm->cpu.ip = 0x026Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x026Eu; break;
        case 0x026Eu:
            vm->cpu.ip = 0x026Eu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x026Fu; break;
        case 0x026Fu:
            vm->cpu.ip = 0x026Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0270u; break;
        case 0x0270u:
            vm->cpu.ip = 0x0270u;
            vm->cpu.di = (uint16_t)(0x0206u);
            pc = 0x0273u; break;
        case 0x0273u:
            vm->cpu.ip = 0x0273u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0274u; break;
        case 0x0274u:
            vm->cpu.ip = 0x0274u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0275u; break;
        case 0x0275u:
            vm->cpu.ip = 0x0275u;
            st = pr_vm_call_far(vm, 0x027Au, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x027Au:
            vm->cpu.ip = 0x027Au;
            st = pr_vm_call_far(vm, 0x027Fu, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0281u; break;
        case 0x0281u:
            vm->cpu.ip = 0x0281u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0282u; break;
        case 0x0282u:
            vm->cpu.ip = 0x0282u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b6_0207(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B6u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b6_0207(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
