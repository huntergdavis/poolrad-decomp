#include "poolrad/batch16b_vm.h"

/* OVL_005E_2998: canonical_seg=0x005E entry=0x2998 reachable_end=0x2A69 (209 code B, 264 bound B) */
pr_vm_status pr_vm_body_ovl_005e_2998(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2998u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2998u:
            vm->cpu.ip = 0x2998u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2999u; break;
        case 0x2999u:
            vm->cpu.ip = 0x2999u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x299Bu; break;
        case 0x299Bu:
            vm->cpu.ip = 0x299Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0014u));
            pc = 0x299Eu; break;
        case 0x299Eu:
            vm->cpu.ip = 0x299Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x29A1u; break;
        case 0x29A1u:
            vm->cpu.ip = 0x29A1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x29A4u; break;
        case 0x29A4u:
            vm->cpu.ip = 0x29A4u;
            st = pr_vm_call_far(vm, 0x29A9u, 0x00BAu, 0x23B7u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29A9u:
            vm->cpu.ip = 0x29A9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x29ACu; break;
        case 0x29ACu:
            vm->cpu.ip = 0x29ACu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu)));
            pc = 0x29B1u; break;
        case 0x29B1u:
            vm->cpu.ip = 0x29B1u;
            pc = pr_cc_e(&vm->cpu) ? 0x29BEu : 0x29B3u; break;
        case 0x29B3u:
            vm->cpu.ip = 0x29B3u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x29B6u; break;
        case 0x29B6u:
            vm->cpu.ip = 0x29B6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Fu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x29BCu; break;
        case 0x29BCu:
            vm->cpu.ip = 0x29BCu;
            pc = pr_cc_e(&vm->cpu) ? 0x29C5u : 0x29BEu; break;
        case 0x29BEu:
            vm->cpu.ip = 0x29BEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x29C2u; break;
        case 0x29C2u:
            vm->cpu.ip = 0x29C2u;
            pc = 0x2A60u; break;
        case 0x29C5u:
            vm->cpu.ip = 0x29C5u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEDu));
            pc = 0x29C8u; break;
        case 0x29C8u:
            vm->cpu.ip = 0x29C8u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x29C9u; break;
        case 0x29C9u:
            vm->cpu.ip = 0x29C9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29CAu; break;
        case 0x29CAu:
            vm->cpu.ip = 0x29CAu;
            vm->cpu.di = (uint16_t)(0x298Au);
            pc = 0x29CDu; break;
        case 0x29CDu:
            vm->cpu.ip = 0x29CDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x29CEu; break;
        case 0x29CEu:
            vm->cpu.ip = 0x29CEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x29CFu; break;
        case 0x29CFu:
            vm->cpu.ip = 0x29CFu;
            st = pr_vm_call_far(vm, 0x29D4u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29D4u:
            vm->cpu.ip = 0x29D4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x29D6u; break;
        case 0x29D6u:
            vm->cpu.ip = 0x29D6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29D7u; break;
        case 0x29D7u:
            vm->cpu.ip = 0x29D7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x29D9u; break;
        case 0x29D9u:
            vm->cpu.ip = 0x29D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29DAu; break;
        case 0x29DAu:
            vm->cpu.ip = 0x29DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x29DCu; break;
        case 0x29DCu:
            vm->cpu.ip = 0x29DCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x29DDu; break;
        case 0x29DDu:
            vm->cpu.ip = 0x29DDu;
            st = pr_vm_call_far(vm, 0x29E2u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x29E2u:
            vm->cpu.ip = 0x29E2u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x59u);
            pc = 0x29E4u; break;
        case 0x29E4u:
            vm->cpu.ip = 0x29E4u;
            pc = pr_cc_e(&vm->cpu) ? 0x29ECu : 0x29E6u; break;
        case 0x29E6u:
            vm->cpu.ip = 0x29E6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x29EAu; break;
        case 0x29EAu:
            vm->cpu.ip = 0x29EAu;
            pc = 0x2A60u; break;
        case 0x29ECu:
            vm->cpu.ip = 0x29ECu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x29F0u; break;
        case 0x29F0u:
            vm->cpu.ip = 0x29F0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6DE2u), (uint8_t)(0x01u));
            pc = 0x29F5u; break;
        case 0x29F5u:
            vm->cpu.ip = 0x29F5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D6u)));
            pc = 0x29F9u; break;
        case 0x29F9u:
            vm->cpu.ip = 0x29F9u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0666u), (uint16_t)(0x0001u));
            pc = 0x2A00u; break;
        case 0x2A00u:
            vm->cpu.ip = 0x2A00u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D96u)));
            pc = 0x2A03u; break;
        case 0x2A03u:
            vm->cpu.ip = 0x2A03u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D98u)));
            pc = 0x2A07u; break;
        case 0x2A07u:
            vm->cpu.ip = 0x2A07u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x2A0Au; break;
        case 0x2A0Au:
            vm->cpu.ip = 0x2A0Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x2A0Du; break;
        case 0x2A0Du:
            vm->cpu.ip = 0x2A0Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2A10u; break;
        case 0x2A10u:
            vm->cpu.ip = 0x2A10u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x2A13u; break;
        case 0x2A13u:
            vm->cpu.ip = 0x2A13u;
            pc = pr_cc_e(&vm->cpu) ? 0x2A5Bu : 0x2A15u; break;
        case 0x2A15u:
            vm->cpu.ip = 0x2A15u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2A18u; break;
        case 0x2A18u:
            vm->cpu.ip = 0x2A18u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x010Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2A1Eu; break;
        case 0x2A1Eu:
            vm->cpu.ip = 0x2A1Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2A46u : 0x2A20u; break;
        case 0x2A20u:
            vm->cpu.ip = 0x2A20u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2A23u; break;
        case 0x2A23u:
            vm->cpu.ip = 0x2A23u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0084u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x2A29u; break;
        case 0x2A29u:
            vm->cpu.ip = 0x2A29u;
            pc = pr_cc_be(&vm->cpu) ? 0x2A46u : 0x2A2Bu; break;
        case 0x2A2Bu:
            vm->cpu.ip = 0x2A2Bu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2A2Eu; break;
        case 0x2A2Eu:
            vm->cpu.ip = 0x2A2Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x010Eu), (uint8_t)(0x01u));
            pc = 0x2A34u; break;
        case 0x2A34u:
            vm->cpu.ip = 0x2A34u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2A37u; break;
        case 0x2A37u:
            vm->cpu.ip = 0x2A37u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0108u)));
            pc = 0x2A3Cu; break;
        case 0x2A3Cu:
            vm->cpu.ip = 0x2A3Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x2A3Eu; break;
        case 0x2A3Eu:
            vm->cpu.ip = 0x2A3Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x2A42u; break;
        case 0x2A42u:
            vm->cpu.ip = 0x2A42u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu), (uint16_t)(vm->cpu.ax));
            pc = 0x2A46u; break;
        case 0x2A46u:
            vm->cpu.ip = 0x2A46u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu)));
            pc = 0x2A49u; break;
        case 0x2A49u:
            vm->cpu.ip = 0x2A49u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0104u)));
            pc = 0x2A4Eu; break;
        case 0x2A4Eu:
            vm->cpu.ip = 0x2A4Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0106u)));
            pc = 0x2A53u; break;
        case 0x2A53u:
            vm->cpu.ip = 0x2A53u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint16_t)(vm->cpu.ax));
            pc = 0x2A56u; break;
        case 0x2A56u:
            vm->cpu.ip = 0x2A56u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint16_t)(vm->cpu.dx));
            pc = 0x2A59u; break;
        case 0x2A59u:
            vm->cpu.ip = 0x2A59u;
            pc = 0x2A0Du; break;
        case 0x2A5Bu:
            vm->cpu.ip = 0x2A5Bu;
            st = pr_vm_call_far(vm, 0x2A60u, 0x00BAu, 0x23DBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2A60u:
            vm->cpu.ip = 0x2A60u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x2A63u; break;
        case 0x2A63u:
            vm->cpu.ip = 0x2A63u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x2A65u; break;
        case 0x2A65u:
            vm->cpu.ip = 0x2A65u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x2A66u; break;
        case 0x2A66u:
            vm->cpu.ip = 0x2A66u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_2998(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x005Eu };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_005e_2998(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
