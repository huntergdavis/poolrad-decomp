#include "poolrad/recovered/batch6a_vm.h"

/* OVL_03C2_0909: canonical_seg=0x03C2 entry=0x0909 reachable_end=0x0BD9 (720 code B, 720 bound B) */
pr_vm_status pr_vm_body_ovl_03c2_0909(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0909u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0909u:
            vm->cpu.ip = 0x0909u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x090Au; break;
        case 0x090Au:
            vm->cpu.ip = 0x090Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x090Cu; break;
        case 0x090Cu:
            vm->cpu.ip = 0x090Cu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0020u));
            pc = 0x090Fu; break;
        case 0x090Fu:
            vm->cpu.ip = 0x090Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0913u; break;
        case 0x0913u:
            vm->cpu.ip = 0x0913u;
            pc = 0x0918u; break;
        case 0x0915u:
            vm->cpu.ip = 0x0915u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0918u; break;
        case 0x0918u:
            vm->cpu.ip = 0x0918u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x091Bu; break;
        case 0x091Bu:
            vm->cpu.ip = 0x091Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x091Cu; break;
        case 0x091Cu:
            vm->cpu.ip = 0x091Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x091Fu; break;
        case 0x091Fu:
            vm->cpu.ip = 0x091Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0920u; break;
        case 0x0920u:
            vm->cpu.ip = 0x0920u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x0923u; break;
        case 0x0923u:
            vm->cpu.ip = 0x0923u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0924u; break;
        case 0x0924u:
            vm->cpu.ip = 0x0924u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0925u; break;
        case 0x0925u:
            vm->cpu.ip = 0x0925u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x0928u; break;
        case 0x0928u:
            vm->cpu.ip = 0x0928u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0929u; break;
        case 0x0929u:
            vm->cpu.ip = 0x0929u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x092Au; break;
        case 0x092Au:
            vm->cpu.ip = 0x092Au;
            st = pr_vm_call_far(vm, 0x092Fu, 0x03E0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x092Fu:
            vm->cpu.ip = 0x092Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            pc = pr_cc_e(&vm->cpu) ? 0x0965u : 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x0936u; break;
        case 0x0936u:
            vm->cpu.ip = 0x0936u;
            pr_vm_cbw(vm);
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0939u; break;
        case 0x0939u:
            vm->cpu.ip = 0x0939u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x093Cu; break;
        case 0x093Cu:
            vm->cpu.ip = 0x093Cu;
            pr_vm_cbw(vm);
            pc = 0x093Du; break;
        case 0x093Du:
            vm->cpu.ip = 0x093Du;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x093Fu; break;
        case 0x093Fu:
            vm->cpu.ip = 0x093Fu;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0941u; break;
        case 0x0941u:
            vm->cpu.ip = 0x0941u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0944u; break;
        case 0x0944u:
            vm->cpu.ip = 0x0944u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0946u; break;
        case 0x0946u:
            vm->cpu.ip = 0x0946u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0948u; break;
        case 0x0948u:
            vm->cpu.ip = 0x0948u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF1u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x094Bu; break;
        case 0x094Bu:
            vm->cpu.ip = 0x094Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            pr_vm_cbw(vm);
            pc = 0x094Fu; break;
        case 0x094Fu:
            vm->cpu.ip = 0x094Fu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0951u; break;
        case 0x0951u:
            vm->cpu.ip = 0x0951u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x0954u; break;
        case 0x0954u:
            vm->cpu.ip = 0x0954u;
            pr_vm_cbw(vm);
            pc = 0x0955u; break;
        case 0x0955u:
            vm->cpu.ip = 0x0955u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0957u; break;
        case 0x0957u:
            vm->cpu.ip = 0x0957u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0959u; break;
        case 0x0959u:
            vm->cpu.ip = 0x0959u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x095Cu; break;
        case 0x095Cu:
            vm->cpu.ip = 0x095Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x095Eu; break;
        case 0x095Eu:
            vm->cpu.ip = 0x095Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0960u; break;
        case 0x0960u:
            vm->cpu.ip = 0x0960u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFEDu), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0963u; break;
        case 0x0963u:
            vm->cpu.ip = 0x0963u;
            pc = 0x0970u; break;
        case 0x0965u:
            vm->cpu.ip = 0x0965u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0968u; break;
        case 0x0968u:
            vm->cpu.ip = 0x0968u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x096Au; break;
        case 0x096Au:
            vm->cpu.ip = 0x096Au;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x096Cu; break;
        case 0x096Cu:
            vm->cpu.ip = 0x096Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF1u), (uint8_t)(0xFFu));
            pc = 0x0970u; break;
        case 0x0970u:
            vm->cpu.ip = 0x0970u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0974u; break;
        case 0x0974u:
            vm->cpu.ip = 0x0974u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0915u : 0x0976u; break;
        case 0x0976u:
            vm->cpu.ip = 0x0976u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x671Au), (uint8_t)(0x00u));
            pc = 0x097Bu; break;
        case 0x097Bu:
            vm->cpu.ip = 0x097Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x5F2Au))));
            pc = 0x097Eu; break;
        case 0x097Eu:
            vm->cpu.ip = 0x097Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0981u; break;
        case 0x0981u:
            vm->cpu.ip = 0x0981u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0983u; break;
        case 0x0983u:
            vm->cpu.ip = 0x0983u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u)));
            pc = 0x0986u; break;
        case 0x0986u:
            vm->cpu.ip = 0x0986u;
            pc = pr_cc_be(&vm->cpu) ? 0x098Bu : 0x0988u; break;
        case 0x0988u:
            vm->cpu.ip = 0x0988u;
            pc = 0x0BCFu; break;
        case 0x098Bu:
            vm->cpu.ip = 0x098Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x098Eu; break;
        case 0x098Eu:
            vm->cpu.ip = 0x098Eu;
            pc = 0x0993u; break;
        case 0x0990u:
            vm->cpu.ip = 0x0990u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0993u; break;
        case 0x0993u:
            vm->cpu.ip = 0x0993u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0996u; break;
        case 0x0996u:
            vm->cpu.ip = 0x0996u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0998u; break;
        case 0x0998u:
            vm->cpu.ip = 0x0998u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x099Au; break;
        case 0x099Au:
            vm->cpu.ip = 0x099Au;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x099Cu; break;
        case 0x099Cu:
            vm->cpu.ip = 0x099Cu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x099Eu; break;
        case 0x099Eu:
            vm->cpu.ip = 0x099Eu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(vm->cpu.di + 0x5F2Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x09A3u; break;
        case 0x09A3u:
            vm->cpu.ip = 0x09A3u;
            pc = pr_cc_a(&vm->cpu) ? 0x09A8u : 0x09A5u; break;
        case 0x09A5u:
            vm->cpu.ip = 0x09A5u;
            pc = 0x0BC4u; break;
        case 0x09A8u:
            vm->cpu.ip = 0x09A8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x00u));
            pc = 0x09ACu; break;
        case 0x09ACu:
            vm->cpu.ip = 0x09ACu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint16_t)(0x00FFu));
            pc = 0x09B1u; break;
        case 0x09B1u:
            vm->cpu.ip = 0x09B1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x09B5u; break;
        case 0x09B5u:
            vm->cpu.ip = 0x09B5u;
            pc = 0x09BAu; break;
        case 0x09B7u:
            vm->cpu.ip = 0x09B7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x09BAu; break;
        case 0x09BAu:
            vm->cpu.ip = 0x09BAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x09BDu; break;
        case 0x09BDu:
            vm->cpu.ip = 0x09BDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09BFu; break;
        case 0x09BFu:
            vm->cpu.ip = 0x09BFu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x09C1u; break;
        case 0x09C1u:
            vm->cpu.ip = 0x09C1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x09C3u; break;
        case 0x09C3u:
            vm->cpu.ip = 0x09C3u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x09C5u; break;
        case 0x09C5u:
            vm->cpu.ip = 0x09C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F2Au))));
            pc = 0x09C9u; break;
        case 0x09C9u:
            vm->cpu.ip = 0x09C9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09CAu; break;
        case 0x09CAu:
            vm->cpu.ip = 0x09CAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x09CDu; break;
        case 0x09CDu:
            vm->cpu.ip = 0x09CDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x09CEu; break;
        case 0x09CEu:
            vm->cpu.ip = 0x09CEu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF6u));
            pc = 0x09D1u; break;
        case 0x09D1u:
            vm->cpu.ip = 0x09D1u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09D2u; break;
        case 0x09D2u:
            vm->cpu.ip = 0x09D2u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D3u; break;
        case 0x09D3u:
            vm->cpu.ip = 0x09D3u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF5u));
            pc = 0x09D6u; break;
        case 0x09D6u:
            vm->cpu.ip = 0x09D6u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x09D7u; break;
        case 0x09D7u:
            vm->cpu.ip = 0x09D7u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x09D8u; break;
        case 0x09D8u:
            vm->cpu.ip = 0x09D8u;
            st = pr_vm_call_far(vm, 0x09DDu, 0x03E0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x09DDu:
            vm->cpu.ip = 0x09DDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x09DFu; break;
        case 0x09DFu:
            vm->cpu.ip = 0x09DFu;
            pc = pr_cc_e(&vm->cpu) ? 0x0A2Bu : 0x09E1u; break;
        case 0x09E1u:
            vm->cpu.ip = 0x09E1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x09E4u; break;
        case 0x09E4u:
            vm->cpu.ip = 0x09E4u;
            pr_vm_cbw(vm);
            pc = 0x09E5u; break;
        case 0x09E5u:
            vm->cpu.ip = 0x09E5u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x09E7u; break;
        case 0x09E7u:
            vm->cpu.ip = 0x09E7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x09EAu; break;
        case 0x09EAu:
            vm->cpu.ip = 0x09EAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x09ECu; break;
        case 0x09ECu:
            vm->cpu.ip = 0x09ECu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x09EEu; break;
        case 0x09EEu:
            vm->cpu.ip = 0x09EEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x09F0u; break;
        case 0x09F0u:
            vm->cpu.ip = 0x09F0u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x09F2u; break;
        case 0x09F2u:
            vm->cpu.ip = 0x09F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F27u))));
            pc = 0x09F6u; break;
        case 0x09F6u:
            vm->cpu.ip = 0x09F6u;
            pr_vm_cbw(vm);
            pc = 0x09F7u; break;
        case 0x09F7u:
            vm->cpu.ip = 0x09F7u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x09F9u; break;
        case 0x09F9u:
            vm->cpu.ip = 0x09F9u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x09FBu; break;
        case 0x09FBu:
            vm->cpu.ip = 0x09FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x09FEu; break;
        case 0x09FEu:
            vm->cpu.ip = 0x09FEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A00u; break;
        case 0x0A00u:
            vm->cpu.ip = 0x0A00u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A02u; break;
        case 0x0A02u:
            vm->cpu.ip = 0x0A02u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE9u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0A05u; break;
        case 0x0A05u:
            vm->cpu.ip = 0x0A05u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x0A08u; break;
        case 0x0A08u:
            vm->cpu.ip = 0x0A08u;
            pr_vm_cbw(vm);
            pc = 0x0A09u; break;
        case 0x0A09u:
            vm->cpu.ip = 0x0A09u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0A0Bu; break;
        case 0x0A0Bu:
            vm->cpu.ip = 0x0A0Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0A0Eu; break;
        case 0x0A0Eu:
            vm->cpu.ip = 0x0A0Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A10u; break;
        case 0x0A10u:
            vm->cpu.ip = 0x0A10u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A12u; break;
        case 0x0A12u:
            vm->cpu.ip = 0x0A12u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0A14u; break;
        case 0x0A14u:
            vm->cpu.ip = 0x0A14u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0A16u; break;
        case 0x0A16u:
            vm->cpu.ip = 0x0A16u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x5F28u))));
            pc = 0x0A1Au; break;
        case 0x0A1Au:
            vm->cpu.ip = 0x0A1Au;
            pr_vm_cbw(vm);
            pc = 0x0A1Bu; break;
        case 0x0A1Bu:
            vm->cpu.ip = 0x0A1Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x0A1Du; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0A1Fu; break;
        case 0x0A1Fu:
            vm->cpu.ip = 0x0A1Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0A22u; break;
        case 0x0A22u:
            vm->cpu.ip = 0x0A22u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A24u; break;
        case 0x0A24u:
            vm->cpu.ip = 0x0A24u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A26u; break;
        case 0x0A26u:
            vm->cpu.ip = 0x0A26u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE5u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0A29u; break;
        case 0x0A29u:
            vm->cpu.ip = 0x0A29u;
            pc = 0x0A36u; break;
        case 0x0A2Bu:
            vm->cpu.ip = 0x0A2Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0A2Eu; break;
        case 0x0A2Eu:
            vm->cpu.ip = 0x0A2Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A30u; break;
        case 0x0A30u:
            vm->cpu.ip = 0x0A30u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A32u; break;
        case 0x0A32u:
            vm->cpu.ip = 0x0A32u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE9u), (uint8_t)(0xFFu));
            pc = 0x0A36u; break;
        case 0x0A36u:
            vm->cpu.ip = 0x0A36u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0A3Au; break;
        case 0x0A3Au:
            vm->cpu.ip = 0x0A3Au;
            pc = pr_cc_e(&vm->cpu) ? 0x0A3Fu : 0x0A3Cu; break;
        case 0x0A3Cu:
            vm->cpu.ip = 0x0A3Cu;
            pc = 0x09B7u; break;
        case 0x0A3Fu:
            vm->cpu.ip = 0x0A3Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x0A43u; break;
        case 0x0A43u:
            vm->cpu.ip = 0x0A43u;
            pc = 0x0A48u; break;
        case 0x0A45u:
            vm->cpu.ip = 0x0A45u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0A48u; break;
        case 0x0A48u:
            vm->cpu.ip = 0x0A48u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0A4Bu; break;
        case 0x0A4Bu:
            vm->cpu.ip = 0x0A4Bu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A4Du; break;
        case 0x0A4Du:
            vm->cpu.ip = 0x0A4Du;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A4Fu; break;
        case 0x0A4Fu:
            vm->cpu.ip = 0x0A4Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A53u; break;
        case 0x0A53u:
            vm->cpu.ip = 0x0A53u;
            pc = pr_cc_ge(&vm->cpu) ? 0x0A58u : 0x0A55u; break;
        case 0x0A55u:
            vm->cpu.ip = 0x0A55u;
            pc = 0x0B23u; break;
        case 0x0A58u:
            vm->cpu.ip = 0x0A58u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu), (uint8_t)(0x00u));
            pc = 0x0A5Cu; break;
        case 0x0A5Cu:
            vm->cpu.ip = 0x0A5Cu;
            pc = 0x0A61u; break;
        case 0x0A5Eu:
            vm->cpu.ip = 0x0A5Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0A61u; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0A64u; break;
        case 0x0A64u:
            vm->cpu.ip = 0x0A64u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A66u; break;
        case 0x0A66u:
            vm->cpu.ip = 0x0A66u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A68u; break;
        case 0x0A68u:
            vm->cpu.ip = 0x0A68u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0A6Cu; break;
        case 0x0A6Cu:
            vm->cpu.ip = 0x0A6Cu;
            pc = pr_cc_ge(&vm->cpu) ? 0x0A71u : 0x0A6Eu; break;
        case 0x0A6Eu:
            vm->cpu.ip = 0x0A6Eu;
            pc = 0x0B1Au; break;
        case 0x0A71u:
            vm->cpu.ip = 0x0A71u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0A74u; break;
        case 0x0A74u:
            vm->cpu.ip = 0x0A74u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A76u; break;
        case 0x0A76u:
            vm->cpu.ip = 0x0A76u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A78u; break;
        case 0x0A78u:
            vm->cpu.ip = 0x0A78u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF1u))));
            pc = 0x0A7Bu; break;
        case 0x0A7Bu:
            vm->cpu.ip = 0x0A7Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A7Cu; break;
        case 0x0A7Cu:
            vm->cpu.ip = 0x0A7Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0A7Fu; break;
        case 0x0A7Fu:
            vm->cpu.ip = 0x0A7Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A81u; break;
        case 0x0A81u:
            vm->cpu.ip = 0x0A81u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A83u; break;
        case 0x0A83u:
            vm->cpu.ip = 0x0A83u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFEDu))));
            pc = 0x0A86u; break;
        case 0x0A86u:
            vm->cpu.ip = 0x0A86u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A87u; break;
        case 0x0A87u:
            vm->cpu.ip = 0x0A87u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0A8Au; break;
        case 0x0A8Au:
            vm->cpu.ip = 0x0A8Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A8Cu; break;
        case 0x0A8Cu:
            vm->cpu.ip = 0x0A8Cu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A8Eu; break;
        case 0x0A8Eu:
            vm->cpu.ip = 0x0A8Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE9u))));
            pc = 0x0A91u; break;
        case 0x0A91u:
            vm->cpu.ip = 0x0A91u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A92u; break;
        case 0x0A92u:
            vm->cpu.ip = 0x0A92u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0A95u; break;
        case 0x0A95u:
            vm->cpu.ip = 0x0A95u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0A97u; break;
        case 0x0A97u:
            vm->cpu.ip = 0x0A97u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0A99u; break;
        case 0x0A99u:
            vm->cpu.ip = 0x0A99u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE5u))));
            pc = 0x0A9Cu; break;
        case 0x0A9Cu:
            vm->cpu.ip = 0x0A9Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A9Du; break;
        case 0x0A9Du:
            vm->cpu.ip = 0x0A9Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0AA0u; break;
        case 0x0AA0u:
            vm->cpu.ip = 0x0AA0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AA1u; break;
        case 0x0AA1u:
            vm->cpu.ip = 0x0AA1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AA2u; break;
        case 0x0AA2u:
            vm->cpu.ip = 0x0AA2u;
            st = pr_vm_call_near(vm, 0x0AA5u, 0x057Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AA5u:
            vm->cpu.ip = 0x0AA5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0AA7u; break;
        case 0x0AA7u:
            vm->cpu.ip = 0x0AA7u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B1Au : 0x0AA9u; break;
        case 0x0AA9u:
            vm->cpu.ip = 0x0AA9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0AACu; break;
        case 0x0AACu:
            vm->cpu.ip = 0x0AACu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0AAEu; break;
        case 0x0AAEu:
            vm->cpu.ip = 0x0AAEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0AB0u; break;
        case 0x0AB0u:
            vm->cpu.ip = 0x0AB0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE9u))));
            pc = 0x0AB3u; break;
        case 0x0AB3u:
            vm->cpu.ip = 0x0AB3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AB6u; break;
        case 0x0AB6u:
            vm->cpu.ip = 0x0AB6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0AB9u; break;
        case 0x0AB9u:
            vm->cpu.ip = 0x0AB9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0ABBu; break;
        case 0x0ABBu:
            vm->cpu.ip = 0x0ABBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0ABDu; break;
        case 0x0ABDu:
            vm->cpu.ip = 0x0ABDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE5u))));
            pc = 0x0AC0u; break;
        case 0x0AC0u:
            vm->cpu.ip = 0x0AC0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0AC3u; break;
        case 0x0AC3u:
            vm->cpu.ip = 0x0AC3u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0AC6u; break;
        case 0x0AC6u:
            vm->cpu.ip = 0x0AC6u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u), (uint16_t)(vm->cpu.ax));
            pc = 0x0AC9u; break;
        case 0x0AC9u:
            vm->cpu.ip = 0x0AC9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0ACCu; break;
        case 0x0ACCu:
            vm->cpu.ip = 0x0ACCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0ACEu; break;
        case 0x0ACEu:
            vm->cpu.ip = 0x0ACEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0AD0u; break;
        case 0x0AD0u:
            vm->cpu.ip = 0x0AD0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF1u))));
            pc = 0x0AD3u; break;
        case 0x0AD3u:
            vm->cpu.ip = 0x0AD3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0AD4u; break;
        case 0x0AD4u:
            vm->cpu.ip = 0x0AD4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0AD7u; break;
        case 0x0AD7u:
            vm->cpu.ip = 0x0AD7u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0AD9u; break;
        case 0x0AD9u:
            vm->cpu.ip = 0x0AD9u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0ADBu; break;
        case 0x0ADBu:
            vm->cpu.ip = 0x0ADBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFEDu))));
            pc = 0x0ADEu; break;
        case 0x0ADEu:
            vm->cpu.ip = 0x0ADEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0ADFu; break;
        case 0x0ADFu:
            vm->cpu.ip = 0x0ADFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF8u));
            pc = 0x0AE2u; break;
        case 0x0AE2u:
            vm->cpu.ip = 0x0AE2u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AE3u; break;
        case 0x0AE3u:
            vm->cpu.ip = 0x0AE3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AE4u; break;
        case 0x0AE4u:
            vm->cpu.ip = 0x0AE4u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFF7u));
            pc = 0x0AE7u; break;
        case 0x0AE7u:
            vm->cpu.ip = 0x0AE7u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AE8u; break;
        case 0x0AE8u:
            vm->cpu.ip = 0x0AE8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AE9u; break;
        case 0x0AE9u:
            vm->cpu.ip = 0x0AE9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE3u));
            pc = 0x0AECu; break;
        case 0x0AECu:
            vm->cpu.ip = 0x0AECu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0AEDu; break;
        case 0x0AEDu:
            vm->cpu.ip = 0x0AEDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0AEEu; break;
        case 0x0AEEu:
            vm->cpu.ip = 0x0AEEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0AF1u; break;
        case 0x0AF1u:
            vm->cpu.ip = 0x0AF1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0AF4u; break;
        case 0x0AF4u:
            vm->cpu.ip = 0x0AF4u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0AF5u; break;
        case 0x0AF5u:
            vm->cpu.ip = 0x0AF5u;
            st = pr_vm_call_near(vm, 0x0AF8u, 0x0422u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0AF8u:
            vm->cpu.ip = 0x0AF8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0AFAu; break;
        case 0x0AFAu:
            vm->cpu.ip = 0x0AFAu;
            pc = pr_cc_e(&vm->cpu) ? 0x0B1Au : 0x0AFCu; break;
        case 0x0AFCu:
            vm->cpu.ip = 0x0AFCu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint8_t)(0x01u));
            pc = 0x0B00u; break;
        case 0x0B00u:
            vm->cpu.ip = 0x0B00u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0B03u; break;
        case 0x0B03u:
            vm->cpu.ip = 0x0B03u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u)));
            pc = 0x0B06u; break;
        case 0x0B06u:
            vm->cpu.ip = 0x0B06u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0B1Au : 0x0B08u; break;
        case 0x0B08u:
            vm->cpu.ip = 0x0B08u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE3u)));
            pc = 0x0B0Bu; break;
        case 0x0B0Bu:
            vm->cpu.ip = 0x0B0Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u), (uint16_t)(vm->cpu.ax));
            pc = 0x0B0Eu; break;
        case 0x0B0Eu:
            vm->cpu.ip = 0x0B0Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFDu))));
            pc = 0x0B11u; break;
        case 0x0B11u:
            vm->cpu.ip = 0x0B11u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B14u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu))));
            pc = 0x0B17u; break;
        case 0x0B17u:
            vm->cpu.ip = 0x0B17u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B1Au; break;
        case 0x0B1Au:
            vm->cpu.ip = 0x0B1Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0B1Eu; break;
        case 0x0B1Eu:
            vm->cpu.ip = 0x0B1Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x0B23u : 0x0B20u; break;
        case 0x0B20u:
            vm->cpu.ip = 0x0B20u;
            pc = 0x0A5Eu; break;
        case 0x0B23u:
            vm->cpu.ip = 0x0B23u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0B27u; break;
        case 0x0B27u:
            vm->cpu.ip = 0x0B27u;
            pc = pr_cc_e(&vm->cpu) ? 0x0B2Cu : 0x0B29u; break;
        case 0x0B29u:
            vm->cpu.ip = 0x0B29u;
            pc = 0x0A45u; break;
        case 0x0B2Cu:
            vm->cpu.ip = 0x0B2Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF9u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0B30u; break;
        case 0x0B30u:
            vm->cpu.ip = 0x0B30u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0B35u : 0x0B32u; break;
        case 0x0B32u:
            vm->cpu.ip = 0x0B32u;
            pc = 0x0BC4u; break;
        case 0x0B35u:
            vm->cpu.ip = 0x0B35u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x671Au); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0B3Cu; break;
        case 0x0B3Cu:
            vm->cpu.ip = 0x0B3Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x0B3Fu; break;
        case 0x0B3Fu:
            vm->cpu.ip = 0x0B3Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B41u; break;
        case 0x0B41u:
            vm->cpu.ip = 0x0B41u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B43u; break;
        case 0x0B43u:
            vm->cpu.ip = 0x0B43u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0B45u; break;
        case 0x0B45u:
            vm->cpu.ip = 0x0B45u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B47u; break;
        case 0x0B47u:
            vm->cpu.ip = 0x0B47u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0B49u; break;
        case 0x0B49u:
            vm->cpu.ip = 0x0B49u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6718u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0B4Du; break;
        case 0x0B4Du:
            vm->cpu.ip = 0x0B4Du;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE1u))));
            pc = 0x0B50u; break;
        case 0x0B50u:
            vm->cpu.ip = 0x0B50u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x0B53u; break;
        case 0x0B53u:
            vm->cpu.ip = 0x0B53u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B55u; break;
        case 0x0B55u:
            vm->cpu.ip = 0x0B55u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B57u; break;
        case 0x0B57u:
            vm->cpu.ip = 0x0B57u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0B59u; break;
        case 0x0B59u:
            vm->cpu.ip = 0x0B59u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0B5Bu; break;
        case 0x0B5Bu:
            vm->cpu.ip = 0x0B5Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0B5Du; break;
        case 0x0B5Du:
            vm->cpu.ip = 0x0B5Du;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6719u), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0B61u; break;
        case 0x0B61u:
            vm->cpu.ip = 0x0B61u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(0x00u));
            pc = 0x0B65u; break;
        case 0x0B65u:
            vm->cpu.ip = 0x0B65u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x08u); }
            pc = 0x0B69u; break;
        case 0x0B69u:
            vm->cpu.ip = 0x0B69u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0B73u : 0x0B6Bu; break;
        case 0x0B6Bu:
            vm->cpu.ip = 0x0B6Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0B6Eu; break;
        case 0x0B6Eu:
            vm->cpu.ip = 0x0B6Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B71u; break;
        case 0x0B71u:
            vm->cpu.ip = 0x0B71u;
            pc = 0x0BB0u; break;
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0B76u; break;
        case 0x0B76u:
            vm->cpu.ip = 0x0B76u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B78u; break;
        case 0x0B78u:
            vm->cpu.ip = 0x0B78u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B7Au; break;
        case 0x0B7Au:
            vm->cpu.ip = 0x0B7Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFF1u))));
            pc = 0x0B7Du; break;
        case 0x0B7Du:
            vm->cpu.ip = 0x0B7Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B7Eu; break;
        case 0x0B7Eu:
            vm->cpu.ip = 0x0B7Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu))));
            pc = 0x0B81u; break;
        case 0x0B81u:
            vm->cpu.ip = 0x0B81u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B83u; break;
        case 0x0B83u:
            vm->cpu.ip = 0x0B83u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B85u; break;
        case 0x0B85u:
            vm->cpu.ip = 0x0B85u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFEDu))));
            pc = 0x0B88u; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B89u; break;
        case 0x0B89u:
            vm->cpu.ip = 0x0B89u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0B8Cu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B8Eu; break;
        case 0x0B8Eu:
            vm->cpu.ip = 0x0B8Eu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B90u; break;
        case 0x0B90u:
            vm->cpu.ip = 0x0B90u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE9u))));
            pc = 0x0B93u; break;
        case 0x0B93u:
            vm->cpu.ip = 0x0B93u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B94u; break;
        case 0x0B94u:
            vm->cpu.ip = 0x0B94u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu))));
            pc = 0x0B97u; break;
        case 0x0B97u:
            vm->cpu.ip = 0x0B97u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B99u; break;
        case 0x0B99u:
            vm->cpu.ip = 0x0B99u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0B9Bu; break;
        case 0x0B9Bu:
            vm->cpu.ip = 0x0B9Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFE5u))));
            pc = 0x0B9Eu; break;
        case 0x0B9Eu:
            vm->cpu.ip = 0x0B9Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0B9Fu; break;
        case 0x0B9Fu:
            vm->cpu.ip = 0x0B9Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0BA2u; break;
        case 0x0BA2u:
            vm->cpu.ip = 0x0BA2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0BA3u; break;
        case 0x0BA3u:
            vm->cpu.ip = 0x0BA3u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BA4u; break;
        case 0x0BA4u:
            vm->cpu.ip = 0x0BA4u;
            st = pr_vm_call_near(vm, 0x0BA7u, 0x057Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BA7u:
            vm->cpu.ip = 0x0BA7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0BA9u; break;
        case 0x0BA9u:
            vm->cpu.ip = 0x0BA9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0BB0u : 0x0BABu; break;
        case 0x0BABu:
            vm->cpu.ip = 0x0BABu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pc = 0x0B73u; break;
        case 0x0BB0u:
            vm->cpu.ip = 0x0BB0u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0BB3u; break;
        case 0x0BB3u:
            vm->cpu.ip = 0x0BB3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x671Au))));
            pc = 0x0BB6u; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0BB8u; break;
        case 0x0BB8u:
            vm->cpu.ip = 0x0BB8u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0BBAu; break;
        case 0x0BBAu:
            vm->cpu.ip = 0x0BBAu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0BBCu; break;
        case 0x0BBCu:
            vm->cpu.ip = 0x0BBCu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0BBEu; break;
        case 0x0BBEu:
            vm->cpu.ip = 0x0BBEu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x0BC0u; break;
        case 0x0BC0u:
            vm->cpu.ip = 0x0BC0u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x671Au), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0BC4u; break;
        case 0x0BC4u:
            vm->cpu.ip = 0x0BC4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0BC7u; break;
        case 0x0BC7u:
            vm->cpu.ip = 0x0BC7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFE0u)));
            pc = 0x0BCAu; break;
        case 0x0BCAu:
            vm->cpu.ip = 0x0BCAu;
            pc = pr_cc_e(&vm->cpu) ? 0x0BCFu : 0x0BCCu; break;
        case 0x0BCCu:
            vm->cpu.ip = 0x0BCCu;
            pc = 0x0990u; break;
        case 0x0BCFu:
            vm->cpu.ip = 0x0BCFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0BD0u; break;
        case 0x0BD0u:
            vm->cpu.ip = 0x0BD0u;
            st = pr_vm_call_near(vm, 0x0BD3u, 0x002Eu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0BD3u:
            vm->cpu.ip = 0x0BD3u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0BD5u; break;
        case 0x0BD5u:
            vm->cpu.ip = 0x0BD5u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0BD6u; break;
        case 0x0BD6u:
            vm->cpu.ip = 0x0BD6u;
            pr_vm_retf(vm, 0x000Eu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03c2_0909(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03C2u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03c2_0909(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
