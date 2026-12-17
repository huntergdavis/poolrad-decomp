#include "poolrad/batch16c_vm.h"

/* OVL_0086_1822: canonical_seg=0x0086 entry=0x1822 reachable_end=0x184F (45 code B, 57 bound B) */
pr_vm_status pr_vm_body_ovl_0086_1822(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1822u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1822u:
            vm->cpu.ip = 0x1822u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1823u; break;
        case 0x1823u:
            vm->cpu.ip = 0x1823u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1825u; break;
        case 0x1825u:
            vm->cpu.ip = 0x1825u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x000Cu));
            pc = 0x1828u; break;
        case 0x1828u:
            vm->cpu.ip = 0x1828u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x681Bu))));
            pc = 0x182Bu; break;
        case 0x182Bu:
            vm->cpu.ip = 0x182Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x182Cu; break;
        case 0x182Cu:
            vm->cpu.ip = 0x182Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x182Eu; break;
        case 0x182Eu:
            vm->cpu.ip = 0x182Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x182Fu; break;
        case 0x182Fu:
            vm->cpu.ip = 0x182Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1831u; break;
        case 0x1831u:
            vm->cpu.ip = 0x1831u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1832u; break;
        case 0x1832u:
            vm->cpu.ip = 0x1832u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1834u; break;
        case 0x1834u:
            vm->cpu.ip = 0x1834u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1835u; break;
        case 0x1835u:
            vm->cpu.ip = 0x1835u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x1837u; break;
        case 0x1837u:
            vm->cpu.ip = 0x1837u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1838u; break;
        case 0x1838u:
            vm->cpu.ip = 0x1838u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF4u));
            pc = 0x183Bu; break;
        case 0x183Bu:
            vm->cpu.ip = 0x183Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x183Cu; break;
        case 0x183Cu:
            vm->cpu.ip = 0x183Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x183Du; break;
        case 0x183Du:
            vm->cpu.ip = 0x183Du;
            vm->cpu.di = (uint16_t)(0x1816u);
            pc = 0x1840u; break;
        case 0x1840u:
            vm->cpu.ip = 0x1840u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1841u; break;
        case 0x1841u:
            vm->cpu.ip = 0x1841u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1842u; break;
        case 0x1842u:
            vm->cpu.ip = 0x1842u;
            st = pr_vm_call_far(vm, 0x1847u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x1847u:
            vm->cpu.ip = 0x1847u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x1848u; break;
        case 0x1848u:
            vm->cpu.ip = 0x1848u;
            st = pr_vm_call_near(vm, 0x184Bu, 0x08C3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x184Bu:
            vm->cpu.ip = 0x184Bu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x184Du; break;
        case 0x184Du:
            vm->cpu.ip = 0x184Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x184Eu; break;
        case 0x184Eu:
            vm->cpu.ip = 0x184Eu;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0086_1822(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_0086_1822(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
