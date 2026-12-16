#include "poolrad/recovered/batch8a_vm.h"

/* RES_0709_01DF: canonical_seg=0x0709 entry=0x01DF reachable_end=0x05EB (1036 code B, 1036 bound B) */
pr_vm_status pr_vm_body_res_0709_01df(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x01DFu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x01DFu:
            vm->cpu.ip = 0x01DFu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x01E0u; break;
        case 0x01E0u:
            vm->cpu.ip = 0x01E0u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x01E2u; break;
        case 0x01E2u:
            vm->cpu.ip = 0x01E2u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0012u));
            pc = 0x01E5u; break;
        case 0x01E5u:
            vm->cpu.ip = 0x01E5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x27u); }
            pc = 0x01E9u; break;
        case 0x01E9u:
            vm->cpu.ip = 0x01E9u;
            pc = pr_cc_a(&vm->cpu) ? 0x01FAu : 0x01EBu; break;
        case 0x01EBu:
            vm->cpu.ip = 0x01EBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x000Eu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x18u); }
            pc = 0x01EFu; break;
        case 0x01EFu:
            vm->cpu.ip = 0x01EFu;
            pc = pr_cc_a(&vm->cpu) ? 0x01FAu : 0x01F1u; break;
        case 0x01F1u:
            vm->cpu.ip = 0x01F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E20u)));
            pc = 0x01F4u; break;
        case 0x01F4u:
            vm->cpu.ip = 0x01F4u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5E22u))));
            pc = 0x01F8u; break;
        case 0x01F8u:
            vm->cpu.ip = 0x01F8u;
            pc = pr_cc_ne(&vm->cpu) ? 0x01FDu : 0x01FAu; break;
        case 0x01FAu:
            vm->cpu.ip = 0x01FAu;
            pc = 0x05E5u; break;
        case 0x01FDu:
            vm->cpu.ip = 0x01FDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0201u; break;
        case 0x0201u:
            vm->cpu.ip = 0x0201u;
            pc = pr_cc_e(&vm->cpu) ? 0x021Au : 0x0203u; break;
        case 0x0203u:
            vm->cpu.ip = 0x0203u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x0206u; break;
        case 0x0206u:
            vm->cpu.ip = 0x0206u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0207u; break;
        case 0x0207u:
            vm->cpu.ip = 0x0207u;
            st = pr_vm_call_far(vm, 0x020Cu, 0x0AF8u, 0x182Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x020Cu:
            vm->cpu.ip = 0x020Cu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x020Eu; break;
        case 0x020Eu:
            vm->cpu.ip = 0x020Eu;
            pr_vm_cwd(vm);
            pc = 0x020Fu; break;
        case 0x020Fu:
            vm->cpu.ip = 0x020Fu;
            vm->cpu.cx = (uint16_t)(0x0040u);
            pc = 0x0212u; break;
        case 0x0212u:
            vm->cpu.ip = 0x0212u;
            st = pr_vm_idiv16(vm, vm->cpu.cx);
            if (st != PR_VM_OK) return st;
            pc = 0x0214u; break;
        case 0x0214u:
            vm->cpu.ip = 0x0214u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0215u; break;
        case 0x0215u:
            vm->cpu.ip = 0x0215u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0218u; break;
        case 0x0218u:
            vm->cpu.ip = 0x0218u;
            pc = 0x0220u; break;
        case 0x021Au:
            vm->cpu.ip = 0x021Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u))));
            pc = 0x021Du; break;
        case 0x021Du:
            vm->cpu.ip = 0x021Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0220u; break;
        case 0x0220u:
            vm->cpu.ip = 0x0220u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x0223u; break;
        case 0x0223u:
            vm->cpu.ip = 0x0223u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0226u; break;
        case 0x0226u:
            vm->cpu.ip = 0x0226u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0228u; break;
        case 0x0228u:
            vm->cpu.ip = 0x0228u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x022Bu; break;
        case 0x022Bu:
            vm->cpu.ip = 0x022Bu;
            pc = pr_cc_be(&vm->cpu) ? 0x0230u : 0x022Du; break;
        case 0x022Du:
            vm->cpu.ip = 0x022Du;
            pc = 0x05E5u; break;
        case 0x0230u:
            vm->cpu.ip = 0x0230u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0233u; break;
        case 0x0233u:
            vm->cpu.ip = 0x0233u;
            pc = 0x0238u; break;
        case 0x0235u:
            vm->cpu.ip = 0x0235u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFFu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0238u; break;
        case 0x0238u:
            vm->cpu.ip = 0x0238u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(0x4A1Eu))));
            pc = 0x023Bu; break;
        case 0x023Bu:
            vm->cpu.ip = 0x023Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x023Du; break;
        case 0x023Du:
            vm->cpu.ip = 0x023Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0242u : 0x023Fu; break;
        case 0x023Fu:
            vm->cpu.ip = 0x023Fu;
            pc = 0x0387u; break;
        case 0x0242u:
            vm->cpu.ip = 0x0242u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0245u; break;
        case 0x0245u:
            vm->cpu.ip = 0x0245u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0247u; break;
        case 0x0247u:
            vm->cpu.ip = 0x0247u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25D5u))));
            pc = 0x024Du; break;
        case 0x024Du:
            vm->cpu.ip = 0x024Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0250u; break;
        case 0x0250u:
            vm->cpu.ip = 0x0250u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0253u; break;
        case 0x0253u:
            vm->cpu.ip = 0x0253u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0255u; break;
        case 0x0255u:
            vm->cpu.ip = 0x0255u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0257u; break;
        case 0x0257u:
            vm->cpu.ip = 0x0257u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0259u; break;
        case 0x0259u:
            vm->cpu.ip = 0x0259u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x025Cu; break;
        case 0x025Cu:
            vm->cpu.ip = 0x025Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x025Eu; break;
        case 0x025Eu:
            vm->cpu.ip = 0x025Eu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x0261u; break;
        case 0x0261u:
            vm->cpu.ip = 0x0261u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x00u));
            pc = 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            pc = 0x026Au; break;
        case 0x0267u:
            vm->cpu.ip = 0x0267u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x026Au; break;
        case 0x026Au:
            vm->cpu.ip = 0x026Au;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x026Cu; break;
        case 0x026Cu:
            vm->cpu.ip = 0x026Cu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x026Fu; break;
        case 0x026Fu:
            vm->cpu.ip = 0x026Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x80u));
            pc = 0x0273u; break;
        case 0x0273u:
            vm->cpu.ip = 0x0273u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(0x00u));
            pc = 0x0277u; break;
        case 0x0277u:
            vm->cpu.ip = 0x0277u;
            pc = 0x027Cu; break;
        case 0x0279u:
            vm->cpu.ip = 0x0279u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x027Cu; break;
        case 0x027Cu:
            vm->cpu.ip = 0x027Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x027Fu; break;
        case 0x027Fu:
            vm->cpu.ip = 0x027Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0282u; break;
        case 0x0282u:
            vm->cpu.ip = 0x0282u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0284u; break;
        case 0x0284u:
            vm->cpu.ip = 0x0284u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0286u; break;
        case 0x0286u:
            vm->cpu.ip = 0x0286u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0288u; break;
        case 0x0288u:
            vm->cpu.ip = 0x0288u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5E20u)));
            pc = 0x028Cu; break;
        case 0x028Cu:
            vm->cpu.ip = 0x028Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x028Eu; break;
        case 0x028Eu:
            vm->cpu.ip = 0x028Eu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x0290u; break;
        case 0x0290u:
            vm->cpu.ip = 0x0290u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0293u; break;
        case 0x0293u:
            vm->cpu.ip = 0x0293u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)))));
            pc = 0x0296u; break;
        case 0x0296u:
            vm->cpu.ip = 0x0296u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0298u; break;
        case 0x0298u:
            vm->cpu.ip = 0x0298u;
            pc = pr_cc_be(&vm->cpu) ? 0x02BCu : 0x029Au; break;
        case 0x029Au:
            vm->cpu.ip = 0x029Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x029Du; break;
        case 0x029Du:
            vm->cpu.ip = 0x029Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x029Fu; break;
        case 0x029Fu:
            vm->cpu.ip = 0x029Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02A1u; break;
        case 0x02A1u:
            vm->cpu.ip = 0x02A1u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x02A3u; break;
        case 0x02A3u:
            vm->cpu.ip = 0x02A3u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25CDu)));
            pc = 0x02A7u; break;
        case 0x02A7u:
            vm->cpu.ip = 0x02A7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x02AAu; break;
        case 0x02AAu:
            vm->cpu.ip = 0x02AAu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02ACu; break;
        case 0x02ACu:
            vm->cpu.ip = 0x02ACu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02AEu; break;
        case 0x02AEu:
            vm->cpu.ip = 0x02AEu;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x02B0u; break;
        case 0x02B0u:
            vm->cpu.ip = 0x02B0u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25E5u)));
            pc = 0x02B4u; break;
        case 0x02B4u:
            vm->cpu.ip = 0x02B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x02B6u; break;
        case 0x02B6u:
            vm->cpu.ip = 0x02B6u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x02B9u; break;
        case 0x02B9u:
            vm->cpu.ip = 0x02B9u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x02BCu; break;
        case 0x02BCu:
            vm->cpu.ip = 0x02BCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x02BFu; break;
        case 0x02BFu:
            vm->cpu.ip = 0x02BFu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02C1u; break;
        case 0x02C1u:
            vm->cpu.ip = 0x02C1u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x02C3u; break;
        case 0x02C3u:
            vm->cpu.ip = 0x02C3u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x02C6u; break;
        case 0x02C6u:
            vm->cpu.ip = 0x02C6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x02CAu; break;
        case 0x02CAu:
            vm->cpu.ip = 0x02CAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0279u : 0x02CCu; break;
        case 0x02CCu:
            vm->cpu.ip = 0x02CCu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x02CFu; break;
        case 0x02CFu:
            vm->cpu.ip = 0x02CFu;
            { uint8_t _a = pr_cpu_ah(&vm->cpu), _b = pr_cpu_al(&vm->cpu);
              pr_cpu_set_ah(&vm->cpu, (uint8_t)(_b)); pr_cpu_set_al(&vm->cpu, (uint8_t)(_a)); }
            pc = 0x02D1u; break;
        case 0x02D1u:
            vm->cpu.ip = 0x02D1u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x02D3u; break;
        case 0x02D3u:
            vm->cpu.ip = 0x02D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x02D6u; break;
        case 0x02D6u:
            vm->cpu.ip = 0x02D6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x02D8u; break;
        case 0x02D8u:
            vm->cpu.ip = 0x02D8u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x02DAu; break;
        case 0x02DAu:
            vm->cpu.ip = 0x02DAu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x02DCu; break;
        case 0x02DCu:
            vm->cpu.ip = 0x02DCu;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x02DFu; break;
        case 0x02DFu:
            vm->cpu.ip = 0x02DFu;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x02E2u; break;
        case 0x02E2u:
            vm->cpu.ip = 0x02E2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x02E4u; break;
        case 0x02E4u:
            vm->cpu.ip = 0x02E4u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x02E6u; break;
        case 0x02E6u:
            vm->cpu.ip = 0x02E6u;
            vm->cpu.si = (uint16_t)(0xB800u);
            pc = 0x02E9u; break;
        case 0x02E9u:
            vm->cpu.ip = 0x02E9u;
            vm->cpu.es = (uint16_t)(vm->cpu.si);
            pc = 0x02EBu; break;
        case 0x02EBu:
            vm->cpu.ip = 0x02EBu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.bx));
            pc = 0x02EEu; break;
        case 0x02EEu:
            vm->cpu.ip = 0x02EEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x02F1u; break;
        case 0x02F1u:
            vm->cpu.ip = 0x02F1u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x02F3u; break;
        case 0x02F3u:
            vm->cpu.ip = 0x02F3u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x02F6u; break;
        case 0x02F6u:
            vm->cpu.ip = 0x02F6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x80u));
            pc = 0x02FAu; break;
        case 0x02FAu:
            vm->cpu.ip = 0x02FAu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(0x00u));
            pc = 0x02FEu; break;
        case 0x02FEu:
            vm->cpu.ip = 0x02FEu;
            pc = 0x0303u; break;
        case 0x0300u:
            vm->cpu.ip = 0x0300u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0303u; break;
        case 0x0303u:
            vm->cpu.ip = 0x0303u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0306u; break;
        case 0x0306u:
            vm->cpu.ip = 0x0306u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x0309u; break;
        case 0x0309u:
            vm->cpu.ip = 0x0309u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x030Bu; break;
        case 0x030Bu:
            vm->cpu.ip = 0x030Bu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x030Du; break;
        case 0x030Du:
            vm->cpu.ip = 0x030Du;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5E20u)));
            pc = 0x0313u; break;
        case 0x0313u:
            vm->cpu.ip = 0x0313u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0315u; break;
        case 0x0315u:
            vm->cpu.ip = 0x0315u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x0317u; break;
        case 0x0317u:
            vm->cpu.ip = 0x0317u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x031Au; break;
        case 0x031Au:
            vm->cpu.ip = 0x031Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)))));
            pc = 0x031Du; break;
        case 0x031Du:
            vm->cpu.ip = 0x031Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x031Fu; break;
        case 0x031Fu:
            vm->cpu.ip = 0x031Fu;
            pc = pr_cc_be(&vm->cpu) ? 0x0343u : 0x0321u; break;
        case 0x0321u:
            vm->cpu.ip = 0x0321u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x0324u; break;
        case 0x0324u:
            vm->cpu.ip = 0x0324u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0326u; break;
        case 0x0326u:
            vm->cpu.ip = 0x0326u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x032Au; break;
        case 0x032Au:
            vm->cpu.ip = 0x032Au;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25CDu)));
            pc = 0x032Eu; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x0331u; break;
        case 0x0331u:
            vm->cpu.ip = 0x0331u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0333u; break;
        case 0x0333u:
            vm->cpu.ip = 0x0333u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0335u; break;
        case 0x0335u:
            vm->cpu.ip = 0x0335u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0337u; break;
        case 0x0337u:
            vm->cpu.ip = 0x0337u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25E5u)));
            pc = 0x033Bu; break;
        case 0x033Bu:
            vm->cpu.ip = 0x033Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u))));
            pc = 0x0340u; break;
        case 0x0340u:
            vm->cpu.ip = 0x0340u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u), (uint16_t)(vm->cpu.ax));
            pc = 0x0343u; break;
        case 0x0343u:
            vm->cpu.ip = 0x0343u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x0346u; break;
        case 0x0346u:
            vm->cpu.ip = 0x0346u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0348u; break;
        case 0x0348u:
            vm->cpu.ip = 0x0348u;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x034Au; break;
        case 0x034Au:
            vm->cpu.ip = 0x034Au;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x034Du; break;
        case 0x034Du:
            vm->cpu.ip = 0x034Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x0351u; break;
        case 0x0351u:
            vm->cpu.ip = 0x0351u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0300u : 0x0353u; break;
        case 0x0353u:
            vm->cpu.ip = 0x0353u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF6u)));
            pc = 0x0356u; break;
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            { uint8_t _a = pr_cpu_ah(&vm->cpu), _b = pr_cpu_al(&vm->cpu);
              pr_cpu_set_ah(&vm->cpu, (uint8_t)(_b)); pr_cpu_set_al(&vm->cpu, (uint8_t)(_a)); }
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x035Au; break;
        case 0x035Au:
            vm->cpu.ip = 0x035Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x035Du; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x035Fu; break;
        case 0x035Fu:
            vm->cpu.ip = 0x035Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0361u; break;
        case 0x0361u:
            vm->cpu.ip = 0x0361u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            vm->cpu.ax = (uint16_t)(0x0050u);
            pc = 0x0366u; break;
        case 0x0366u:
            vm->cpu.ip = 0x0366u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0369u; break;
        case 0x0369u:
            vm->cpu.ip = 0x0369u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x036Bu; break;
        case 0x036Bu:
            vm->cpu.ip = 0x036Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x036Du; break;
        case 0x036Du:
            vm->cpu.ip = 0x036Du;
            vm->cpu.si = (uint16_t)(0xBA00u);
            pc = 0x0370u; break;
        case 0x0370u:
            vm->cpu.ip = 0x0370u;
            vm->cpu.es = (uint16_t)(vm->cpu.si);
            pc = 0x0372u; break;
        case 0x0372u:
            vm->cpu.ip = 0x0372u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.bx));
            pc = 0x0375u; break;
        case 0x0375u:
            vm->cpu.ip = 0x0375u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x037Bu; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            pc = pr_cc_e(&vm->cpu) ? 0x0384u : 0x0381u; break;
        case 0x0381u:
            vm->cpu.ip = 0x0381u;
            pc = 0x0267u; break;
        case 0x0384u:
            vm->cpu.ip = 0x0384u;
            pc = 0x05D7u; break;
        case 0x0387u:
            vm->cpu.ip = 0x0387u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x0389u; break;
        case 0x0389u:
            vm->cpu.ip = 0x0389u;
            pc = pr_cc_e(&vm->cpu) ? 0x038Eu : 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            pc = 0x0474u; break;
        case 0x038Eu:
            vm->cpu.ip = 0x038Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x0391u; break;
        case 0x0391u:
            vm->cpu.ip = 0x0391u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0393u; break;
        case 0x0393u:
            vm->cpu.ip = 0x0393u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x0395u; break;
        case 0x0395u:
            vm->cpu.ip = 0x0395u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0398u; break;
        case 0x0398u:
            vm->cpu.ip = 0x0398u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x039Au; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x039Cu; break;
        case 0x039Cu:
            vm->cpu.ip = 0x039Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x039Eu; break;
        case 0x039Eu:
            vm->cpu.ip = 0x039Eu;
            vm->cpu.dx = (uint16_t)(0x0028u);
            pc = 0x03A1u; break;
        case 0x03A1u:
            vm->cpu.ip = 0x03A1u;
            pr_vm_mul16(vm, vm->cpu.dx);
            pc = 0x03A3u; break;
        case 0x03A3u:
            vm->cpu.ip = 0x03A3u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.bx));
            pc = 0x03A5u; break;
        case 0x03A5u:
            vm->cpu.ip = 0x03A5u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x03A8u; break;
        case 0x03A8u:
            vm->cpu.ip = 0x03A8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x02u));
            pc = 0x03AAu; break;
        case 0x03AAu:
            vm->cpu.ip = 0x03AAu;
            vm->cpu.dx = (uint16_t)(0x03C4u);
            pc = 0x03ADu; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x03AEu; break;
        case 0x03AEu:
            vm->cpu.ip = 0x03AEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x00u));
            pc = 0x03B2u; break;
        case 0x03B2u:
            vm->cpu.ip = 0x03B2u;
            pc = 0x03B7u; break;
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(0x00u));
            pc = 0x03BBu; break;
        case 0x03BBu:
            vm->cpu.ip = 0x03BBu;
            pc = 0x03C0u; break;
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x03C0u; break;
        case 0x03C0u:
            vm->cpu.ip = 0x03C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x03C3u; break;
        case 0x03C3u:
            vm->cpu.ip = 0x03C3u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03C5u; break;
        case 0x03C5u:
            vm->cpu.ip = 0x03C5u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x03C7u; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x03CAu; break;
        case 0x03CAu:
            vm->cpu.ip = 0x03CAu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x03CCu; break;
        case 0x03CCu:
            vm->cpu.ip = 0x03CCu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x03CEu; break;
        case 0x03CEu:
            vm->cpu.ip = 0x03CEu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25C9u))));
            pc = 0x03D2u; break;
        case 0x03D2u:
            vm->cpu.ip = 0x03D2u;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x03D5u; break;
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x03D6u; break;
        case 0x03D6u:
            vm->cpu.ip = 0x03D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x03D9u; break;
        case 0x03D9u:
            vm->cpu.ip = 0x03D9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03DBu; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x03DDu; break;
        case 0x03DDu:
            vm->cpu.ip = 0x03DDu;
            vm->cpu.ax = (uint16_t)(0x0003u);
            pc = 0x03E0u; break;
        case 0x03E0u:
            vm->cpu.ip = 0x03E0u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.dx));
            pc = 0x03E2u; break;
        case 0x03E2u:
            vm->cpu.ip = 0x03E2u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x03E4u; break;
        case 0x03E4u:
            vm->cpu.ip = 0x03E4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x25C9u))));
            pc = 0x03E8u; break;
        case 0x03E8u:
            vm->cpu.ip = 0x03E8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)))));
            pc = 0x03EBu; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x03EDu; break;
        case 0x03EDu:
            vm->cpu.ip = 0x03EDu;
            pc = pr_cc_be(&vm->cpu) ? 0x043Du : 0x03EFu; break;
        case 0x03EFu:
            vm->cpu.ip = 0x03EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x03F2u; break;
        case 0x03F2u:
            vm->cpu.ip = 0x03F2u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03F4u; break;
        case 0x03F4u:
            vm->cpu.ip = 0x03F4u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x03F6u; break;
        case 0x03F6u:
            vm->cpu.ip = 0x03F6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x03F9u; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x03FBu; break;
        case 0x03FBu:
            vm->cpu.ip = 0x03FBu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x03FDu; break;
        case 0x03FDu:
            vm->cpu.ip = 0x03FDu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x03FFu; break;
        case 0x03FFu:
            vm->cpu.ip = 0x03FFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5E20u)));
            pc = 0x0403u; break;
        case 0x0403u:
            vm->cpu.ip = 0x0403u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0405u; break;
        case 0x0405u:
            vm->cpu.ip = 0x0405u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x0407u; break;
        case 0x0407u:
            vm->cpu.ip = 0x0407u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x040Au; break;
        case 0x040Au:
            vm->cpu.ip = 0x040Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A16u)));
            pc = 0x040Du; break;
        case 0x040Du:
            vm->cpu.ip = 0x040Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x040Eu; break;
        case 0x040Eu:
            vm->cpu.ip = 0x040Eu;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0411u; break;
        case 0x0411u:
            vm->cpu.ip = 0x0411u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x0412u; break;
        case 0x0412u:
            vm->cpu.ip = 0x0412u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x0415u; break;
        case 0x0415u:
            vm->cpu.ip = 0x0415u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u))));
            pc = 0x0418u; break;
        case 0x0418u:
            vm->cpu.ip = 0x0418u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x041Au; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x041Cu; break;
        case 0x041Cu:
            vm->cpu.ip = 0x041Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x041Fu; break;
        case 0x041Fu:
            vm->cpu.ip = 0x041Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0421u; break;
        case 0x0421u:
            vm->cpu.ip = 0x0421u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0423u; break;
        case 0x0423u:
            vm->cpu.ip = 0x0423u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x0425u; break;
        case 0x0425u:
            vm->cpu.ip = 0x0425u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5E20u)));
            pc = 0x0429u; break;
        case 0x0429u:
            vm->cpu.ip = 0x0429u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x042Bu; break;
        case 0x042Bu:
            vm->cpu.ip = 0x042Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x042Du; break;
        case 0x042Du:
            vm->cpu.ip = 0x042Du;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0430u; break;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A18u)));
            pc = 0x0433u; break;
        case 0x0433u:
            vm->cpu.ip = 0x0433u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0434u; break;
        case 0x0434u:
            vm->cpu.ip = 0x0434u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0437u; break;
        case 0x0437u:
            vm->cpu.ip = 0x0437u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x0438u; break;
        case 0x0438u:
            vm->cpu.ip = 0x0438u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x043Bu; break;
        case 0x043Bu:
            vm->cpu.ip = 0x043Bu;
            pc = 0x0455u; break;
        case 0x043Du:
            vm->cpu.ip = 0x043Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A16u)));
            pc = 0x0440u; break;
        case 0x0440u:
            vm->cpu.ip = 0x0440u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0441u; break;
        case 0x0441u:
            vm->cpu.ip = 0x0441u;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0444u; break;
        case 0x0444u:
            vm->cpu.ip = 0x0444u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x0445u; break;
        case 0x0445u:
            vm->cpu.ip = 0x0445u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0449u; break;
        case 0x0449u:
            vm->cpu.ip = 0x0449u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4A18u)));
            pc = 0x044Cu; break;
        case 0x044Cu:
            vm->cpu.ip = 0x044Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x044Du; break;
        case 0x044Du:
            vm->cpu.ip = 0x044Du;
            vm->cpu.di = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x0450u; break;
        case 0x0450u:
            vm->cpu.ip = 0x0450u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x0455u; break;
        case 0x0455u:
            vm->cpu.ip = 0x0455u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0459u; break;
        case 0x0459u:
            vm->cpu.ip = 0x0459u;
            pc = pr_cc_e(&vm->cpu) ? 0x045Eu : 0x045Bu; break;
        case 0x045Bu:
            vm->cpu.ip = 0x045Bu;
            pc = 0x03BDu; break;
        case 0x045Eu:
            vm->cpu.ip = 0x045Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_add16(vm, pr_vm_rd16(vm, _s, _o), 0x0028u))); }
            pc = 0x0462u; break;
        case 0x0462u:
            vm->cpu.ip = 0x0462u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x07u); }
            pc = 0x0466u; break;
        case 0x0466u:
            vm->cpu.ip = 0x0466u;
            pc = pr_cc_e(&vm->cpu) ? 0x046Bu : 0x0468u; break;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            pc = 0x03B4u; break;
        case 0x046Bu:
            vm->cpu.ip = 0x046Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Fu));
            pc = 0x046Du; break;
        case 0x046Du:
            vm->cpu.ip = 0x046Du;
            vm->cpu.dx = (uint16_t)(0x03C5u);
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            st = pr_vm_out(vm, vm->cpu.dx, pr_cpu_al(&vm->cpu), 1u);
            if (st != PR_VM_OK) return st;
            pc = 0x0471u; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            pc = 0x05D7u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0476u; break;
        case 0x0476u:
            vm->cpu.ip = 0x0476u;
            pc = pr_cc_e(&vm->cpu) ? 0x047Bu : 0x0478u; break;
        case 0x0478u:
            vm->cpu.ip = 0x0478u;
            pc = 0x05D7u; break;
        case 0x047Bu:
            vm->cpu.ip = 0x047Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x047Du; break;
        case 0x047Du:
            vm->cpu.ip = 0x047Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint16_t)(vm->cpu.ax));
            pc = 0x0480u; break;
        case 0x0480u:
            vm->cpu.ip = 0x0480u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x0483u; break;
        case 0x0483u:
            vm->cpu.ip = 0x0483u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0485u; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0487u; break;
        case 0x0487u:
            vm->cpu.ip = 0x0487u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu), (uint16_t)(vm->cpu.ax));
            pc = 0x048Au; break;
        case 0x048Au:
            vm->cpu.ip = 0x048Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x048Du; break;
        case 0x048Du:
            vm->cpu.ip = 0x048Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x048Fu; break;
        case 0x048Fu:
            vm->cpu.ip = 0x048Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0491u; break;
        case 0x0491u:
            vm->cpu.ip = 0x0491u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0493u; break;
        case 0x0493u:
            vm->cpu.ip = 0x0493u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u), (uint16_t)(vm->cpu.ax));
            pc = 0x0496u; break;
        case 0x0496u:
            vm->cpu.ip = 0x0496u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF1u), (uint8_t)(0x00u));
            pc = 0x049Au; break;
        case 0x049Au:
            vm->cpu.ip = 0x049Au;
            pc = 0x049Fu; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x049Fu; break;
        case 0x049Fu:
            vm->cpu.ip = 0x049Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u), (uint8_t)(0x00u));
            pc = 0x04A3u; break;
        case 0x04A3u:
            vm->cpu.ip = 0x04A3u;
            pc = 0x04A8u; break;
        case 0x04A5u:
            vm->cpu.ip = 0x04A5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(0x80u));
            pc = 0x04ACu; break;
        case 0x04ACu:
            vm->cpu.ip = 0x04ACu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u), (uint8_t)(0x00u));
            pc = 0x04B0u; break;
        case 0x04B0u:
            vm->cpu.ip = 0x04B0u;
            pc = 0x04B5u; break;
        case 0x04B2u:
            vm->cpu.ip = 0x04B2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x04B5u; break;
        case 0x04B5u:
            vm->cpu.ip = 0x04B5u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x04B8u; break;
        case 0x04B8u:
            vm->cpu.ip = 0x04B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x04BBu; break;
        case 0x04BBu:
            vm->cpu.ip = 0x04BBu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04BDu; break;
        case 0x04BDu:
            vm->cpu.ip = 0x04BDu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x04BFu; break;
        case 0x04BFu:
            vm->cpu.ip = 0x04BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x04C1u; break;
        case 0x04C1u:
            vm->cpu.ip = 0x04C1u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5E20u)));
            pc = 0x04C5u; break;
        case 0x04C5u:
            vm->cpu.ip = 0x04C5u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x04C7u; break;
        case 0x04C7u:
            vm->cpu.ip = 0x04C7u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x04C9u; break;
        case 0x04C9u:
            vm->cpu.ip = 0x04C9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x04CCu; break;
        case 0x04CCu:
            vm->cpu.ip = 0x04CCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)))));
            pc = 0x04CFu; break;
        case 0x04CFu:
            vm->cpu.ip = 0x04CFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x04D1u; break;
        case 0x04D1u:
            vm->cpu.ip = 0x04D1u;
            pc = pr_cc_be(&vm->cpu) ? 0x04E2u : 0x04D3u; break;
        case 0x04D3u:
            vm->cpu.ip = 0x04D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu))));
            pc = 0x04D6u; break;
        case 0x04D6u:
            vm->cpu.ip = 0x04D6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04D8u; break;
        case 0x04D8u:
            vm->cpu.ip = 0x04D8u;
            vm->cpu.cx = (uint16_t)(0x0004u);
            pc = 0x04DBu; break;
        case 0x04DBu:
            vm->cpu.ip = 0x04DBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x04DDu; break;
        case 0x04DDu:
            vm->cpu.ip = 0x04DDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04E0u; break;
        case 0x04E0u:
            vm->cpu.ip = 0x04E0u;
            pc = 0x04E6u; break;
        case 0x04E2u:
            vm->cpu.ip = 0x04E2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(0x00u));
            pc = 0x04E6u; break;
        case 0x04E6u:
            vm->cpu.ip = 0x04E6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x04E9u; break;
        case 0x04E9u:
            vm->cpu.ip = 0x04E9u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04EBu; break;
        case 0x04EBu:
            vm->cpu.ip = 0x04EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x04EDu; break;
        case 0x04EDu:
            vm->cpu.ip = 0x04EDu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x04F0u; break;
        case 0x04F0u:
            vm->cpu.ip = 0x04F0u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu)));
            pc = 0x04F3u; break;
        case 0x04F3u:
            vm->cpu.ip = 0x04F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFEu))));
            pc = 0x04F6u; break;
        case 0x04F6u:
            vm->cpu.ip = 0x04F6u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x04F8u; break;
        case 0x04F8u:
            vm->cpu.ip = 0x04F8u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, pr_cpu_cl(&vm->cpu)));
            pc = 0x04FCu; break;
        case 0x04FCu:
            vm->cpu.ip = 0x04FCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5E20u)));
            pc = 0x0500u; break;
        case 0x0500u:
            vm->cpu.ip = 0x0500u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0502u; break;
        case 0x0502u:
            vm->cpu.ip = 0x0502u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x0504u; break;
        case 0x0504u:
            vm->cpu.ip = 0x0504u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0507u; break;
        case 0x0507u:
            vm->cpu.ip = 0x0507u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u)))));
            pc = 0x050Au; break;
        case 0x050Au:
            vm->cpu.ip = 0x050Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x050Cu; break;
        case 0x050Cu:
            vm->cpu.ip = 0x050Cu;
            pc = pr_cc_be(&vm->cpu) ? 0x0517u : 0x050Eu; break;
        case 0x050Eu:
            vm->cpu.ip = 0x050Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x0511u; break;
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)))));
            pc = 0x0514u; break;
        case 0x0514u:
            vm->cpu.ip = 0x0514u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u))));
            pc = 0x051Au; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x051Cu; break;
        case 0x051Cu:
            vm->cpu.ip = 0x051Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_shr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x051Eu; break;
        case 0x051Eu:
            vm->cpu.ip = 0x051Eu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF3u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0521u; break;
        case 0x0521u:
            vm->cpu.ip = 0x0521u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF2u))));
            pc = 0x0524u; break;
        case 0x0524u:
            vm->cpu.ip = 0x0524u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x0526u; break;
        case 0x0526u:
            vm->cpu.ip = 0x0526u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0549u : 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x052Bu; break;
        case 0x052Bu:
            vm->cpu.ip = 0x052Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x052Eu; break;
        case 0x052Eu:
            vm->cpu.ip = 0x052Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0530u; break;
        case 0x0530u:
            vm->cpu.ip = 0x0530u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x0533u; break;
        case 0x0533u:
            vm->cpu.ip = 0x0533u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            vm->cpu.ax = (uint16_t)(0x00A0u);
            pc = 0x0538u; break;
        case 0x0538u:
            vm->cpu.ip = 0x0538u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x053Bu; break;
        case 0x053Bu:
            vm->cpu.ip = 0x053Bu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x053Du; break;
        case 0x053Du:
            vm->cpu.ip = 0x053Du;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x053Fu; break;
        case 0x053Fu:
            vm->cpu.ip = 0x053Fu;
            vm->cpu.si = (uint16_t)(0xB800u);
            pc = 0x0542u; break;
        case 0x0542u:
            vm->cpu.ip = 0x0542u;
            vm->cpu.es = (uint16_t)(vm->cpu.si);
            pc = 0x0544u; break;
        case 0x0544u:
            vm->cpu.ip = 0x0544u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_bl(&vm->cpu)));
            pc = 0x0547u; break;
        case 0x0547u:
            vm->cpu.ip = 0x0547u;
            pc = 0x05B6u; break;
        case 0x0549u:
            vm->cpu.ip = 0x0549u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x054Bu; break;
        case 0x054Bu:
            vm->cpu.ip = 0x054Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x056Eu : 0x054Du; break;
        case 0x054Du:
            vm->cpu.ip = 0x054Du;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x0550u; break;
        case 0x0550u:
            vm->cpu.ip = 0x0550u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x0553u; break;
        case 0x0553u:
            vm->cpu.ip = 0x0553u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0555u; break;
        case 0x0555u:
            vm->cpu.ip = 0x0555u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x0558u; break;
        case 0x0558u:
            vm->cpu.ip = 0x0558u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x055Au; break;
        case 0x055Au:
            vm->cpu.ip = 0x055Au;
            vm->cpu.ax = (uint16_t)(0x00A0u);
            pc = 0x055Du; break;
        case 0x055Du:
            vm->cpu.ip = 0x055Du;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0560u; break;
        case 0x0560u:
            vm->cpu.ip = 0x0560u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0562u; break;
        case 0x0562u:
            vm->cpu.ip = 0x0562u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0564u; break;
        case 0x0564u:
            vm->cpu.ip = 0x0564u;
            vm->cpu.si = (uint16_t)(0xBA00u);
            pc = 0x0567u; break;
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            vm->cpu.es = (uint16_t)(vm->cpu.si);
            pc = 0x0569u; break;
        case 0x0569u:
            vm->cpu.ip = 0x0569u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_bl(&vm->cpu)));
            pc = 0x056Cu; break;
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            pc = 0x05B6u; break;
        case 0x056Eu:
            vm->cpu.ip = 0x056Eu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x02u);
            pc = 0x0570u; break;
        case 0x0570u:
            vm->cpu.ip = 0x0570u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0593u : 0x0572u; break;
        case 0x0572u:
            vm->cpu.ip = 0x0572u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x0575u; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x0578u; break;
        case 0x0578u:
            vm->cpu.ip = 0x0578u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x057Du; break;
        case 0x057Du:
            vm->cpu.ip = 0x057Du;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x057Fu; break;
        case 0x057Fu:
            vm->cpu.ip = 0x057Fu;
            vm->cpu.ax = (uint16_t)(0x00A0u);
            pc = 0x0582u; break;
        case 0x0582u:
            vm->cpu.ip = 0x0582u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x0585u; break;
        case 0x0585u:
            vm->cpu.ip = 0x0585u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0587u; break;
        case 0x0587u:
            vm->cpu.ip = 0x0587u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0589u; break;
        case 0x0589u:
            vm->cpu.ip = 0x0589u;
            vm->cpu.si = (uint16_t)(0xBC00u);
            pc = 0x058Cu; break;
        case 0x058Cu:
            vm->cpu.ip = 0x058Cu;
            vm->cpu.es = (uint16_t)(vm->cpu.si);
            pc = 0x058Eu; break;
        case 0x058Eu:
            vm->cpu.ip = 0x058Eu;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_bl(&vm->cpu)));
            pc = 0x0591u; break;
        case 0x0591u:
            vm->cpu.ip = 0x0591u;
            pc = 0x05B6u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x03u);
            pc = 0x0595u; break;
        case 0x0595u:
            vm->cpu.ip = 0x0595u;
            pc = pr_cc_ne(&vm->cpu) ? 0x05B6u : 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF5u))));
            pc = 0x059Au; break;
        case 0x059Au:
            vm->cpu.ip = 0x059Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF4u))));
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF8u))));
            pc = 0x05A2u; break;
        case 0x05A2u:
            vm->cpu.ip = 0x05A2u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x05A4u; break;
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            vm->cpu.ax = (uint16_t)(0x00A0u);
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFAu)));
            pc = 0x05AAu; break;
        case 0x05AAu:
            vm->cpu.ip = 0x05AAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05ACu; break;
        case 0x05ACu:
            vm->cpu.ip = 0x05ACu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x05AEu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            vm->cpu.si = (uint16_t)(0xBE00u);
            pc = 0x05B1u; break;
        case 0x05B1u:
            vm->cpu.ip = 0x05B1u;
            vm->cpu.es = (uint16_t)(vm->cpu.si);
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(pr_cpu_bl(&vm->cpu)));
            pc = 0x05B6u; break;
        case 0x05B6u:
            vm->cpu.ip = 0x05B6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF4u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            pc = pr_cc_e(&vm->cpu) ? 0x05BFu : 0x05BCu; break;
        case 0x05BCu:
            vm->cpu.ip = 0x05BCu;
            pc = 0x04B2u; break;
        case 0x05BFu:
            vm->cpu.ip = 0x05BFu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x05C6u; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            pc = pr_cc_e(&vm->cpu) ? 0x05CBu : 0x05C8u; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            pc = 0x04A5u; break;
        case 0x05CBu:
            vm->cpu.ip = 0x05CBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFAu); pr_vm_wr16(vm, _s, _o, (uint16_t)(pr_vm_inc16(vm, pr_vm_rd16(vm, _s, _o)))); }
            pc = 0x05CEu; break;
        case 0x05CEu:
            vm->cpu.ip = 0x05CEu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFF1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x05D2u; break;
        case 0x05D2u:
            vm->cpu.ip = 0x05D2u;
            pc = pr_cc_e(&vm->cpu) ? 0x05D7u : 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            pc = 0x049Cu; break;
        case 0x05D7u:
            vm->cpu.ip = 0x05D7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05DAu; break;
        case 0x05DAu:
            vm->cpu.ip = 0x05DAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x05DDu; break;
        case 0x05DDu:
            vm->cpu.ip = 0x05DDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFEFu)));
            pc = 0x05E0u; break;
        case 0x05E0u:
            vm->cpu.ip = 0x05E0u;
            pc = pr_cc_e(&vm->cpu) ? 0x05E5u : 0x05E2u; break;
        case 0x05E2u:
            vm->cpu.ip = 0x05E2u;
            pc = 0x0235u; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x05E7u; break;
        case 0x05E7u:
            vm->cpu.ip = 0x05E7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x05E8u; break;
        case 0x05E8u:
            vm->cpu.ip = 0x05E8u;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_res_0709_01df(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0709u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_res_0709_01df(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
