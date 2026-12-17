#include "poolrad/batch16a_vm.h"

/* OVL_0020_0916: canonical_seg=0x0020 entry=0x0916 reachable_end=0x0B02 (492 code B, 510 bound B) */
pr_vm_status pr_vm_body_ovl_0020_0916(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0916u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0917u; break;
        case 0x0917u:
            vm->cpu.ip = 0x0917u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0919u; break;
        case 0x0919u:
            vm->cpu.ip = 0x0919u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0210u));
            pc = 0x091Du; break;
        case 0x091Du:
            vm->cpu.ip = 0x091Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF2u), (uint8_t)(0x00u));
            pc = 0x0922u; break;
        case 0x0922u:
            vm->cpu.ip = 0x0922u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0924u; break;
        case 0x0924u:
            vm->cpu.ip = 0x0924u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0925u; break;
        case 0x0925u:
            vm->cpu.ip = 0x0925u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0927u; break;
        case 0x0927u:
            vm->cpu.ip = 0x0927u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0928u; break;
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x092Au; break;
        case 0x092Au:
            vm->cpu.ip = 0x092Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x092Bu; break;
        case 0x092Bu:
            vm->cpu.ip = 0x092Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x16u));
            pc = 0x092Du; break;
        case 0x092Du:
            vm->cpu.ip = 0x092Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x092Eu; break;
        case 0x092Eu:
            vm->cpu.ip = 0x092Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0930u; break;
        case 0x0930u:
            vm->cpu.ip = 0x0930u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0934u; break;
        case 0x0934u:
            vm->cpu.ip = 0x0934u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF0u));
            pc = 0x0938u; break;
        case 0x0938u:
            vm->cpu.ip = 0x0938u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0939u; break;
        case 0x0939u:
            vm->cpu.ip = 0x0939u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x093Au; break;
        case 0x093Au:
            vm->cpu.ip = 0x093Au;
            vm->cpu.di = (uint16_t)(0x083Cu);
            pc = 0x093Du; break;
        case 0x093Du:
            vm->cpu.ip = 0x093Du;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x093Eu; break;
        case 0x093Eu:
            vm->cpu.ip = 0x093Eu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x093Fu; break;
        case 0x093Fu:
            vm->cpu.ip = 0x093Fu;
            st = pr_vm_call_far(vm, 0x0944u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0944u:
            vm->cpu.ip = 0x0944u;
            st = pr_vm_call_far(vm, 0x0949u, 0x03F1u, 0x02E8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0949u:
            vm->cpu.ip = 0x0949u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x443Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x095Au : 0x0950u; break;
        case 0x0950u:
            vm->cpu.ip = 0x0950u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0955u; break;
        case 0x0955u:
            vm->cpu.ip = 0x0955u;
            pc = pr_cc_ne(&vm->cpu) ? 0x095Au : 0x0957u; break;
        case 0x0957u:
            vm->cpu.ip = 0x0957u;
            pc = 0x09D7u; break;
        case 0x095Au:
            vm->cpu.ip = 0x095Au;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x095Fu; break;
        case 0x095Fu:
            vm->cpu.ip = 0x095Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0990u : 0x0961u; break;
        case 0x0961u:
            vm->cpu.ip = 0x0961u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84DAu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0966u; break;
        case 0x0966u:
            vm->cpu.ip = 0x0966u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0990u : 0x0968u; break;
        case 0x0968u:
            vm->cpu.ip = 0x0968u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x096Au; break;
        case 0x096Au:
            vm->cpu.ip = 0x096Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x096Bu; break;
        case 0x096Bu:
            vm->cpu.ip = 0x096Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x096Du; break;
        case 0x096Du:
            vm->cpu.ip = 0x096Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x096Eu; break;
        case 0x096Eu:
            vm->cpu.ip = 0x096Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0970u; break;
        case 0x0970u:
            vm->cpu.ip = 0x0970u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0971u; break;
        case 0x0971u:
            vm->cpu.ip = 0x0971u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED9u));
            pc = 0x0975u; break;
        case 0x0975u:
            vm->cpu.ip = 0x0975u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0976u; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0977u; break;
        case 0x0977u:
            vm->cpu.ip = 0x0977u;
            vm->cpu.di = (uint16_t)(0x083Du);
            pc = 0x097Au; break;
        case 0x097Au:
            vm->cpu.ip = 0x097Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x097Bu; break;
        case 0x097Bu:
            vm->cpu.ip = 0x097Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x097Cu; break;
        case 0x097Cu:
            vm->cpu.ip = 0x097Cu;
            st = pr_vm_call_far(vm, 0x0981u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0981u:
            vm->cpu.ip = 0x0981u;
            st = pr_vm_call_far(vm, 0x0986u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0986u:
            vm->cpu.ip = 0x0986u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0988u; break;
        case 0x0988u:
            vm->cpu.ip = 0x0988u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u), (uint16_t)(vm->cpu.ax));
            pc = 0x098Bu; break;
        case 0x098Bu:
            vm->cpu.ip = 0x098Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u), (uint16_t)(vm->cpu.ax));
            pc = 0x098Eu; break;
        case 0x098Eu:
            vm->cpu.ip = 0x098Eu;
            pc = 0x09D5u; break;
        case 0x0990u:
            vm->cpu.ip = 0x0990u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0995u; break;
        case 0x0995u:
            vm->cpu.ip = 0x0995u;
            pc = pr_cc_e(&vm->cpu) ? 0x09B7u : 0x0997u; break;
        case 0x0997u:
            vm->cpu.ip = 0x0997u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0999u; break;
        case 0x0999u:
            vm->cpu.ip = 0x0999u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x099Au; break;
        case 0x099Au:
            vm->cpu.ip = 0x099Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x099Cu; break;
        case 0x099Cu:
            vm->cpu.ip = 0x099Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x099Du; break;
        case 0x099Du:
            vm->cpu.ip = 0x099Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x099Fu; break;
        case 0x099Fu:
            vm->cpu.ip = 0x099Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09A0u; break;
        case 0x09A0u:
            vm->cpu.ip = 0x09A0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDAu));
            pc = 0x09A4u; break;
        case 0x09A4u:
            vm->cpu.ip = 0x09A4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09A5u; break;
        case 0x09A5u:
            vm->cpu.ip = 0x09A5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09A6u; break;
        case 0x09A6u:
            vm->cpu.ip = 0x09A6u;
            vm->cpu.di = (uint16_t)(0x0855u);
            pc = 0x09A9u; break;
        case 0x09A9u:
            vm->cpu.ip = 0x09A9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09AAu; break;
        case 0x09AAu:
            vm->cpu.ip = 0x09AAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09ABu; break;
        case 0x09ABu:
            vm->cpu.ip = 0x09ABu;
            st = pr_vm_call_far(vm, 0x09B0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09B0u:
            vm->cpu.ip = 0x09B0u;
            st = pr_vm_call_far(vm, 0x09B5u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09B5u:
            vm->cpu.ip = 0x09B5u;
            pc = 0x09D5u; break;
        case 0x09B7u:
            vm->cpu.ip = 0x09B7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x09B9u; break;
        case 0x09B9u:
            vm->cpu.ip = 0x09B9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09BAu; break;
        case 0x09BAu:
            vm->cpu.ip = 0x09BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x09BCu; break;
        case 0x09BCu:
            vm->cpu.ip = 0x09BCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09BDu; break;
        case 0x09BDu:
            vm->cpu.ip = 0x09BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x09BFu; break;
        case 0x09BFu:
            vm->cpu.ip = 0x09BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09C0u; break;
        case 0x09C0u:
            vm->cpu.ip = 0x09C0u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDEu));
            pc = 0x09C4u; break;
        case 0x09C4u:
            vm->cpu.ip = 0x09C4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09C5u; break;
        case 0x09C5u:
            vm->cpu.ip = 0x09C5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09C6u; break;
        case 0x09C6u:
            vm->cpu.ip = 0x09C6u;
            vm->cpu.di = (uint16_t)(0x086Cu);
            pc = 0x09C9u; break;
        case 0x09C9u:
            vm->cpu.ip = 0x09C9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09CAu; break;
        case 0x09CAu:
            vm->cpu.ip = 0x09CAu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09CBu; break;
        case 0x09CBu:
            vm->cpu.ip = 0x09CBu;
            st = pr_vm_call_far(vm, 0x09D0u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09D0u:
            vm->cpu.ip = 0x09D0u;
            st = pr_vm_call_far(vm, 0x09D5u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09D5u:
            vm->cpu.ip = 0x09D5u;
            pc = 0x0A24u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x443Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09DCu; break;
        case 0x09DCu:
            vm->cpu.ip = 0x09DCu;
            pc = pr_cc_e(&vm->cpu) ? 0x0A06u : 0x09DEu; break;
        case 0x09DEu:
            vm->cpu.ip = 0x09DEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x09E0u; break;
        case 0x09E0u:
            vm->cpu.ip = 0x09E0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E1u; break;
        case 0x09E1u:
            vm->cpu.ip = 0x09E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x09E3u; break;
        case 0x09E3u:
            vm->cpu.ip = 0x09E3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E4u; break;
        case 0x09E4u:
            vm->cpu.ip = 0x09E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x09E6u; break;
        case 0x09E6u:
            vm->cpu.ip = 0x09E6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09E7u; break;
        case 0x09E7u:
            vm->cpu.ip = 0x09E7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDDu));
            pc = 0x09EBu; break;
        case 0x09EBu:
            vm->cpu.ip = 0x09EBu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09ECu; break;
        case 0x09ECu:
            vm->cpu.ip = 0x09ECu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09EDu; break;
        case 0x09EDu:
            vm->cpu.ip = 0x09EDu;
            vm->cpu.di = (uint16_t)(0x087Fu);
            pc = 0x09F0u; break;
        case 0x09F0u:
            vm->cpu.ip = 0x09F0u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x09F1u; break;
        case 0x09F1u:
            vm->cpu.ip = 0x09F1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            st = pr_vm_call_far(vm, 0x09F7u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09F7u:
            vm->cpu.ip = 0x09F7u;
            st = pr_vm_call_far(vm, 0x09FCu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09FCu:
            vm->cpu.ip = 0x09FCu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x09FEu; break;
        case 0x09FEu:
            vm->cpu.ip = 0x09FEu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A01u; break;
        case 0x0A01u:
            vm->cpu.ip = 0x0A01u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u), (uint16_t)(vm->cpu.ax));
            pc = 0x0A04u; break;
        case 0x0A04u:
            vm->cpu.ip = 0x0A04u;
            pc = 0x0A24u; break;
        case 0x0A06u:
            vm->cpu.ip = 0x0A06u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A08u; break;
        case 0x0A08u:
            vm->cpu.ip = 0x0A08u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A09u; break;
        case 0x0A09u:
            vm->cpu.ip = 0x0A09u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0A0Bu; break;
        case 0x0A0Bu:
            vm->cpu.ip = 0x0A0Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0A0Eu; break;
        case 0x0A0Eu:
            vm->cpu.ip = 0x0A0Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A0Fu; break;
        case 0x0A0Fu:
            vm->cpu.ip = 0x0A0Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFED3u));
            pc = 0x0A13u; break;
        case 0x0A13u:
            vm->cpu.ip = 0x0A13u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A14u; break;
        case 0x0A14u:
            vm->cpu.ip = 0x0A14u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A15u; break;
        case 0x0A15u:
            vm->cpu.ip = 0x0A15u;
            vm->cpu.di = (uint16_t)(0x0893u);
            pc = 0x0A18u; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A19u; break;
        case 0x0A19u:
            vm->cpu.ip = 0x0A19u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A1Au; break;
        case 0x0A1Au:
            vm->cpu.ip = 0x0A1Au;
            st = pr_vm_call_far(vm, 0x0A1Fu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A1Fu:
            vm->cpu.ip = 0x0A1Fu;
            st = pr_vm_call_far(vm, 0x0A24u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A24u:
            vm->cpu.ip = 0x0A24u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0A27u; break;
        case 0x0A27u:
            vm->cpu.ip = 0x0A27u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A2Au; break;
        case 0x0A2Au:
            vm->cpu.ip = 0x0A2Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0A2Cu; break;
        case 0x0A2Cu:
            vm->cpu.ip = 0x0A2Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A2Du; break;
        case 0x0A2Du:
            vm->cpu.ip = 0x0A2Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x0A30u; break;
        case 0x0A30u:
            vm->cpu.ip = 0x0A30u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A31u; break;
        case 0x0A31u:
            vm->cpu.ip = 0x0A31u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A32u; break;
        case 0x0A32u:
            vm->cpu.ip = 0x0A32u;
            vm->cpu.ax = (uint16_t)(0x000Au);
            pc = 0x0A35u; break;
        case 0x0A35u:
            vm->cpu.ip = 0x0A35u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A36u; break;
        case 0x0A36u:
            vm->cpu.ip = 0x0A36u;
            st = pr_vm_call_far(vm, 0x0A3Bu, 0x0AF8u, 0x1366u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A3Bu:
            vm->cpu.ip = 0x0A3Bu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x84D4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A40u; break;
        case 0x0A40u:
            vm->cpu.ip = 0x0A40u;
            pc = pr_cc_e(&vm->cpu) ? 0x0A6Du : 0x0A42u; break;
        case 0x0A42u:
            vm->cpu.ip = 0x0A42u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF1u));
            pc = 0x0A46u; break;
        case 0x0A46u:
            vm->cpu.ip = 0x0A46u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A47u; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A48u; break;
        case 0x0A48u:
            vm->cpu.ip = 0x0A48u;
            vm->cpu.di = (uint16_t)(0x08B1u);
            pc = 0x0A4Bu; break;
        case 0x0A4Bu:
            vm->cpu.ip = 0x0A4Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A4Cu; break;
        case 0x0A4Cu:
            vm->cpu.ip = 0x0A4Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A4Du; break;
        case 0x0A4Du:
            vm->cpu.ip = 0x0A4Du;
            st = pr_vm_call_far(vm, 0x0A52u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A52u:
            vm->cpu.ip = 0x0A52u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x0A55u; break;
        case 0x0A55u:
            vm->cpu.ip = 0x0A55u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A56u; break;
        case 0x0A56u:
            vm->cpu.ip = 0x0A56u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A57u; break;
        case 0x0A57u:
            vm->cpu.ip = 0x0A57u;
            st = pr_vm_call_far(vm, 0x0A5Cu, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A5Cu:
            vm->cpu.ip = 0x0A5Cu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF5u));
            pc = 0x0A60u; break;
        case 0x0A60u:
            vm->cpu.ip = 0x0A60u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A61u; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0A65u; break;
        case 0x0A65u:
            vm->cpu.ip = 0x0A65u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A66u; break;
        case 0x0A66u:
            vm->cpu.ip = 0x0A66u;
            st = pr_vm_call_far(vm, 0x0A6Bu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            pc = 0x0A96u; break;
        case 0x0A6Du:
            vm->cpu.ip = 0x0A6Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFDF1u));
            pc = 0x0A71u; break;
        case 0x0A71u:
            vm->cpu.ip = 0x0A71u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A72u; break;
        case 0x0A72u:
            vm->cpu.ip = 0x0A72u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A73u; break;
        case 0x0A73u:
            vm->cpu.ip = 0x0A73u;
            vm->cpu.di = (uint16_t)(0x08C7u);
            pc = 0x0A76u; break;
        case 0x0A76u:
            vm->cpu.ip = 0x0A76u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0A77u; break;
        case 0x0A77u:
            vm->cpu.ip = 0x0A77u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A78u; break;
        case 0x0A78u:
            vm->cpu.ip = 0x0A78u;
            st = pr_vm_call_far(vm, 0x0A7Du, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A7Du:
            vm->cpu.ip = 0x0A7Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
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
            st = pr_vm_call_far(vm, 0x0A87u, 0x0AF8u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A87u:
            vm->cpu.ip = 0x0A87u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF5u));
            pc = 0x0A8Bu; break;
        case 0x0A8Bu:
            vm->cpu.ip = 0x0A8Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0A8Cu; break;
        case 0x0A8Cu:
            vm->cpu.ip = 0x0A8Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A8Du; break;
        case 0x0A8Du:
            vm->cpu.ip = 0x0A8Du;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0A90u; break;
        case 0x0A90u:
            vm->cpu.ip = 0x0A90u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            st = pr_vm_call_far(vm, 0x0A96u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A96u:
            vm->cpu.ip = 0x0A96u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A98u; break;
        case 0x0A98u:
            vm->cpu.ip = 0x0A98u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A99u; break;
        case 0x0A99u:
            vm->cpu.ip = 0x0A99u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x0A9Bu; break;
        case 0x0A9Bu:
            vm->cpu.ip = 0x0A9Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A9Cu; break;
        case 0x0A9Cu:
            vm->cpu.ip = 0x0A9Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0A9Eu; break;
        case 0x0A9Eu:
            vm->cpu.ip = 0x0A9Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A9Fu; break;
        case 0x0A9Fu:
            vm->cpu.ip = 0x0A9Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF5u));
            pc = 0x0AA3u; break;
        case 0x0AA3u:
            vm->cpu.ip = 0x0AA3u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AA4u; break;
        case 0x0AA4u:
            vm->cpu.ip = 0x0AA4u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AA5u; break;
        case 0x0AA5u:
            vm->cpu.ip = 0x0AA5u;
            st = pr_vm_call_far(vm, 0x0AAAu, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AAAu:
            vm->cpu.ip = 0x0AAAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0AACu; break;
        case 0x0AACu:
            vm->cpu.ip = 0x0AACu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AADu; break;
        case 0x0AADu:
            vm->cpu.ip = 0x0AADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x07u));
            pc = 0x0AAFu; break;
        case 0x0AAFu:
            vm->cpu.ip = 0x0AAFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB0u; break;
        case 0x0AB0u:
            vm->cpu.ip = 0x0AB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0AB2u; break;
        case 0x0AB2u:
            vm->cpu.ip = 0x0AB2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AB3u; break;
        case 0x0AB3u:
            vm->cpu.ip = 0x0AB3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEDEu));
            pc = 0x0AB7u; break;
        case 0x0AB7u:
            vm->cpu.ip = 0x0AB7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AB8u; break;
        case 0x0AB8u:
            vm->cpu.ip = 0x0AB8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AB9u; break;
        case 0x0AB9u:
            vm->cpu.ip = 0x0AB9u;
            vm->cpu.di = (uint16_t)(0x08E0u);
            pc = 0x0ABCu; break;
        case 0x0ABCu:
            vm->cpu.ip = 0x0ABCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0ABDu; break;
        case 0x0ABDu:
            vm->cpu.ip = 0x0ABDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0ABEu; break;
        case 0x0ABEu:
            vm->cpu.ip = 0x0ABEu;
            st = pr_vm_call_far(vm, 0x0AC3u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AC3u:
            vm->cpu.ip = 0x0AC3u;
            st = pr_vm_call_far(vm, 0x0AC8u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AC8u:
            vm->cpu.ip = 0x0AC8u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF2u));
            pc = 0x0ACCu; break;
        case 0x0ACCu:
            vm->cpu.ip = 0x0ACCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0ACDu; break;
        case 0x0ACDu:
            vm->cpu.ip = 0x0ACDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0ACEu; break;
        case 0x0ACEu:
            vm->cpu.ip = 0x0ACEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFECEu));
            pc = 0x0AD2u; break;
        case 0x0AD2u:
            vm->cpu.ip = 0x0AD2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AD3u; break;
        case 0x0AD3u:
            vm->cpu.ip = 0x0AD3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AD4u; break;
        case 0x0AD4u:
            vm->cpu.ip = 0x0AD4u;
            vm->cpu.di = (uint16_t)(0x08F3u);
            pc = 0x0AD7u; break;
        case 0x0AD7u:
            vm->cpu.ip = 0x0AD7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AD8u; break;
        case 0x0AD8u:
            vm->cpu.ip = 0x0AD8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AD9u; break;
        case 0x0AD9u:
            vm->cpu.ip = 0x0AD9u;
            st = pr_vm_call_far(vm, 0x0ADEu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0ADEu:
            vm->cpu.ip = 0x0ADEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0AE0u; break;
        case 0x0AE0u:
            vm->cpu.ip = 0x0AE0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AE1u; break;
        case 0x0AE1u:
            vm->cpu.ip = 0x0AE1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0AE3u; break;
        case 0x0AE3u:
            vm->cpu.ip = 0x0AE3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AE4u; break;
        case 0x0AE4u:
            vm->cpu.ip = 0x0AE4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x0AE6u; break;
        case 0x0AE6u:
            vm->cpu.ip = 0x0AE6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AE7u; break;
        case 0x0AE7u:
            vm->cpu.ip = 0x0AE7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0AE9u; break;
        case 0x0AE9u:
            vm->cpu.ip = 0x0AE9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AEAu; break;
        case 0x0AEAu:
            vm->cpu.ip = 0x0AEAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0AECu; break;
        case 0x0AECu:
            vm->cpu.ip = 0x0AECu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AEDu; break;
        case 0x0AEDu:
            vm->cpu.ip = 0x0AEDu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEF1u));
            pc = 0x0AF1u; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AF2u; break;
        case 0x0AF2u:
            vm->cpu.ip = 0x0AF2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AF3u; break;
        case 0x0AF3u:
            vm->cpu.ip = 0x0AF3u;
            st = pr_vm_call_far(vm, 0x0AF8u, 0x03C5u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFEF4u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AFCu; break;
        case 0x0AFCu:
            vm->cpu.ip = 0x0AFCu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0AFFu; break;
        case 0x0AFFu:
            vm->cpu.ip = 0x0AFFu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0020_0916(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0020u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0020_0916(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
