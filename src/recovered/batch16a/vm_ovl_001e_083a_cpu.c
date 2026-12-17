#include "poolrad/batch16a_vm.h"

/* OVL_001E_083A: canonical_seg=0x001E entry=0x083A reachable_end=0x090A (208 code B, 238 bound B) */
pr_vm_status pr_vm_body_ovl_001e_083a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x083Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x083Au:
            vm->cpu.ip = 0x083Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x083Bu; break;
        case 0x083Bu:
            vm->cpu.ip = 0x083Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x083Du; break;
        case 0x083Du:
            vm->cpu.ip = 0x083Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x011Au));
            pc = 0x0841u; break;
        case 0x0841u:
            vm->cpu.ip = 0x0841u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF7u), (uint8_t)(0x00u));
            pc = 0x0846u; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF6u), (uint8_t)(0x59u));
            pc = 0x084Bu; break;
        case 0x084Bu:
            vm->cpu.ip = 0x084Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x084Fu; break;
        case 0x084Fu:
            vm->cpu.ip = 0x084Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0853u; break;
        case 0x0853u:
            vm->cpu.ip = 0x0853u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00C8u)));
            pc = 0x0858u; break;
        case 0x0858u:
            vm->cpu.ip = 0x0858u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CAu)));
            pc = 0x085Du; break;
        case 0x085Du:
            vm->cpu.ip = 0x085Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x0860u; break;
        case 0x0860u:
            vm->cpu.ip = 0x0860u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x0863u; break;
        case 0x0863u:
            vm->cpu.ip = 0x0863u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0866u; break;
        case 0x0866u:
            vm->cpu.ip = 0x0866u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0869u; break;
        case 0x0869u:
            vm->cpu.ip = 0x0869u;
            pc = pr_cc_e(&vm->cpu) ? 0x0892u : 0x086Bu; break;
        case 0x086Bu:
            vm->cpu.ip = 0x086Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x086Fu; break;
        case 0x086Fu:
            vm->cpu.ip = 0x086Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0892u : 0x0871u; break;
        case 0x0871u:
            vm->cpu.ip = 0x0871u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0874u; break;
        case 0x0874u:
            vm->cpu.ip = 0x0874u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0036u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0879u; break;
        case 0x0879u:
            vm->cpu.ip = 0x0879u;
            pc = pr_cc_e(&vm->cpu) ? 0x087Fu : 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x087Fu; break;
        case 0x087Fu:
            vm->cpu.ip = 0x087Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x0882u; break;
        case 0x0882u:
            vm->cpu.ip = 0x0882u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Au)));
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Cu)));
            pc = 0x088Au; break;
        case 0x088Au:
            vm->cpu.ip = 0x088Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x088Du; break;
        case 0x088Du:
            vm->cpu.ip = 0x088Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x0890u; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            pc = 0x0863u; break;
        case 0x0892u:
            vm->cpu.ip = 0x0892u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0896u; break;
        case 0x0896u:
            vm->cpu.ip = 0x0896u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08C9u : 0x0898u; break;
        case 0x0898u:
            vm->cpu.ip = 0x0898u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x089Cu; break;
        case 0x089Cu:
            vm->cpu.ip = 0x089Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x08A0u; break;
        case 0x08A0u:
            vm->cpu.ip = 0x08A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x24u));
            pc = 0x08A2u; break;
        case 0x08A2u:
            vm->cpu.ip = 0x08A2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08A3u; break;
        case 0x08A3u:
            vm->cpu.ip = 0x08A3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x08A6u; break;
        case 0x08A6u:
            vm->cpu.ip = 0x08A6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08A7u; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08A8u; break;
        case 0x08A8u:
            vm->cpu.ip = 0x08A8u;
            st = pr_vm_call_far(vm, 0x08ADu, 0x00BAu, 0x2199u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08ADu:
            vm->cpu.ip = 0x08ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x08AFu; break;
        case 0x08AFu:
            vm->cpu.ip = 0x08AFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x08C9u : 0x08B1u; break;
        case 0x08B1u:
            vm->cpu.ip = 0x08B1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE7u));
            pc = 0x08B5u; break;
        case 0x08B5u:
            vm->cpu.ip = 0x08B5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08B6u; break;
        case 0x08B6u:
            vm->cpu.ip = 0x08B6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08B7u; break;
        case 0x08B7u:
            vm->cpu.ip = 0x08B7u;
            vm->cpu.di = (uint16_t)(0x081Eu);
            pc = 0x08BAu; break;
        case 0x08BAu:
            vm->cpu.ip = 0x08BAu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08BBu; break;
        case 0x08BBu:
            vm->cpu.ip = 0x08BBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08BCu; break;
        case 0x08BCu:
            vm->cpu.ip = 0x08BCu;
            st = pr_vm_call_far(vm, 0x08C1u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08C1u:
            vm->cpu.ip = 0x08C1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08C2u; break;
        case 0x08C2u:
            vm->cpu.ip = 0x08C2u;
            st = pr_vm_call_near(vm, 0x08C5u, 0x0013u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08C5u:
            vm->cpu.ip = 0x08C5u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08C9u; break;
        case 0x08C9u:
            vm->cpu.ip = 0x08C9u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x08CEu; break;
        case 0x08CEu:
            vm->cpu.ip = 0x08CEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0906u : 0x08D0u; break;
        case 0x08D0u:
            vm->cpu.ip = 0x08D0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEE9u));
            pc = 0x08D4u; break;
        case 0x08D4u:
            vm->cpu.ip = 0x08D4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08D5u; break;
        case 0x08D5u:
            vm->cpu.ip = 0x08D5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08D6u; break;
        case 0x08D6u:
            vm->cpu.ip = 0x08D6u;
            vm->cpu.di = (uint16_t)(0x082Du);
            pc = 0x08D9u; break;
        case 0x08D9u:
            vm->cpu.ip = 0x08D9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08DBu; break;
        case 0x08DBu:
            vm->cpu.ip = 0x08DBu;
            st = pr_vm_call_far(vm, 0x08E0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E0u:
            vm->cpu.ip = 0x08E0u;
            vm->cpu.ax = (uint16_t)(0x0DACu);
            pc = 0x08E3u; break;
        case 0x08E3u:
            vm->cpu.ip = 0x08E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08E4u; break;
        case 0x08E4u:
            vm->cpu.ip = 0x08E4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08E5u; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            st = pr_vm_call_near(vm, 0x08E8u, 0x00BFu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E8u:
            vm->cpu.ip = 0x08E8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF6u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x08ECu; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFEF6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x59u); }
            pc = 0x08F1u; break;
        case 0x08F1u:
            vm->cpu.ip = 0x08F1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0906u : 0x08F3u; break;
        case 0x08F3u:
            vm->cpu.ip = 0x08F3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x08F6u; break;
        case 0x08F6u:
            vm->cpu.ip = 0x08F6u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x08FAu; break;
        case 0x08FAu:
            vm->cpu.ip = 0x08FAu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C95u), (uint16_t)(vm->cpu.ax));
            pc = 0x08FDu; break;
        case 0x08FDu:
            vm->cpu.ip = 0x08FDu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x6C97u), (uint16_t)(vm->cpu.dx));
            pc = 0x0901u; break;
        case 0x0901u:
            vm->cpu.ip = 0x0901u;
            st = pr_vm_call_far(vm, 0x0906u, 0x0096u, 0x004Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0906u:
            vm->cpu.ip = 0x0906u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0908u; break;
        case 0x0908u:
            vm->cpu.ip = 0x0908u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0909u; break;
        case 0x0909u:
            vm->cpu.ip = 0x0909u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001e_083a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001e_083a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
