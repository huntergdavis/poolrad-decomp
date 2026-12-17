#include "poolrad/batch16b_vm.h"

/* OVL_006A_05A4: canonical_seg=0x006A entry=0x05A4 reachable_end=0x077A (470 code B, 470 bound B) */
pr_vm_status pr_vm_body_ovl_006a_05a4(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x05A4u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x05A4u:
            vm->cpu.ip = 0x05A4u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x05A5u; break;
        case 0x05A5u:
            vm->cpu.ip = 0x05A5u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0144u));
            pc = 0x05ABu; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBDu), (uint8_t)(0x00u));
            pc = 0x05AFu; break;
        case 0x05AFu:
            vm->cpu.ip = 0x05AFu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u), (uint8_t)(0x00u));
            pc = 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            pc = 0x05B8u; break;
        case 0x05B5u:
            vm->cpu.ip = 0x05B5u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05B8u; break;
        case 0x05B8u:
            vm->cpu.ip = 0x05B8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x05BBu; break;
        case 0x05BBu:
            vm->cpu.ip = 0x05BBu;
            pr_vm_cbw(vm);
            pc = 0x05BCu; break;
        case 0x05BCu:
            vm->cpu.ip = 0x05BCu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05BEu; break;
        case 0x05BEu:
            vm->cpu.ip = 0x05BEu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFC2u), (uint8_t)(0x00u));
            pc = 0x05C2u; break;
        case 0x05C2u:
            vm->cpu.ip = 0x05C2u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u), (uint8_t)(0x01u));
            pc = 0x05C6u; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            pc = 0x05CBu; break;
        case 0x05C8u:
            vm->cpu.ip = 0x05C8u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x05CBu; break;
        case 0x05CBu:
            vm->cpu.ip = 0x05CBu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFEBDu));
            pc = 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x05D0u; break;
        case 0x05D0u:
            vm->cpu.ip = 0x05D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u))));
            pc = 0x05D4u; break;
        case 0x05D4u:
            vm->cpu.ip = 0x05D4u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05D5u; break;
        case 0x05D5u:
            vm->cpu.ip = 0x05D5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x05D8u; break;
        case 0x05D8u:
            vm->cpu.ip = 0x05D8u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05D9u; break;
        case 0x05D9u:
            vm->cpu.ip = 0x05D9u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x05DAu; break;
        case 0x05DAu:
            vm->cpu.ip = 0x05DAu;
            st = pr_vm_call_near(vm, 0x05DDu, 0x025Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05DDu:
            vm->cpu.ip = 0x05DDu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05DEu; break;
        case 0x05DEu:
            vm->cpu.ip = 0x05DEu;
            st = pr_vm_call_far(vm, 0x05E3u, 0x00BAu, 0x1037u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05E3u:
            vm->cpu.ip = 0x05E3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x05E6u; break;
        case 0x05E6u:
            vm->cpu.ip = 0x05E6u;
            pr_vm_cbw(vm);
            pc = 0x05E7u; break;
        case 0x05E7u:
            vm->cpu.ip = 0x05E7u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x05E9u; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x05EBu; break;
        case 0x05EBu:
            vm->cpu.ip = 0x05EBu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x05EDu; break;
        case 0x05EDu:
            vm->cpu.ip = 0x05EDu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x05EFu; break;
        case 0x05EFu:
            vm->cpu.ip = 0x05EFu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u))));
            pc = 0x05F2u; break;
        case 0x05F2u:
            vm->cpu.ip = 0x05F2u;
            pr_vm_cbw(vm);
            pc = 0x05F3u; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x05F5u; break;
        case 0x05F5u:
            vm->cpu.ip = 0x05F5u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x05F7u; break;
        case 0x05F7u:
            vm->cpu.ip = 0x05F7u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x05F9u; break;
        case 0x05F9u:
            vm->cpu.ip = 0x05F9u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x05FBu; break;
        case 0x05FBu:
            vm->cpu.ip = 0x05FBu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x05FDu; break;
        case 0x05FDu:
            vm->cpu.ip = 0x05FDu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x05FFu; break;
        case 0x05FFu:
            vm->cpu.ip = 0x05FFu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFBEu));
            pc = 0x0602u; break;
        case 0x0602u:
            vm->cpu.ip = 0x0602u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0603u; break;
        case 0x0603u:
            vm->cpu.ip = 0x0603u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0604u; break;
        case 0x0604u:
            vm->cpu.ip = 0x0604u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x0607u; break;
        case 0x0607u:
            vm->cpu.ip = 0x0607u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0608u; break;
        case 0x0608u:
            vm->cpu.ip = 0x0608u;
            st = pr_vm_call_far(vm, 0x060Du, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x060Du:
            vm->cpu.ip = 0x060Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u))));
            pc = 0x0610u; break;
        case 0x0610u:
            vm->cpu.ip = 0x0610u;
            pr_vm_cbw(vm);
            pc = 0x0611u; break;
        case 0x0611u:
            vm->cpu.ip = 0x0611u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0613u; break;
        case 0x0613u:
            vm->cpu.ip = 0x0613u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x0616u; break;
        case 0x0616u:
            vm->cpu.ip = 0x0616u;
            pr_vm_cbw(vm);
            pc = 0x0617u; break;
        case 0x0617u:
            vm->cpu.ip = 0x0617u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x0619u; break;
        case 0x0619u:
            vm->cpu.ip = 0x0619u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x061Bu; break;
        case 0x061Bu:
            vm->cpu.ip = 0x061Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x061Du; break;
        case 0x061Du:
            vm->cpu.ip = 0x061Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x0621u; break;
        case 0x0621u:
            vm->cpu.ip = 0x0621u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.ax));
            pc = 0x0623u; break;
        case 0x0623u:
            vm->cpu.ip = 0x0623u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x0625u; break;
        case 0x0625u:
            vm->cpu.ip = 0x0625u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x00B1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x062Bu; break;
        case 0x062Bu:
            vm->cpu.ip = 0x062Bu;
            pc = pr_cc_ne(&vm->cpu) ? 0x065Eu : 0x062Du; break;
        case 0x062Du:
            vm->cpu.ip = 0x062Du;
            vm->cpu.di = (uint16_t)(0x056Eu);
            pc = 0x0630u; break;
        case 0x0630u:
            vm->cpu.ip = 0x0630u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0631u; break;
        case 0x0631u:
            vm->cpu.ip = 0x0631u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0632u; break;
        case 0x0632u:
            vm->cpu.ip = 0x0632u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x0635u; break;
        case 0x0635u:
            vm->cpu.ip = 0x0635u;
            pr_vm_cbw(vm);
            pc = 0x0636u; break;
        case 0x0636u:
            vm->cpu.ip = 0x0636u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x0638u; break;
        case 0x0638u:
            vm->cpu.ip = 0x0638u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x063Au; break;
        case 0x063Au:
            vm->cpu.ip = 0x063Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x063Cu; break;
        case 0x063Cu:
            vm->cpu.ip = 0x063Cu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x063Eu; break;
        case 0x063Eu:
            vm->cpu.ip = 0x063Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u))));
            pc = 0x0641u; break;
        case 0x0641u:
            vm->cpu.ip = 0x0641u;
            pr_vm_cbw(vm);
            pc = 0x0642u; break;
        case 0x0642u:
            vm->cpu.ip = 0x0642u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0644u; break;
        case 0x0644u:
            vm->cpu.ip = 0x0644u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0646u; break;
        case 0x0646u:
            vm->cpu.ip = 0x0646u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0648u; break;
        case 0x0648u:
            vm->cpu.ip = 0x0648u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x064Au; break;
        case 0x064Au:
            vm->cpu.ip = 0x064Au;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x064Cu; break;
        case 0x064Cu:
            vm->cpu.ip = 0x064Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x064Eu; break;
        case 0x064Eu:
            vm->cpu.ip = 0x064Eu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFBEu));
            pc = 0x0651u; break;
        case 0x0651u:
            vm->cpu.ip = 0x0651u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0652u; break;
        case 0x0652u:
            vm->cpu.ip = 0x0652u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0653u; break;
        case 0x0653u:
            vm->cpu.ip = 0x0653u;
            vm->cpu.ax = (uint16_t)(0x0002u);
            pc = 0x0656u; break;
        case 0x0656u:
            vm->cpu.ip = 0x0656u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0657u; break;
        case 0x0657u:
            vm->cpu.ip = 0x0657u;
            st = pr_vm_call_far(vm, 0x065Cu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x065Cu:
            vm->cpu.ip = 0x065Cu;
            pc = 0x066Cu; break;
        case 0x065Eu:
            vm->cpu.ip = 0x065Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x0661u; break;
        case 0x0661u:
            vm->cpu.ip = 0x0661u;
            pr_vm_cbw(vm);
            pc = 0x0662u; break;
        case 0x0662u:
            vm->cpu.ip = 0x0662u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0664u; break;
        case 0x0664u:
            vm->cpu.ip = 0x0664u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFC2u), (uint8_t)(0x01u));
            pc = 0x0668u; break;
        case 0x0668u:
            vm->cpu.ip = 0x0668u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBDu), (uint8_t)(0x01u));
            pc = 0x066Cu; break;
        case 0x066Cu:
            vm->cpu.ip = 0x066Cu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x0670u; break;
        case 0x0670u:
            vm->cpu.ip = 0x0670u;
            pc = pr_cc_e(&vm->cpu) ? 0x0675u : 0x0672u; break;
        case 0x0672u:
            vm->cpu.ip = 0x0672u;
            pc = 0x05C8u; break;
        case 0x0675u:
            vm->cpu.ip = 0x0675u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0679u; break;
        case 0x0679u:
            vm->cpu.ip = 0x0679u;
            pc = pr_cc_e(&vm->cpu) ? 0x067Eu : 0x067Bu; break;
        case 0x067Bu:
            vm->cpu.ip = 0x067Bu;
            pc = 0x05B5u; break;
        case 0x067Eu:
            vm->cpu.ip = 0x067Eu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFBDu);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x0682u; break;
        case 0x0682u:
            vm->cpu.ip = 0x0682u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0687u : 0x0684u; break;
        case 0x0684u:
            vm->cpu.ip = 0x0684u;
            pc = 0x076Du; break;
        case 0x0687u:
            vm->cpu.ip = 0x0687u;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D94u)));
            pc = 0x068Bu; break;
        case 0x068Bu:
            vm->cpu.ip = 0x068Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x5D92u)));
            pc = 0x068Fu; break;
        case 0x068Fu:
            vm->cpu.ip = 0x068Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFAFu));
            pc = 0x0692u; break;
        case 0x0692u:
            vm->cpu.ip = 0x0692u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0693u; break;
        case 0x0693u:
            vm->cpu.ip = 0x0693u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0694u; break;
        case 0x0694u:
            vm->cpu.ip = 0x0694u;
            vm->cpu.di = (uint16_t)(0x0570u);
            pc = 0x0697u; break;
        case 0x0697u:
            vm->cpu.ip = 0x0697u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0698u; break;
        case 0x0698u:
            vm->cpu.ip = 0x0698u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0699u; break;
        case 0x0699u:
            vm->cpu.ip = 0x0699u;
            st = pr_vm_call_far(vm, 0x069Eu, 0x0AF8u, 0x0B0Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x069Eu:
            vm->cpu.ip = 0x069Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x06A0u; break;
        case 0x06A0u:
            vm->cpu.ip = 0x06A0u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06A1u; break;
        case 0x06A1u:
            vm->cpu.ip = 0x06A1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x06A3u; break;
        case 0x06A3u:
            vm->cpu.ip = 0x06A3u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06A4u; break;
        case 0x06A4u:
            vm->cpu.ip = 0x06A4u;
            st = pr_vm_call_far(vm, 0x06A9u, 0x00BAu, 0x16ECu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06A9u:
            vm->cpu.ip = 0x06A9u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBEu), (uint8_t)(0x03u));
            pc = 0x06ADu; break;
        case 0x06ADu:
            vm->cpu.ip = 0x06ADu;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u), (uint8_t)(0x00u));
            pc = 0x06B1u; break;
        case 0x06B1u:
            vm->cpu.ip = 0x06B1u;
            pc = 0x06B6u; break;
        case 0x06B3u:
            vm->cpu.ip = 0x06B3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC1u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x06B6u; break;
        case 0x06B6u:
            vm->cpu.ip = 0x06B6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x06B9u; break;
        case 0x06B9u:
            vm->cpu.ip = 0x06B9u;
            pr_vm_cbw(vm);
            pc = 0x06BAu; break;
        case 0x06BAu:
            vm->cpu.ip = 0x06BAu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x06BCu; break;
        case 0x06BCu:
            vm->cpu.ip = 0x06BCu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFC2u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x00u); }
            pc = 0x06C0u; break;
        case 0x06C0u:
            vm->cpu.ip = 0x06C0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x06C5u : 0x06C2u; break;
        case 0x06C2u:
            vm->cpu.ip = 0x06C2u;
            pc = 0x0764u; break;
        case 0x06C5u:
            vm->cpu.ip = 0x06C5u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x06C8u; break;
        case 0x06C8u:
            vm->cpu.ip = 0x06C8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x00u);
            pc = 0x06CAu; break;
        case 0x06CAu:
            vm->cpu.ip = 0x06CAu;
            pc = pr_cc_ne(&vm->cpu) ? 0x06E1u : 0x06CCu; break;
        case 0x06CCu:
            vm->cpu.ip = 0x06CCu;
            vm->cpu.di = (uint16_t)(0x057Eu);
            pc = 0x06CFu; break;
        case 0x06CFu:
            vm->cpu.ip = 0x06CFu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06D0u; break;
        case 0x06D0u:
            vm->cpu.ip = 0x06D0u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06D1u; break;
        case 0x06D1u:
            vm->cpu.ip = 0x06D1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x06D4u; break;
        case 0x06D4u:
            vm->cpu.ip = 0x06D4u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06D5u; break;
        case 0x06D5u:
            vm->cpu.ip = 0x06D5u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06D6u; break;
        case 0x06D6u:
            vm->cpu.ip = 0x06D6u;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x06D9u; break;
        case 0x06D9u:
            vm->cpu.ip = 0x06D9u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06DAu; break;
        case 0x06DAu:
            vm->cpu.ip = 0x06DAu;
            st = pr_vm_call_far(vm, 0x06DFu, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06DFu:
            vm->cpu.ip = 0x06DFu;
            pc = 0x06F8u; break;
        case 0x06E1u:
            vm->cpu.ip = 0x06E1u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x06E3u; break;
        case 0x06E3u:
            vm->cpu.ip = 0x06E3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x06F8u : 0x06E5u; break;
        case 0x06E5u:
            vm->cpu.ip = 0x06E5u;
            vm->cpu.di = (uint16_t)(0x0591u);
            pc = 0x06E8u; break;
        case 0x06E8u:
            vm->cpu.ip = 0x06E8u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x06E9u; break;
        case 0x06E9u:
            vm->cpu.ip = 0x06E9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06EAu; break;
        case 0x06EAu:
            vm->cpu.ip = 0x06EAu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x06EDu; break;
        case 0x06EDu:
            vm->cpu.ip = 0x06EDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x06EEu; break;
        case 0x06EEu:
            vm->cpu.ip = 0x06EEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x06EFu; break;
        case 0x06EFu:
            vm->cpu.ip = 0x06EFu;
            vm->cpu.ax = (uint16_t)(0x0028u);
            pc = 0x06F2u; break;
        case 0x06F2u:
            vm->cpu.ip = 0x06F2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06F3u; break;
        case 0x06F3u:
            vm->cpu.ip = 0x06F3u;
            st = pr_vm_call_far(vm, 0x06F8u, 0x0AF8u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x06F8u:
            vm->cpu.ip = 0x06F8u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x06FAu; break;
        case 0x06FAu:
            vm->cpu.ip = 0x06FAu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x06FBu; break;
        case 0x06FBu:
            vm->cpu.ip = 0x06FBu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBEu))));
            pc = 0x06FEu; break;
        case 0x06FEu:
            vm->cpu.ip = 0x06FEu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0700u; break;
        case 0x0700u:
            vm->cpu.ip = 0x0700u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0011u));
            pc = 0x0703u; break;
        case 0x0703u:
            vm->cpu.ip = 0x0703u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0704u; break;
        case 0x0704u:
            vm->cpu.ip = 0x0704u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0706u; break;
        case 0x0706u:
            vm->cpu.ip = 0x0706u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0707u; break;
        case 0x0707u:
            vm->cpu.ip = 0x0707u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFD6u));
            pc = 0x070Au; break;
        case 0x070Au:
            vm->cpu.ip = 0x070Au;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x070Bu; break;
        case 0x070Bu:
            vm->cpu.ip = 0x070Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x070Cu; break;
        case 0x070Cu:
            vm->cpu.ip = 0x070Cu;
            st = pr_vm_call_far(vm, 0x0711u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0711u:
            vm->cpu.ip = 0x0711u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBFu), (uint8_t)(0x13u));
            pc = 0x0715u; break;
        case 0x0715u:
            vm->cpu.ip = 0x0715u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u), (uint8_t)(0x01u));
            pc = 0x0719u; break;
        case 0x0719u:
            vm->cpu.ip = 0x0719u;
            pc = 0x071Eu; break;
        case 0x071Bu:
            vm->cpu.ip = 0x071Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC0u); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x071Eu; break;
        case 0x071Eu:
            vm->cpu.ip = 0x071Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBFu))));
            pc = 0x0721u; break;
        case 0x0721u:
            vm->cpu.ip = 0x0721u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0723u; break;
        case 0x0723u:
            vm->cpu.ip = 0x0723u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0724u; break;
        case 0x0724u:
            vm->cpu.ip = 0x0724u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0725u; break;
        case 0x0725u:
            vm->cpu.ip = 0x0725u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBEu))));
            pc = 0x0728u; break;
        case 0x0728u:
            vm->cpu.ip = 0x0728u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x072Au; break;
        case 0x072Au:
            vm->cpu.ip = 0x072Au;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0011u));
            pc = 0x072Du; break;
        case 0x072Du:
            vm->cpu.ip = 0x072Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x072Eu; break;
        case 0x072Eu:
            vm->cpu.ip = 0x072Eu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x0730u; break;
        case 0x0730u:
            vm->cpu.ip = 0x0730u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0731u; break;
        case 0x0731u:
            vm->cpu.ip = 0x0731u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC1u))));
            pc = 0x0734u; break;
        case 0x0734u:
            vm->cpu.ip = 0x0734u;
            pr_vm_cbw(vm);
            pc = 0x0735u; break;
        case 0x0735u:
            vm->cpu.ip = 0x0735u;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x0737u; break;
        case 0x0737u:
            vm->cpu.ip = 0x0737u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x0739u; break;
        case 0x0739u:
            vm->cpu.ip = 0x0739u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x073Bu; break;
        case 0x073Bu:
            vm->cpu.ip = 0x073Bu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x073Du; break;
        case 0x073Du:
            vm->cpu.ip = 0x073Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFC0u))));
            pc = 0x0740u; break;
        case 0x0740u:
            vm->cpu.ip = 0x0740u;
            pr_vm_cbw(vm);
            pc = 0x0741u; break;
        case 0x0741u:
            vm->cpu.ip = 0x0741u;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0743u; break;
        case 0x0743u:
            vm->cpu.ip = 0x0743u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0745u; break;
        case 0x0745u:
            vm->cpu.ip = 0x0745u;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x0747u; break;
        case 0x0747u:
            vm->cpu.ip = 0x0747u;
            vm->cpu.di = (uint16_t)(pr_vm_shl16(vm, vm->cpu.di, 0x01u));
            pc = 0x0749u; break;
        case 0x0749u:
            vm->cpu.ip = 0x0749u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.si));
            pc = 0x074Bu; break;
        case 0x074Bu:
            vm->cpu.ip = 0x074Bu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.dx));
            pc = 0x074Du; break;
        case 0x074Du:
            vm->cpu.ip = 0x074Du;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + vm->cpu.di + 0xFFBEu));
            pc = 0x0750u; break;
        case 0x0750u:
            vm->cpu.ip = 0x0750u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0751u; break;
        case 0x0751u:
            vm->cpu.ip = 0x0751u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0752u; break;
        case 0x0752u:
            vm->cpu.ip = 0x0752u;
            st = pr_vm_call_far(vm, 0x0757u, 0x0709u, 0x0626u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0757u:
            vm->cpu.ip = 0x0757u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFBFu);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), 0x03u))); }
            pc = 0x075Bu; break;
        case 0x075Bu:
            vm->cpu.ip = 0x075Bu;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC0u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x03u); }
            pc = 0x075Fu; break;
        case 0x075Fu:
            vm->cpu.ip = 0x075Fu;
            pc = pr_cc_ne(&vm->cpu) ? 0x071Bu : 0x0761u; break;
        case 0x0761u:
            vm->cpu.ip = 0x0761u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFBEu); pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_inc8(vm, pr_vm_rd8(vm, _s, _o)))); }
            pc = 0x0764u; break;
        case 0x0764u:
            vm->cpu.ip = 0x0764u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0xFFC1u);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x01u); }
            pc = 0x0768u; break;
        case 0x0768u:
            vm->cpu.ip = 0x0768u;
            pc = pr_cc_e(&vm->cpu) ? 0x076Du : 0x076Au; break;
        case 0x076Au:
            vm->cpu.ip = 0x076Au;
            pc = 0x06B3u; break;
        case 0x076Du:
            vm->cpu.ip = 0x076Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFBDu))));
            pc = 0x0770u; break;
        case 0x0770u:
            vm->cpu.ip = 0x0770u;
            pr_vm_wr8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0773u; break;
        case 0x0773u:
            vm->cpu.ip = 0x0773u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0xFFFFu))));
            pc = 0x0776u; break;
        case 0x0776u:
            vm->cpu.ip = 0x0776u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0778u; break;
        case 0x0778u:
            vm->cpu.ip = 0x0778u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0779u; break;
        case 0x0779u:
            vm->cpu.ip = 0x0779u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

pr_vm_status pr_vm_run_ovl_006a_05a4(pr_cpu *cpu_inout, pr_bus *bus, uint16_t load_base, uint64_t step_budget)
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
    st = pr_vm_body_ovl_006a_05a4(&vm);
    *cpu_inout = vm.cpu;
    return st;
}
