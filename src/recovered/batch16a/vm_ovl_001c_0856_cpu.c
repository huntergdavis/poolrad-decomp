#include "poolrad/batch16a_vm.h"

/* OVL_001C_0856: canonical_seg=0x001C entry=0x0856 reachable_end=0x0951 (251 code B, 251 bound B) */
pr_vm_status pr_vm_body_ovl_001c_0856(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0856u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0856u:
            vm->cpu.ip = 0x0856u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0857u; break;
        case 0x0857u:
            vm->cpu.ip = 0x0857u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0859u; break;
        case 0x0859u:
            vm->cpu.ip = 0x0859u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0006u));
            pc = 0x085Cu; break;
        case 0x085Cu:
            vm->cpu.ip = 0x085Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x085Eu; break;
        case 0x085Eu:
            vm->cpu.ip = 0x085Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x085Fu; break;
        case 0x085Fu:
            vm->cpu.ip = 0x085Fu;
            st = pr_vm_call_far(vm, 0x0864u, 0x002Bu, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0864u:
            vm->cpu.ip = 0x0864u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0866u; break;
        case 0x0866u:
            vm->cpu.ip = 0x0866u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0867u; break;
        case 0x0867u:
            vm->cpu.ip = 0x0867u;
            st = pr_vm_call_far(vm, 0x086Cu, 0x002Bu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x086Cu:
            vm->cpu.ip = 0x086Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x086Fu; break;
        case 0x086Fu:
            vm->cpu.ip = 0x086Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0873u; break;
        case 0x0873u:
            vm->cpu.ip = 0x0873u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x01CCu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0879u; break;
        case 0x0879u:
            vm->cpu.ip = 0x0879u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08A7u : 0x087Bu; break;
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x087Fu; break;
        case 0x087Fu:
            vm->cpu.ip = 0x087Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x08A7u : 0x0881u; break;
        case 0x0881u:
            vm->cpu.ip = 0x0881u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0883u; break;
        case 0x0883u:
            vm->cpu.ip = 0x0883u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0884u; break;
        case 0x0884u:
            vm->cpu.ip = 0x0884u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0886u; break;
        case 0x0886u:
            vm->cpu.ip = 0x0886u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0887u; break;
        case 0x0887u:
            vm->cpu.ip = 0x0887u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0889u; break;
        case 0x0889u:
            vm->cpu.ip = 0x0889u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x088Au; break;
        case 0x088Au:
            vm->cpu.ip = 0x088Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x088Cu; break;
        case 0x088Cu:
            vm->cpu.ip = 0x088Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x088Du; break;
        case 0x088Du:
            vm->cpu.ip = 0x088Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x088Fu; break;
        case 0x088Fu:
            vm->cpu.ip = 0x088Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0890u; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0892u; break;
        case 0x0892u:
            vm->cpu.ip = 0x0892u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0893u; break;
        case 0x0893u:
            vm->cpu.ip = 0x0893u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0896u; break;
        case 0x0896u:
            vm->cpu.ip = 0x0896u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0897u; break;
        case 0x0897u:
            vm->cpu.ip = 0x0897u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0898u; break;
        case 0x0898u:
            vm->cpu.ip = 0x0898u;
            vm->cpu.di = (uint16_t)(0x0851u);
            pc = 0x089Bu; break;
        case 0x089Bu:
            vm->cpu.ip = 0x089Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x089Cu; break;
        case 0x089Cu:
            vm->cpu.ip = 0x089Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x089Du; break;
        case 0x089Du:
            vm->cpu.ip = 0x089Du;
            st = pr_vm_call_far(vm, 0x08A2u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08A2u:
            vm->cpu.ip = 0x08A2u;
            st = pr_vm_call_far(vm, 0x08A7u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08A7u:
            vm->cpu.ip = 0x08A7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x08ABu; break;
        case 0x08ABu:
            vm->cpu.ip = 0x08ABu;
            pc = pr_cc_e(&vm->cpu) ? 0x0913u : 0x08ADu; break;
        case 0x08ADu:
            vm->cpu.ip = 0x08ADu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84C9u), (uint8_t)(0x01u));
            pc = 0x08B2u; break;
        case 0x08B2u:
            vm->cpu.ip = 0x08B2u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E0u), (uint8_t)(0x01u));
            pc = 0x08B7u; break;
        case 0x08B7u:
            vm->cpu.ip = 0x08B7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x08BBu; break;
        case 0x08BBu:
            vm->cpu.ip = 0x08BBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x05C2u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x00FFu); }
            pc = 0x08C2u; break;
        case 0x08C2u:
            vm->cpu.ip = 0x08C2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08FEu : 0x08C4u; break;
        case 0x08C4u:
            vm->cpu.ip = 0x08C4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFBu));
            pc = 0x08C7u; break;
        case 0x08C7u:
            vm->cpu.ip = 0x08C7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x08C8u; break;
        case 0x08C8u:
            vm->cpu.ip = 0x08C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08C9u; break;
        case 0x08C9u:
            vm->cpu.ip = 0x08C9u;
            vm->cpu.di = (uint16_t)(0x0852u);
            pc = 0x08CCu; break;
        case 0x08CCu:
            vm->cpu.ip = 0x08CCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x08CDu; break;
        case 0x08CDu:
            vm->cpu.ip = 0x08CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08CEu; break;
        case 0x08CEu:
            vm->cpu.ip = 0x08CEu;
            st = pr_vm_call_far(vm, 0x08D3u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08D3u:
            vm->cpu.ip = 0x08D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x08D6u; break;
        case 0x08D6u:
            vm->cpu.ip = 0x08D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08D7u; break;
        case 0x08D7u:
            vm->cpu.ip = 0x08D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x08D9u; break;
        case 0x08D9u:
            vm->cpu.ip = 0x08D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08DAu; break;
        case 0x08DAu:
            vm->cpu.ip = 0x08DAu;
            vm->cpu.di = (uint16_t)(0x6ABEu);
            pc = 0x08DDu; break;
        case 0x08DDu:
            vm->cpu.ip = 0x08DDu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x08DEu; break;
        case 0x08DEu:
            vm->cpu.ip = 0x08DEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08DFu; break;
        case 0x08DFu:
            vm->cpu.ip = 0x08DFu;
            st = pr_vm_call_far(vm, 0x08E4u, 0x03D0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08E4u:
            vm->cpu.ip = 0x08E4u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x08E7u; break;
        case 0x08E7u:
            vm->cpu.ip = 0x08E7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08E8u; break;
        case 0x08E8u:
            vm->cpu.ip = 0x08E8u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x08EBu; break;
        case 0x08EBu:
            vm->cpu.ip = 0x08EBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08ECu; break;
        case 0x08ECu:
            vm->cpu.ip = 0x08ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x08EEu; break;
        case 0x08EEu:
            vm->cpu.ip = 0x08EEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x08EFu; break;
        case 0x08EFu:
            vm->cpu.ip = 0x08EFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6AC6u)));
            pc = 0x08F3u; break;
        case 0x08F3u:
            vm->cpu.ip = 0x08F3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6AC4u)));
            pc = 0x08F7u; break;
        case 0x08F7u:
            vm->cpu.ip = 0x08F7u;
            st = pr_vm_call_far(vm, 0x08FCu, 0x03D0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08FCu:
            vm->cpu.ip = 0x08FCu;
            pc = 0x0911u; break;
        case 0x08FEu:
            vm->cpu.ip = 0x08FEu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x0902u; break;
        case 0x0902u:
            vm->cpu.ip = 0x0902u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x05C2u))));
            pc = 0x0907u; break;
        case 0x0907u:
            vm->cpu.ip = 0x0907u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0908u; break;
        case 0x0908u:
            vm->cpu.ip = 0x0908u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x090Bu; break;
        case 0x090Bu:
            vm->cpu.ip = 0x090Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x090Cu; break;
        case 0x090Cu:
            vm->cpu.ip = 0x090Cu;
            st = pr_vm_call_far(vm, 0x0911u, 0x002Bu, 0x0043u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0911u:
            vm->cpu.ip = 0x0911u;
            pc = 0x094Du; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0918u; break;
        case 0x0918u:
            vm->cpu.ip = 0x0918u;
            pc = pr_cc_a(&vm->cpu) ? 0x0921u : 0x091Au; break;
        case 0x091Au:
            vm->cpu.ip = 0x091Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49FAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x091Fu; break;
        case 0x091Fu:
            vm->cpu.ip = 0x091Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0943u : 0x0921u; break;
        case 0x0921u:
            vm->cpu.ip = 0x0921u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0926u; break;
        case 0x0926u:
            vm->cpu.ip = 0x0926u;
            pc = pr_cc_ne(&vm->cpu) ? 0x092Fu : 0x0928u; break;
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84E3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x092Du; break;
        case 0x092Du:
            vm->cpu.ip = 0x092Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0943u : 0x092Fu; break;
        case 0x092Fu:
            vm->cpu.ip = 0x092Fu;
            st = pr_vm_call_far(vm, 0x0934u, 0x03CAu, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0934u:
            vm->cpu.ip = 0x0934u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E0u), (uint8_t)(0x00u));
            pc = 0x0939u; break;
        case 0x0939u:
            vm->cpu.ip = 0x0939u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E3u), (uint8_t)(0x00u));
            pc = 0x093Eu; break;
        case 0x093Eu:
            vm->cpu.ip = 0x093Eu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84E1u), (uint8_t)(0x01u));
            pc = 0x0943u; break;
        case 0x0943u:
            vm->cpu.ip = 0x0943u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84C8u), (uint8_t)(0x00u));
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x84C9u), (uint8_t)(0x00u));
            pc = 0x094Du; break;
        case 0x094Du:
            vm->cpu.ip = 0x094Du;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x094Fu; break;
        case 0x094Fu:
            vm->cpu.ip = 0x094Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0950u; break;
        case 0x0950u:
            vm->cpu.ip = 0x0950u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_001c_0856(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x001Cu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_001c_0856(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
