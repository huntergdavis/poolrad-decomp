#include "poolrad/batch16b_vm.h"

/* OVL_006A_090A: canonical_seg=0x006A entry=0x090A reachable_end=0x0AB9 (431 code B, 593 bound B) */
pr_vm_status pr_vm_body_ovl_006a_090a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x090Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x090Au:
            vm->cpu.ip = 0x090Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x090Bu; break;
        case 0x090Bu:
            vm->cpu.ip = 0x090Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x090Du; break;
        case 0x090Du:
            vm->cpu.ip = 0x090Du;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0022u));
            pc = 0x0910u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x0912u; break;
        case 0x0912u:
            vm->cpu.ip = 0x0912u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0913u; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0914u; break;
        case 0x0914u:
            vm->cpu.ip = 0x0914u;
            st = pr_vm_call_near(vm, 0x0917u, 0x036Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0917u:
            vm->cpu.ip = 0x0917u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0919u; break;
        case 0x0919u:
            vm->cpu.ip = 0x0919u;
            pc = pr_cc_ne(&vm->cpu) ? 0x091Eu : 0x091Bu; break;
        case 0x091Bu:
            vm->cpu.ip = 0x091Bu;
            pc = 0x0AB5u; break;
        case 0x091Eu:
            vm->cpu.ip = 0x091Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x00u));
            pc = 0x0922u; break;
        case 0x0922u:
            vm->cpu.ip = 0x0922u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(0xFFFFu));
            pc = 0x0927u; break;
        case 0x0927u:
            vm->cpu.ip = 0x0927u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0929u; break;
        case 0x0929u:
            vm->cpu.ip = 0x0929u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x092Au; break;
        case 0x092Au:
            vm->cpu.ip = 0x092Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x092Cu; break;
        case 0x092Cu:
            vm->cpu.ip = 0x092Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x092Du; break;
        case 0x092Du:
            vm->cpu.ip = 0x092Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x0930u; break;
        case 0x0930u:
            vm->cpu.ip = 0x0930u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0932u; break;
        case 0x0932u:
            vm->cpu.ip = 0x0932u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0935u; break;
        case 0x0935u:
            vm->cpu.ip = 0x0935u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0936u; break;
        case 0x0936u:
            vm->cpu.ip = 0x0936u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            st = pr_vm_call_far(vm, 0x093Cu, 0x0085u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x093Cu:
            vm->cpu.ip = 0x093Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x093Fu; break;
        case 0x093Fu:
            vm->cpu.ip = 0x093Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x0943u; break;
        case 0x0943u:
            vm->cpu.ip = 0x0943u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0947u; break;
        case 0x0947u:
            vm->cpu.ip = 0x0947u;
            pc = pr_cc_e(&vm->cpu) ? 0x097Eu : 0x0949u; break;
        case 0x0949u:
            vm->cpu.ip = 0x0949u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE1u));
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
            vm->cpu.di = (uint16_t)(0x08BFu);
            pc = 0x0951u; break;
        case 0x0951u:
            vm->cpu.ip = 0x0951u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0952u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0953u; break;
        case 0x0953u:
            vm->cpu.ip = 0x0953u;
            st = pr_vm_call_far(vm, 0x0958u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0958u:
            vm->cpu.ip = 0x0958u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x095Au; break;
        case 0x095Au:
            vm->cpu.ip = 0x095Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x095Bu; break;
        case 0x095Bu:
            vm->cpu.ip = 0x095Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x095Du; break;
        case 0x095Du:
            vm->cpu.ip = 0x095Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x095Eu; break;
        case 0x095Eu:
            vm->cpu.ip = 0x095Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0960u; break;
        case 0x0960u:
            vm->cpu.ip = 0x0960u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0961u; break;
        case 0x0961u:
            vm->cpu.ip = 0x0961u;
            st = pr_vm_call_far(vm, 0x0966u, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0966u:
            vm->cpu.ip = 0x0966u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x0968u; break;
        case 0x0968u:
            vm->cpu.ip = 0x0968u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0978u : 0x096Au; break;
        case 0x096Au:
            vm->cpu.ip = 0x096Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x096Eu; break;
        case 0x096Eu:
            vm->cpu.ip = 0x096Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0972u; break;
        case 0x0972u:
            vm->cpu.ip = 0x0972u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0973u; break;
        case 0x0973u:
            vm->cpu.ip = 0x0973u;
            st = pr_vm_call_near(vm, 0x0976u, 0x0159u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            pc = 0x097Cu; break;
        case 0x0978u:
            vm->cpu.ip = 0x0978u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x097Cu; break;
        case 0x097Cu:
            vm->cpu.ip = 0x097Cu;
            pc = 0x0982u; break;
        case 0x097Eu:
            vm->cpu.ip = 0x097Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0982u; break;
        case 0x0982u:
            vm->cpu.ip = 0x0982u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(0xFFFFu));
            pc = 0x0987u; break;
        case 0x0987u:
            vm->cpu.ip = 0x0987u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x098Bu; break;
        case 0x098Bu:
            vm->cpu.ip = 0x098Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0990u : 0x098Du; break;
        case 0x098Du:
            vm->cpu.ip = 0x098Du;
            pc = 0x0A54u; break;
        case 0x0990u:
            vm->cpu.ip = 0x0990u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0991u; break;
        case 0x0991u:
            vm->cpu.ip = 0x0991u;
            st = pr_vm_call_near(vm, 0x0994u, 0x05A4u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0994u:
            vm->cpu.ip = 0x0994u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0996u; break;
        case 0x0996u:
            vm->cpu.ip = 0x0996u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0998u; break;
        case 0x0998u:
            vm->cpu.ip = 0x0998u;
            pc = pr_cc_ne(&vm->cpu) ? 0x099Bu : 0x099Au; break;
        case 0x099Au:
            vm->cpu.ip = 0x099Au;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x099Bu; break;
        case 0x099Bu:
            vm->cpu.ip = 0x099Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x099Eu; break;
        case 0x099Eu:
            vm->cpu.ip = 0x099Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09A2u; break;
        case 0x09A2u:
            vm->cpu.ip = 0x09A2u;
            pc = pr_cc_e(&vm->cpu) ? 0x09C9u : 0x09A4u; break;
        case 0x09A4u:
            vm->cpu.ip = 0x09A4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x09A8u; break;
        case 0x09A8u:
            vm->cpu.ip = 0x09A8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x09ACu; break;
        case 0x09ACu:
            vm->cpu.ip = 0x09ACu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFDEu));
            pc = 0x09AFu; break;
        case 0x09AFu:
            vm->cpu.ip = 0x09AFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09B0u; break;
        case 0x09B0u:
            vm->cpu.ip = 0x09B0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09B1u; break;
        case 0x09B1u:
            vm->cpu.ip = 0x09B1u;
            vm->cpu.di = (uint16_t)(0x08D7u);
            pc = 0x09B4u; break;
        case 0x09B4u:
            vm->cpu.ip = 0x09B4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09B5u; break;
        case 0x09B5u:
            vm->cpu.ip = 0x09B5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09B6u; break;
        case 0x09B6u:
            vm->cpu.ip = 0x09B6u;
            st = pr_vm_call_far(vm, 0x09BBu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09BBu:
            vm->cpu.ip = 0x09BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x09BDu; break;
        case 0x09BDu:
            vm->cpu.ip = 0x09BDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09BEu; break;
        case 0x09BEu:
            vm->cpu.ip = 0x09BEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x09C0u; break;
        case 0x09C0u:
            vm->cpu.ip = 0x09C0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C1u; break;
        case 0x09C1u:
            vm->cpu.ip = 0x09C1u;
            st = pr_vm_call_far(vm, 0x09C6u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09C6u:
            vm->cpu.ip = 0x09C6u;
            pc = 0x0A51u; break;
        case 0x09C9u:
            vm->cpu.ip = 0x09C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x09CBu; break;
        case 0x09CBu:
            vm->cpu.ip = 0x09CBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09CCu; break;
        case 0x09CCu:
            vm->cpu.ip = 0x09CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x09CEu; break;
        case 0x09CEu:
            vm->cpu.ip = 0x09CEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09CFu; break;
        case 0x09CFu:
            vm->cpu.ip = 0x09CFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x09D2u; break;
        case 0x09D2u:
            vm->cpu.ip = 0x09D2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09D3u; break;
        case 0x09D3u:
            vm->cpu.ip = 0x09D3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D4u; break;
        case 0x09D4u:
            vm->cpu.ip = 0x09D4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x09D7u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09D8u; break;
        case 0x09D8u:
            vm->cpu.ip = 0x09D8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D9u; break;
        case 0x09D9u:
            vm->cpu.ip = 0x09D9u;
            st = pr_vm_call_far(vm, 0x09DEu, 0x0085u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09DEu:
            vm->cpu.ip = 0x09DEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09E1u; break;
        case 0x09E1u:
            vm->cpu.ip = 0x09E1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x01u));
            pc = 0x09E5u; break;
        case 0x09E5u:
            vm->cpu.ip = 0x09E5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09E9u; break;
        case 0x09E9u:
            vm->cpu.ip = 0x09E9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x09F1u : 0x09EBu; break;
        case 0x09EBu:
            vm->cpu.ip = 0x09EBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(0x01u));
            pc = 0x09EFu; break;
        case 0x09EFu:
            vm->cpu.ip = 0x09EFu;
            pc = 0x0A51u; break;
        case 0x09F1u:
            vm->cpu.ip = 0x09F1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x09F4u; break;
        case 0x09F4u:
            vm->cpu.ip = 0x09F4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09F6u; break;
        case 0x09F6u:
            vm->cpu.ip = 0x09F6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x09F8u; break;
        case 0x09F8u:
            vm->cpu.ip = 0x09F8u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x09FAu; break;
        case 0x09FAu:
            vm->cpu.ip = 0x09FAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x09FCu; break;
        case 0x09FCu:
            vm->cpu.ip = 0x09FCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x31FBu))));
            pc = 0x0A00u; break;
        case 0x0A00u:
            vm->cpu.ip = 0x0A00u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0A04u; break;
        case 0x0A04u:
            vm->cpu.ip = 0x0A04u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A06u; break;
        case 0x0A06u:
            vm->cpu.ip = 0x0A06u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A08u; break;
        case 0x0A08u:
            vm->cpu.ip = 0x0A08u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x0A0Au; break;
        case 0x0A0Au:
            vm->cpu.ip = 0x0A0Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x31FAu))));
            pc = 0x0A10u; break;
        case 0x0A10u:
            vm->cpu.ip = 0x0A10u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A11u; break;
        case 0x0A11u:
            vm->cpu.ip = 0x0A11u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A12u; break;
        case 0x0A12u:
            vm->cpu.ip = 0x0A12u;
            st = pr_vm_call_near(vm, 0x0A15u, 0x025Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A15u:
            vm->cpu.ip = 0x0A15u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0A17u; break;
        case 0x0A17u:
            vm->cpu.ip = 0x0A17u;
            pc = pr_cc_be(&vm->cpu) ? 0x0A51u : 0x0A19u; break;
        case 0x0A19u:
            vm->cpu.ip = 0x0A19u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x0A1Du; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0A20u; break;
        case 0x0A20u:
            vm->cpu.ip = 0x0A20u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A22u; break;
        case 0x0A22u:
            vm->cpu.ip = 0x0A22u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0A26u; break;
        case 0x0A26u:
            vm->cpu.ip = 0x0A26u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A28u; break;
        case 0x0A28u:
            vm->cpu.ip = 0x0A28u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0017u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A2Du; break;
        case 0x0A2Du:
            vm->cpu.ip = 0x0A2Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0A34u : 0x0A2Fu; break;
        case 0x0A2Fu:
            vm->cpu.ip = 0x0A2Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0A32u; break;
        case 0x0A32u:
            vm->cpu.ip = 0x0A32u;
            pc = 0x0A1Du; break;
        case 0x0A34u:
            vm->cpu.ip = 0x0A34u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0A37u; break;
        case 0x0A37u:
            vm->cpu.ip = 0x0A37u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A39u; break;
        case 0x0A39u:
            vm->cpu.ip = 0x0A39u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0080u));
            pc = 0x0A3Cu; break;
        case 0x0A3Cu:
            vm->cpu.ip = 0x0A3Cu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A3Eu; break;
        case 0x0A3Eu:
            vm->cpu.ip = 0x0A3Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0A41u; break;
        case 0x0A41u:
            vm->cpu.ip = 0x0A41u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A43u; break;
        case 0x0A43u:
            vm->cpu.ip = 0x0A43u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0A47u; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0A49u; break;
        case 0x0A49u:
            vm->cpu.ip = 0x0A49u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0017u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0A4Du; break;
        case 0x0A4Du:
            vm->cpu.ip = 0x0A4Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A4Eu; break;
        case 0x0A4Eu:
            vm->cpu.ip = 0x0A4Eu;
            st = pr_vm_call_near(vm, 0x0A51u, 0x0824u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A51u:
            vm->cpu.ip = 0x0A51u;
            pc = 0x0987u; break;
        case 0x0A54u:
            vm->cpu.ip = 0x0A54u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0xFFFFu); }
            pc = 0x0A58u; break;
        case 0x0A58u:
            vm->cpu.ip = 0x0A58u;
            pc = pr_cc_e(&vm->cpu) ? 0x0AAAu : 0x0A5Au; break;
        case 0x0A5Au:
            vm->cpu.ip = 0x0A5Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(0xFFFFu));
            pc = 0x0A5Fu; break;
        case 0x0A5Fu:
            vm->cpu.ip = 0x0A5Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0A61u; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0A64u; break;
        case 0x0A64u:
            vm->cpu.ip = 0x0A64u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A65u; break;
        case 0x0A65u:
            vm->cpu.ip = 0x0A65u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF9u));
            pc = 0x0A68u; break;
        case 0x0A68u:
            vm->cpu.ip = 0x0A68u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A69u; break;
        case 0x0A69u:
            vm->cpu.ip = 0x0A69u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A6Au; break;
        case 0x0A6Au:
            vm->cpu.ip = 0x0A6Au;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x0A6Du; break;
        case 0x0A6Du:
            vm->cpu.ip = 0x0A6Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A6Eu; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A6Fu; break;
        case 0x0A6Fu:
            vm->cpu.ip = 0x0A6Fu;
            st = pr_vm_call_far(vm, 0x0A74u, 0x0085u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A74u:
            vm->cpu.ip = 0x0A74u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A77u; break;
        case 0x0A77u:
            vm->cpu.ip = 0x0A77u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A7Bu; break;
        case 0x0A7Bu:
            vm->cpu.ip = 0x0A7Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x0AAAu : 0x0A7Du; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE1u));
            pc = 0x0A80u; break;
        case 0x0A80u:
            vm->cpu.ip = 0x0A80u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A81u; break;
        case 0x0A81u:
            vm->cpu.ip = 0x0A81u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A82u; break;
        case 0x0A82u:
            vm->cpu.ip = 0x0A82u;
            vm->cpu.di = (uint16_t)(0x08F2u);
            pc = 0x0A85u; break;
        case 0x0A85u:
            vm->cpu.ip = 0x0A85u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A86u; break;
        case 0x0A86u:
            vm->cpu.ip = 0x0A86u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A87u; break;
        case 0x0A87u:
            vm->cpu.ip = 0x0A87u;
            st = pr_vm_call_far(vm, 0x0A8Cu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A8Cu:
            vm->cpu.ip = 0x0A8Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Eu));
            pc = 0x0A8Eu; break;
        case 0x0A8Eu:
            vm->cpu.ip = 0x0A8Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A8Fu; break;
        case 0x0A8Fu:
            vm->cpu.ip = 0x0A8Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A92u; break;
        case 0x0A92u:
            vm->cpu.ip = 0x0A92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0A94u; break;
        case 0x0A94u:
            vm->cpu.ip = 0x0A94u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A95u; break;
        case 0x0A95u:
            vm->cpu.ip = 0x0A95u;
            st = pr_vm_call_far(vm, 0x0A9Au, 0x03C5u, 0x0039u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A9Au:
            vm->cpu.ip = 0x0A9Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x0A9Cu; break;
        case 0x0A9Cu:
            vm->cpu.ip = 0x0A9Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0AAAu : 0x0A9Eu; break;
        case 0x0A9Eu:
            vm->cpu.ip = 0x0A9Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x0AA2u; break;
        case 0x0AA2u:
            vm->cpu.ip = 0x0AA2u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0AA6u; break;
        case 0x0AA6u:
            vm->cpu.ip = 0x0AA6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AA7u; break;
        case 0x0AA7u:
            vm->cpu.ip = 0x0AA7u;
            st = pr_vm_call_near(vm, 0x0AAAu, 0x0159u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AAAu:
            vm->cpu.ip = 0x0AAAu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0AAEu; break;
        case 0x0AAEu:
            vm->cpu.ip = 0x0AAEu;
            pc = pr_cc_e(&vm->cpu) ? 0x0AB5u : 0x0AB0u; break;
        case 0x0AB0u:
            vm->cpu.ip = 0x0AB0u;
            st = pr_vm_call_far(vm, 0x0AB5u, 0x00BAu, 0x27D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AB5u:
            vm->cpu.ip = 0x0AB5u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0AB7u; break;
        case 0x0AB7u:
            vm->cpu.ip = 0x0AB7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0AB8u; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_090a(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x006Au };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_006a_090a(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
