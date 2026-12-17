#include "poolrad/batch16d_vm.h"

/* OVL_03B0_03BD: canonical_seg=0x03B0 entry=0x03BD reachable_end=0x06FB (830 code B, 830 bound B) */
pr_vm_status pr_vm_body_ovl_03b0_03bd(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x03BDu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x03BEu; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x03C0u; break;
        case 0x03C0u:
            vm->cpu.ip = 0x03C0u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0090u));
            pc = 0x03C4u; break;
        case 0x03C4u:
            vm->cpu.ip = 0x03C4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0018u)));
            pc = 0x03C7u; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x03C8u; break;
        case 0x03C8u:
            vm->cpu.ip = 0x03C8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03C9u; break;
        case 0x03C9u:
            vm->cpu.ip = 0x03C9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x03CCu; break;
        case 0x03CCu:
            vm->cpu.ip = 0x03CCu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x03CDu; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03CEu; break;
        case 0x03CEu:
            vm->cpu.ip = 0x03CEu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x03D1u; break;
        case 0x03D1u:
            vm->cpu.ip = 0x03D1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03D2u; break;
        case 0x03D2u:
            vm->cpu.ip = 0x03D2u;
            st = pr_vm_call_far(vm, 0x03D7u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03D7u:
            vm->cpu.ip = 0x03D7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x03DAu; break;
        case 0x03DAu:
            vm->cpu.ip = 0x03DAu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x03DBu; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03DCu; break;
        case 0x03DCu:
            vm->cpu.ip = 0x03DCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFADu));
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
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x03E4u; break;
        case 0x03E4u:
            vm->cpu.ip = 0x03E4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03E5u; break;
        case 0x03E5u:
            vm->cpu.ip = 0x03E5u;
            st = pr_vm_call_far(vm, 0x03EAu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03EAu:
            vm->cpu.ip = 0x03EAu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B2Cu), (uint8_t)(0x00u));
            pc = 0x03EFu; break;
        case 0x03EFu:
            vm->cpu.ip = 0x03EFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03FFu : 0x03F5u; break;
        case 0x03F5u:
            vm->cpu.ip = 0x03F5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x03F9u; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x03FFu : 0x03FBu; break;
        case 0x03FBu:
            vm->cpu.ip = 0x03FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x03FDu; break;
        case 0x03FDu:
            vm->cpu.ip = 0x03FDu;
            pc = 0x0401u; break;
        case 0x03FFu:
            vm->cpu.ip = 0x03FFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0401u; break;
        case 0x0401u:
            vm->cpu.ip = 0x0401u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF71u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0405u; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFADu));
            pc = 0x0408u; break;
        case 0x0408u:
            vm->cpu.ip = 0x0408u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0409u; break;
        case 0x0409u:
            vm->cpu.ip = 0x0409u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x040Au; break;
        case 0x040Au:
            vm->cpu.ip = 0x040Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x040Bu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x040Cu; break;
        case 0x040Cu:
            vm->cpu.ip = 0x040Cu;
            st = pr_vm_call_near(vm, 0x040Fu, 0x00CBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x040Fu:
            vm->cpu.ip = 0x040Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu))));
            pc = 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF72u)));
            pc = 0x0416u; break;
        case 0x0416u:
            vm->cpu.ip = 0x0416u;
            pc = pr_cc_be(&vm->cpu) ? 0x041Du : 0x0418u; break;
        case 0x0418u:
            vm->cpu.ip = 0x0418u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu), (uint8_t)(0x01u));
            pc = 0x041Du; break;
        case 0x041Du:
            vm->cpu.ip = 0x041Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFADu))));
            pc = 0x0420u; break;
        case 0x0420u:
            vm->cpu.ip = 0x0420u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0423u; break;
        case 0x0423u:
            vm->cpu.ip = 0x0423u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(0x00u));
            pc = 0x0427u; break;
        case 0x0427u:
            vm->cpu.ip = 0x0427u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x042Au; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x042Eu; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du), (uint8_t)(0x00u));
            pc = 0x0432u; break;
        case 0x0432u:
            vm->cpu.ip = 0x0432u;
            st = pr_vm_call_far(vm, 0x0437u, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0437u:
            vm->cpu.ip = 0x0437u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA9u), (uint16_t)(vm->cpu.ax));
            pc = 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFABu), (uint16_t)(vm->cpu.dx));
            pc = 0x043Du; break;
        case 0x043Du:
            vm->cpu.ip = 0x043Du;
            st = pr_vm_call_far(vm, 0x0442u, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0442u:
            vm->cpu.ip = 0x0442u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x001Eu));
            pc = 0x0445u; break;
        case 0x0445u:
            vm->cpu.ip = 0x0445u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x0448u; break;
        case 0x0448u:
            vm->cpu.ip = 0x0448u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA5u), (uint16_t)(vm->cpu.ax));
            pc = 0x044Bu; break;
        case 0x044Bu:
            vm->cpu.ip = 0x044Bu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA7u), (uint16_t)(vm->cpu.dx));
            pc = 0x044Eu; break;
        case 0x044Eu:
            vm->cpu.ip = 0x044Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA5u)));
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA7u)));
            pc = 0x0454u; break;
        case 0x0454u:
            vm->cpu.ip = 0x0454u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0032u));
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x045Au; break;
        case 0x045Au:
            vm->cpu.ip = 0x045Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA1u), (uint16_t)(vm->cpu.ax));
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA3u), (uint16_t)(vm->cpu.dx));
            pc = 0x0460u; break;
        case 0x0460u:
            vm->cpu.ip = 0x0460u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFD6u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0464u; break;
        case 0x0464u:
            vm->cpu.ip = 0x0464u;
            pc = pr_cc_e(&vm->cpu) ? 0x047Au : 0x0466u; break;
        case 0x0466u:
            vm->cpu.ip = 0x0466u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0468u; break;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x18u));
            pc = 0x046Bu; break;
        case 0x046Bu:
            vm->cpu.ip = 0x046Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x046Fu; break;
        case 0x046Fu:
            vm->cpu.ip = 0x046Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0474u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            st = pr_vm_call_far(vm, 0x047Au, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x047Au:
            vm->cpu.ip = 0x047Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFD6u))));
            pc = 0x047Du; break;
        case 0x047Du:
            vm->cpu.ip = 0x047Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x047Fu; break;
        case 0x047Fu:
            vm->cpu.ip = 0x047Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0000u));
            pc = 0x0482u; break;
        case 0x0482u:
            vm->cpu.ip = 0x0482u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0485u; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu))));
            pc = 0x0488u; break;
        case 0x0488u:
            vm->cpu.ip = 0x0488u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0489u; break;
        case 0x0489u:
            vm->cpu.ip = 0x0489u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x048Au; break;
        case 0x048Au:
            vm->cpu.ip = 0x048Au;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x048Bu; break;
        case 0x048Bu:
            vm->cpu.ip = 0x048Bu;
            st = pr_vm_call_near(vm, 0x048Eu, 0x01DAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x048Eu:
            vm->cpu.ip = 0x048Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x0492u; break;
        case 0x0492u:
            vm->cpu.ip = 0x0492u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x03FEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0498u; break;
        case 0x0498u:
            vm->cpu.ip = 0x0498u;
            pc = pr_cc_ne(&vm->cpu) ? 0x04A3u : 0x049Au; break;
        case 0x049Au:
            vm->cpu.ip = 0x049Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Au);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x049Eu; break;
        case 0x049Eu:
            vm->cpu.ip = 0x049Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x04A3u : 0x04A0u; break;
        case 0x04A0u:
            vm->cpu.ip = 0x04A0u;
            pc = 0x0530u; break;
        case 0x04A3u:
            vm->cpu.ip = 0x04A3u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6ABFu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            pc = pr_cc_a(&vm->cpu) ? 0x04ADu : 0x04AAu; break;
        case 0x04AAu:
            vm->cpu.ip = 0x04AAu;
            pc = 0x0530u; break;
        case 0x04ADu:
            vm->cpu.ip = 0x04ADu;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x04B0u; break;
        case 0x04B0u:
            vm->cpu.ip = 0x04B0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B1u; break;
        case 0x04B1u:
            vm->cpu.ip = 0x04B1u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x04B4u; break;
        case 0x04B4u:
            vm->cpu.ip = 0x04B4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B5u; break;
        case 0x04B5u:
            vm->cpu.ip = 0x04B5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x04B8u; break;
        case 0x04B8u:
            vm->cpu.ip = 0x04B8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04B9u; break;
        case 0x04B9u:
            vm->cpu.ip = 0x04B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6ABFu))));
            pc = 0x04BCu; break;
        case 0x04BCu:
            vm->cpu.ip = 0x04BCu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04BEu; break;
        case 0x04BEu:
            vm->cpu.ip = 0x04BEu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x04C0u; break;
        case 0x04C0u:
            vm->cpu.ip = 0x04C0u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x04C2u; break;
        case 0x04C2u:
            vm->cpu.ip = 0x04C2u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x04C4u; break;
        case 0x04C4u:
            vm->cpu.ip = 0x04C4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6ABEu)));
            pc = 0x04C8u; break;
        case 0x04C8u:
            vm->cpu.ip = 0x04C8u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6ABCu)));
            pc = 0x04CCu; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            st = pr_vm_call_far(vm, 0x04D1u, 0x03D0u, 0x0025u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6ABFu))));
            pc = 0x04D4u; break;
        case 0x04D4u:
            vm->cpu.ip = 0x04D4u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x04D8u; break;
        case 0x04D8u:
            vm->cpu.ip = 0x04D8u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x04DAu; break;
        case 0x04DAu:
            vm->cpu.ip = 0x04DAu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x04DCu; break;
        case 0x04DCu:
            vm->cpu.ip = 0x04DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6AB8u)));
            pc = 0x04E0u; break;
        case 0x04E0u:
            vm->cpu.ip = 0x04E0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x6ABAu)));
            pc = 0x04E4u; break;
        case 0x04E4u:
            vm->cpu.ip = 0x04E4u;
            vm->cpu.cx = (uint16_t)(0x000Au);
            pc = 0x04E7u; break;
        case 0x04E7u:
            vm->cpu.ip = 0x04E7u;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x04E9u; break;
        case 0x04E9u:
            vm->cpu.ip = 0x04E9u;
            st = pr_vm_call_far(vm, 0x04EEu, 0x0AF8u, 0x0A5Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04EEu:
            vm->cpu.ip = 0x04EEu;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x04EFu; break;
        case 0x04EFu:
            vm->cpu.ip = 0x04EFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            st = pr_vm_call_far(vm, 0x04F5u, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x04F5u:
            vm->cpu.ip = 0x04F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA9u))));
            pc = 0x04F8u; break;
        case 0x04F8u:
            vm->cpu.ip = 0x04F8u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFABu))));
            pc = 0x04FBu; break;
        case 0x04FBu:
            vm->cpu.ip = 0x04FBu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.cx = (uint16_t)(_v); }
            pc = 0x04FCu; break;
        case 0x04FCu:
            vm->cpu.ip = 0x04FCu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x04FDu; break;
        case 0x04FDu:
            vm->cpu.ip = 0x04FDu;
            pr_vm_cmp16(vm, vm->cpu.dx, vm->cpu.bx);
            pc = 0x04FFu; break;
        case 0x04FFu:
            vm->cpu.ip = 0x04FFu;
            pc = pr_cc_g(&vm->cpu) ? 0x0513u : 0x0501u; break;
        case 0x0501u:
            vm->cpu.ip = 0x0501u;
            pc = pr_cc_l(&vm->cpu) ? 0x0507u : 0x0503u; break;
        case 0x0503u:
            vm->cpu.ip = 0x0503u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x0505u; break;
        case 0x0505u:
            vm->cpu.ip = 0x0505u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0513u : 0x0507u; break;
        case 0x0507u:
            vm->cpu.ip = 0x0507u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x050Bu; break;
        case 0x050Bu:
            vm->cpu.ip = 0x050Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x03FEu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0511u; break;
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            pc = pr_cc_e(&vm->cpu) ? 0x0530u : 0x0513u; break;
        case 0x0513u:
            vm->cpu.ip = 0x0513u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6ABFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6ABFu))));
            pc = 0x051Au; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6ABEu)));
            pc = 0x051Eu; break;
        case 0x051Eu:
            vm->cpu.ip = 0x051Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x0525u : 0x0520u; break;
        case 0x0520u:
            vm->cpu.ip = 0x0520u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6ABFu), (uint8_t)(0x01u));
            pc = 0x0525u; break;
        case 0x0525u:
            vm->cpu.ip = 0x0525u;
            st = pr_vm_call_far(vm, 0x052Au, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x052Au:
            vm->cpu.ip = 0x052Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA9u), (uint16_t)(vm->cpu.ax));
            pc = 0x052Du; break;
        case 0x052Du:
            vm->cpu.ip = 0x052Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFABu), (uint16_t)(vm->cpu.dx));
            pc = 0x0530u; break;
        case 0x0530u:
            vm->cpu.ip = 0x0530u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6B30u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            pc = pr_cc_g(&vm->cpu) ? 0x0540u : 0x0537u; break;
        case 0x0537u:
            vm->cpu.ip = 0x0537u;
            pc = pr_cc_l(&vm->cpu) ? 0x0566u : 0x0539u; break;
        case 0x0539u:
            vm->cpu.ip = 0x0539u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6B2Eu);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x053Eu; break;
        case 0x053Eu:
            vm->cpu.ip = 0x053Eu;
            pc = pr_cc_be(&vm->cpu) ? 0x0566u : 0x0540u; break;
        case 0x0540u:
            vm->cpu.ip = 0x0540u;
            st = pr_vm_call_far(vm, 0x0545u, 0x0709u, 0x0C3Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0545u:
            vm->cpu.ip = 0x0545u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA9u))));
            pc = 0x0548u; break;
        case 0x0548u:
            vm->cpu.ip = 0x0548u;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFABu))));
            pc = 0x054Bu; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B30u)));
            pc = 0x054Fu; break;
        case 0x054Fu:
            vm->cpu.ip = 0x054Fu;
            pc = pr_cc_g(&vm->cpu) ? 0x0559u : 0x0551u; break;
        case 0x0551u:
            vm->cpu.ip = 0x0551u;
            pc = pr_cc_l(&vm->cpu) ? 0x0566u : 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x6B2Eu)));
            pc = 0x0557u; break;
        case 0x0557u:
            vm->cpu.ip = 0x0557u;
            pc = pr_cc_b(&vm->cpu) ? 0x0566u : 0x0559u; break;
        case 0x0559u:
            vm->cpu.ip = 0x0559u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6B32u))));
            pc = 0x055Cu; break;
        case 0x055Cu:
            vm->cpu.ip = 0x055Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x055Fu; break;
        case 0x055Fu:
            vm->cpu.ip = 0x055Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du), (uint8_t)(0x01u));
            pc = 0x0563u; break;
        case 0x0563u:
            vm->cpu.ip = 0x0563u;
            pc = 0x06CFu; break;
        case 0x0566u:
            vm->cpu.ip = 0x0566u;
            st = pr_vm_call_far(vm, 0x056Bu, 0x0A40u, 0x02FDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x056Bu:
            vm->cpu.ip = 0x056Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x056Du; break;
        case 0x056Du:
            vm->cpu.ip = 0x056Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0572u : 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            pc = 0x06CFu; break;
        case 0x0572u:
            vm->cpu.ip = 0x0572u;
            st = pr_vm_call_far(vm, 0x0577u, 0x0899u, 0x0059u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0577u:
            vm->cpu.ip = 0x0577u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFA0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x057Eu; break;
        case 0x057Eu:
            vm->cpu.ip = 0x057Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x059Cu : 0x0580u; break;
        case 0x0580u:
            vm->cpu.ip = 0x0580u;
            st = pr_vm_call_far(vm, 0x0585u, 0x0899u, 0x0059u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0588u; break;
        case 0x0588u:
            vm->cpu.ip = 0x0588u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x058Cu; break;
        case 0x058Cu:
            vm->cpu.ip = 0x058Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0599u : 0x058Eu; break;
        case 0x058Eu:
            vm->cpu.ip = 0x058Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x0595u; break;
        case 0x0595u:
            vm->cpu.ip = 0x0595u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du), (uint8_t)(0x01u));
            pc = 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            pc = 0x06CFu; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u))));
            pc = 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Bu);
            pc = 0x05A1u; break;
        case 0x05A1u:
            vm->cpu.ip = 0x05A1u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05AEu : 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du), (uint8_t)(0x01u));
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(0x00u));
            pc = 0x05ABu; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            pc = 0x06CFu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x05B0u; break;
        case 0x05B0u:
            vm->cpu.ip = 0x05B0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05C4u : 0x05B2u; break;
        case 0x05B2u:
            vm->cpu.ip = 0x05B2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF71u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x05B7u; break;
        case 0x05B7u:
            vm->cpu.ip = 0x05B7u;
            pc = pr_cc_e(&vm->cpu) ? 0x05C1u : 0x05B9u; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(0x0Du));
            pc = 0x05BDu; break;
        case 0x05BDu:
            vm->cpu.ip = 0x05BDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du), (uint8_t)(0x01u));
            pc = 0x05C1u; break;
        case 0x05C1u:
            vm->cpu.ip = 0x05C1u;
            pc = 0x06CFu; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Cu);
            pc = 0x05C6u; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05E8u : 0x05C8u; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6B2Bu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x05CDu; break;
        case 0x05CDu:
            vm->cpu.ip = 0x05CDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x05D8u : 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF72u))));
            pc = 0x05D3u; break;
        case 0x05D3u:
            vm->cpu.ip = 0x05D3u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x05D6u; break;
        case 0x05D6u:
            vm->cpu.ip = 0x05D6u;
            pc = 0x05DCu; break;
        case 0x05D8u:
            vm->cpu.ip = 0x05D8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6B2Bu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_dec8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05DCu; break;
        case 0x05DCu:
            vm->cpu.ip = 0x05DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu))));
            pc = 0x05DFu; break;
        case 0x05DFu:
            vm->cpu.ip = 0x05DFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E0u; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x05E1u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05E2u; break;
        case 0x05E2u:
            vm->cpu.ip = 0x05E2u;
            st = pr_vm_call_near(vm, 0x05E5u, 0x01DAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            pc = 0x06CFu; break;
        case 0x05E8u:
            vm->cpu.ip = 0x05E8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x2Eu);
            pc = 0x05EAu; break;
        case 0x05EAu:
            vm->cpu.ip = 0x05EAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x060Cu : 0x05ECu; break;
        case 0x05ECu:
            vm->cpu.ip = 0x05ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu))));
            pc = 0x05EFu; break;
        case 0x05EFu:
            vm->cpu.ip = 0x05EFu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF72u)));
            pc = 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05FCu : 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu), (uint8_t)(0x01u));
            pc = 0x05FAu; break;
        case 0x05FAu:
            vm->cpu.ip = 0x05FAu;
            pc = 0x0600u; break;
        case 0x05FCu:
            vm->cpu.ip = 0x05FCu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x6B2Bu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0600u; break;
        case 0x0600u:
            vm->cpu.ip = 0x0600u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu))));
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0604u; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0605u; break;
        case 0x0605u:
            vm->cpu.ip = 0x0605u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0606u; break;
        case 0x0606u:
            vm->cpu.ip = 0x0606u;
            st = pr_vm_call_near(vm, 0x0609u, 0x01DAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0609u:
            vm->cpu.ip = 0x0609u;
            pc = 0x06CFu; break;
        case 0x060Cu:
            vm->cpu.ip = 0x060Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u))));
            pc = 0x060Fu; break;
        case 0x060Fu:
            vm->cpu.ip = 0x060Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0610u; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            st = pr_vm_call_far(vm, 0x0615u, 0x0AF8u, 0x182Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0615u:
            vm->cpu.ip = 0x0615u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0618u; break;
        case 0x0618u:
            vm->cpu.ip = 0x0618u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u))));
            pc = 0x061Bu; break;
        case 0x061Bu:
            vm->cpu.ip = 0x061Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x061Cu; break;
        case 0x061Cu:
            vm->cpu.ip = 0x061Cu;
            vm->cpu.di = (uint16_t)(0x037Du);
            pc = 0x061Fu; break;
        case 0x061Fu:
            vm->cpu.ip = 0x061Fu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0620u; break;
        case 0x0620u:
            vm->cpu.ip = 0x0620u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0621u; break;
        case 0x0621u:
            vm->cpu.ip = 0x0621u;
            st = pr_vm_call_far(vm, 0x0626u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0626u:
            vm->cpu.ip = 0x0626u;
            pc = pr_cc_e(&vm->cpu) ? 0x0691u : 0x0628u; break;
        case 0x0628u:
            vm->cpu.ip = 0x0628u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFA0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x20u); }
            pc = 0x062Cu; break;
        case 0x062Cu:
            vm->cpu.ip = 0x062Cu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0634u : 0x062Eu; break;
        case 0x062Eu:
            vm->cpu.ip = 0x062Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du), (uint8_t)(0x01u));
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pc = 0x0691u; break;
        case 0x0634u:
            vm->cpu.ip = 0x0634u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Cu))));
            pc = 0x0637u; break;
        case 0x0637u:
            vm->cpu.ip = 0x0637u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF70u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x063Bu; break;
        case 0x063Bu:
            vm->cpu.ip = 0x063Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x063Du; break;
        case 0x063Du:
            vm->cpu.ip = 0x063Du;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF70u)));
            pc = 0x0641u; break;
        case 0x0641u:
            vm->cpu.ip = 0x0641u;
            pc = pr_cc_a(&vm->cpu) ? 0x0691u : 0x0643u; break;
        case 0x0643u:
            vm->cpu.ip = 0x0643u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Eu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0646u; break;
        case 0x0646u:
            vm->cpu.ip = 0x0646u;
            pc = 0x064Bu; break;
        case 0x0648u:
            vm->cpu.ip = 0x0648u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF9Eu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x064Bu; break;
        case 0x064Bu:
            vm->cpu.ip = 0x064Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Eu))));
            pc = 0x064Eu; break;
        case 0x064Eu:
            vm->cpu.ip = 0x064Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0650u; break;
        case 0x0650u:
            vm->cpu.ip = 0x0650u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFADu))));
            pc = 0x0655u; break;
        case 0x0655u:
            vm->cpu.ip = 0x0655u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u)));
            pc = 0x0658u; break;
        case 0x0658u:
            vm->cpu.ip = 0x0658u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0688u : 0x065Au; break;
        case 0x065Au:
            vm->cpu.ip = 0x065Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du), (uint8_t)(0x01u));
            pc = 0x065Eu; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu), (uint8_t)(0x01u));
            pc = 0x0662u; break;
        case 0x0662u:
            vm->cpu.ip = 0x0662u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu))));
            pc = 0x0665u; break;
        case 0x0665u:
            vm->cpu.ip = 0x0665u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0667u; break;
        case 0x0667u:
            vm->cpu.ip = 0x0667u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0669u; break;
        case 0x0669u:
            vm->cpu.ip = 0x0669u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x066Bu; break;
        case 0x066Bu:
            vm->cpu.ip = 0x066Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFF71u))));
            pc = 0x066Fu; break;
        case 0x066Fu:
            vm->cpu.ip = 0x066Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Eu)));
            pc = 0x0672u; break;
        case 0x0672u:
            vm->cpu.ip = 0x0672u;
            pc = pr_cc_e(&vm->cpu) ? 0x0679u : 0x0674u; break;
        case 0x0674u:
            vm->cpu.ip = 0x0674u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF9Fu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0677u; break;
        case 0x0677u:
            vm->cpu.ip = 0x0677u;
            pc = 0x0662u; break;
        case 0x0679u:
            vm->cpu.ip = 0x0679u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Fu))));
            pc = 0x067Cu; break;
        case 0x067Cu:
            vm->cpu.ip = 0x067Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x067Fu; break;
        case 0x067Fu:
            vm->cpu.ip = 0x067Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x6B2Bu))));
            pc = 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0683u; break;
        case 0x0683u:
            vm->cpu.ip = 0x0683u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0684u; break;
        case 0x0684u:
            vm->cpu.ip = 0x0684u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0685u; break;
        case 0x0685u:
            vm->cpu.ip = 0x0685u;
            st = pr_vm_call_near(vm, 0x0688u, 0x01DAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0688u:
            vm->cpu.ip = 0x0688u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Eu))));
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF70u)));
            pc = 0x068Fu; break;
        case 0x068Fu:
            vm->cpu.ip = 0x068Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0648u : 0x0691u; break;
        case 0x0691u:
            vm->cpu.ip = 0x0691u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Cu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0695u; break;
        case 0x0695u:
            vm->cpu.ip = 0x0695u;
            pc = pr_cc_e(&vm->cpu) ? 0x06CFu : 0x0697u; break;
        case 0x0697u:
            vm->cpu.ip = 0x0697u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u))));
            pc = 0x069Au; break;
        case 0x069Au:
            vm->cpu.ip = 0x069Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x069Bu; break;
        case 0x069Bu:
            vm->cpu.ip = 0x069Bu;
            vm->cpu.di = (uint16_t)(0x039Du);
            pc = 0x069Eu; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x069Fu; break;
        case 0x069Fu:
            vm->cpu.ip = 0x069Fu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06A0u; break;
        case 0x06A0u:
            vm->cpu.ip = 0x06A0u;
            st = pr_vm_call_far(vm, 0x06A5u, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06A5u:
            vm->cpu.ip = 0x06A5u;
            pc = pr_cc_e(&vm->cpu) ? 0x06CFu : 0x06A7u; break;
        case 0x06A7u:
            vm->cpu.ip = 0x06A7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFA0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x5Cu); }
            pc = 0x06ABu; break;
        case 0x06ABu:
            vm->cpu.ip = 0x06ABu;
            pc = pr_cc_ne(&vm->cpu) ? 0x06B3u : 0x06ADu; break;
        case 0x06ADu:
            vm->cpu.ip = 0x06ADu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(0x37u));
            pc = 0x06B1u; break;
        case 0x06B1u:
            vm->cpu.ip = 0x06B1u;
            pc = 0x06C4u; break;
        case 0x06B3u:
            vm->cpu.ip = 0x06B3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u))));
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x06B8u; break;
        case 0x06B8u:
            vm->cpu.ip = 0x06B8u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, 0x0031u));
            pc = 0x06BBu; break;
        case 0x06BBu:
            vm->cpu.ip = 0x06BBu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x06BDu; break;
        case 0x06BDu:
            vm->cpu.ip = 0x06BDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x288Cu))));
            pc = 0x06C1u; break;
        case 0x06C1u:
            vm->cpu.ip = 0x06C1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x06C4u; break;
        case 0x06C4u:
            vm->cpu.ip = 0x06C4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06C7u; break;
        case 0x06C7u:
            vm->cpu.ip = 0x06C7u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x01u));
            pc = 0x06CBu; break;
        case 0x06CBu:
            vm->cpu.ip = 0x06CBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF9Du), (uint8_t)(0x01u));
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF9Du);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x06D3u; break;
        case 0x06D3u:
            vm->cpu.ip = 0x06D3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x06D8u : 0x06D5u; break;
        case 0x06D5u:
            vm->cpu.ip = 0x06D5u;
            pc = 0x048Eu; break;
        case 0x06D8u:
            vm->cpu.ip = 0x06D8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x49D2u)));
            pc = 0x06DCu; break;
        case 0x06DCu:
            vm->cpu.ip = 0x06DCu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x06DEu; break;
        case 0x06DEu:
            vm->cpu.ip = 0x06DEu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x03FEu), (uint16_t)(vm->cpu.ax));
            pc = 0x06E3u; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFA0u))));
            pc = 0x06E6u; break;
        case 0x06E6u:
            vm->cpu.ip = 0x06E6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x06ECu; break;
        case 0x06ECu:
            vm->cpu.ip = 0x06ECu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x06EFu; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6B2Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x06F5u; break;
        case 0x06F5u:
            vm->cpu.ip = 0x06F5u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x06F7u; break;
        case 0x06F7u:
            vm->cpu.ip = 0x06F7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x06F8u; break;
        case 0x06F8u:
            vm->cpu.ip = 0x06F8u;
            pr_vm_retf(vm, 0x0016u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_03b0_03bd(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x03B0u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_03b0_03bd(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
