#include "poolrad/batch16c_vm.h"

/* OVL_007D_0925: canonical_seg=0x007D entry=0x0925 reachable_end=0x09DB (182 code B, 194 bound B) */
pr_vm_status pr_vm_body_ovl_007d_0925(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0925u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0925u:
            vm->cpu.ip = 0x0925u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0926u; break;
        case 0x0926u:
            vm->cpu.ip = 0x0926u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0928u; break;
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x092Bu; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x092Fu; break;
        case 0x092Fu:
            vm->cpu.ip = 0x092Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x14u); }
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            pc = pr_cc_be(&vm->cpu) ? 0x093Cu : 0x0939u; break;
        case 0x0939u:
            vm->cpu.ip = 0x0939u;
            pc = 0x09CCu; break;
        case 0x093Cu:
            vm->cpu.ip = 0x093Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0940u; break;
        case 0x0940u:
            vm->cpu.ip = 0x0940u;
            pc = pr_cc_e(&vm->cpu) ? 0x0945u : 0x0942u; break;
        case 0x0942u:
            vm->cpu.ip = 0x0942u;
            pc = 0x09CCu; break;
        case 0x0945u:
            vm->cpu.ip = 0x0945u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x094Au; break;
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x094Du; break;
        case 0x094Du:
            vm->cpu.ip = 0x094Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x094Fu; break;
        case 0x094Fu:
            vm->cpu.ip = 0x094Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0017u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x7Fu); }
            pc = 0x0954u; break;
        case 0x0954u:
            vm->cpu.ip = 0x0954u;
            pc = pr_cc_be(&vm->cpu) ? 0x09C6u : 0x0956u; break;
        case 0x0956u:
            vm->cpu.ip = 0x0956u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0959u; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x095Du; break;
        case 0x095Du:
            vm->cpu.ip = 0x095Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0980u : 0x095Fu; break;
        case 0x095Fu:
            vm->cpu.ip = 0x095Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0962u; break;
        case 0x0962u:
            vm->cpu.ip = 0x0962u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0964u; break;
        case 0x0964u:
            vm->cpu.ip = 0x0964u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0967u; break;
        case 0x0967u:
            vm->cpu.ip = 0x0967u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0969u; break;
        case 0x0969u:
            vm->cpu.ip = 0x0969u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x7Fu)));
            pc = 0x096Fu; break;
        case 0x096Fu:
            vm->cpu.ip = 0x096Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0971u; break;
        case 0x0971u:
            vm->cpu.ip = 0x0971u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0973u; break;
        case 0x0973u:
            vm->cpu.ip = 0x0973u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0975u; break;
        case 0x0975u:
            vm->cpu.ip = 0x0975u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0977u; break;
        case 0x0977u:
            vm->cpu.ip = 0x0977u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x31FBu))));
            pc = 0x097Bu; break;
        case 0x097Bu:
            vm->cpu.ip = 0x097Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x097Eu; break;
        case 0x097Eu:
            vm->cpu.ip = 0x097Eu;
            pc = 0x09C6u; break;
        case 0x0980u:
            vm->cpu.ip = 0x0980u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0983u; break;
        case 0x0983u:
            vm->cpu.ip = 0x0983u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0985u; break;
        case 0x0985u:
            vm->cpu.ip = 0x0985u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0988u; break;
        case 0x0988u:
            vm->cpu.ip = 0x0988u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x098Au; break;
        case 0x098Au:
            vm->cpu.ip = 0x098Au;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0017u);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_sub8(vm, pr_vm_rd8(vm, _s, _o), 0x80u))); }
            pc = 0x098Fu; break;
        case 0x098Fu:
            vm->cpu.ip = 0x098Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0991u; break;
        case 0x0991u:
            vm->cpu.ip = 0x0991u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0992u; break;
        case 0x0992u:
            vm->cpu.ip = 0x0992u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0993u; break;
        case 0x0993u:
            vm->cpu.ip = 0x0993u;
            st = pr_vm_call_near(vm, 0x0996u, 0x05F0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0996u:
            vm->cpu.ip = 0x0996u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0999u; break;
        case 0x0999u:
            vm->cpu.ip = 0x0999u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x099Cu; break;
        case 0x099Cu:
            vm->cpu.ip = 0x099Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEFu));
            pc = 0x099Fu; break;
        case 0x099Fu:
            vm->cpu.ip = 0x099Fu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09A0u; break;
        case 0x09A0u:
            vm->cpu.ip = 0x09A0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09A1u; break;
        case 0x09A1u:
            vm->cpu.ip = 0x09A1u;
            vm->cpu.di = (uint16_t)(0x0917u);
            pc = 0x09A4u; break;
        case 0x09A4u:
            vm->cpu.ip = 0x09A4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09A5u; break;
        case 0x09A5u:
            vm->cpu.ip = 0x09A5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09A6u; break;
        case 0x09A6u:
            vm->cpu.ip = 0x09A6u;
            st = pr_vm_call_far(vm, 0x09ABu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09ABu:
            vm->cpu.ip = 0x09ABu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x09AEu; break;
        case 0x09AEu:
            vm->cpu.ip = 0x09AEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09B0u; break;
        case 0x09B0u:
            vm->cpu.ip = 0x09B0u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x09B3u; break;
        case 0x09B3u:
            vm->cpu.ip = 0x09B3u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x09B5u; break;
        case 0x09B5u:
            vm->cpu.ip = 0x09B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u))));
            pc = 0x09B9u; break;
        case 0x09B9u:
            vm->cpu.ip = 0x09B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09BAu; break;
        case 0x09BAu:
            vm->cpu.ip = 0x09BAu;
            st = pr_vm_call_far(vm, 0x09BFu, 0x0096u, 0x0048u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09BFu:
            vm->cpu.ip = 0x09BFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x09C2u; break;
        case 0x09C2u:
            vm->cpu.ip = 0x09C2u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x09C6u; break;
        case 0x09C6u:
            vm->cpu.ip = 0x09C6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x09C9u; break;
        case 0x09C9u:
            vm->cpu.ip = 0x09C9u;
            pc = 0x0933u; break;
        case 0x09CCu:
            vm->cpu.ip = 0x09CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x09CFu; break;
        case 0x09CFu:
            vm->cpu.ip = 0x09CFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09D2u; break;
        case 0x09D2u:
            vm->cpu.ip = 0x09D2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x09D5u; break;
        case 0x09D5u:
            vm->cpu.ip = 0x09D5u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x09D7u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x09D8u; break;
        case 0x09D8u:
            vm->cpu.ip = 0x09D8u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_007d_0925(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x007Du };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_007d_0925(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
