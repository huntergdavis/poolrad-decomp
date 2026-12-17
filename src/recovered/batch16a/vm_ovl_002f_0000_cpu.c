#include "poolrad/batch16a_vm.h"

/* OVL_002F_0000: canonical_seg=0x002F entry=0x0000 reachable_end=0x007A (122 code B, 122 bound B) */
pr_vm_status pr_vm_body_ovl_002f_0000(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0000u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0000u:
            vm->cpu.ip = 0x0000u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0001u; break;
        case 0x0001u:
            vm->cpu.ip = 0x0001u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0003u; break;
        case 0x0003u:
            vm->cpu.ip = 0x0003u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x0006u; break;
        case 0x0006u:
            vm->cpu.ip = 0x0006u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBBu)));
            pc = 0x0009u; break;
        case 0x0009u:
            vm->cpu.ip = 0x0009u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBDu))));
            pc = 0x000Du; break;
        case 0x000Du:
            vm->cpu.ip = 0x000Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0041u : 0x000Fu; break;
        case 0x000Fu:
            vm->cpu.ip = 0x000Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x6DBBu)));
            pc = 0x0013u; break;
        case 0x0013u:
            vm->cpu.ip = 0x0013u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x0017u; break;
        case 0x0017u:
            vm->cpu.ip = 0x0017u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u)));
            pc = 0x001Bu; break;
        case 0x001Bu:
            vm->cpu.ip = 0x001Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x001Eu; break;
        case 0x001Eu:
            vm->cpu.ip = 0x001Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint16_t)(vm->cpu.dx));
            pc = 0x0021u; break;
        case 0x0021u:
            vm->cpu.ip = 0x0021u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBDu)));
            pc = 0x0025u; break;
        case 0x0025u:
            vm->cpu.ip = 0x0025u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6DBBu)));
            pc = 0x0029u; break;
        case 0x0029u:
            vm->cpu.ip = 0x0029u;
            vm->cpu.ax = (uint16_t)(0x0013u);
            pc = 0x002Cu; break;
        case 0x002Cu:
            vm->cpu.ip = 0x002Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x002Du; break;
        case 0x002Du:
            vm->cpu.ip = 0x002Du;
            st = pr_vm_call_far(vm, 0x0032u, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0032u:
            vm->cpu.ip = 0x0032u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0035u; break;
        case 0x0035u:
            vm->cpu.ip = 0x0035u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu)));
            pc = 0x0038u; break;
        case 0x0038u:
            vm->cpu.ip = 0x0038u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DBBu), (uint16_t)(vm->cpu.ax));
            pc = 0x003Bu; break;
        case 0x003Bu:
            vm->cpu.ip = 0x003Bu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6DBDu), (uint16_t)(vm->cpu.dx));
            pc = 0x003Fu; break;
        case 0x003Fu:
            vm->cpu.ip = 0x003Fu;
            pc = 0x0006u; break;
        case 0x0041u:
            vm->cpu.ip = 0x0041u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6718u)));
            pc = 0x0045u; break;
        case 0x0045u:
            vm->cpu.ip = 0x0045u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6716u)));
            pc = 0x0049u; break;
        case 0x0049u:
            vm->cpu.ip = 0x0049u;
            vm->cpu.ax = (uint16_t)(0x04E9u);
            pc = 0x004Cu; break;
        case 0x004Cu:
            vm->cpu.ip = 0x004Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x004Du; break;
        case 0x004Du:
            vm->cpu.ip = 0x004Du;
            st = pr_vm_call_far(vm, 0x0052u, 0x0AF8u, 0x0254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0052u:
            vm->cpu.ip = 0x0052u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0054u; break;
        case 0x0054u:
            vm->cpu.ip = 0x0054u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6716u), (uint16_t)(vm->cpu.ax));
            pc = 0x0057u; break;
        case 0x0057u:
            vm->cpu.ip = 0x0057u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6718u), (uint16_t)(vm->cpu.ax));
            pc = 0x005Au; break;
        case 0x005Au:
            vm->cpu.ip = 0x005Au;
            vm->cpu.di = (uint16_t)(0x6E36u);
            pc = 0x005Du; break;
        case 0x005Du:
            vm->cpu.ip = 0x005Du;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x005Eu; break;
        case 0x005Eu:
            vm->cpu.ip = 0x005Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x005Fu; break;
        case 0x005Fu:
            vm->cpu.ip = 0x005Fu;
            st = pr_vm_call_far(vm, 0x0064u, 0x0464u, 0x2595u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0064u:
            vm->cpu.ip = 0x0064u;
            st = pr_vm_call_far(vm, 0x0069u, 0x03E0u, 0x002Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0069u:
            vm->cpu.ip = 0x0069u;
            vm->cpu.ax = (uint16_t)(0x0034u);
            pc = 0x006Cu; break;
        case 0x006Cu:
            vm->cpu.ip = 0x006Cu;
            vm->cpu.dx = (uint16_t)((uint16_t)(0x0096u + vm->load_base));
            pc = 0x006Fu; break;
        case 0x006Fu:
            vm->cpu.ip = 0x006Fu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B84u), (uint16_t)(vm->cpu.ax));
            pc = 0x0072u; break;
        case 0x0072u:
            vm->cpu.ip = 0x0072u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6B86u), (uint16_t)(vm->cpu.dx));
            pc = 0x0076u; break;
        case 0x0076u:
            vm->cpu.ip = 0x0076u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0078u; break;
        case 0x0078u:
            vm->cpu.ip = 0x0078u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0079u; break;
        case 0x0079u:
            vm->cpu.ip = 0x0079u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_002f_0000(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x002Fu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_002f_0000(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
