#include "poolrad/recovered/batch4c_vm.h"

/* RES_00BA_08EF: canonical_seg=0x00BA entry=0x08EF reachable_end=0x0973 (132 code B, 132 bound B) */
pr_vm_status pr_vm_body_res_00ba_08ef(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x08EFu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x08EFu:
            vm->cpu.ip = 0x08EFu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x08F0u; break;
        case 0x08F0u:
            vm->cpu.ip = 0x08F0u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x08F2u; break;
        case 0x08F2u:
            vm->cpu.ip = 0x08F2u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0202u));
            pc = 0x08F6u; break;
        case 0x08F6u:
            vm->cpu.ip = 0x08F6u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFFu));
            pc = 0x08FAu; break;
        case 0x08FAu:
            vm->cpu.ip = 0x08FAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08FBu; break;
        case 0x08FBu:
            vm->cpu.ip = 0x08FBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08FCu; break;
        case 0x08FCu:
            vm->cpu.ip = 0x08FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x08FFu; break;
        case 0x08FFu:
            vm->cpu.ip = 0x08FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0111u))));
            pc = 0x0904u; break;
        case 0x0904u:
            vm->cpu.ip = 0x0904u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0906u; break;
        case 0x0906u:
            vm->cpu.ip = 0x0906u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x003Cu));
            pc = 0x0909u; break;
        case 0x0909u:
            vm->cpu.ip = 0x0909u;
            pr_vm_cwd(vm);
            pc = 0x090Au; break;
        case 0x090Au:
            vm->cpu.ip = 0x090Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x090Cu; break;
        case 0x090Cu:
            vm->cpu.ip = 0x090Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x090Eu; break;
        case 0x090Eu:
            vm->cpu.ip = 0x090Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x090Fu; break;
        case 0x090Fu:
            vm->cpu.ip = 0x090Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0910u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            st = pr_vm_call_near(vm, 0x0913u, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0917u; break;
        case 0x0917u:
            vm->cpu.ip = 0x0917u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0918u; break;
        case 0x0918u:
            vm->cpu.ip = 0x0918u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0919u; break;
        case 0x0919u:
            vm->cpu.ip = 0x0919u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x091Cu; break;
        case 0x091Cu:
            vm->cpu.ip = 0x091Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x091Du; break;
        case 0x091Du:
            vm->cpu.ip = 0x091Du;
            st = pr_vm_call_far(vm, 0x0922u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0922u:
            vm->cpu.ip = 0x0922u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0925u; break;
        case 0x0925u:
            vm->cpu.ip = 0x0925u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0111u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x3Cu); }
            pc = 0x092Bu; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            pc = pr_cc_be(&vm->cpu) ? 0x0957u : 0x092Du; break;
        case 0x092Du:
            vm->cpu.ip = 0x092Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDFFu));
            pc = 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0932u; break;
        case 0x0932u:
            vm->cpu.ip = 0x0932u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            vm->cpu.di = (uint16_t)(0x08EDu);
            pc = 0x0936u; break;
        case 0x0936u:
            vm->cpu.ip = 0x0936u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0938u; break;
        case 0x0938u:
            vm->cpu.ip = 0x0938u;
            st = pr_vm_call_far(vm, 0x093Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x093Du:
            vm->cpu.ip = 0x093Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0941u; break;
        case 0x0941u:
            vm->cpu.ip = 0x0941u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0942u; break;
        case 0x0942u:
            vm->cpu.ip = 0x0942u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0943u; break;
        case 0x0943u:
            vm->cpu.ip = 0x0943u;
            st = pr_vm_call_far(vm, 0x0948u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x094Cu; break;
        case 0x094Cu:
            vm->cpu.ip = 0x094Cu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x094Du; break;
        case 0x094Du:
            vm->cpu.ip = 0x094Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0951u; break;
        case 0x0951u:
            vm->cpu.ip = 0x0951u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0952u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            st = pr_vm_call_far(vm, 0x0957u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0957u:
            vm->cpu.ip = 0x0957u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x095Au; break;
        case 0x095Au:
            vm->cpu.ip = 0x095Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x095Bu; break;
        case 0x095Bu:
            vm->cpu.ip = 0x095Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x095Eu; break;
        case 0x095Eu:
            vm->cpu.ip = 0x095Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x095Fu; break;
        case 0x095Fu:
            vm->cpu.ip = 0x095Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0961u; break;
        case 0x0961u:
            vm->cpu.ip = 0x0961u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0962u; break;
        case 0x0962u:
            vm->cpu.ip = 0x0962u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0966u; break;
        case 0x0966u:
            vm->cpu.ip = 0x0966u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0967u; break;
        case 0x0967u:
            vm->cpu.ip = 0x0967u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0968u; break;
        case 0x0968u:
            vm->cpu.ip = 0x0968u;
            st = pr_vm_call_far(vm, 0x096Du, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x096Fu; break;
        case 0x096Fu:
            vm->cpu.ip = 0x096Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0970u; break;
        case 0x0970u:
            vm->cpu.ip = 0x0970u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_00ba_08ef(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_res_00ba_08ef(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
