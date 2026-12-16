#include "poolrad/recovered/batch7b_vm.h"

/* RES_0802_0356: canonical_seg=0x0802 entry=0x0356 reachable_end=0x0425 (207 code B, 207 bound B) */
pr_vm_status pr_vm_body_res_0802_0356(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0356u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0357u; break;
        case 0x0357u:
            vm->cpu.ip = 0x0357u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0359u; break;
        case 0x0359u:
            vm->cpu.ip = 0x0359u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0304u));
            pc = 0x035Du; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0360u; break;
        case 0x0360u:
            vm->cpu.ip = 0x0360u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0361u; break;
        case 0x0361u:
            vm->cpu.ip = 0x0361u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0362u; break;
        case 0x0362u:
            vm->cpu.ip = 0x0362u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0366u; break;
        case 0x0366u:
            vm->cpu.ip = 0x0366u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0367u; break;
        case 0x0367u:
            vm->cpu.ip = 0x0367u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0368u; break;
        case 0x0368u:
            vm->cpu.ip = 0x0368u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x036Bu; break;
        case 0x036Bu:
            vm->cpu.ip = 0x036Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x036Cu; break;
        case 0x036Cu:
            vm->cpu.ip = 0x036Cu;
            st = pr_vm_call_far(vm, 0x0371u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0371u:
            vm->cpu.ip = 0x0371u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0374u; break;
        case 0x0374u:
            vm->cpu.ip = 0x0374u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0375u; break;
        case 0x0375u:
            vm->cpu.ip = 0x0375u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0376u; break;
        case 0x0376u:
            vm->cpu.ip = 0x0376u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x037Au; break;
        case 0x037Au:
            vm->cpu.ip = 0x037Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x037Bu; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x037Cu; break;
        case 0x037Cu:
            vm->cpu.ip = 0x037Cu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0380u; break;
        case 0x0380u:
            vm->cpu.ip = 0x0380u;
            st = pr_vm_call_far(vm, 0x0385u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0385u:
            vm->cpu.ip = 0x0385u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFE00u))));
            pc = 0x0389u; break;
        case 0x0389u:
            vm->cpu.ip = 0x0389u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFEu))));
            pc = 0x0391u; break;
        case 0x0391u:
            vm->cpu.ip = 0x0391u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0393u; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0395u; break;
        case 0x0395u:
            vm->cpu.ip = 0x0395u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF00u))));
            pc = 0x0399u; break;
        case 0x0399u:
            vm->cpu.ip = 0x0399u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x039Bu; break;
        case 0x039Bu:
            vm->cpu.ip = 0x039Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x039Du; break;
        case 0x039Du:
            vm->cpu.ip = 0x039Du;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x039Eu; break;
        case 0x039Eu:
            vm->cpu.ip = 0x039Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x03A2u; break;
        case 0x03A2u:
            vm->cpu.ip = 0x03A2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFFu))));
            pc = 0x03A6u; break;
        case 0x03A6u:
            vm->cpu.ip = 0x03A6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x03AAu; break;
        case 0x03AAu:
            vm->cpu.ip = 0x03AAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x03ACu; break;
        case 0x03ACu:
            vm->cpu.ip = 0x03ACu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFCu)));
            pc = 0x03B0u; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            pc = pr_cc_a(&vm->cpu) ? 0x040Bu : 0x03B2u; break;
        case 0x03B2u:
            vm->cpu.ip = 0x03B2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFDu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x03B6u; break;
        case 0x03B6u:
            vm->cpu.ip = 0x03B6u;
            pc = 0x03BCu; break;
        case 0x03B8u:
            vm->cpu.ip = 0x03B8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFDFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x03BCu; break;
        case 0x03BCu:
            vm->cpu.ip = 0x03BCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFCFCu));
            pc = 0x03C0u; break;
        case 0x03C0u:
            vm->cpu.ip = 0x03C0u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03C1u; break;
        case 0x03C1u:
            vm->cpu.ip = 0x03C1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C2u; break;
        case 0x03C2u:
            vm->cpu.ip = 0x03C2u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x03C6u; break;
        case 0x03C6u:
            vm->cpu.ip = 0x03C6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03C7u; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C8u; break;
        case 0x03C8u:
            vm->cpu.ip = 0x03C8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFDu))));
            pc = 0x03CCu; break;
        case 0x03CCu:
            vm->cpu.ip = 0x03CCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03CEu; break;
        case 0x03CEu:
            vm->cpu.ip = 0x03CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03CFu; break;
        case 0x03CFu:
            vm->cpu.ip = 0x03CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFEu))));
            pc = 0x03D3u; break;
        case 0x03D3u:
            vm->cpu.ip = 0x03D3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03D5u; break;
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03D6u; break;
        case 0x03D6u:
            vm->cpu.ip = 0x03D6u;
            st = pr_vm_call_far(vm, 0x03DBu, 0x0AF8u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x03DFu; break;
        case 0x03DFu:
            vm->cpu.ip = 0x03DFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03E0u; break;
        case 0x03E0u:
            vm->cpu.ip = 0x03E0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            st = pr_vm_call_far(vm, 0x03E6u, 0x0AF8u, 0x0C10u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03E6u:
            vm->cpu.ip = 0x03E6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0401u : 0x03E8u; break;
        case 0x03E8u:
            vm->cpu.ip = 0x03E8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x03ECu; break;
        case 0x03ECu:
            vm->cpu.ip = 0x03ECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03EDu; break;
        case 0x03EDu:
            vm->cpu.ip = 0x03EDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03EEu; break;
        case 0x03EEu:
            vm->cpu.ip = 0x03EEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFDu))));
            pc = 0x03F2u; break;
        case 0x03F2u:
            vm->cpu.ip = 0x03F2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03F4u; break;
        case 0x03F4u:
            vm->cpu.ip = 0x03F4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03F5u; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFEu))));
            pc = 0x03F9u; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03FBu; break;
        case 0x03FBu:
            vm->cpu.ip = 0x03FBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03FCu; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            st = pr_vm_call_far(vm, 0x0401u, 0x0AF8u, 0x0CBCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0401u:
            vm->cpu.ip = 0x0401u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFDu))));
            pc = 0x0405u; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFDFCu)));
            pc = 0x0409u; break;
        case 0x0409u:
            vm->cpu.ip = 0x0409u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03B8u : 0x040Bu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x040Fu; break;
        case 0x040Fu:
            vm->cpu.ip = 0x040Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0410u; break;
        case 0x0410u:
            vm->cpu.ip = 0x0410u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0411u; break;
        case 0x0411u:
            vm->cpu.ip = 0x0411u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0414u; break;
        case 0x0414u:
            vm->cpu.ip = 0x0414u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0416u; break;
        case 0x0416u:
            vm->cpu.ip = 0x0416u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0419u; break;
        case 0x0419u:
            vm->cpu.ip = 0x0419u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x041Au; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            st = pr_vm_call_far(vm, 0x041Fu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0421u; break;
        case 0x0421u:
            vm->cpu.ip = 0x0421u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0422u; break;
        case 0x0422u:
            vm->cpu.ip = 0x0422u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0802_0356(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0802u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0802_0356(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
