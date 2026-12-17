#include "poolrad/batch16b_vm.h"

/* OVL_0038_2F57: canonical_seg=0x0038 entry=0x2F57 reachable_end=0x30A5 (334 code B, 334 bound B) */
pr_vm_status pr_vm_body_ovl_0038_2f57(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x2F57u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x2F57u:
            vm->cpu.ip = 0x2F57u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x2F58u; break;
        case 0x2F58u:
            vm->cpu.ip = 0x2F58u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x2F5Au; break;
        case 0x2F5Au:
            vm->cpu.ip = 0x2F5Au;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0016u));
            pc = 0x2F5Du; break;
        case 0x2F5Du:
            vm->cpu.ip = 0x2F5Du;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2F61u; break;
        case 0x2F61u:
            vm->cpu.ip = 0x2F61u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F66u : 0x2F63u; break;
        case 0x2F63u:
            vm->cpu.ip = 0x2F63u;
            pc = 0x3015u; break;
        case 0x2F66u:
            vm->cpu.ip = 0x2F66u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x00u));
            pc = 0x2F6Au; break;
        case 0x2F6Au:
            vm->cpu.ip = 0x2F6Au;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2F6Du; break;
        case 0x2F6Du:
            vm->cpu.ip = 0x2F6Du;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x007Fu)));
            pc = 0x2F71u; break;
        case 0x2F71u:
            vm->cpu.ip = 0x2F71u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0081u)));
            pc = 0x2F76u; break;
        case 0x2F76u:
            vm->cpu.ip = 0x2F76u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x2F79u; break;
        case 0x2F79u:
            vm->cpu.ip = 0x2F79u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x2F7Cu; break;
        case 0x2F7Cu:
            vm->cpu.ip = 0x2F7Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2F7Fu; break;
        case 0x2F7Fu:
            vm->cpu.ip = 0x2F7Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x12u); }
            pc = 0x2F84u; break;
        case 0x2F84u:
            vm->cpu.ip = 0x2F84u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F96u : 0x2F86u; break;
        case 0x2F86u:
            vm->cpu.ip = 0x2F86u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2F89u; break;
        case 0x2F89u:
            vm->cpu.ip = 0x2F89u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0016u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x64u); }
            pc = 0x2F8Eu; break;
        case 0x2F8Eu:
            vm->cpu.ip = 0x2F8Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2F96u : 0x2F90u; break;
        case 0x2F90u:
            vm->cpu.ip = 0x2F90u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x01u));
            pc = 0x2F94u; break;
        case 0x2F94u:
            vm->cpu.ip = 0x2F94u;
            pc = 0x2F9Au; break;
        case 0x2F96u:
            vm->cpu.ip = 0x2F96u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFCu), (uint8_t)(0x00u));
            pc = 0x2F9Au; break;
        case 0x2F9Au:
            vm->cpu.ip = 0x2F9Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2F9Du; break;
        case 0x2F9Du:
            vm->cpu.ip = 0x2F9Du;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u))));
            pc = 0x2FA0u; break;
        case 0x2FA0u:
            vm->cpu.ip = 0x2FA0u;
            pc = pr_cc_e(&vm->cpu) ? 0x3012u : 0x2FA2u; break;
        case 0x2FA2u:
            vm->cpu.ip = 0x2FA2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFBu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2FA6u; break;
        case 0x2FA6u:
            vm->cpu.ip = 0x2FA6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3012u : 0x2FA8u; break;
        case 0x2FA8u:
            vm->cpu.ip = 0x2FA8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2FABu; break;
        case 0x2FABu:
            vm->cpu.ip = 0x2FABu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x26u); }
            pc = 0x2FAFu; break;
        case 0x2FAFu:
            vm->cpu.ip = 0x2FAFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FFFu : 0x2FB1u; break;
        case 0x2FB1u:
            vm->cpu.ip = 0x2FB1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2FB4u; break;
        case 0x2FB4u:
            vm->cpu.ip = 0x2FB4u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2FB7u; break;
        case 0x2FB7u:
            vm->cpu.ip = 0x2FB7u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFEu));
            pc = 0x2FBAu; break;
        case 0x2FBAu:
            vm->cpu.ip = 0x2FBAu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2FBBu; break;
        case 0x2FBBu:
            vm->cpu.ip = 0x2FBBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2FBCu; break;
        case 0x2FBCu:
            vm->cpu.ip = 0x2FBCu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFDu));
            pc = 0x2FBFu; break;
        case 0x2FBFu:
            vm->cpu.ip = 0x2FBFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x2FC0u; break;
        case 0x2FC0u:
            vm->cpu.ip = 0x2FC0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x2FC1u; break;
        case 0x2FC1u:
            vm->cpu.ip = 0x2FC1u;
            st = pr_vm_call_far(vm, 0x2FC6u, 0x00B0u, 0x0075u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FC6u:
            vm->cpu.ip = 0x2FC6u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2FCAu; break;
        case 0x2FCAu:
            vm->cpu.ip = 0x2FCAu;
            pc = pr_cc_e(&vm->cpu) ? 0x2FD5u : 0x2FCCu; break;
        case 0x2FCCu:
            vm->cpu.ip = 0x2FCCu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2FCFu; break;
        case 0x2FCFu:
            vm->cpu.ip = 0x2FCFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x80u); }
            pc = 0x2FD3u; break;
        case 0x2FD3u:
            vm->cpu.ip = 0x2FD3u;
            pc = pr_cc_b(&vm->cpu) ? 0x2FE7u : 0x2FD5u; break;
        case 0x2FD5u:
            vm->cpu.ip = 0x2FD5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFEu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x12u); }
            pc = 0x2FD9u; break;
        case 0x2FD9u:
            vm->cpu.ip = 0x2FD9u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FFFu : 0x2FDBu; break;
        case 0x2FDBu:
            vm->cpu.ip = 0x2FDBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x64u); }
            pc = 0x2FDFu; break;
        case 0x2FDFu:
            vm->cpu.ip = 0x2FDFu;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FFFu : 0x2FE1u; break;
        case 0x2FE1u:
            vm->cpu.ip = 0x2FE1u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFFCu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x2FE5u; break;
        case 0x2FE5u:
            vm->cpu.ip = 0x2FE5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x2FFFu : 0x2FE7u; break;
        case 0x2FE7u:
            vm->cpu.ip = 0x2FE7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x2FEAu; break;
        case 0x2FEAu:
            vm->cpu.ip = 0x2FEAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x2FEDu; break;
        case 0x2FEDu:
            vm->cpu.ip = 0x2FEDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x2FEFu; break;
        case 0x2FEFu:
            vm->cpu.ip = 0x2FEFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x2FF0u; break;
        case 0x2FF0u:
            vm->cpu.ip = 0x2FF0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u)));
            pc = 0x2FF3u; break;
        case 0x2FF3u:
            vm->cpu.ip = 0x2FF3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x2FF6u; break;
        case 0x2FF6u:
            vm->cpu.ip = 0x2FF6u;
            st = pr_vm_call_far(vm, 0x2FFBu, 0x00B0u, 0x002Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x2FFBu:
            vm->cpu.ip = 0x2FFBu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFBu), (uint8_t)(0x01u));
            pc = 0x2FFFu; break;
        case 0x2FFFu:
            vm->cpu.ip = 0x2FFFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u)));
            pc = 0x3002u; break;
        case 0x3002u:
            vm->cpu.ip = 0x3002u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0005u)));
            pc = 0x3006u; break;
        case 0x3006u:
            vm->cpu.ip = 0x3006u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0007u)));
            pc = 0x300Au; break;
        case 0x300Au:
            vm->cpu.ip = 0x300Au;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF7u), (uint16_t)(vm->cpu.ax));
            pc = 0x300Du; break;
        case 0x300Du:
            vm->cpu.ip = 0x300Du;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFF9u), (uint16_t)(vm->cpu.dx));
            pc = 0x3010u; break;
        case 0x3010u:
            vm->cpu.ip = 0x3010u;
            pc = 0x2F9Au; break;
        case 0x3012u:
            vm->cpu.ip = 0x3012u;
            pc = 0x309Fu; break;
        case 0x3015u:
            vm->cpu.ip = 0x3015u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3018u; break;
        case 0x3018u:
            vm->cpu.ip = 0x3018u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x301Bu; break;
        case 0x301Bu:
            vm->cpu.ip = 0x301Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x12u));
            pc = 0x301Du; break;
        case 0x301Du:
            vm->cpu.ip = 0x301Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x301Eu; break;
        case 0x301Eu:
            vm->cpu.ip = 0x301Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x64u));
            pc = 0x3020u; break;
        case 0x3020u:
            vm->cpu.ip = 0x3020u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3021u; break;
        case 0x3021u:
            vm->cpu.ip = 0x3021u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFFFu));
            pc = 0x3024u; break;
        case 0x3024u:
            vm->cpu.ip = 0x3024u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3025u; break;
        case 0x3025u:
            vm->cpu.ip = 0x3025u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3026u; break;
        case 0x3026u:
            vm->cpu.ip = 0x3026u;
            st = pr_vm_call_far(vm, 0x302Bu, 0x00B0u, 0x007Au);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x302Bu:
            vm->cpu.ip = 0x302Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x302Du; break;
        case 0x302Du:
            vm->cpu.ip = 0x302Du;
            pc = pr_cc_e(&vm->cpu) ? 0x3082u : 0x302Fu; break;
        case 0x302Fu:
            vm->cpu.ip = 0x302Fu;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x49F3u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x05u); }
            pc = 0x3034u; break;
        case 0x3034u:
            vm->cpu.ip = 0x3034u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3062u : 0x3036u; break;
        case 0x3036u:
            vm->cpu.ip = 0x3036u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x02u));
            pc = 0x303Bu; break;
        case 0x303Bu:
            vm->cpu.ip = 0x303Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x303Eu; break;
        case 0x303Eu:
            vm->cpu.ip = 0x303Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3041u; break;
        case 0x3041u:
            vm->cpu.ip = 0x3041u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x3044u; break;
        case 0x3044u:
            vm->cpu.ip = 0x3044u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x3045u; break;
        case 0x3045u:
            vm->cpu.ip = 0x3045u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3046u; break;
        case 0x3046u:
            vm->cpu.ip = 0x3046u;
            vm->cpu.di = (uint16_t)(0x2F4Bu);
            pc = 0x3049u; break;
        case 0x3049u:
            vm->cpu.ip = 0x3049u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x304Au; break;
        case 0x304Au:
            vm->cpu.ip = 0x304Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x304Bu; break;
        case 0x304Bu:
            vm->cpu.ip = 0x304Bu;
            st = pr_vm_call_far(vm, 0x3050u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3050u:
            vm->cpu.ip = 0x3050u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3052u; break;
        case 0x3052u:
            vm->cpu.ip = 0x3052u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3053u; break;
        case 0x3053u:
            vm->cpu.ip = 0x3053u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3055u; break;
        case 0x3055u:
            vm->cpu.ip = 0x3055u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3056u; break;
        case 0x3056u:
            vm->cpu.ip = 0x3056u;
            st = pr_vm_call_far(vm, 0x305Bu, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x305Bu:
            vm->cpu.ip = 0x305Bu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x49F3u), (uint8_t)(0x05u));
            pc = 0x3060u; break;
        case 0x3060u:
            vm->cpu.ip = 0x3060u;
            pc = 0x3082u; break;
        case 0x3062u:
            vm->cpu.ip = 0x3062u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x3065u; break;
        case 0x3065u:
            vm->cpu.ip = 0x3065u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x3068u; break;
        case 0x3068u:
            vm->cpu.ip = 0x3068u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFEBu));
            pc = 0x306Bu; break;
        case 0x306Bu:
            vm->cpu.ip = 0x306Bu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x306Cu; break;
        case 0x306Cu:
            vm->cpu.ip = 0x306Cu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x306Du; break;
        case 0x306Du:
            vm->cpu.ip = 0x306Du;
            vm->cpu.di = (uint16_t)(0x2F4Bu);
            pc = 0x3070u; break;
        case 0x3070u:
            vm->cpu.ip = 0x3070u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3071u; break;
        case 0x3071u:
            vm->cpu.ip = 0x3071u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3072u; break;
        case 0x3072u:
            vm->cpu.ip = 0x3072u;
            st = pr_vm_call_far(vm, 0x3077u, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3077u:
            vm->cpu.ip = 0x3077u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x3079u; break;
        case 0x3079u:
            vm->cpu.ip = 0x3079u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x307Au; break;
        case 0x307Au:
            vm->cpu.ip = 0x307Au;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x307Cu; break;
        case 0x307Cu:
            vm->cpu.ip = 0x307Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x307Du; break;
        case 0x307Du:
            vm->cpu.ip = 0x307Du;
            st = pr_vm_call_far(vm, 0x3082u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3082u:
            vm->cpu.ip = 0x3082u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(0x6821u), (uint8_t)(0x01u));
            pc = 0x3087u; break;
        case 0x3087u:
            vm->cpu.ip = 0x3087u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x308Au; break;
        case 0x308Au:
            vm->cpu.ip = 0x308Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x308Du; break;
        case 0x308Du:
            vm->cpu.ip = 0x308Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x26u));
            pc = 0x308Fu; break;
        case 0x308Fu:
            vm->cpu.ip = 0x308Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3090u; break;
        case 0x3090u:
            vm->cpu.ip = 0x3090u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x3092u; break;
        case 0x3092u:
            vm->cpu.ip = 0x3092u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3093u; break;
        case 0x3093u:
            vm->cpu.ip = 0x3093u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x3096u; break;
        case 0x3096u:
            vm->cpu.ip = 0x3096u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3097u; break;
        case 0x3097u:
            vm->cpu.ip = 0x3097u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x3099u; break;
        case 0x3099u:
            vm->cpu.ip = 0x3099u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x309Au; break;
        case 0x309Au:
            vm->cpu.ip = 0x309Au;
            st = pr_vm_call_far(vm, 0x309Fu, 0x00B0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x309Fu:
            vm->cpu.ip = 0x309Fu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x30A1u; break;
        case 0x30A1u:
            vm->cpu.ip = 0x30A1u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x30A2u; break;
        case 0x30A2u:
            vm->cpu.ip = 0x30A2u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_0038_2f57(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
{
    pr_vm vm;
    pr_vm_status st;
    if (!cpu_inout || !bus || !bus->ram) return PR_VM_ERR_ARG;
    pr_vm_init(&vm, bus, step_budget);
    vm.cpu = *cpu_inout;
    vm.load_base = load_base;
    const pr_vm_seg_binding binding = { cpu_inout->cs, 0x0038u };
    vm.seg_bindings = &binding;
    vm.seg_binding_count = 1u;
    st = pr_vm_body_ovl_0038_2f57(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
