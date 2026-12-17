#include "poolrad/batch16b_vm.h"

/* OVL_005E_3558: canonical_seg=0x005E entry=0x3558 reachable_end=0x37E4 (652 code B, 652 bound B) */
pr_vm_status pr_vm_body_ovl_005e_3558(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x3558u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x3558u:
            vm->cpu.ip = 0x3558u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x3559u; break;
        case 0x3559u:
            vm->cpu.ip = 0x3559u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x355Bu; break;
        case 0x355Bu:
            vm->cpu.ip = 0x355Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x00E6u));
            pc = 0x355Fu; break;
        case 0x355Fu:
            vm->cpu.ip = 0x355Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x3561u; break;
        case 0x3561u:
            vm->cpu.ip = 0x3561u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3562u; break;
        case 0x3562u:
            vm->cpu.ip = 0x3562u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3564u; break;
        case 0x3564u:
            vm->cpu.ip = 0x3564u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3565u; break;
        case 0x3565u:
            vm->cpu.ip = 0x3565u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3567u; break;
        case 0x3567u:
            vm->cpu.ip = 0x3567u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3568u; break;
        case 0x3568u:
            vm->cpu.ip = 0x3568u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x356Au; break;
        case 0x356Au:
            vm->cpu.ip = 0x356Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x356Bu; break;
        case 0x356Bu:
            vm->cpu.ip = 0x356Bu;
            st = pr_vm_call_far(vm, 0x3570u, 0x00BAu, 0x1892u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3570u:
            vm->cpu.ip = 0x3570u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3573u; break;
        case 0x3573u:
            vm->cpu.ip = 0x3573u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3574u; break;
        case 0x3574u:
            vm->cpu.ip = 0x3574u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3575u; break;
        case 0x3575u:
            vm->cpu.ip = 0x3575u;
            vm->cpu.ax = (uint16_t)(0x0007u);
            pc = 0x3578u; break;
        case 0x3578u:
            vm->cpu.ip = 0x3578u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3579u; break;
        case 0x3579u:
            vm->cpu.ip = 0x3579u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x357Bu; break;
        case 0x357Bu:
            vm->cpu.ip = 0x357Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x357Cu; break;
        case 0x357Cu:
            vm->cpu.ip = 0x357Cu;
            st = pr_vm_call_far(vm, 0x3581u, 0x0AF8u, 0x16A8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3581u:
            vm->cpu.ip = 0x3581u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x3584u; break;
        case 0x3584u:
            vm->cpu.ip = 0x3584u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0x00u));
            pc = 0x3588u; break;
        case 0x3588u:
            vm->cpu.ip = 0x3588u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0012u))));
            pc = 0x358Bu; break;
        case 0x358Bu:
            vm->cpu.ip = 0x358Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF27u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x358Fu; break;
        case 0x358Fu:
            vm->cpu.ip = 0x358Fu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF27u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x3594u; break;
        case 0x3594u:
            vm->cpu.ip = 0x3594u;
            pc = pr_cc_ne(&vm->cpu) ? 0x35CBu : 0x3596u; break;
        case 0x3596u:
            vm->cpu.ip = 0x3596u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x3599u; break;
        case 0x3599u:
            vm->cpu.ip = 0x3599u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x359Eu; break;
        case 0x359Eu:
            vm->cpu.ip = 0x359Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CEu))));
            pc = 0x35A3u; break;
        case 0x35A3u:
            vm->cpu.ip = 0x35A3u;
            pc = pr_cc_e(&vm->cpu) ? 0x35C6u : 0x35A5u; break;
        case 0x35A5u:
            vm->cpu.ip = 0x35A5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x35A8u; break;
        case 0x35A8u:
            vm->cpu.ip = 0x35A8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x00CCu)));
            pc = 0x35ADu; break;
        case 0x35ADu:
            vm->cpu.ip = 0x35ADu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x002Eu))));
            pc = 0x35B1u; break;
        case 0x35B1u:
            vm->cpu.ip = 0x35B1u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x35B3u; break;
        case 0x35B3u:
            vm->cpu.ip = 0x35B3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x35B5u; break;
        case 0x35B5u:
            vm->cpu.ip = 0x35B5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x35B7u; break;
        case 0x35B7u:
            vm->cpu.ip = 0x35B7u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, pr_cpu_cl(&vm->cpu)));
            pc = 0x35B9u; break;
        case 0x35B9u:
            vm->cpu.ip = 0x35B9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.di + 0x558Eu))));
            pc = 0x35BDu; break;
        case 0x35BDu:
            vm->cpu.ip = 0x35BDu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x35BFu; break;
        case 0x35BFu:
            vm->cpu.ip = 0x35BFu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x35C0u; break;
        case 0x35C0u:
            vm->cpu.ip = 0x35C0u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF27u), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x35C4u; break;
        case 0x35C4u:
            vm->cpu.ip = 0x35C4u;
            pc = 0x35CBu; break;
        case 0x35C6u:
            vm->cpu.ip = 0x35C6u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF27u), (uint8_t)(0x01u));
            pc = 0x35CBu; break;
        case 0x35CBu:
            vm->cpu.ip = 0x35CBu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF27u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x35D0u; break;
        case 0x35D0u:
            vm->cpu.ip = 0x35D0u;
            pc = pr_cc_e(&vm->cpu) ? 0x35D9u : 0x35D2u; break;
        case 0x35D2u:
            vm->cpu.ip = 0x35D2u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFF27u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0xFFu); }
            pc = 0x35D7u; break;
        case 0x35D7u:
            vm->cpu.ip = 0x35D7u;
            pc = pr_cc_ne(&vm->cpu) ? 0x35DEu : 0x35D9u; break;
        case 0x35D9u:
            vm->cpu.ip = 0x35D9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF27u), (uint8_t)(0x01u));
            pc = 0x35DEu; break;
        case 0x35DEu:
            vm->cpu.ip = 0x35DEu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x35E1u; break;
        case 0x35E1u:
            vm->cpu.ip = 0x35E1u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x35E4u; break;
        case 0x35E4u:
            vm->cpu.ip = 0x35E4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x35E5u; break;
        case 0x35E5u:
            vm->cpu.ip = 0x35E5u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x35E6u; break;
        case 0x35E6u:
            vm->cpu.ip = 0x35E6u;
            st = pr_vm_call_near(vm, 0x35E9u, 0x32E6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x35E9u:
            vm->cpu.ip = 0x35E9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF25u), (uint8_t)(0x01u));
            pc = 0x35EEu; break;
        case 0x35EEu:
            vm->cpu.ip = 0x35EEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u), (uint8_t)(0x00u));
            pc = 0x35F3u; break;
        case 0x35F3u:
            vm->cpu.ip = 0x35F3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u))));
            pc = 0x35F7u; break;
        case 0x35F7u:
            vm->cpu.ip = 0x35F7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x35F8u; break;
        case 0x35F8u:
            vm->cpu.ip = 0x35F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x35FAu; break;
        case 0x35FAu:
            vm->cpu.ip = 0x35FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x35FBu; break;
        case 0x35FBu:
            vm->cpu.ip = 0x35FBu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x35FCu; break;
        case 0x35FCu:
            vm->cpu.ip = 0x35FCu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x35FDu; break;
        case 0x35FDu:
            vm->cpu.ip = 0x35FDu;
            st = pr_vm_call_near(vm, 0x3600u, 0x3389u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3600u:
            vm->cpu.ip = 0x3600u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu), (uint16_t)(vm->cpu.ax));
            pc = 0x3604u; break;
        case 0x3604u:
            vm->cpu.ip = 0x3604u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du), (uint16_t)(vm->cpu.dx));
            pc = 0x3608u; break;
        case 0x3608u:
            vm->cpu.ip = 0x3608u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u), (uint8_t)(0x01u));
            pc = 0x360Du; break;
        case 0x360Du:
            vm->cpu.ip = 0x360Du;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Au), (uint8_t)(0x20u));
            pc = 0x3612u; break;
        case 0x3612u:
            vm->cpu.ip = 0x3612u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x3615u; break;
        case 0x3615u:
            vm->cpu.ip = 0x3615u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x3619u; break;
        case 0x3619u:
            vm->cpu.ip = 0x3619u;
            pc = pr_cc_e(&vm->cpu) ? 0x361Eu : 0x361Bu; break;
        case 0x361Bu:
            vm->cpu.ip = 0x361Bu;
            pc = 0x37C7u; break;
        case 0x361Eu:
            vm->cpu.ip = 0x361Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Au))));
            pc = 0x3622u; break;
        case 0x3622u:
            vm->cpu.ip = 0x3622u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3623u; break;
        case 0x3623u:
            vm->cpu.ip = 0x3623u;
            vm->cpu.di = (uint16_t)(0x3538u);
            pc = 0x3626u; break;
        case 0x3626u:
            vm->cpu.ip = 0x3626u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3627u; break;
        case 0x3627u:
            vm->cpu.ip = 0x3627u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3628u; break;
        case 0x3628u:
            vm->cpu.ip = 0x3628u;
            st = pr_vm_call_far(vm, 0x362Du, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x362Du:
            vm->cpu.ip = 0x362Du;
            pc = pr_cc_e(&vm->cpu) ? 0x3632u : 0x362Fu; break;
        case 0x362Fu:
            vm->cpu.ip = 0x362Fu;
            pc = 0x37C7u; break;
        case 0x3632u:
            vm->cpu.ip = 0x3632u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x3635u; break;
        case 0x3635u:
            vm->cpu.ip = 0x3635u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x3638u; break;
        case 0x3638u:
            vm->cpu.ip = 0x3638u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du)));
            pc = 0x363Cu; break;
        case 0x363Cu:
            vm->cpu.ip = 0x363Cu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu)));
            pc = 0x3640u; break;
        case 0x3640u:
            vm->cpu.ip = 0x3640u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3641u; break;
        case 0x3641u:
            vm->cpu.ip = 0x3641u;
            st = pr_vm_call_near(vm, 0x3644u, 0x1085u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3644u:
            vm->cpu.ip = 0x3644u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x3646u; break;
        case 0x3646u:
            vm->cpu.ip = 0x3646u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3660u : 0x3648u; break;
        case 0x3648u:
            vm->cpu.ip = 0x3648u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u))));
            pc = 0x364Cu; break;
        case 0x364Cu:
            vm->cpu.ip = 0x364Cu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x364Du; break;
        case 0x364Du:
            vm->cpu.ip = 0x364Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x364Fu; break;
        case 0x364Fu:
            vm->cpu.ip = 0x364Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3650u; break;
        case 0x3650u:
            vm->cpu.ip = 0x3650u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x3651u; break;
        case 0x3651u:
            vm->cpu.ip = 0x3651u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3652u; break;
        case 0x3652u:
            vm->cpu.ip = 0x3652u;
            st = pr_vm_call_near(vm, 0x3655u, 0x3389u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3655u:
            vm->cpu.ip = 0x3655u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu), (uint16_t)(vm->cpu.ax));
            pc = 0x3659u; break;
        case 0x3659u:
            vm->cpu.ip = 0x3659u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du), (uint16_t)(vm->cpu.dx));
            pc = 0x365Du; break;
        case 0x365Du:
            vm->cpu.ip = 0x365Du;
            pc = 0x37C4u; break;
        case 0x3660u:
            vm->cpu.ip = 0x3660u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x3663u; break;
        case 0x3663u:
            vm->cpu.ip = 0x3663u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x3666u; break;
        case 0x3666u:
            vm->cpu.ip = 0x3666u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du)));
            pc = 0x366Au; break;
        case 0x366Au:
            vm->cpu.ip = 0x366Au;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu)));
            pc = 0x366Eu; break;
        case 0x366Eu:
            vm->cpu.ip = 0x366Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF27u))));
            pc = 0x3672u; break;
        case 0x3672u:
            vm->cpu.ip = 0x3672u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3673u; break;
        case 0x3673u:
            vm->cpu.ip = 0x3673u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x3676u; break;
        case 0x3676u:
            vm->cpu.ip = 0x3676u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3677u; break;
        case 0x3677u:
            vm->cpu.ip = 0x3677u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x367Au; break;
        case 0x367Au:
            vm->cpu.ip = 0x367Au;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x367Bu; break;
        case 0x367Bu:
            vm->cpu.ip = 0x367Bu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x367Cu; break;
        case 0x367Cu:
            vm->cpu.ip = 0x367Cu;
            st = pr_vm_call_near(vm, 0x367Fu, 0x2AA0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x367Fu:
            vm->cpu.ip = 0x367Fu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Au), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x3683u; break;
        case 0x3683u:
            vm->cpu.ip = 0x3683u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Au))));
            pc = 0x3687u; break;
        case 0x3687u:
            vm->cpu.ip = 0x3687u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Eu);
            pc = 0x3689u; break;
        case 0x3689u:
            vm->cpu.ip = 0x3689u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3698u : 0x368Bu; break;
        case 0x368Bu:
            vm->cpu.ip = 0x368Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u), (uint8_t)(0x01u));
            pc = 0x3690u; break;
        case 0x3690u:
            vm->cpu.ip = 0x3690u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF23u), (uint8_t)(0x01u));
            pc = 0x3695u; break;
        case 0x3695u:
            vm->cpu.ip = 0x3695u;
            pc = 0x3770u; break;
        case 0x3698u:
            vm->cpu.ip = 0x3698u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x50u);
            pc = 0x369Au; break;
        case 0x369Au:
            vm->cpu.ip = 0x369Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x36A9u : 0x369Cu; break;
        case 0x369Cu:
            vm->cpu.ip = 0x369Cu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF24u), (uint8_t)(0xFFu));
            pc = 0x36A1u; break;
        case 0x36A1u:
            vm->cpu.ip = 0x36A1u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF23u), (uint8_t)(0xFFu));
            pc = 0x36A6u; break;
        case 0x36A6u:
            vm->cpu.ip = 0x36A6u;
            pc = 0x3770u; break;
        case 0x36A9u:
            vm->cpu.ip = 0x36A9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Du);
            pc = 0x36ABu; break;
        case 0x36ABu:
            vm->cpu.ip = 0x36ABu;
            pc = pr_cc_ne(&vm->cpu) ? 0x36F9u : 0x36ADu; break;
        case 0x36ADu:
            vm->cpu.ip = 0x36ADu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x36B0u; break;
        case 0x36B0u:
            vm->cpu.ip = 0x36B0u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x36B3u; break;
        case 0x36B3u:
            vm->cpu.ip = 0x36B3u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du)));
            pc = 0x36B7u; break;
        case 0x36B7u:
            vm->cpu.ip = 0x36B7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu)));
            pc = 0x36BBu; break;
        case 0x36BBu:
            vm->cpu.ip = 0x36BBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF27u))));
            pc = 0x36BFu; break;
        case 0x36BFu:
            vm->cpu.ip = 0x36BFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x36C0u; break;
        case 0x36C0u:
            vm->cpu.ip = 0x36C0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x36C3u; break;
        case 0x36C3u:
            vm->cpu.ip = 0x36C3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x36C4u; break;
        case 0x36C4u:
            vm->cpu.ip = 0x36C4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu))));
            pc = 0x36C7u; break;
        case 0x36C7u:
            vm->cpu.ip = 0x36C7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x36C8u; break;
        case 0x36C8u:
            vm->cpu.ip = 0x36C8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x36CBu; break;
        case 0x36CBu:
            vm->cpu.ip = 0x36CBu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x36CCu; break;
        case 0x36CCu:
            vm->cpu.ip = 0x36CCu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x36CDu; break;
        case 0x36CDu:
            vm->cpu.ip = 0x36CDu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x36D0u; break;
        case 0x36D0u:
            vm->cpu.ip = 0x36D0u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x36D1u; break;
        case 0x36D1u:
            vm->cpu.ip = 0x36D1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x36D2u; break;
        case 0x36D2u:
            vm->cpu.ip = 0x36D2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x36D3u; break;
        case 0x36D3u:
            vm->cpu.ip = 0x36D3u;
            st = pr_vm_call_near(vm, 0x36D6u, 0x2DFAu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x36D6u:
            vm->cpu.ip = 0x36D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x36D8u; break;
        case 0x36D8u:
            vm->cpu.ip = 0x36D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x36D9u; break;
        case 0x36D9u:
            vm->cpu.ip = 0x36D9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x36DBu; break;
        case 0x36DBu:
            vm->cpu.ip = 0x36DBu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x36DCu; break;
        case 0x36DCu:
            vm->cpu.ip = 0x36DCu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x36DEu; break;
        case 0x36DEu:
            vm->cpu.ip = 0x36DEu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x36DFu; break;
        case 0x36DFu:
            vm->cpu.ip = 0x36DFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x36E1u; break;
        case 0x36E1u:
            vm->cpu.ip = 0x36E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x36E2u; break;
        case 0x36E2u:
            vm->cpu.ip = 0x36E2u;
            st = pr_vm_call_far(vm, 0x36E7u, 0x00BAu, 0x1892u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x36E7u:
            vm->cpu.ip = 0x36E7u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x36EAu; break;
        case 0x36EAu:
            vm->cpu.ip = 0x36EAu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x36EDu; break;
        case 0x36EDu:
            vm->cpu.ip = 0x36EDu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x36EEu; break;
        case 0x36EEu:
            vm->cpu.ip = 0x36EEu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x36EFu; break;
        case 0x36EFu:
            vm->cpu.ip = 0x36EFu;
            st = pr_vm_call_near(vm, 0x36F2u, 0x32E6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x36F2u:
            vm->cpu.ip = 0x36F2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF23u), (uint8_t)(0x00u));
            pc = 0x36F7u; break;
        case 0x36F7u:
            vm->cpu.ip = 0x36F7u;
            pc = 0x3770u; break;
        case 0x36F9u:
            vm->cpu.ip = 0x36F9u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x54u);
            pc = 0x36FBu; break;
        case 0x36FBu:
            vm->cpu.ip = 0x36FBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x3740u : 0x36FDu; break;
        case 0x36FDu:
            vm->cpu.ip = 0x36FDu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x3700u; break;
        case 0x3700u:
            vm->cpu.ip = 0x3700u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x3703u; break;
        case 0x3703u:
            vm->cpu.ip = 0x3703u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du)));
            pc = 0x3707u; break;
        case 0x3707u:
            vm->cpu.ip = 0x3707u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu)));
            pc = 0x370Bu; break;
        case 0x370Bu:
            vm->cpu.ip = 0x370Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u))));
            pc = 0x370Eu; break;
        case 0x370Eu:
            vm->cpu.ip = 0x370Eu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x370Fu; break;
        case 0x370Fu:
            vm->cpu.ip = 0x370Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x3712u; break;
        case 0x3712u:
            vm->cpu.ip = 0x3712u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3713u; break;
        case 0x3713u:
            vm->cpu.ip = 0x3713u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3714u; break;
        case 0x3714u:
            vm->cpu.ip = 0x3714u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x3717u; break;
        case 0x3717u:
            vm->cpu.ip = 0x3717u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x3718u; break;
        case 0x3718u:
            vm->cpu.ip = 0x3718u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x3719u; break;
        case 0x3719u:
            vm->cpu.ip = 0x3719u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x371Au; break;
        case 0x371Au:
            vm->cpu.ip = 0x371Au;
            st = pr_vm_call_near(vm, 0x371Du, 0x2C3Du);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x371Du:
            vm->cpu.ip = 0x371Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x19u));
            pc = 0x371Fu; break;
        case 0x371Fu:
            vm->cpu.ip = 0x371Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3720u; break;
        case 0x3720u:
            vm->cpu.ip = 0x3720u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3722u; break;
        case 0x3722u:
            vm->cpu.ip = 0x3722u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3723u; break;
        case 0x3723u:
            vm->cpu.ip = 0x3723u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3725u; break;
        case 0x3725u:
            vm->cpu.ip = 0x3725u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3726u; break;
        case 0x3726u:
            vm->cpu.ip = 0x3726u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3728u; break;
        case 0x3728u:
            vm->cpu.ip = 0x3728u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3729u; break;
        case 0x3729u:
            vm->cpu.ip = 0x3729u;
            st = pr_vm_call_far(vm, 0x372Eu, 0x00BAu, 0x1892u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x372Eu:
            vm->cpu.ip = 0x372Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0016u)));
            pc = 0x3731u; break;
        case 0x3731u:
            vm->cpu.ip = 0x3731u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0014u)));
            pc = 0x3734u; break;
        case 0x3734u:
            vm->cpu.ip = 0x3734u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x3735u; break;
        case 0x3735u:
            vm->cpu.ip = 0x3735u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x3736u; break;
        case 0x3736u:
            vm->cpu.ip = 0x3736u;
            st = pr_vm_call_near(vm, 0x3739u, 0x32E6u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3739u:
            vm->cpu.ip = 0x3739u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF23u), (uint8_t)(0x00u));
            pc = 0x373Eu; break;
        case 0x373Eu:
            vm->cpu.ip = 0x373Eu;
            pc = 0x3770u; break;
        case 0x3740u:
            vm->cpu.ip = 0x3740u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x43u);
            pc = 0x3742u; break;
        case 0x3742u:
            vm->cpu.ip = 0x3742u;
            pc = pr_cc_ne(&vm->cpu) ? 0x3770u : 0x3744u; break;
        case 0x3744u:
            vm->cpu.ip = 0x3744u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du)));
            pc = 0x3748u; break;
        case 0x3748u:
            vm->cpu.ip = 0x3748u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu)));
            pc = 0x374Cu; break;
        case 0x374Cu:
            vm->cpu.ip = 0x374Cu;
            st = pr_vm_call_far(vm, 0x3751u, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3751u:
            vm->cpu.ip = 0x3751u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3752u; break;
        case 0x3752u:
            vm->cpu.ip = 0x3752u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du)));
            pc = 0x3756u; break;
        case 0x3756u:
            vm->cpu.ip = 0x3756u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu)));
            pc = 0x375Au; break;
        case 0x375Au:
            vm->cpu.ip = 0x375Au;
            st = pr_vm_call_far(vm, 0x375Fu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x375Fu:
            vm->cpu.ip = 0x375Fu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3760u; break;
        case 0x3760u:
            vm->cpu.ip = 0x3760u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x3762u; break;
        case 0x3762u:
            vm->cpu.ip = 0x3762u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3763u; break;
        case 0x3763u:
            vm->cpu.ip = 0x3763u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x08u));
            pc = 0x3765u; break;
        case 0x3765u:
            vm->cpu.ip = 0x3765u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3766u; break;
        case 0x3766u:
            vm->cpu.ip = 0x3766u;
            st = pr_vm_call_far(vm, 0x376Bu, 0x03E0u, 0x0052u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x376Bu:
            vm->cpu.ip = 0x376Bu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF23u), (uint8_t)(0x00u));
            pc = 0x3770u; break;
        case 0x3770u:
            vm->cpu.ip = 0x3770u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du)));
            pc = 0x3774u; break;
        case 0x3774u:
            vm->cpu.ip = 0x3774u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu)));
            pc = 0x3778u; break;
        case 0x3778u:
            vm->cpu.ip = 0x3778u;
            st = pr_vm_call_far(vm, 0x377Du, 0x03E0u, 0x005Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x377Du:
            vm->cpu.ip = 0x377Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x377Eu; break;
        case 0x377Eu:
            vm->cpu.ip = 0x377Eu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du)));
            pc = 0x3782u; break;
        case 0x3782u:
            vm->cpu.ip = 0x3782u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu)));
            pc = 0x3786u; break;
        case 0x3786u:
            vm->cpu.ip = 0x3786u;
            st = pr_vm_call_far(vm, 0x378Bu, 0x03E0u, 0x0061u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x378Bu:
            vm->cpu.ip = 0x378Bu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x378Cu; break;
        case 0x378Cu:
            vm->cpu.ip = 0x378Cu;
            st = pr_vm_call_far(vm, 0x3791u, 0x03E0u, 0x0034u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x3791u:
            vm->cpu.ip = 0x3791u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF23u))));
            pc = 0x3795u; break;
        case 0x3795u:
            vm->cpu.ip = 0x3795u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x3796u; break;
        case 0x3796u:
            vm->cpu.ip = 0x3796u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x3799u; break;
        case 0x3799u:
            vm->cpu.ip = 0x3799u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x379Du; break;
        case 0x379Du:
            vm->cpu.ip = 0x379Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x37B0u : 0x379Fu; break;
        case 0x379Fu:
            vm->cpu.ip = 0x379Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Au))));
            pc = 0x37A3u; break;
        case 0x37A3u:
            vm->cpu.ip = 0x37A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x37A4u; break;
        case 0x37A4u:
            vm->cpu.ip = 0x37A4u;
            vm->cpu.di = (uint16_t)(0x3538u);
            pc = 0x37A7u; break;
        case 0x37A7u:
            vm->cpu.ip = 0x37A7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x37A8u; break;
        case 0x37A8u:
            vm->cpu.ip = 0x37A8u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x37A9u; break;
        case 0x37A9u:
            vm->cpu.ip = 0x37A9u;
            st = pr_vm_call_far(vm, 0x37AEu, 0x0AF8u, 0x0DC0u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x37AEu:
            vm->cpu.ip = 0x37AEu;
            pc = pr_cc_e(&vm->cpu) ? 0x37B4u : 0x37B0u; break;
        case 0x37B0u:
            vm->cpu.ip = 0x37B0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x37B2u; break;
        case 0x37B2u:
            vm->cpu.ip = 0x37B2u;
            pc = 0x37B6u; break;
        case 0x37B4u:
            vm->cpu.ip = 0x37B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x37B6u; break;
        case 0x37B6u:
            vm->cpu.ip = 0x37B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x37B7u; break;
        case 0x37B7u:
            vm->cpu.ip = 0x37B7u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x37B8u; break;
        case 0x37B8u:
            vm->cpu.ip = 0x37B8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x37B9u; break;
        case 0x37B9u:
            vm->cpu.ip = 0x37B9u;
            st = pr_vm_call_near(vm, 0x37BCu, 0x3389u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x37BCu:
            vm->cpu.ip = 0x37BCu;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Bu), (uint16_t)(vm->cpu.ax));
            pc = 0x37C0u; break;
        case 0x37C0u:
            vm->cpu.ip = 0x37C0u;
            pr_vm_wr16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFF1Du), (uint16_t)(vm->cpu.dx));
            pc = 0x37C4u; break;
        case 0x37C4u:
            vm->cpu.ip = 0x37C4u;
            pc = 0x3612u; break;
        case 0x37C7u:
            vm->cpu.ip = 0x37C7u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0010u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x37CBu; break;
        case 0x37CBu:
            vm->cpu.ip = 0x37CBu;
            pc = pr_cc_e(&vm->cpu) ? 0x37DEu : 0x37CDu; break;
        case 0x37CDu:
            vm->cpu.ip = 0x37CDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x37CFu; break;
        case 0x37CFu:
            vm->cpu.ip = 0x37CFu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x37D0u; break;
        case 0x37D0u:
            vm->cpu.ip = 0x37D0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x37D2u; break;
        case 0x37D2u:
            vm->cpu.ip = 0x37D2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x37D3u; break;
        case 0x37D3u:
            vm->cpu.ip = 0x37D3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x27u));
            pc = 0x37D5u; break;
        case 0x37D5u:
            vm->cpu.ip = 0x37D5u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x37D6u; break;
        case 0x37D6u:
            vm->cpu.ip = 0x37D6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x17u));
            pc = 0x37D8u; break;
        case 0x37D8u:
            vm->cpu.ip = 0x37D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x37D9u; break;
        case 0x37D9u:
            vm->cpu.ip = 0x37D9u;
            st = pr_vm_call_far(vm, 0x37DEu, 0x03F1u, 0x0137u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x37DEu:
            vm->cpu.ip = 0x37DEu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x37E0u; break;
        case 0x37E0u:
            vm->cpu.ip = 0x37E0u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x37E1u; break;
        case 0x37E1u:
            vm->cpu.ip = 0x37E1u;
            pr_vm_retf(vm, 0x0012u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_005e_3558(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_005e_3558(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
